#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MINIMP3_IMPLEMENTATION
#define MINIMP3_ONLY_MP3
#include "../third_party/minimp3/minimp3_ex.h"

#include "audio.h"

#define AUDIO_CHANNEL 0
#define BUFFER_FRAMES 4096
#define BUFFER_COUNT 2

static mp3dec_ex_t decoder;
static ndspWaveBuf waveBuf[BUFFER_COUNT];

static s16 *audioBuffers[BUFFER_COUNT];
static s16 *decodeBuffer;

static bool initialized = false;
static bool playing = false;
static bool paused = false;
static bool finished = false;

static int channels = 0;
static int nextBuffer = 0;

static bool fillBuffer(int index)
{
    if (!playing || finished)
        return false;

    size_t samples = mp3dec_ex_read(
        &decoder,
        decodeBuffer,
        BUFFER_FRAMES * channels
    );

    if (samples == 0)
    {
        finished = true;
        return false;
    }

    size_t frames = samples / channels;

    if (channels == 2)
    {
        memcpy(
            audioBuffers[index],
            decodeBuffer,
            samples * sizeof(s16)
        );
    }
    else
    {
        for (size_t i = 0; i < frames; i++)
        {
            audioBuffers[index][i * 2] = decodeBuffer[i];
            audioBuffers[index][i * 2 + 1] = decodeBuffer[i];
        }
    }

    DSP_FlushDataCache(
        audioBuffers[index],
        frames * 2 * sizeof(s16)
    );

    waveBuf[index].data_pcm16 = audioBuffers[index];
    waveBuf[index].nsamples = frames;
    waveBuf[index].looping = false;

    ndspChnWaveBufAdd(AUDIO_CHANNEL, &waveBuf[index]);

    return true;
}

bool audioInit(void)
{
    if (R_FAILED(ndspInit()))
        return false;

    ndspSetOutputMode(NDSP_OUTPUT_STEREO);
    ndspChnSetInterp(AUDIO_CHANNEL, NDSP_INTERP_LINEAR);

    ndspSetMasterVol(0.7f);

    for (int i = 0; i < BUFFER_COUNT; i++)
    {
        audioBuffers[i] = linearAlloc(
            BUFFER_FRAMES * 2 * sizeof(s16)
        );

        if (!audioBuffers[i])
        {
            audioExit();
            return false;
        }
    }

    decodeBuffer = malloc(
        BUFFER_FRAMES * 2 * sizeof(s16)
    );

    if (!decodeBuffer)
    {
        audioExit();
        return false;
    }

    memset(waveBuf, 0, sizeof(waveBuf));

    initialized = true;
    return true;
}

bool audioStart(const char *path)
{
    if (!initialized)
        return false;

    audioStop();

    memset(&decoder, 0, sizeof(decoder));

    if (mp3dec_ex_open(
        &decoder,
        path,
        MP3D_SEEK_TO_SAMPLE
    ) != 0)
    {
        return false;
    }

    channels = decoder.info.channels;

    if (channels < 1 || channels > 2 ||
        decoder.info.hz <= 0)
    {
        mp3dec_ex_close(&decoder);
        return false;
    }

    ndspChnReset(AUDIO_CHANNEL);

    ndspChnSetRate(
        AUDIO_CHANNEL,
        (float)decoder.info.hz
    );

    ndspChnSetFormat(
        AUDIO_CHANNEL,
        NDSP_FORMAT_STEREO_PCM16
    );

    float mix[12] = {0};
    mix[0] = 1.0f;
    mix[1] = 1.0f;

    ndspChnSetMix(AUDIO_CHANNEL, mix);

    memset(waveBuf, 0, sizeof(waveBuf));

    playing = true;
    paused = false;
    finished = false;
    nextBuffer = 0;

    fillBuffer(0);
    fillBuffer(1);

    return true;
}

void audioUpdate(void)
{
    if (!playing || paused || !initialized)
        return;

    if (waveBuf[nextBuffer].status == NDSP_WBUF_DONE ||
        waveBuf[nextBuffer].status == NDSP_WBUF_FREE)
    {
        if (finished)
        {
            if (waveBuf[0].status == NDSP_WBUF_DONE &&
                waveBuf[1].status == NDSP_WBUF_DONE)
            {
                audioStop();
            }
            return;
        }

        fillBuffer(nextBuffer);
        nextBuffer = 1 - nextBuffer;
    }
}

void audioTogglePause(void)
{
    if (!playing)
        return;

    paused = !paused;

    ndspChnSetPaused(AUDIO_CHANNEL, paused);
}

void audioSetVolume(float volume)
{
    if (volume < 0.0f)
        volume = 0.0f;

    if (volume > 1.0f)
        volume = 1.0f;

    ndspSetMasterVol(volume);
}

bool audioIsPlaying(void)
{
    return playing && !paused;
}

void audioStop(void)
{
    if (!initialized)
        return;

    ndspChnReset(AUDIO_CHANNEL);

    if (playing)
        mp3dec_ex_close(&decoder);

    playing = false;
    paused = false;
    finished = false;
}

void audioExit(void)
{
    if (initialized)
        audioStop();

    if (decodeBuffer)
    {
        free(decodeBuffer);
        decodeBuffer = NULL;
    }

    for (int i = 0; i < BUFFER_COUNT; i++)
    {
        if (audioBuffers[i])
        {
            linearFree(audioBuffers[i]);
            audioBuffers[i] = NULL;
        }
    }

    if (initialized)
        ndspExit();

    initialized = false;
}

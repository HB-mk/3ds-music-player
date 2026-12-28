
#include <3ds.h>
#include <stdio.h>
#include "touch.h"
#include "playlist.h"
#include "ui.h"

#include "library.h"
#include "audio.h"

static void drawScreen(
    int selected,
    bool audioReady,
    bool started,
    bool paused
)
{
    consoleClear();

    printf("\x1b[32m3DS MUSIC PLAYER\n");
    printf("\x1b[37m--------------------------------\n\n");

    if (!audioReady)
    {
        printf("\x1b[31mAudio kon niet starten.\n");
        printf("\x1b[37m\nSTART = Afsluiten\n");
        return;
    }

    printf("Muzieknummers: %d\n\n", songCount);

    if (songCount == 0)
    {
        printf("Geen MP3-bestanden gevonden.\n");
        printf("\nPlaats MP3's in:\n");
        printf("sdmc:/music\n");
    }
    else
    {
        int visibleSongs = songCount < 15 ? songCount : 15;

        for (int i = 0; i < visibleSongs; i++)
        {
            if (i == selected)
                printf("\x1b[32m> %.45s\n", songs[i].name);
            else
                printf("\x1b[37m  %.45s\n", songs[i].name);
        }
    }

    printf("\n\x1b[37m--------------------------------\n");

    if (started)
    {
        if (paused)
            printf("Status: Gepauzeerd\n");
        else
            printf("Status: Afspelen\n");
    }
    else
    {
        printf("Status: Gestopt\n");
    }

    printf("\nA = Afspelen");
    printf("\nB = Pauzeren");
    printf("\nOMHOOG/OMLAAG = Selecteren");
    printf("\nL/R = Vorige/Volgende");
    printf("\nSTART = Afsluiten\n");
}

int main(void)
{
    gfxInitDefault();

    PrintConsole topScreen;
    consoleInit(GFX_TOP, &topScreen);
    consoleSelect(&topScreen);

    libraryScan();

    bool audioReady = audioInit();

    int selected = 0;
    bool started = false;
    bool paused = false;
    bool screenDirty = true;

    while (aptMainLoop())
    {
        hidScanInput();

        u32 keys = hidKeysDown();

        if (keys & KEY_START)
            break;

        if (songCount > 0)
        {
            if (keys & KEY_DOWN)
            {
                selected = (selected + 1) % songCount;
                screenDirty = true;
            }

            if (keys & KEY_UP)
            {
                selected = (selected - 1 + songCount) % songCount;
                screenDirty = true;
            }

            if (keys & KEY_L)
            {
                selected = (selected - 1 + songCount) % songCount;
                screenDirty = true;
            }

            if (keys & KEY_R)
            {
                selected = (selected + 1) % songCount;
                screenDirty = true;
            }

            if ((keys & KEY_A) && audioReady)
            {
                if (audioStart(songs[selected].path))
                {
                    started = true;
                    paused = false;
                }

                screenDirty = true;
            }

            if ((keys & KEY_B) && audioReady && started)
            {
                audioTogglePause();
                paused = !paused;
                screenDirty = true;
            }
        }

        if (audioReady)
            audioUpdate();

        if (screenDirty)
        {
            drawScreen(
                selected,
                audioReady,
                started,
                paused
            );

            screenDirty = false;
        }

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    audioExit();
    gfxExit();

    return 0;
}

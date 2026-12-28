#ifndef AUDIO_H
#define AUDIO_H

#include <3ds.h>
#include <stdbool.h>

bool audioInit(void);
bool audioStart(const char *path);
void audioUpdate(void);
void audioTogglePause(void);
void audioStop(void);
void audioSetVolume(float volume);
bool audioIsPlaying(void);
void audioExit(void);

#endif

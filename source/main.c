#include <3ds.h>
#include <stdio.h>

#include "library.h"
#include "audio.h"

int main(void)
{
    gfxInitDefault();

    PrintConsole topScreen;
    consoleInit(GFX_TOP, &topScreen);
    consoleSelect(&topScreen);

    libraryScan();

    bool audioReady = audioInit();
    int selected = 0;

    while (aptMainLoop())
    {
        hidScanInput();
        u32 keys = hidKeysDown();

        if (keys & KEY_START)
            break;

        if (songCount > 0)
        {
            if (keys & KEY_DOWN)
                selected = (selected + 1) % songCount;

            if (keys & KEY_UP)
                selected = (selected - 1 + songCount) % songCount;

            if (keys & KEY_A && audioReady)
                audioStart(songs[selected].path);

            if (keys & KEY_B && audioReady)
                audioTogglePause();

            if (keys & KEY_L)
                selected = (selected - 1 + songCount) % songCount;

            if (keys & KEY_R)
                selected = (selected + 1) % songCount;
        }

        if (audioReady)
            audioUpdate();

        consoleClear();

        printf("\x1b[32m3DS MUSIC PLAYER\n");
        printf("\x1b[37m------------------------\n\n");

        if (!audioReady)
        {
            printf("Audio kon niet starten.\n");
        }
        else
        {
            printf("Muzieknummers: %d\n\n", songCount);

            for (int i = 0; i < songCount && i < 15; i++)
            {
                if (i == selected)
                    printf("\x1b[32m> %s\n", songs[i].name);
                else
                    printf("\x1b[37m  %s\n", songs[i].name);
            }

            printf("\nA = Afspelen");
            printf("\nB = Pauzeren");
            printf("\nSTART = Afsluiten");
        }

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    audioExit();
    gfxExit();

    return 0;
}

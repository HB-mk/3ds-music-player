#include <3ds.h>
#include <stdio.h>
#include "library.h"

int main(void)
{
    gfxInitDefault();

    consoleInit(GFX_TOP, NULL);
    consoleClear();

    libraryScan();

    while (aptMainLoop())
    {
        hidScanInput();
        u32 keys = hidKeysDown();

        consoleClear();

        printf("\x1b[32m3DS MUSIC PLAYER\n");
        printf("\x1b[37m------------------------\n\n");
        printf("Aantal nummers: %d\n\n", songCount);

        for (int i = 0; i < songCount && i < 12; i++)
        {
            printf("%d. %s\n", i + 1, songs[i].name);
        }

        printf("\nSTART = afsluiten\n");

        if (keys & KEY_START)
            break;

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}

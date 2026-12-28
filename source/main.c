#include <3ds.h>
#include <stdio.h>
#include "library.h"

int main(void)
{
    gfxInitDefault();

    consoleInit(GFX_TOP, NULL);
    consoleInit(GFX_BOTTOM, NULL);

    libraryScan();

    while (aptMainLoop())
    {
        hidScanInput();
        u32 keys = hidKeysDown();

        consoleSelect(&GSPGPU_FRAMEBUFFER_FLIP(0));

        printf("\x1b[2J");
        printf("\x1b[32m3DS MUSIC PLAYER\n");
        printf("\x1b[37m------------------------\n\n");
        printf("Aantal nummers: %d\n\n", songCount);

        for (int i = 0; i < songCount && i < 15; i++)
            printf("%d. %s\n", i + 1, songs[i].name);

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

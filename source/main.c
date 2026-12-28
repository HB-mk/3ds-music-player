#include <3ds.h>
#include <stdio.h>

int main(void)
{
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);

    printf("\x1b[32m3DS MUSIC PLAYER\n");
    printf("\x1b[37m------------------------\n\n");
    printf("Welkom bij mijn muziekspeler!\n\n");
    printf("Eerste online build\n\n");
    printf("Druk op START om af te sluiten.\n");

    while (aptMainLoop())
    {
        hidScanInput();
        u32 kDown = hidKeysDown();

        if (kDown & KEY_START)
            break;

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}

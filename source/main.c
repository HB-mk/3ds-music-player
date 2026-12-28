#include <3ds.h>
#include <stdio.h>
#include <dirent.h>
#include <string.h>

int main(void)
{
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);

    printf("\x1b[32m3DS MUSIC PLAYER\n");
    printf("\x1b[37m------------------------\n\n");
    printf("Mijn muziek\n\n");

    DIR *dir = opendir("sdmc:/music");
    struct dirent *entry;

    if (dir == NULL) {
        printf("Map /music niet gevonden.\n");
        printf("Maak een map music op je SD-kaart.\n");
    } else {
        while ((entry = readdir(dir)) != NULL) {
            if (strstr(entry->d_name, ".mp3") != NULL ||
                strstr(entry->d_name, ".MP3") != NULL) {
                printf("  %s\n", entry->d_name);
            }
        }
        closedir(dir);
    }

    printf("\n\nB = afsluiten\n");
    printf("START = afsluiten\n");

    while (aptMainLoop()) {
        hidScanInput();
        u32 kDown = hidKeysDown();

        if (kDown & (KEY_START | KEY_B))
            break;

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}

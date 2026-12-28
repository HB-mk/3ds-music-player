
#include <3ds.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "library.h"
#include "audio.h"
#include "touch.h"
#include "playlist.h"
#include "ui.h"

static void drawScreen(
    int selected,
    bool audioReady,
    bool started,
    bool paused
)
{
    consoleSelect(NULL);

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

    // Bovenste en onderste scherm
    PrintConsole topScreen;
    PrintConsole bottomScreen;

    consoleInit(GFX_TOP, &topScreen);
    consoleInit(GFX_BOTTOM, &bottomScreen);

    // Muziekbibliotheek laden
    libraryScan();

    // Audio starten
    bool audioReady = audioInit();

    // Touchscreen en afspeellijsten initialiseren
    uiInit(&bottomScreen);

    int selected = 0;

    bool started = false;
    bool paused = false;
    bool screenDirty = true;

    while (aptMainLoop())
    {
        hidScanInput();

        u32 keys = hidKeysDown();

        // Afsluiten
        if (keys & KEY_START)
            break;

        // Fysieke knoppen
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

        // Touchscreenbediening
        UIAction action = uiHandleTouch(&selected, songCount);

        switch (action)
        {
            case UI_PLAY:
                if (songCount > 0 && audioReady)
                {
                    if (audioStart(songs[selected].path))
                    {
                        started = true;
                        paused = false;
                    }
                }
                screenDirty = true;
                break;

            case UI_PAUSE:
                if (audioReady && started)
                {
                    audioTogglePause();
                    paused = !paused;
                }
                screenDirty = true;
                break;

            case UI_PREVIOUS:
                if (songCount > 0)
                {
                    selected = (selected - 1 + songCount) % songCount;
                }
                screenDirty = true;
                break;

            case UI_NEXT:
                if (songCount > 0)
                {
                    selected = (selected + 1) % songCount;
                }
                screenDirty = true;
                break;

            case UI_CREATE_PLAYLIST:
                screenDirty = true;
                break;

            case UI_ADD_SONG:
            {
                int p = uiGetSelectedPlaylist();

                if (p >= 0 && selected >= 0 && selected < songCount)
                {
                    playlistAddSong(p, songs[selected].path);
                }

                screenDirty = true;
                break;
            }

            case UI_REMOVE_SONG:
            {
                int p = uiGetSelectedPlaylist();

                if (p >= 0 && selected >= 0 && selected < songCount)
                {
                    for (int i = 0; i < playlists[p].songCount; i++)
                    {
                        if (strcmp(
                            playlists[p].songs[i],
                            songs[selected].path
                        ) == 0)
                        {
                            playlistRemoveSong(p, i);
                            break;
                        }
                    }
                }

                screenDirty = true;
                break;
            }

            case UI_PLAYLIST_PREVIOUS:
                uiMovePlaylist(-1);
                screenDirty = true;
                break;

            case UI_PLAYLIST_NEXT:
                uiMovePlaylist(1);
                screenDirty = true;
                break;

            default:
                break;
        }

        // Audio bijwerken
        if (audioReady)
            audioUpdate();

        // Alleen tekenen als iets veranderd is
        if (screenDirty)
        {
            drawScreen(
                selected,
                audioReady,
                started,
                paused
            );

            uiDraw(
                selected,
                songCount,
                started,
                paused
            );

            screenDirty = false;
        }

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    // Opruimen
    audioExit();

    gfxExit();

    return 0;
}

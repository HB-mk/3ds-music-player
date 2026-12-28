#include <stdio.h>
#include <string.h>

#include "ui.h"
#include "touch.h"
#include "playlist.h"
#include "library.h"

static PrintConsole *bottomConsole = NULL;
static int selectedPlaylist = -1;
static int playlistNumber = 1;

void uiInit(PrintConsole *console)
{
    bottomConsole = console;

    playlistLoad();

    selectedPlaylist = playlistCount > 0 ? 0 : -1;
    playlistNumber = playlistCount + 1;
}

int uiGetSelectedPlaylist(void)
{
    return selectedPlaylist;
}

void uiDraw(int selected, int count, bool started, bool paused)
{
    if (!bottomConsole)
        return;

    consoleSelect(bottomConsole);
    consoleClear();

    printf("\x1b[32m3DS MUSIC PLAYER\n");
    printf("\x1b[37m------------------------------\n");

    printf("Nummer: ");

    if (count > 0 && selected >= 0 && selected < count)
        printf("%.25s\n", songs[selected].name);
    else
        printf("Geen nummer\n");

    printf("\n");

    if (!started)
        printf("Status: Gestopt\n");
    else if (paused)
        printf("Status: Gepauzeerd\n");
    else
        printf("Status: Afspelen\n");

    printf("\n\x1b[32m[ PLAY ]  [ PAUZE ]\n");
    printf("\x1b[37m[ VORIGE ] [ VOLGENDE ]\n");

    printf("\n\x1b[32mAFSPEELLIJST\n");

    if (selectedPlaylist >= 0 &&
        selectedPlaylist < playlistCount)
    {
        printf("\x1b[37m%s\n",
               playlists[selectedPlaylist].name);

        printf("Nummers: %d\n",
               playlists[selectedPlaylist].songCount);
    }
    else
    {
        printf("\x1b[37mGeen afspeellijst\n");
    }

    printf("\n[ NIEUWE LIJST ]\n");
    printf("[ NUMMER TOEVOEGEN ]\n");
    printf("[ NUMMER VERWIJDEREN ]\n");
    printf("[ VORIGE LIJST ] [ VOLGENDE LIJST ]\n");

    printf("\n\x1b[36mTik op een knop om te bedienen.\n");
}

UIAction uiHandleTouch(int *selected, int count)
{
    int x, y;

    if (!touchGetTap(&x, &y))
        return UI_NONE;

    // Bovenste bedieningsknoppen
    if (y >= 55 && y < 95)
    {
        if (x < 160)
            return UI_PLAY;

        return UI_PAUSE;
    }

    // Vorige en volgende nummer
    if (y >= 95 && y < 135)
    {
        if (x < 160)
            return UI_PREVIOUS;

        return UI_NEXT;
    }

    // Nieuwe afspeellijst
    if (y >= 165 && y < 190)
    {
        char name[PLAYLIST_NAME_SIZE];

        snprintf(name, sizeof(name),
                 "Playlist %d", playlistNumber);

        int result = playlistCreate(name);

        if (result >= 0)
        {
            selectedPlaylist = result;
            playlistNumber++;
        }

        return UI_CREATE_PLAYLIST;
    }

    // Nummer toevoegen
    if (y >= 190 && y < 215)
        return UI_ADD_SONG;

    // Nummer verwijderen
    if (y >= 215 && y < 240)
        return UI_REMOVE_SONG;

    // Wisselen van afspeellijst
    if (y >= 135 && y < 165)
    {
        if (x < 160)
            return UI_PLAYLIST_PREVIOUS;

        return UI_PLAYLIST_NEXT;
    }

    return UI_NONE;
}

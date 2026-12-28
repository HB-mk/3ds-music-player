void uiDraw(int selected, int count, bool started, bool paused)
{
    if (!bottomConsole)
        return;

    consoleSelect(bottomConsole);
    consoleClear();

    printf("\x1b[1;1H\x1b[32m3DS MUSIC PLAYER");
    printf("\x1b[3;1H\x1b[37mNummer: ");

    if (count > 0 && selected >= 0 && selected < count)
        printf("%.30s", songs[selected].name);
    else
        printf("Geen nummer");

    printf("\x1b[5;1HStatus: ");

    if (!started)
        printf("Gestopt");
    else if (paused)
        printf("Gepauzeerd");
    else
        printf("Afspelen");

    printf("\x1b[7;1H\x1b[32m[ PLAY ]             [ PAUZE ]");
    printf("\x1b[9;1H\x1b[37m[ VORIGE ]           [ VOLGENDE ]");

    printf("\x1b[12;1H\x1b[32mAFSPEELLIJST");

    if (selectedPlaylist >= 0 && selectedPlaylist < playlistCount)
        printf("\x1b[13;1H\x1b[37m%s", playlists[selectedPlaylist].name);
    else
        printf("\x1b[13;1H\x1b[37mGeen afspeellijst");

    printf("\x1b[15;1H\x1b[32m[ NIEUWE LIJST ]");
    printf("\x1b[17;1H\x1b[37m[ NUMMER TOEVOEGEN ]");
    printf("\x1b[19;1H\x1b[37m[ NUMMER VERWIJDEREN ]");
    printf("\x1b[21;1H\x1b[32m[ VORIGE LIJST ]     [ VOLGENDE LIJST ]");
}

UIAction uiHandleTouch(int *selected, int count)
{
    int x, y;

    if (!touchGetTap(&x, &y))
        return UI_NONE;

    if (y >= 48 && y < 64)
        return x < 160 ? UI_PLAY : UI_PAUSE;

    if (y >= 64 && y < 80)
        return x < 160 ? UI_PREVIOUS : UI_NEXT;

    if (y >= 112 && y < 128)
    {
        char name[PLAYLIST_NAME_SIZE];

        snprintf(name, sizeof(name), "Playlist %d", playlistNumber);

        int result = playlistCreate(name);

        if (result >= 0)
        {
            selectedPlaylist = result;
            playlistNumber++;
        }

        return UI_CREATE_PLAYLIST;
    }

    if (y >= 128 && y < 144)
        return UI_ADD_SONG;

    if (y >= 144 && y < 160)
        return UI_REMOVE_SONG;

    if (y >= 160 && y < 176)
        return x < 160 ? UI_PLAYLIST_PREVIOUS : UI_PLAYLIST_NEXT;

    return UI_NONE;
}

void uiMovePlaylist(int direction)
{
    if (playlistCount == 0)
    {
        selectedPlaylist = -1;
        return;
    }

    selectedPlaylist += direction;

    if (selectedPlaylist < 0)
        selectedPlaylist = playlistCount - 1;

    if (selectedPlaylist >= playlistCount)
        selectedPlaylist = 0;
}

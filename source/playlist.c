#include <stdio.h>
#include <string.h>

#include "playlist.h"
#include "library.h"

Playlist playlists[MAX_PLAYLISTS];
int playlistCount = 0;

#define PLAYLIST_FILE "sdmc:/playlists.dat"

void playlistSave(void)
{
    FILE *file = fopen(PLAYLIST_FILE, "wb");

    if (!file)
        return;

    fwrite(&playlistCount, sizeof(int), 1, file);
    fwrite(playlists, sizeof(Playlist), playlistCount, file);

    fclose(file);
}

void playlistLoad(void)
{
    FILE *file = fopen(PLAYLIST_FILE, "rb");

    playlistCount = 0;
    memset(playlists, 0, sizeof(playlists));

    if (!file)
        return;

    int count = 0;

    if (fread(&count, sizeof(int), 1, file) == 1 &&
        count >= 0 && count <= MAX_PLAYLISTS)
    {
        if (fread(playlists, sizeof(Playlist), count, file) == count)
            playlistCount = count;
    }

    fclose(file);
}

int playlistCreate(const char *name)
{
    if (playlistCount >= MAX_PLAYLISTS)
        return -1;

    if (!name || name[0] == '\0')
        return -1;

    Playlist *p = &playlists[playlistCount];

    memset(p, 0, sizeof(Playlist));
    snprintf(p->name, sizeof(p->name), "%s", name);

    int index = playlistCount;
    playlistCount++;

    playlistSave();

    return index;
}

int playlistAddSong(int playlist, const char *path)
{
    if (playlist < 0 || playlist >= playlistCount)
        return -1;

    if (!path || path[0] == '\0')
        return -1;

    Playlist *p = &playlists[playlist];

    if (p->songCount >= MAX_PLAYLIST_SONGS)
        return -1;

    for (int i = 0; i < p->songCount; i++)
    {
        if (strcmp(p->songs[i], path) == 0)
            return -1;
    }

    snprintf(p->songs[p->songCount],
             sizeof(p->songs[p->songCount]),
             "%s", path);

    p->songCount++;

    playlistSave();

    return 0;
}

int playlistRemoveSong(int playlist, int song)
{
    if (playlist < 0 || playlist >= playlistCount)
        return -1;

    Playlist *p = &playlists[playlist];

    if (song < 0 || song >= p->songCount)
        return -1;

    for (int i = song; i < p->songCount - 1; i++)
    {
        strcpy(p->songs[i], p->songs[i + 1]);
    }

    p->songCount--;
    memset(p->songs[p->songCount], 0, 512);

    playlistSave();

    return 0;
}

int playlistGetSongIndex(int playlist, int position)
{
    if (playlist < 0 || playlist >= playlistCount)
        return -1;

    Playlist *p = &playlists[playlist];

    if (position < 0 || position >= p->songCount)
        return -1;

    for (int i = 0; i < songCount; i++)
    {
        if (strcmp(songs[i].path, p->songs[position]) == 0)
            return i;
    }

    return -1;
}

#ifndef PLAYLIST_H
#define PLAYLIST_H

#define MAX_PLAYLISTS 10
#define MAX_PLAYLIST_SONGS 100
#define PLAYLIST_NAME_SIZE 32

typedef struct
{
    char name[PLAYLIST_NAME_SIZE];
    char songs[MAX_PLAYLIST_SONGS][512];
    int songCount;
} Playlist;

extern Playlist playlists[MAX_PLAYLISTS];
extern int playlistCount;

void playlistLoad(void);
void playlistSave(void);

int playlistCreate(const char *name);
int playlistAddSong(int playlist, const char *path);
int playlistRemoveSong(int playlist, int song);
int playlistGetSongIndex(int playlist, int position);

#endif

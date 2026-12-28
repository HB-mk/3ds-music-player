#ifndef LIBRARY_H
#define LIBRARY_H

#define MAX_SONGS 100
#define SONG_NAME_SIZE 256
#define SONG_PATH_SIZE 512

typedef struct {
    char name[SONG_NAME_SIZE];
    char path[SONG_PATH_SIZE];
} Song;

extern Song songs[MAX_SONGS];
extern int songCount;

void libraryScan(void);

#endif

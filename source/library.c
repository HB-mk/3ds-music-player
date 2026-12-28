#include "library.h"
#include <stdio.h>
#include <string.h>
#include <dirent.h>

Song songs[MAX_SONGS];
int songCount = 0;

static int isMp3(const char *name)
{
    size_t len = strlen(name);

    if (len < 4)
        return 0;

    const char *ext = name + len - 4;

    return ext[0] == '.' &&
           (ext[1] == 'm' || ext[1] == 'M') &&
           (ext[2] == 'p' || ext[2] == 'P') &&
           (ext[3] == '3');
}

void libraryScan(void)
{
    songCount = 0;

    DIR *dir = opendir("sdmc:/music");

    if (!dir)
        return;

    struct dirent *entry;

    while ((entry = readdir(dir)) != NULL &&
           songCount < MAX_SONGS)
    {
        if (entry->d_type == DT_DIR)
            continue;

        if (!isMp3(entry->d_name))
            continue;

        snprintf(songs[songCount].name,
                 SONG_NAME_SIZE, "%s", entry->d_name);

        snprintf(songs[songCount].path,
                 SONG_PATH_SIZE,
                 "sdmc:/music/%s",
                 entry->d_name);

        songCount++;
    }

    closedir(dir);
}

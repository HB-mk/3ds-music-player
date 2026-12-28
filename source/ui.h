#ifndef UI_H
#define UI_H

#include <3ds.h>
#include <stdbool.h>

typedef enum {
    UI_NONE,

    UI_PLAY,
    UI_PAUSE,

    UI_PREVIOUS,
    UI_NEXT,

    UI_CREATE_PLAYLIST,
    UI_ADD_SONG,
    UI_REMOVE_SONG,

    UI_PLAYLIST_PREVIOUS,
    UI_PLAYLIST_NEXT

} UIAction;

void uiInit(PrintConsole *console);

void uiDraw(
    int selected,
    int songCount,
    bool started,
    bool paused
);

UIAction uiHandleTouch(
    int *selected,
    int songCount
);

int uiGetSelectedPlaylist(void);

void uiMovePlaylist(int direction);

#endif

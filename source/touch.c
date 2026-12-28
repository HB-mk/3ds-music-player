#include <3ds.h>
#include "touch.h"

bool touchGetTap(int *x, int *y)
{
    static bool wasTouched = false;

    bool isTouched = (hidKeysHeld() & KEY_TOUCH) != 0;

    if (isTouched && !wasTouched)
    {
        touchPosition pos;
        hidTouchRead(&pos);

        *x = pos.px;
        *y = pos.py;

        wasTouched = true;
        return true;
    }

    if (!isTouched)
        wasTouched = false;

    return false;
}

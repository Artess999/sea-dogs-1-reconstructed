#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "TOWN.h"

int __fastcall TWN_SyncLayoutRect(const char *app, const char *key, int surface)
{
    int entryId;
    int x2;
    int y1;
    int x1;
    sscanf(g_townPath->GetKey(app, key), g_strFormatInt4, &entryId, &x1, &y1, &x2);
    RECT leftRect;
    RECT rightRect;
    RECT centerRect;
    g_api2d->GetSpriteRect(g_decorImages[entryId][0], &leftRect);
    g_api2d->GetSpriteRect(g_decorImages[entryId][3], &rightRect);
    return g_api2d->GetSpriteRect(g_decorImages[entryId][2], &centerRect);
}

void __fastcall TWN_LoadLayoutRect(const char *app, const char *key, int id, int dx, int dy, int image, RECT *out)
{
    const char *text = g_townPath->GetKey(app, key);
    if (!strlen(text))
        return;
    int bottom;
    int right;
    int top;
    int left;
    int imageId;
    sscanf(text, g_strFormatInt5_2, &imageId, &left, &top, &right, &bottom);
    left += dx;
    top += dy;
    right += dx;
    bottom += dy;
    if (id != -1)
        imageId = id;
    TWN_FillRect(image, imageId, (int)(left * g_uiScaleX), (int)(top * g_uiScaleY), (int)(right * g_uiScaleX),
                 (int)(bottom * g_uiScaleY), out);
}

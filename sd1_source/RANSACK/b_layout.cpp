#include "RANSACK.h"
#include "RANSACK_path.h"
#include "RANSACK_uifw.h"
#include "RANSACK_strings.h"

// 0x10002980: reads a "%d,..." layout key and queries three image handles.
int __fastcall RansackSyncLayoutRect(const char *app, const char *key, int)
{
    int entryId;
    int x2;
    int y2;
    int x1;
    sscanf(g_ransackPath->GetKey(app, key), g_strFormatInt4, &entryId, &x1, &y2, &x2);
    RECT leftRect;
    RECT rightRect;
    RECT centerRect;
    g_api2d->GetSpriteRect(g_decorImages[entryId][0], &leftRect);
    g_api2d->GetSpriteRect(g_decorImages[entryId][3], &rightRect);
    return g_api2d->GetSpriteRect(g_decorImages[entryId][2], &centerRect);
}

// 0x10002A80: loads a five-value layout record and fills the rectangle.
void __fastcall RansackLoadLayoutRect(const char *app, const char *key, int id, int dx, int dy, int image, RECT *out)
{
    const char *text = g_ransackPath->GetKey(app, key);
    if (!strlen(text))
        return;
    int bottom;
    int right;
    int top;
    int left;
    int imageId;
    sscanf(text, g_strFormatInt5, &imageId, &left, &top, &right, &bottom);
    left += dx;
    top += dy;
    right += dx;
    bottom += dy;
    if (id != -1)
        imageId = id;
    RansackFillRect(image, imageId, (int)(left * g_uiScaleX), (int)(top * g_uiScaleY), (int)(right * g_uiScaleX),
                    (int)(bottom * g_uiScaleY), out);
}

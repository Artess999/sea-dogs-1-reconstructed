#include <string.h>
#include "TOOLS_SHIPEDITOR.h"

void __fastcall SetWidgetContext(VAPI * api, dword owner)
{
    g_widgetApi = api;
    g_eventOwner = (int)owner;
}

int __fastcall CreateEditControl(int id, const char * text,
                                 float x, float y, float w, float h,
                                 int param)
{
    float rect[4];
    float sx;

    if (!g_widgetApi)
        return -1;

    sx = x;
    rect[0] = sx * g_inv800;
    sx = x + w;
    rect[1] = sx * g_inv800;
    sx = y;
    rect[3] = sx * g_inv600;
    sx = y + h;
    rect[2] = sx * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->v35(aWsEditstring, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 906, handle, -1,
                                 aLl, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 901, handle, -1,
                                 aL_3, param);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 903, handle, -1,
                                 aS, 16, rect);
    if (text)
        (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 907, handle, -1,
                                     aS_0, strlen(text) + 1, text);
    return handle;
}

int __fastcall CreateBackgroundControl(int id, int style,
                                       float x, float y, float w, float h)
{
    float rect[4];
    float sx;

    if (!g_widgetApi)
        return -1;

    sx = x;
    rect[0] = sx * g_inv800;
    sx = x + w;
    rect[1] = sx * g_inv800;
    sx = y;
    rect[3] = sx * g_inv600;
    sx = y + h;
    rect[2] = sx * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->v35(aWsBackground, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 906, handle, -1,
                                 aLl_0, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 901, handle, -1,
                                 aL_5, style);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 903, handle, -1,
                                 aS_1, 16, rect);
    return handle;
}

int __fastcall CreateSpinControl(dword * out, int value, int low, int high,
                                 int id, float x, float y, float w, float h,
                                 int param)
{
    float rect[4];
    float sx;

    if (!g_widgetApi)
        return -1;

    sx = x;
    rect[0] = sx * g_inv800;
    sx = x + w;
    rect[1] = sx * g_inv800;
    sx = y;
    rect[3] = sx * g_inv600;
    sx = y + h;
    rect[2] = sx * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->v35(aWsSpin, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 906, *out, -1,
                                 aLl_1, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 901, *out, -1,
                                 aL_6, param);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 903, *out, -1,
                                 aS_2, 16, rect);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 13, *out, -1,
                                 aLll, value, low, high);
    return (int)*out;
}

int __fastcall CreateMenuControl(dword * out, int id, float x, float y,
                                 float w, float h, int param)
{
    float rect[4];
    float sx;

    if (!g_widgetApi)
        return -1;

    sx = x;
    rect[0] = sx * g_inv800;
    sx = x + w;
    rect[1] = sx * g_inv800;
    sx = y;
    rect[3] = sx * g_inv600;
    sx = y + h;
    rect[2] = sx * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->v35(aWsHmenu, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 906, *out, -1,
                                 aLl_2, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 901, *out, -1,
                                 aL_8, param);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 903, *out, -1,
                                 aS_3, 16, rect);
    return (int)*out;
}

int __fastcall CreateListControl(dword * out, int id, float x, float y,
                                 float w, float h, const char * title,
                                 int rows)
{
    float rect[4];
    float sx;

    if (!g_widgetApi)
        return -1;

    sx = x;
    rect[0] = sx * g_inv800;
    sx = x + w;
    rect[1] = sx * g_inv800;
    sx = y;
    rect[3] = sx * g_inv600;
    sx = y + h;
    rect[2] = sx * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->v35(aWsList, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 901, *out, -1,
                                 aL_10, rows);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 903, *out, -1,
                                 aS_4, 16, rect);
    if (title)
        (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 904, *out, -1,
                                     aS_5, strlen(title) + 1, title);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 906, *out, -1,
                                 aLl_3, g_eventOwner, g_widgetApi);
    return (int)*out;
}

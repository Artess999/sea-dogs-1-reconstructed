#include <string.h>
#include "tacticlogic.h"

void __fastcall SetResultContext(VAPI * api, dword owner)
{
    g_widgetApi = api;
    g_resultOwner = owner;
}

int __fastcall CreateButtonControl(int id, const char * text,
                                          float x, float y, float w,
                                          float h, int param)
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

    int handle = (int)g_widgetApi->v35(g_wsButton, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 906, handle, -1,
                                 g_ll_button, g_resultOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 901, handle, -1,
                                 g_l_button, param);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 903, handle, -1,
                                 g_s_button, 16, rect);
    if (text)
        (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 907, handle, -1,
                                     g_s_button2, strlen(text) + 1, text);
    return handle;
}

int __fastcall CreateEditControl(int id, const char * text,
                                        float x, float y, float w,
                                        float h, int param)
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

    int handle = (int)g_widgetApi->v35(g_wsEditstring, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 906, handle, -1,
                                 g_ll_edit, g_resultOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 901, handle, -1,
                                 g_l_edit, param);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 903, handle, -1,
                                 g_s_edit, 16, rect);
    if (text)
        (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 907, handle, -1,
                                     g_s_edit2, strlen(text) + 1, text);
    return handle;
}

int __fastcall CreateBackgroundControl(int id, int style,
                                              float x, float y, float w,
                                              float h)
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

    int handle = (int)g_widgetApi->v35(g_wsBackground, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 906, handle, -1,
                                 g_ll_bg, g_resultOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 901, handle, -1,
                                 g_l_bg, style);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 903, handle, -1,
                                 g_s_bg, 16, rect);
    return handle;
}

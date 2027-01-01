#include <string.h>
#include "TOOLS_SHIPEDITOR.h"

void __fastcall SetWidgetContext(VAPI *api, dword owner)
{
    g_widgetApi = api;
    g_eventOwner = (int)owner;
}

int __fastcall CreateEditControl(int id, float x, float y, float width, float height, const char *text, int flags)
{
    RECT_F rect;
    float coord;

    if (!g_widgetApi)
        return -1;

    coord = x;
    rect.left = coord * g_inv800;
    coord = x + width;
    rect.right = coord * g_inv800;
    coord = y;
    rect.top = coord * g_inv600;
    coord = y + height;
    rect.bottom = coord * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault("ws_editstring", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, handle, -1, "ll", g_eventOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, handle, -1, "l", flags);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, handle, -1, "s", sizeof(RECT_F), &rect);
    if (text)
        (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_STRING, handle, -1, "s", strlen(text) + 1,
                                            text);
    return handle;
}

int __fastcall CreateBackgroundControl(int id, float x, float y, float width, float height, int style)
{
    RECT_F rect;
    float coord;

    if (!g_widgetApi)
        return -1;

    coord = x;
    rect.left = coord * g_inv800;
    coord = x + width;
    rect.right = coord * g_inv800;
    coord = y;
    rect.top = coord * g_inv600;
    coord = y + height;
    rect.bottom = coord * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault("ws_background", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, handle, -1, "ll", g_eventOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, handle, -1, "l", style);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, handle, -1, "s", sizeof(RECT_F), &rect);
    return handle;
}

int __fastcall CreateSpinControl(dword *out, int initialValue, int low, int high, int id, float x, float y, float width,
                                 float height, int flags)
{
    RECT_F rect;
    float coord;

    if (!g_widgetApi)
        return -1;

    coord = x;
    rect.left = coord * g_inv800;
    coord = x + width;
    rect.right = coord * g_inv800;
    coord = y;
    rect.top = coord * g_inv600;
    coord = y + height;
    rect.bottom = coord * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->CreateEntityDefault("ws_spin", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, *out, -1, "ll", g_eventOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, *out, -1, "l", flags);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, *out, -1, "s", sizeof(RECT_F), &rect);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_ENGINE_SET_PARAMETER, *out, -1, "lll", initialValue, low,
                                        high);
    return (int)*out;
}

int __fastcall CreateMenuControl(dword *out, int id, float x, float y, float width, float height, int flags)
{
    RECT_F rect;
    float coord;

    if (!g_widgetApi)
        return -1;

    coord = x;
    rect.left = coord * g_inv800;
    coord = x + width;
    rect.right = coord * g_inv800;
    coord = y;
    rect.top = coord * g_inv600;
    coord = y + height;
    rect.bottom = coord * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->CreateEntityDefault("ws_hmenu", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, *out, -1, "ll", g_eventOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, *out, -1, "l", flags);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, *out, -1, "s", sizeof(RECT_F), &rect);
    return (int)*out;
}

int __fastcall CreateListControl(dword *out, int id, float x, float y, float width, float height, const char *title,
                                 int rows)
{
    RECT_F rect;
    float coord;

    if (!g_widgetApi)
        return -1;

    coord = x;
    rect.left = coord * g_inv800;
    coord = x + width;
    rect.right = coord * g_inv800;
    coord = y;
    rect.top = coord * g_inv600;
    coord = y + height;
    rect.bottom = coord * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->CreateEntityDefault("ws_list", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, *out, -1, "l", rows);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, *out, -1, "s", sizeof(RECT_F), &rect);
    if (title)
        (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_TEXT, *out, -1, "s", strlen(title) + 1,
                                            title);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, *out, -1, "ll", g_eventOwner,
                                        g_widgetApi);
    return (int)*out;
}

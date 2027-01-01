#include <string.h>
#include "tacticlogic.h"

void __fastcall SetResultContext(VAPI *api, dword owner)
{
    g_widgetApi = api;
    g_resultOwner = owner;
}

int __fastcall CreateButtonControl(int id, float x, float y, float width, float height, const char *text, int flags)
{
    RECT_F rect;
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect.left = scaled * g_inv800;
    scaled = x + width;
    rect.right = scaled * g_inv800;
    scaled = y;
    rect.top = scaled * g_inv600;
    scaled = y + height;
    rect.bottom = scaled * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault("ws_button", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, handle, -1, "ll", g_resultOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, handle, -1, "l", flags);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, handle, -1, "s", sizeof(RECT_F), &rect);
    if (text)
        (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_STRING, handle, -1, "s", strlen(text) + 1,
                                            text);
    return handle;
}

int __fastcall CreateEditControl(int id, float x, float y, float width, float height, const char *text, int flags)
{
    RECT_F rect;
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect.left = scaled * g_inv800;
    scaled = x + width;
    rect.right = scaled * g_inv800;
    scaled = y;
    rect.top = scaled * g_inv600;
    scaled = y + height;
    rect.bottom = scaled * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault("ws_editstring", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, handle, -1, "ll", g_resultOwner,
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
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect.left = scaled * g_inv800;
    scaled = x + width;
    rect.right = scaled * g_inv800;
    scaled = y;
    rect.top = scaled * g_inv600;
    scaled = y + height;
    rect.bottom = scaled * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault("ws_background", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, handle, -1, "ll", g_resultOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, handle, -1, "l", style);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, handle, -1, "s", sizeof(RECT_F), &rect);
    return handle;
}

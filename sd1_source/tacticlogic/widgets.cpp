#include <string.h>
#include "tacticlogic.h"

void __fastcall SetResultContext(VAPI *api, dword owner)
{
    g_widgetApi = api;
    g_resultOwner = owner;
}

int __fastcall CreateButtonControl(int id, float x, float y, float w, float h, const char *text, int param)
{
    RECT_F rect;
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect.left = scaled * g_inv800;
    scaled = x + w;
    rect.right = scaled * g_inv800;
    scaled = y;
    rect.top = scaled * g_inv600;
    scaled = y + h;
    rect.bottom = scaled * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault(g_buttonClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 906, handle, -1, g_buttonFormatLL, g_resultOwner, g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 901, handle, -1, g_buttonFormatL, param);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 903, handle, -1, g_buttonFormatS, 16, &rect);
    if (text)
        (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 907, handle, -1, g_buttonTextFormatS, strlen(text) + 1, text);
    return handle;
}

int __fastcall CreateEditControl(int id, float x, float y, float w, float h, const char *text, int param)
{
    RECT_F rect;
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect.left = scaled * g_inv800;
    scaled = x + w;
    rect.right = scaled * g_inv800;
    scaled = y;
    rect.top = scaled * g_inv600;
    scaled = y + h;
    rect.bottom = scaled * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault(g_editClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 906, handle, -1, g_editFormatLL, g_resultOwner, g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 901, handle, -1, g_editFormatL, param);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 903, handle, -1, g_editFormatS, 16, &rect);
    if (text)
        (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 907, handle, -1, g_editTextFormatS, strlen(text) + 1, text);
    return handle;
}

int __fastcall CreateBackgroundControl(int id, float x, float y, float w, float h, int style)
{
    RECT_F rect;
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect.left = scaled * g_inv800;
    scaled = x + w;
    rect.right = scaled * g_inv800;
    scaled = y;
    rect.top = scaled * g_inv600;
    scaled = y + h;
    rect.bottom = scaled * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault(g_backgroundClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 906, handle, -1, g_backgroundFormatLL, g_resultOwner, g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 901, handle, -1, g_backgroundFormatL, style);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 903, handle, -1, g_backgroundFormatS, 16, &rect);
    return handle;
}

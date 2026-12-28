#include <string.h>
#include "TOOLS_SHIPEDITOR.h"

void __fastcall SetWidgetContext(VAPI *api, dword owner)
{
    g_widgetApi = api;
    g_eventOwner = (int)owner;
}

int __fastcall CreateEditControl(int id, float x, float y, float w, float h, const char *text, int param)
{
    RECT_F rect;
    float coord;

    if (!g_widgetApi)
        return -1;

    coord = x;
    rect.left = coord * g_inv800;
    coord = x + w;
    rect.right = coord * g_inv800;
    coord = y;
    rect.top = coord * g_inv600;
    coord = y + h;
    rect.bottom = coord * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault(g_strWidgetEditstring, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 906, handle, -1, g_strFormatLl, g_eventOwner, g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 901, handle, -1, g_strFormatL_3, param);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 903, handle, -1, g_strFormatS, 16, &rect);
    if (text)
        (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 907, handle, -1, g_strFormatS_0, strlen(text) + 1, text);
    return handle;
}

int __fastcall CreateBackgroundControl(int id, float x, float y, float w, float h, int style)
{
    RECT_F rect;
    float coord;

    if (!g_widgetApi)
        return -1;

    coord = x;
    rect.left = coord * g_inv800;
    coord = x + w;
    rect.right = coord * g_inv800;
    coord = y;
    rect.top = coord * g_inv600;
    coord = y + h;
    rect.bottom = coord * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault(g_strWidgetBackground, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 906, handle, -1, g_strFormatLl_0, g_eventOwner, g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 901, handle, -1, g_strFormatL_5, style);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 903, handle, -1, g_strFormatS_1, 16, &rect);
    return handle;
}

int __fastcall CreateSpinControl(dword *out, int value, int low, int high, int id, float x, float y, float w, float h,
                                 int param)
{
    RECT_F rect;
    float coord;

    if (!g_widgetApi)
        return -1;

    coord = x;
    rect.left = coord * g_inv800;
    coord = x + w;
    rect.right = coord * g_inv800;
    coord = y;
    rect.top = coord * g_inv600;
    coord = y + h;
    rect.bottom = coord * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->CreateEntityDefault(g_strWidgetSpin, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 906, *out, -1, g_strFormatLl_1, g_eventOwner, g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 901, *out, -1, g_strFormatL_6, param);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 903, *out, -1, g_strFormatS_2, 16, &rect);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 13, *out, -1, g_strFormatLll, value, low, high);
    return (int)*out;
}

int __fastcall CreateMenuControl(dword *out, int id, float x, float y, float w, float h, int param)
{
    RECT_F rect;
    float coord;

    if (!g_widgetApi)
        return -1;

    coord = x;
    rect.left = coord * g_inv800;
    coord = x + w;
    rect.right = coord * g_inv800;
    coord = y;
    rect.top = coord * g_inv600;
    coord = y + h;
    rect.bottom = coord * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->CreateEntityDefault(g_strWidgetHmenu, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 906, *out, -1, g_strFormatLl_2, g_eventOwner, g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 901, *out, -1, g_strFormatL_8, param);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 903, *out, -1, g_strFormatS_3, 16, &rect);
    return (int)*out;
}

int __fastcall CreateListControl(dword *out, int id, float x, float y, float w, float h, const char *title, int rows)
{
    RECT_F rect;
    float coord;

    if (!g_widgetApi)
        return -1;

    coord = x;
    rect.left = coord * g_inv800;
    coord = x + w;
    rect.right = coord * g_inv800;
    coord = y;
    rect.top = coord * g_inv600;
    coord = y + h;
    rect.bottom = coord * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->CreateEntityDefault(g_strWidgetList, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 901, *out, -1, g_strFormatL_10, rows);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 903, *out, -1, g_strFormatS_4, 16, &rect);
    if (title)
        (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 904, *out, -1, g_strFormatS_5, strlen(title) + 1, title);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 906, *out, -1, g_strFormatLl_3, g_eventOwner, g_widgetApi);
    return (int)*out;
}

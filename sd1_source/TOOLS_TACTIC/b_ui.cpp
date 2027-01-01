#include <windows.h>
#include "face.h"
#include <string.h>
#include "TOOLS_TACTIC.h"

const float g_inv600 = 0.0016666667f;
const float g_inv800 = 0.00125f;

void __fastcall SetWidgetContext(VAPI *api, dword owner)
{
    g_widgetApi = api;
    g_widgetOwner = (int)owner;
}

int __fastcall CreateRadioControl(int id, float x, float y, float width, float height, int style)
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

    int handle = (int)g_widgetApi->CreateEntityDefault("ws_vradio", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, handle, -1, "ll", g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, handle, -1, "l", style);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, handle, -1, "s", sizeof(RECT_F), &rect);
    return handle;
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
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, handle, -1, "ll", g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, handle, -1, "l", flags);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, handle, -1, "s", sizeof(RECT_F), &rect);
    if (text)
        (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_STRING, handle, -1, "s", strlen(text) + 1,
                                            text);
    return handle;
}

int __fastcall CreateCheckControl(int id, float x, float y, float width, float height, int flags)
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

    int handle = (int)g_widgetApi->CreateEntityDefault("ws_vcheck", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, handle, -1, "ll", g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, handle, -1, "l", flags);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, handle, -1, "s", sizeof(RECT_F), &rect);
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
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, handle, -1, "ll", g_widgetOwner,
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
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, handle, -1, "ll", g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, handle, -1, "l", style);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, handle, -1, "s", sizeof(RECT_F), &rect);
    return handle;
}

int __fastcall CreateSpinControl(dword *out, int initialValue, int low, int high, int id, float x, float y, float width,
                                 float height, int flags)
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

    *out = (dword)g_widgetApi->CreateEntityDefault("ws_spin", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, *out, -1, "ll", g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, *out, -1, "l", flags);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, *out, -1, "s", sizeof(RECT_F), &rect);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_ENGINE_SET_PARAMETER, *out, -1, "lll", initialValue, low,
                                        high);
    return (int)*out;
}

int __fastcall CreateVMenuControl(dword *out, int id, float x, float y, float width, float height, int flags)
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

    *out = (dword)g_widgetApi->CreateEntityDefault("ws_vmenu", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, *out, -1, "ll", g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, *out, -1, "l", flags);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, *out, -1, "s", sizeof(RECT_F), &rect);
    return (int)*out;
}

int __fastcall CreateHMenuControl(dword *out, int id, float x, float y, float width, float height, int flags)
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

    *out = (dword)g_widgetApi->CreateEntityDefault("ws_hmenu", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, *out, -1, "ll", g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, *out, -1, "l", flags);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, *out, -1, "s", sizeof(RECT_F), &rect);
    return (int)*out;
}

int __fastcall CreateSliderControl(dword *out, int value, int low, int high, int id, float x, float y, float width,
                                   float height, int flags)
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

    *out = (dword)g_widgetApi->CreateEntityDefault("ws_slider", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, *out, -1, "ll", g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, *out, -1, "s", sizeof(RECT_F), &rect);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_ENGINE_SET_PARAMETER, *out, -1, "lll", value, low, high);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, *out, -1, "l", flags);
    return (int)*out;
}

int __fastcall CreateListControl(dword *out, int id, float x, float y, float width, float height, const char *text,
                                 int rows)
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

    *out = (dword)g_widgetApi->CreateEntityDefault("ws_list", id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_FLAGS, *out, -1, "l", rows);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_RECT, *out, -1, "s", sizeof(RECT_F), &rect);
    if (text)
        (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_TEXT, *out, -1, "s", strlen(text) + 1, text);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, MSG_XWINDOWS_SET_NOTIFY_TARGET, *out, -1, "ll", g_widgetOwner,
                                        g_widgetApi);
    return (int)*out;
}

dword RECT_F::IsInside(long x, long y)
{
    if ((float)x >= left && (float)x <= right)
    {
        if ((float)y >= top && (float)y <= bottom)
            return 1;
    }

    return 0;
}

void __fastcall InitQuad(TEXTURED_FACE *faces, RECT_F rect)
{
    memset(faces, 0, sizeof(*faces) * 6);

    for (int faceIndex = 0; faceIndex < 6; ++faceIndex)
    {
        faces[faceIndex].color = 0x00FFFFFF;
        faces[faceIndex].back = 0xFF000000;
        faces[faceIndex].v = 0.5f;
        faces[faceIndex].u = 0.99999f;
    }

    faces[0].x = rect.left;
    faces[0].y = rect.top;
    faces[0].a = 0.0f;
    faces[0].b = 0.0f;

    faces[1].x = rect.left;
    faces[1].y = rect.bottom;
    faces[1].a = 0.0f;
    faces[1].b = 1.0f;

    faces[2].x = rect.right;
    faces[2].y = rect.top;
    faces[2].a = 1.0f;
    faces[2].b = 0.0f;

    faces[3].x = rect.right;
    faces[3].y = rect.top;
    faces[3].a = 1.0f;
    faces[3].b = 0.0f;

    faces[4].x = rect.left;
    faces[4].y = rect.bottom;
    faces[4].a = 0.0f;
    faces[4].b = 1.0f;

    faces[5].x = rect.right;
    faces[5].y = rect.bottom;
    faces[5].a = 1.0f;
    faces[5].b = 1.0f;
}

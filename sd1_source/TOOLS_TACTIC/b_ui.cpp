#include <windows.h>
#include "face.h"
#include <string.h>
#include "TOOLS_TACTIC.h"

// Constants used by the widget geometry helpers.
const float g_inv600 = 0.0016666667f;
const float g_inv800 = 0.00125f;

void __fastcall SetWidgetContext(VAPI * api, dword owner)
{
    g_widgetApi = api;
    g_eventOwner = (int)owner;
}

int __fastcall CreateRadioControl(int id, float x, float y,
                                  float w, float h, int style)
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

    int handle = (int)g_widgetApi->v35(aWsVradio, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x38A, handle, (dword)-1,
                                 aLl, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x385, handle, (dword)-1,
                                 asc_1000E044, style);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x387, handle, (dword)-1,
                                 aS, 16, rect);
    return handle;
}

int __fastcall CreateButtonControl(int id, float x, float y,
                                   float w, float h, const char * text, int param)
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

    int handle = (int)g_widgetApi->v35(aWsButton, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x38A, handle, (dword)-1,
                                 aLl_0, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x385, handle, (dword)-1,
                                 asc_1000E05C, param);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x387, handle, (dword)-1,
                                 aS_0, 16, rect);
    if (text)
        (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x38B, handle, (dword)-1,
                                     aS_1, strlen(text) + 1, text);
    return handle;
}

int __fastcall CreateCheckControl(int id, float x, float y,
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

    int handle = (int)g_widgetApi->v35(aWsVcheck, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x38A, handle, (dword)-1,
                                 aLl_1, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x385, handle, (dword)-1,
                                 asc_1000E078, param);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x387, handle, (dword)-1,
                                 aS_2, 16, rect);
    return handle;
}

int __fastcall CreateEditControl(int id, float x, float y,
                                 float w, float h, const char * text, int param)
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
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x38A, handle, (dword)-1,
                                 aLl_2, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x385, handle, (dword)-1,
                                 asc_1000E094, param);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x387, handle, (dword)-1,
                                 aS_3, 16, rect);
    if (text)
        (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x38B, handle, (dword)-1,
                                     aS_4, strlen(text) + 1, text);
    return handle;
}

int __fastcall CreateBackgroundControl(int id, float x, float y,
                                       float w, float h, int style)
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
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x38A, handle, (dword)-1,
                                 aLl_3, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x385, handle, (dword)-1,
                                 asc_1000E0D0, style);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x387, handle, (dword)-1,
                                 aS_5, 16, rect);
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
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x38A, *out, (dword)-1,
                                 aLl_4, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x385, *out, (dword)-1,
                                 asc_1000E0E4, param);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x387, *out, (dword)-1,
                                 aS_6, 16, rect);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 13, *out, (dword)-1,
                                 aLll, value, low, high);
    return (int)*out;
}

int __fastcall CreateVMenuControl(dword * out, int id, float x, float y,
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

    *out = (dword)g_widgetApi->v35(aWsVmenu, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x38A, *out, (dword)-1,
                                 aLl_5, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x385, *out, (dword)-1,
                                 asc_1000E100, param);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x387, *out, (dword)-1,
                                 aS_7, 16, rect);
    return (int)*out;
}

int __fastcall CreateHMenuControl(dword * out, int id, float x, float y,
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
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x38A, *out, (dword)-1,
                                 aLl_6, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x385, *out, (dword)-1,
                                 asc_1000E118, param);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x387, *out, (dword)-1,
                                 aS_8, 16, rect);
    return (int)*out;
}

int __fastcall CreateSliderControl(dword * out, int value, int low, int high,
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

    *out = (dword)g_widgetApi->v35(aWsSlider, id, 0);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x38A, *out, (dword)-1,
                                 aLl_7, g_eventOwner, g_widgetApi);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x387, *out, (dword)-1,
                                 aS_9, 16, rect);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 13, *out, (dword)-1,
                                 aLll_0, value, low, high);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x385, *out, (dword)-1,
                                 asc_1000E138, param);
    return (int)*out;
}

int __fastcall CreateListControl(dword * out, int id, float x, float y,
                                 float w, float h, const char * text, int rows)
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
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x385, *out, (dword)-1,
                                 asc_1000E144, rows);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x387, *out, (dword)-1,
                                 aS_10, 16, rect);
    if (text)
        (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x388, *out, (dword)-1,
                                     aS_11, strlen(text) + 1, text);
    (VAPI_EVENT_OF(g_widgetApi))(g_widgetApi, 0x38A, *out, (dword)-1,
                                 aLl_8, g_eventOwner, g_widgetApi);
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

void __fastcall InitQuad(TEXTURED_FACE * faces, float x0, float x1,
                         float y0, float y1)
{
    memset(faces, 0, 0xC0);

    for (int i = 0; i < 6; ++i)
    {
        faces[i].color = 0x00FFFFFF;
        faces[i].back = 0xFF000000;
        faces[i].v = 0.5f;
        faces[i].u = 0.99999f;
    }

    faces[0].x = x0;
    faces[0].y = y1;
    faces[0].a = 0.0f;
    faces[0].b = 0.0f;

    faces[1].x = x0;
    faces[1].y = y0;
    faces[1].a = 0.0f;
    faces[1].b = 1.0f;

    faces[2].x = x1;
    faces[2].y = y1;
    faces[2].a = 1.0f;
    faces[2].b = 0.0f;

    faces[3].x = x1;
    faces[3].y = y1;
    faces[3].a = 1.0f;
    faces[3].b = 0.0f;

    faces[4].x = x0;
    faces[4].y = y0;
    faces[4].a = 0.0f;
    faces[4].b = 1.0f;

    faces[5].x = x1;
    faces[5].y = y0;
    faces[5].a = 1.0f;
    faces[5].b = 1.0f;
}

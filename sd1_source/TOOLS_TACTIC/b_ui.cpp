#include <windows.h>
#include "face.h"
#include <string.h>
#include "TOOLS_TACTIC.h"

// Constants used by the widget geometry helpers.
const float g_inv600 = 0.0016666667f;
const float g_inv800 = 0.00125f;

void __fastcall SetWidgetContext(VAPI *api, dword owner)
{
    g_widgetApi = api;
    g_widgetOwner = (int)owner;
}

int __fastcall CreateRadioControl(int id, float x, float y, float w, float h, int style)
{
    float rect[4];
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect[0] = scaled * g_inv800;
    scaled = x + w;
    rect[1] = scaled * g_inv800;
    scaled = y;
    rect[3] = scaled * g_inv600;
    scaled = y + h;
    rect[2] = scaled * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault(g_strWidgetRadioClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x38A, handle, 0xFFFFFFFF, g_strRadioContextProp, g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x385, handle, 0xFFFFFFFF, g_strRadioStyleProp, style);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x387, handle, 0xFFFFFFFF, g_strRadioRectProp, 16, rect);
    return handle;
}

int __fastcall CreateButtonControl(int id, float x, float y, float w, float h, const char *text, int param)
{
    float rect[4];
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect[0] = scaled * g_inv800;
    scaled = x + w;
    rect[1] = scaled * g_inv800;
    scaled = y;
    rect[3] = scaled * g_inv600;
    scaled = y + h;
    rect[2] = scaled * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault(g_strWidgetButtonClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x38A, handle, 0xFFFFFFFF, g_strButtonContextProp, g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x385, handle, 0xFFFFFFFF, g_strButtonStyleProp, param);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x387, handle, 0xFFFFFFFF, g_strButtonRectProp, 16, rect);
    if (text)
        (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x38B, handle, 0xFFFFFFFF, g_strButtonTextProp,
                                            strlen(text) + 1, text);
    return handle;
}

int __fastcall CreateCheckControl(int id, float x, float y, float w, float h, int param)
{
    float rect[4];
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect[0] = scaled * g_inv800;
    scaled = x + w;
    rect[1] = scaled * g_inv800;
    scaled = y;
    rect[3] = scaled * g_inv600;
    scaled = y + h;
    rect[2] = scaled * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault(g_strWidgetCheckClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x38A, handle, 0xFFFFFFFF, g_strCheckContextProp, g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x385, handle, 0xFFFFFFFF, g_strCheckStyleProp, param);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x387, handle, 0xFFFFFFFF, g_strCheckRectProp, 16, rect);
    return handle;
}

int __fastcall CreateEditControl(int id, float x, float y, float w, float h, const char *text, int param)
{
    float rect[4];
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect[0] = scaled * g_inv800;
    scaled = x + w;
    rect[1] = scaled * g_inv800;
    scaled = y;
    rect[3] = scaled * g_inv600;
    scaled = y + h;
    rect[2] = scaled * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault(g_strWidgetEditClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x38A, handle, 0xFFFFFFFF, g_strEditContextProp, g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x385, handle, 0xFFFFFFFF, g_strEditStyleProp, param);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x387, handle, 0xFFFFFFFF, g_strEditRectProp, 16, rect);
    if (text)
        (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x38B, handle, 0xFFFFFFFF, g_strEditTextProp, strlen(text) + 1,
                                            text);
    return handle;
}

int __fastcall CreateBackgroundControl(int id, float x, float y, float w, float h, int style)
{
    float rect[4];
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect[0] = scaled * g_inv800;
    scaled = x + w;
    rect[1] = scaled * g_inv800;
    scaled = y;
    rect[3] = scaled * g_inv600;
    scaled = y + h;
    rect[2] = scaled * g_inv600;

    if (id < 0)
        id = 512;

    int handle = (int)g_widgetApi->CreateEntityDefault(g_strWidgetBackgroundClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x38A, handle, 0xFFFFFFFF, g_strBackgroundContextProp,
                                        g_widgetOwner, g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x385, handle, 0xFFFFFFFF, g_strBackgroundStyleProp, style);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x387, handle, 0xFFFFFFFF, g_strBackgroundRectProp, 16, rect);
    return handle;
}

int __fastcall CreateSpinControl(dword *out, int value, int low, int high, int id, float x, float y, float w, float h,
                                 int param)
{
    float rect[4];
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect[0] = scaled * g_inv800;
    scaled = x + w;
    rect[1] = scaled * g_inv800;
    scaled = y;
    rect[3] = scaled * g_inv600;
    scaled = y + h;
    rect[2] = scaled * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->CreateEntityDefault(g_strWidgetSpinClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x38A, *out, 0xFFFFFFFF, g_strSpinContextProp, g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x385, *out, 0xFFFFFFFF, g_strSpinStyleProp, param);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x387, *out, 0xFFFFFFFF, g_strSpinRectProp, 16, rect);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 13, *out, 0xFFFFFFFF, g_strSpinRangeProp, value, low, high);
    return (int)*out;
}

int __fastcall CreateVMenuControl(dword *out, int id, float x, float y, float w, float h, int param)
{
    float rect[4];
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect[0] = scaled * g_inv800;
    scaled = x + w;
    rect[1] = scaled * g_inv800;
    scaled = y;
    rect[3] = scaled * g_inv600;
    scaled = y + h;
    rect[2] = scaled * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->CreateEntityDefault(g_strWidgetVMenuClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x38A, *out, 0xFFFFFFFF, g_strVMenuContextProp, g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x385, *out, 0xFFFFFFFF, g_strVMenuStyleProp, param);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x387, *out, 0xFFFFFFFF, g_strVMenuRectProp, 16, rect);
    return (int)*out;
}

int __fastcall CreateHMenuControl(dword *out, int id, float x, float y, float w, float h, int param)
{
    float rect[4];
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect[0] = scaled * g_inv800;
    scaled = x + w;
    rect[1] = scaled * g_inv800;
    scaled = y;
    rect[3] = scaled * g_inv600;
    scaled = y + h;
    rect[2] = scaled * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->CreateEntityDefault(g_strWidgetHMenuClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x38A, *out, 0xFFFFFFFF, g_strHMenuContextProp, g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x385, *out, 0xFFFFFFFF, g_strHMenuStyleProp, param);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x387, *out, 0xFFFFFFFF, g_strHMenuRectProp, 16, rect);
    return (int)*out;
}

int __fastcall CreateSliderControl(dword *out, int value, int low, int high, int id, float x, float y, float w, float h,
                                   int param)
{
    float rect[4];
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect[0] = scaled * g_inv800;
    scaled = x + w;
    rect[1] = scaled * g_inv800;
    scaled = y;
    rect[3] = scaled * g_inv600;
    scaled = y + h;
    rect[2] = scaled * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->CreateEntityDefault(g_strWidgetSliderClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x38A, *out, 0xFFFFFFFF, g_strSliderContextProp, g_widgetOwner,
                                        g_widgetApi);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x387, *out, 0xFFFFFFFF, g_strSliderRectProp, 16, rect);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 13, *out, 0xFFFFFFFF, g_strSliderRangeProp, value, low, high);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x385, *out, 0xFFFFFFFF, g_strSliderStyleProp, param);
    return (int)*out;
}

int __fastcall CreateListControl(dword *out, int id, float x, float y, float w, float h, const char *text, int rows)
{
    float rect[4];
    float scaled;

    if (!g_widgetApi)
        return -1;

    scaled = x;
    rect[0] = scaled * g_inv800;
    scaled = x + w;
    rect[1] = scaled * g_inv800;
    scaled = y;
    rect[3] = scaled * g_inv600;
    scaled = y + h;
    rect[2] = scaled * g_inv600;

    if (id < 0)
        id = 512;

    *out = (dword)g_widgetApi->CreateEntityDefault(g_strWidgetListClass, id, 0);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x385, *out, 0xFFFFFFFF, g_strListRowsProp, rows);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x387, *out, 0xFFFFFFFF, g_strListRectProp, 16, rect);
    if (text)
        (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x388, *out, 0xFFFFFFFF, g_strListTextProp, strlen(text) + 1,
                                            text);
    (VAPI_SEND_MESSAGE_OF(g_widgetApi))(g_widgetApi, 0x38A, *out, 0xFFFFFFFF, g_strListContextProp, g_widgetOwner,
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
    memset(faces, 0, 0xC0);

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

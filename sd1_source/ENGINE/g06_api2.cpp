#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g06_interfaces.h"
#include "ENGINE_strings.h"

// ---------------------------------------------------------------------------
// ENGINE_2D_API: 16-slot renderer/2D interface implementation.
// Reference vtables: derived 0x4316A8, base 0x4319E0.
// ---------------------------------------------------------------------------

void ENGINE_2D_API::BeginFrame()
{
    ((ENGINE_CONTEXT *)lpContext)->FlipFrameSimple();
}

long ENGINE_2D_API::CreateSprite(RECT * rect)
{
    if (g_traceEnabled)
    {
        if (rect)
            Engine_Trace(&g_server, aCreatingSprite,
                         rect->right - rect->left,
                         rect->bottom - rect->top);
        else
            Engine_Trace(&g_server, aCreatingSprite_0);
    }

    dword id = (dword)rect;
    if (((ENGINE_CONTEXT *)lpContext)->CreateSprite((int *)&id, rect) == 0)
        return (long)id;
    return -1;
}

long ENGINE_2D_API::LoadSprite(const char * name)
{
    if (g_traceEnabled)
    {
        if (name)
            Engine_Trace(&g_server, aLoadingSpriteS, name);
        else
            Engine_Trace(&g_server, aLoadingSpriteE);
    }

    dword id = (dword)name;
    if (((ENGINE_CONTEXT *)lpContext)->LoadSprite((int *)&id, name) == 0)
        return (long)id;
    return -1;
}

void ENGINE_2D_API::DrawImage(dword a0, dword a1, dword a2, dword a3, dword a4, float a5)
{
    (void)a0;
    ((ENGINE_CONTEXT *)lpContext)->DrawSpriteProjected(
        (int)a1,
        reinterpret_cast<float&>(a2),
        reinterpret_cast<float&>(a3),
        reinterpret_cast<float&>(a4),
        reinterpret_cast<int&>(a5));
}

void ENGINE_2D_API::FillRect(dword a0, dword a1, dword a2, dword a3, dword a4, dword a5)
{
    (void)a0;
    ((ENGINE_CONTEXT *)lpContext)->DrawSpriteBlend(
        (int)a1, (int)a2, (RECT *)a3, (RECT *)a4, (int)a5);
}

void ENGINE_2D_API::DrawSprite(dword a, dword b, RECT * rc, dword d, dword e)
{
    LAYER * layer = g_server.m_layerPtrs[m_nLayerIndex];
    int index = layer->GetCameraIndexBySlot((int)a);
    if (index < 0)
        return;

    RECT out = *rc;
    RECT drawRect;
    memcpy(&drawRect, layer->m_draw[index].m_rect, sizeof(RECT));
    OffsetRect(&out, drawRect.left, drawRect.top);
    ((ENGINE_CONTEXT *)lpContext)->DrawSpriteClipped(
        (int)b, &out, (RECT *)d, (dword)e);
}

long ENGINE_2D_API::GetSpriteRect(long id, RECT * out)
{
    RECT rc;
    ((ENGINE_CONTEXT *)lpContext)->GetSpriteRect((int)id, &rc);
    if (out)
        *out = rc;
    return (long)((ENGINE_CONTEXT *)lpContext)->GetSpriteLineSize((int)id);
}

void ENGINE_2D_API::SetException(void * exception)
{
    ((ENGINE_CONTEXT *)lpContext)->ReleaseSprite((int)exception);
}

void ENGINE_2D_API::UnlockSurface(dword a, void * b)
{
    ((ENGINE_CONTEXT *)lpContext)->UnlockSprite((int)a, (int)b);
}

void ENGINE_2D_API::LockSurfaceRect(dword a, dword b)
{
    ((ENGINE_CONTEXT *)lpContext)->FillSprite((int)a, (dword)b);
}

byte * ENGINE_2D_API::LockSurface(dword a)
{
    return (byte *)((ENGINE_CONTEXT *)lpContext)->LockSprite((int)a);
}

void ENGINE_2D_API::DrawLine(dword a, dword b)
{
    ((ENGINE_CONTEXT *)lpContext)->ReleaseSpriteDC((int)a, (HDC)b);
}

dword ENGINE_2D_API::SetClip(dword a)
{
    return (dword)((ENGINE_CONTEXT *)lpContext)->GetSpriteDC((int)a);
}

dword ENGINE_2D_API::GetFrame()
{
    return (dword)((ENGINE_CONTEXT *)lpContext)->IsScreenFlipped();
}

long ENGINE_2D_API::SaveScreenTga(long id, const char * fileName)
{
    if (id < 0)
        return -1;
    if (!fileName)
        return -1;

    byte header[18];
    header[0] = 0;
    header[1] = 0;
    header[2] = 2;
    memset(&header[3], 0, 9);
    *(word *)&header[12] = 0;
    *(word *)&header[14] = 0;
    header[16] = 16;
    header[17] = 0;

    RECT rect;
    ((ENGINE_CONTEXT *)lpContext)->GetSpriteRect((int)id, &rect);
    dword width = (dword)rect.right;
    dword height = (dword)rect.bottom;
    *(word *)&header[12] = (word)width;
    *(word *)&header[14] = (word)height;

    HANDLE hFile = CreateFileA(fileName, GENERIC_WRITE, FILE_SHARE_READ, 0,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
        return -1;

    DWORD written;
    WriteFile(hFile, header, 18, &written, 0);

    byte * surface = (byte *)((ENGINE_CONTEXT *)lpContext)->LockSprite((int)id);
    if (!surface)
        return -1;

    dword stride = (dword)((ENGINE_CONTEXT *)lpContext)->GetSpriteLineSize((int)id);
    byte * row = surface + 2 * ((height * stride) >> 1);
    dword rowStep = 2 * (stride >> 1);
    dword lineBytes = 2 * width;
    int rows = (int)height;
    if (rows > 0)
    {
        int y = rows;
        do
        {
            row -= rowStep;
            word * src = (word *)row;
            int count = (int)(stride >> 1);
            for (int i = 0; i < count; ++i)
            {
                word c = src[i];
                g_screenSaveBuffer[i] = (word)(((c >> 1) & 0x7FE0) | (c & 0x1F));
            }
            WriteFile(hFile, g_screenSaveBuffer, lineBytes, &written, 0);
            --y;
        } while (y);
    }
    ((ENGINE_CONTEXT *)lpContext)->UnlockSprite((int)id, (int)row);
    CloseHandle(hFile);
    return 0;
}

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
    lpContext->FlipFrameSimple();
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

    int id = 0;
    if (lpContext->CreateSprite(&id, rect) == 0)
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

    int id = 0;
    if (lpContext->LoadSprite(&id, name) == 0)
        return (long)id;
    return -1;
}

void ENGINE_2D_API::DrawImage(dword a0, dword a1, dword a2, dword a3, dword a4, float a5)
{
    (void)a0;
    lpContext->DrawSpriteProjected(
        (int)a1,
        reinterpret_cast<float&>(a2),
        reinterpret_cast<float&>(a3),
        reinterpret_cast<float&>(a4),
        reinterpret_cast<int&>(a5));
}

void ENGINE_2D_API::FillRect(dword a0, dword a1, dword a2, dword a3, dword a4, dword a5)
{
    (void)a0;
    lpContext->DrawSpriteBlend(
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
    lpContext->DrawSpriteClipped(
        (int)b, &out, (RECT *)d, (dword)e);
}

long ENGINE_2D_API::GetSpriteRect(long id, RECT * out)
{
    RECT rc;
    lpContext->GetSpriteRect((int)id, &rc);
    if (out)
        *out = rc;
    return (long)lpContext->GetSpriteLineSize((int)id);
}

void ENGINE_2D_API::SetException(void * exception)
{
    lpContext->ReleaseSprite((int)exception);
}

void ENGINE_2D_API::UnlockSurface(dword a, void * b)
{
    lpContext->UnlockSprite((int)a, (int)b);
}

void ENGINE_2D_API::LockSurfaceRect(dword a, dword b)
{
    lpContext->FillSprite((int)a, (dword)b);
}

byte * ENGINE_2D_API::LockSurface(dword a)
{
    return (byte *)lpContext->LockSprite((int)a);
}

void ENGINE_2D_API::DrawLine(dword a, dword b)
{
    lpContext->ReleaseSpriteDC((int)a, (HDC)b);
}

dword ENGINE_2D_API::SetClip(dword a)
{
    return (dword)lpContext->GetSpriteDC((int)a);
}

dword ENGINE_2D_API::GetFrame()
{
    return (dword)lpContext->IsScreenFlipped();
}

long ENGINE_2D_API::SaveScreenTga(long id, const char * fileName)
{
    if (id < 0)
        return -1;
    if (!fileName)
        return -1;

    struct TgaFileHeader
    {
        byte m_idLength;
        byte m_colorMapType;
        byte m_imageType;
        byte m_colorMapOrigin[2];
        byte m_colorMapLength[2];
        byte m_colorMapDepth;
        byte m_xOrigin[2];
        byte m_yOrigin[2];
        byte m_width[2];
        byte m_height[2];
        byte m_bitsPerPixel;
        byte m_descriptor;
    };

    TgaFileHeader header;
    memset(&header, 0, sizeof(header));
    header.m_imageType = 2;
    header.m_bitsPerPixel = 16;

    RECT rect;
    lpContext->GetSpriteRect((int)id, &rect);
    dword width = (dword)rect.right;
    dword height = (dword)rect.bottom;
    header.m_width[0] = (byte)(width & 0xFF);
    header.m_width[1] = (byte)((width >> 8) & 0xFF);
    header.m_height[0] = (byte)(height & 0xFF);
    header.m_height[1] = (byte)((height >> 8) & 0xFF);

    HANDLE hFile = CreateFileA(fileName, GENERIC_WRITE, FILE_SHARE_READ, 0,
                               CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
        return -1;

    DWORD written;
    WriteFile(hFile, &header, sizeof(header), &written, 0);

    byte * surface = (byte *)lpContext->LockSprite((int)id);
    if (!surface)
        return -1;

    dword stride = (dword)lpContext->GetSpriteLineSize((int)id);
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
    lpContext->UnlockSprite((int)id, (int)row);
    CloseHandle(hFile);
    return 0;
}

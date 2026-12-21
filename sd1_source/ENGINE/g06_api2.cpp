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

long ENGINE_2D_API::CreateSprite(RECT *rect)
{
    if (g_server.m_logLoading)
    {
        if (rect)
            Engine_Trace(&g_server, g_strCreatingSprite, rect->right - rect->left, rect->bottom - rect->top);
        else
            Engine_Trace(&g_server, g_strCreatingSpriteNullRect);
    }

    int id;
    if (lpContext->CreateSprite(&id, rect) == 0)
        return (long)id;
    return -1;
}

long ENGINE_2D_API::LoadSprite(const char *name)
{
    if (g_server.m_logLoading)
    {
        if (name)
            Engine_Trace(&g_server, g_strLoadingSprite, name);
        else
            Engine_Trace(&g_server, g_strLoadingSpriteNullName);
    }

    int id;
    if (lpContext->LoadSprite(&id, name) == 0)
        return (long)id;
    return -1;
}

void ENGINE_2D_API::DrawSpriteProjected(dword layer, dword spriteIndex, dword leftFrac, dword topFrac, dword rightFrac,
                                        float flags)
{
    lpContext->DrawSpriteProjected((int)spriteIndex, reinterpret_cast<float &>(leftFrac),
                                   reinterpret_cast<float &>(topFrac), reinterpret_cast<float &>(rightFrac),
                                   reinterpret_cast<int &>(flags));
}

void ENGINE_2D_API::DrawSpriteBlend(dword layer, dword destId, dword srcId, dword destRect, dword srcRect, dword flags)
{
    lpContext->DrawSpriteBlend((int)destId, (int)srcId, (RECT *)destRect, (RECT *)srcRect, (int)flags);
}

void ENGINE_2D_API::DrawSpriteClipped(dword cameraSlot, dword srcId, RECT *rect, dword srcRect, dword flags)
{
    int index = g_server.m_layerPtrs[m_nLayerIndex]->GetCameraIndexBySlot((int)cameraSlot);
    if (index < 0)
        return;

    RECT out = *rect;
    RECT drawRect;
    memcpy(&drawRect, g_server.m_layerPtrs[m_nLayerIndex]->m_cameras[index].m_rect, sizeof(RECT));
    OffsetRect(&out, drawRect.left, drawRect.top);
    lpContext->DrawSpriteClipped((int)srcId, &out, (RECT *)srcRect, (dword)flags);
}

long ENGINE_2D_API::GetSpriteRect(long id, RECT *out)
{
    if (out)
    {
        RECT rc;
        *out = *lpContext->GetSpriteRect(&rc, (int)id);
    }
    return (long)lpContext->GetSpriteLineSize((int)id);
}

void ENGINE_2D_API::ReleaseSprite(dword spriteId)
{
    lpContext->ReleaseSprite((int)spriteId);
}

void ENGINE_2D_API::UnlockSprite(dword spriteId, void *data)
{
    lpContext->UnlockSprite((int)spriteId, (int)data);
}

void ENGINE_2D_API::FillSprite(dword spriteId, dword color)
{
    lpContext->FillSprite((int)spriteId, (dword)color);
}

byte *ENGINE_2D_API::LockSprite(dword spriteId)
{
    return (byte *)lpContext->SpriteLock((long)spriteId);
}

void ENGINE_2D_API::ReleaseSpriteDC(dword spriteId, HDC hdc)
{
    lpContext->ReleaseSpriteDC((int)spriteId, hdc);
}

HDC ENGINE_2D_API::GetSpriteDC(dword spriteId)
{
    return (HDC)lpContext->GetSpriteDC((int)spriteId);
}

dword ENGINE_2D_API::IsScreenFlipped()
{
    return (dword)lpContext->IsScreenFlipped();
}

long ENGINE_2D_API::SaveScreenTga(long id, const char *fileName)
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
    lpContext->GetSpriteRect(&rect, (int)id);
    dword width = (dword)rect.right;
    dword height = (dword)rect.bottom;
    header.m_width[0] = (byte)(width & 0xFF);
    header.m_width[1] = (byte)((width >> 8) & 0xFF);
    header.m_height[0] = (byte)(height & 0xFF);
    header.m_height[1] = (byte)((height >> 8) & 0xFF);

    HANDLE hFile = CreateFileA(fileName, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
        return -1;

    DWORD written;
    WriteFile(hFile, &header, sizeof(header), &written, 0);

    byte *surface = (byte *)lpContext->SpriteLock((long)id);
    if (!surface)
        return -1;

    dword stride = (dword)lpContext->GetSpriteLineSize((int)id);
    byte *row = surface + 2 * ((height * stride) >> 1);
    dword rowStep = 2 * (stride >> 1);
    dword lineBytes = 2 * width;
    int rows = (int)height;
    if (rows > 0)
    {
        int y = rows;
        do
        {
            row -= rowStep;
            word *src = (word *)row;
            int count = (int)(stride >> 1);
            for (int i = 0; i < count; ++i)
            {
                word pixel = src[i];
                g_screenSaveBuffer[i] = (word)(((pixel >> 1) & 0x7FE0) | (pixel & 0x1F));
            }
            WriteFile(hFile, g_screenSaveBuffer, lineBytes, &written, 0);
            --y;
        } while (y);
    }
    lpContext->UnlockSprite((int)id, (int)row);
    CloseHandle(hFile);
    return 0;
}

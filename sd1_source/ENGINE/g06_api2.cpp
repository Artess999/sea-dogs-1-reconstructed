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
            G03_LogNoop(&g_server, "Creating sprite: [%d x %d]", rect->right - rect->left, rect->bottom - rect->top);
        else
            G03_LogNoop(&g_server, "Creating sprite: error -> zero rect pointer");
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
            G03_LogNoop(&g_server, "Loading sprite: %s", name);
        else
            G03_LogNoop(&g_server, "Loading sprite: error -> zero name pointer");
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
    memcpy(&drawRect, &g_server.m_layerPtrs[m_nLayerIndex]->m_cameras[index].m_rect, sizeof(RECT));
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
        word m_width;
        word m_height;
        byte m_bitsPerPixel;
        byte m_descriptor;
    };

    TgaFileHeader header = {0, 0, 2, {0, 0}, {0, 0}, 0, {0, 0}, {0, 0}, 0, 0, 16, 0};

    RECT rectOut;
    RECT rect = *lpContext->GetSpriteRect(&rectOut, (int)id);
    header.m_width = (word)rect.right;
    header.m_height = (word)rect.bottom;

    HANDLE hFile = CreateFileA(fileName, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
        return -1;

    DWORD written;
    WriteFile(hFile, &header, sizeof(header), &written, 0);

    byte *surface = (byte *)lpContext->SpriteLock((long)id);
    if (!surface)
        return -1;

    dword stride = (dword)lpContext->GetSpriteLineSize((int)id);
    byte *row = surface + 2 * ((stride * rect.bottom) >> 1);
    if (rect.bottom > 0)
    {
        dword rowStep = 2 * (stride >> 1);
        dword lineBytes = 2 * (dword)rect.right;
        int rows = (int)rect.bottom;
        do
        {
            row -= rowStep;
            if (ENGINE::IsScreenFlipped == 0)
            {
                memcpy(g_screenSaveBuffer, row, stride);
            }
            else
            {
                __asm
                {
                    mov esi, row
                    mov edi, offset g_screenSaveBuffer
                    mov ecx, stride
                    shr ecx, 1
                save_screen_conv_loop:
                    movzx eax, word ptr [esi]
                    mov ebx, eax
                    and eax, 1Fh
                    shr ebx, 1
                    and ebx, 7FE0h
                    or eax, ebx
                    mov word ptr [edi], ax
                    add esi, 2
                    add edi, 2
                    dec ecx
                    jnz save_screen_conv_loop
                }
            }
            WriteFile(hFile, g_screenSaveBuffer, lineBytes, &written, 0);
        } while (--rows);
    }
    lpContext->UnlockSprite((int)id, (int)row);
    CloseHandle(hFile);
    return 0;
}

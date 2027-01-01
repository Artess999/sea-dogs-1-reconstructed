#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "ENGINE_strings.h"
#include "g06_interfaces.h"
#include "g06_tga_save.h"

void ENGINE_2D_API::BeginFrame()
{
    lpContext->FlipFrameSimple();
}

long ENGINE_2D_API::CreateSprite(RECT *rect)
{
    if (g_server.m_logLoading)
    {
        if (rect)
            EngineLogNoop(&g_server, "Creating sprite: [%d x %d]", rect->right - rect->left, rect->bottom - rect->top);
        else
            EngineLogNoop(&g_server, "Creating sprite: error -> zero rect pointer");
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
            EngineLogNoop(&g_server, "Loading sprite: %s", name);
        else
            EngineLogNoop(&g_server, "Loading sprite: error -> zero name pointer");
    }

    int id;
    if (lpContext->LoadSprite(&id, name) == 0)
        return (long)id;
    return -1;
}

void ENGINE_2D_API::DrawSpriteProjected(dword layer, dword spriteIndex, float leftFrac, float topFrac, float rightFrac,
                                        dword flags)
{
    lpContext->DrawSpriteProjected((int)spriteIndex, leftFrac, topFrac, rightFrac, (int)flags);
}

dword ENGINE_2D_API::DrawSpriteBlend(dword layer, dword destId, dword srcId, RECT *destRect, RECT *srcRect, dword flags)
{
    return lpContext->DrawSpriteBlend((int)destId, (int)srcId, destRect, srcRect, (int)flags);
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
        RECT rect;
        *out = *lpContext->GetSpriteRect(&rect, (int)id);
    }
    return (long)lpContext->GetSpriteLineSize((int)id);
}

void ENGINE_2D_API::ReleaseSprite(dword spriteId)
{
    lpContext->ReleaseSprite((int)spriteId);
}

void ENGINE_2D_API::UnlockSprite(dword spriteId, void *spriteData)
{
    lpContext->UnlockSprite((int)spriteId, (int)spriteData);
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
    return SaveScreenToTga(lpContext, id, fileName);
}

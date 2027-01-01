#ifndef _API2D_H_
#define _API2D_H_

#include <windows.h>
#include "d_types.h"

class API2D
{
public:
    virtual ~API2D();
    virtual void BeginFrame();
    virtual dword CreateSprite(RECT *rect);
    virtual dword LoadSprite(const char *name);
    virtual void DrawSpriteProjected(dword layer, dword spriteIndex, float leftFrac, float topFrac, float rightFrac,
                                     dword flags);
    virtual dword DrawSpriteBlend(dword layer, dword destId, dword srcId, RECT *destRect, RECT *srcRect, dword flags);
    virtual void DrawSpriteClipped(dword cameraSlot, dword srcId, RECT *rect, dword srcRect, dword flags);
    virtual dword GetSpriteRect(dword surface, RECT *rect);
    virtual dword ReleaseSprite(dword surface);
    virtual void UnlockSprite(dword surface, void *spriteData);
    virtual void FillSprite(dword surface, dword color);
    virtual byte *LockSprite(dword surface);
    virtual void ReleaseSpriteDC(dword surface, HDC hdc);
    virtual HDC GetSpriteDC(dword surface);
    virtual dword IsScreenFlipped();
    virtual long SaveScreenTga(long id, const char *fileName);
};

#endif

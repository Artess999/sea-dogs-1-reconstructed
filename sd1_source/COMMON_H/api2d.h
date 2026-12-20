#ifndef _API2D_H_
#define _API2D_H_

#include <windows.h>
#include "d_types.h"

// The engine 2D/surface interface returned by VAPI::v59(VAPI::v50(), 1).
// Every module sees the same 16-slot vtable (destructor plus 15 methods).
class API2D
{
public:
    virtual ~API2D();                            // +0x00
    virtual void BeginFrame();                   // +0x04
    virtual dword CreateSprite(RECT *rect);      // +0x08
    virtual dword LoadSprite(const char *name);  // +0x0C
    virtual void DrawSpriteProjected();          // +0x10
    virtual dword DrawSpriteBlend(dword layer, dword destId, dword srcId, RECT *destRect, RECT *srcRect,
                                  dword flags);  // +0x14
    virtual void DrawSpriteClipped(dword cameraSlot, dword srcId, RECT *rect, dword srcRect,
                                   dword flags);                // +0x18
    virtual dword GetSpriteRect(dword surface, RECT *rect);     // +0x1C
    virtual dword ReleaseSprite(dword surface);                 // +0x20
    virtual void UnlockSprite(dword surface, void *data);       // +0x24
    virtual void FillSprite(dword surface, dword color);        // +0x28
    virtual byte *LockSprite(dword surface);                    // +0x2C
    virtual void ReleaseSpriteDC(dword surface, HDC hdc);       // +0x30
    virtual HDC GetSpriteDC(dword surface);                     // +0x34
    virtual dword IsScreenFlipped();                            // +0x38
    virtual long SaveScreenTga(long id, const char *fileName);  // +0x3C
};

#endif

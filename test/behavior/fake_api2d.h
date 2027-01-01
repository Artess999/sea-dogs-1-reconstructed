#ifndef SD1_BEHAVIOR_FAKE_API2D_H
#define SD1_BEHAVIOR_FAKE_API2D_H

#include <windows.h>
#include <string.h>
#include "api2d.h"

struct FakeSurface
{
    byte *pixels;
    RECT rect;
    dword pitch;
};

class FakeApi2D : public API2D
{
public:
    FakeSurface surfaces[8];
    dword flipped;
    int lockFails;

    FakeApi2D()
    {
        memset(surfaces, 0, sizeof(surfaces));
        flipped = 0;
        lockFails = 0;
    }

    virtual ~FakeApi2D()
    {
    }

    virtual void BeginFrame()
    {
    }

    virtual dword CreateSprite(RECT *)
    {
        return 0;
    }

    virtual dword LoadSprite(const char *)
    {
        return 0;
    }

    virtual void DrawSpriteProjected(dword, dword, float, float, float, dword)
    {
    }

    virtual dword DrawSpriteBlend(dword, dword, dword, RECT *, RECT *, dword)
    {
        return 0;
    }

    virtual void DrawSpriteClipped(dword, dword, RECT *, dword, dword)
    {
    }

    virtual dword GetSpriteRect(dword surface, RECT *rect)
    {
        if (rect)
            *rect = surfaces[surface].rect;
        return surfaces[surface].pitch;
    }

    virtual dword ReleaseSprite(dword)
    {
        return 0;
    }

    virtual void UnlockSprite(dword, void *)
    {
    }

    virtual void FillSprite(dword, dword)
    {
    }

    virtual byte *LockSprite(dword surface)
    {
        if (lockFails)
            return 0;
        return surfaces[surface].pixels;
    }

    virtual void ReleaseSpriteDC(dword, HDC)
    {
    }

    virtual HDC GetSpriteDC(dword)
    {
        return 0;
    }

    virtual dword IsScreenFlipped()
    {
        return flipped;
    }

    virtual long SaveScreenTga(long, const char *)
    {
        return 0;
    }
};

#endif

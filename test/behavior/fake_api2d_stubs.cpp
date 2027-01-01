#include <windows.h>
#include "api2d.h"

API2D::~API2D()
{
}

void API2D::BeginFrame()
{
}

dword API2D::CreateSprite(RECT *)
{
    return 0;
}

dword API2D::LoadSprite(const char *)
{
    return 0;
}

void API2D::DrawSpriteProjected(dword, dword, float, float, float, dword)
{
}

dword API2D::DrawSpriteBlend(dword, dword, dword, RECT *, RECT *, dword)
{
    return 0;
}

void API2D::DrawSpriteClipped(dword, dword, RECT *, dword, dword)
{
}

dword API2D::GetSpriteRect(dword, RECT *)
{
    return 0;
}

dword API2D::ReleaseSprite(dword)
{
    return 0;
}

void API2D::UnlockSprite(dword, void *)
{
}

void API2D::FillSprite(dword, dword)
{
}

byte *API2D::LockSprite(dword)
{
    return 0;
}

void API2D::ReleaseSpriteDC(dword, HDC)
{
}

HDC API2D::GetSpriteDC(dword)
{
    return 0;
}

dword API2D::IsScreenFlipped()
{
    return 0;
}

long API2D::SaveScreenTga(long, const char *)
{
    return 0;
}

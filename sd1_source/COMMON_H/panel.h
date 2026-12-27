#ifndef _PANEL_H_
#define _PANEL_H_

#include <windows.h>
#include "d_types.h"
#include "face.h"
#include "service.h"

// Textured 0xF8-byte panel shared by MESSAGE_TERMINAL, TARGET and WSPOPUP:
// owner service, six faces (two triangles), texture handle and three rects.
class PANEL
{
public:
    PANEL();

    ~PANEL()
    {
    }

    dword Setup(long handle, RECT rect, SERVICE *owner);
    dword SetupTextured(long texture, RECT destRect, SERVICE *owner, RECT textureRect, RECT sourceRect);
    void SetRect(RECT *rect);
    void Draw();

    SERVICE *m_owner;         // +0x000
    TEXTURED_FACE m_face[6];  // +0x004 .. +0x0C3
    long m_handle;            // +0x0C4
    RECT m_destRect;          // +0x0C8
    RECT m_textureRect;       // +0x0D8
    RECT m_sourceRect;        // +0x0E8
};

#endif

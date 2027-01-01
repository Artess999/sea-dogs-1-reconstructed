#ifndef _PANEL_H_
#define _PANEL_H_

#include <windows.h>
#include "d_types.h"
#include "face.h"
#include "service.h"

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

    SERVICE *m_owner;
    TEXTURED_FACE m_face[TEXTURED_QUAD_FACE_COUNT];
    long m_handle;
    RECT m_destRect;
    RECT m_textureRect;
    RECT m_sourceRect;
};

#endif

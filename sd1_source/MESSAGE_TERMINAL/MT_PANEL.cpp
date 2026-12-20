// The panel geometry lives in its own translation unit, as in the
// reference (three module objects): the terminal constructs the panels
// through external calls, which is what makes VC6 keep the constructor
// unwind frame in CreateEntity.
#include <windows.h>
#include <string.h>
#include "MESSAGE_TERMINAL.h"

MT_PANEL::MT_PANEL()
{
    m_owner = 0;
    m_handle = 0;
    memset(&m_screenRect, 0, sizeof(m_screenRect));
}

// Draw the panel's two triangles through the owner's SERVICE::DrawProjectedTriangles.
void MT_PANEL::Draw()
{
    if (!m_owner)
        return;

    m_owner->DrawProjectedTriangles((dword)&m_face[0], (dword)m_handle);
    m_owner->DrawProjectedTriangles((dword)&m_face[3], (dword)m_handle);
}

// Place the panel on a rectangle and fill in its vertices. Returns 0 when the
// owner or the handle is missing.
dword MT_PANEL::Setup(long handle, RECT screenRect, SERVICE *owner)
{
    m_owner = owner;

    if (!owner)
        return 0;

    m_handle = handle;

    if (handle < 0)
        return 0;

    m_screenRect = screenRect;

    memset(&m_face[0], 0, sizeof(m_face));

    for (int i = 0; i < 6; ++i)
    {
        m_face[i].color = 0x0FFFFFF;
        m_face[i].back = 0xFF000000;
        m_face[i].v = 0.5f;
        m_face[i].u = 0.99999f;
    }

    m_face[0].x = (float)m_screenRect.left;
    m_face[0].y = (float)m_screenRect.top;
    m_face[1].x = (float)m_screenRect.left;
    m_face[1].y = (float)m_screenRect.bottom;
    m_face[2].x = (float)m_screenRect.right;
    m_face[2].y = (float)m_screenRect.top;
    m_face[3].x = (float)m_screenRect.right;
    m_face[3].y = (float)m_screenRect.top;
    m_face[4].x = (float)m_screenRect.left;
    m_face[4].y = (float)m_screenRect.bottom;
    m_face[5].x = (float)m_screenRect.right;
    m_face[5].y = (float)m_screenRect.bottom;

    float gradientStep = 0.4f / (float)(m_screenRect.right - m_screenRect.left);

    m_face[0].a = gradientStep;
    m_face[0].b = gradientStep;
    m_face[1].a = gradientStep;
    m_face[1].b = gradientStep + 1.0f;
    m_face[2].a = gradientStep + 1.0f;
    m_face[2].b = gradientStep;
    m_face[3].a = gradientStep + 1.0f;
    m_face[3].b = gradientStep;
    m_face[4].a = gradientStep;
    m_face[4].b = gradientStep + 1.0f;
    m_face[5].a = gradientStep + 1.0f;
    m_face[5].b = gradientStep + 1.0f;

    return 1;
}

// Place the panel on a rectangle with two texture sub-rectangles and recompute
// the gradient ends.
dword MT_PANEL::SetupTextured(long texture, RECT screenRect, SERVICE *owner, RECT textureRect, RECT uvRect)
{
    if (!Setup(texture, screenRect, owner))
        return 0;

    float gradientStep = 0.4f / (float)(m_screenRect.right - m_screenRect.left);

    m_textureRect = textureRect;
    m_uvRect = uvRect;
    float uvLeft = (float)m_uvRect.left / (float)m_textureRect.right;
    float uvRight = (float)m_uvRect.right / (float)m_textureRect.right;
    float uvTop = (float)m_uvRect.top / (float)m_textureRect.bottom;
    float uvBottom = (float)m_uvRect.bottom / (float)m_textureRect.bottom;

    m_face[0].a = gradientStep + uvLeft;
    m_face[0].b = gradientStep + uvTop;
    m_face[1].a = gradientStep + uvLeft;
    m_face[1].b = gradientStep + uvBottom;
    m_face[2].a = gradientStep + uvRight;
    m_face[2].b = gradientStep + uvTop;
    m_face[3].a = gradientStep + uvRight;
    m_face[3].b = gradientStep + uvTop;
    m_face[4].a = gradientStep + uvLeft;
    m_face[4].b = gradientStep + uvBottom;
    m_face[5].a = gradientStep + uvRight;
    m_face[5].b = gradientStep + uvBottom;

    return 1;
}

// Move the panel to a rectangle and redraw it.
void MT_PANEL::SetRect(RECT *screenRect)
{
    m_screenRect = *screenRect;

    m_face[0].x = (float)m_screenRect.left;
    m_face[0].y = (float)m_screenRect.top;
    m_face[1].x = (float)m_screenRect.left;
    m_face[1].y = (float)m_screenRect.bottom;
    m_face[2].x = (float)m_screenRect.right;
    m_face[2].y = (float)m_screenRect.top;
    m_face[3].x = (float)m_screenRect.right;
    m_face[3].y = (float)m_screenRect.top;
    m_face[4].x = (float)m_screenRect.left;
    m_face[4].y = (float)m_screenRect.bottom;
    m_face[5].x = (float)m_screenRect.right;
    m_face[5].y = (float)m_screenRect.bottom;

    Draw();
}

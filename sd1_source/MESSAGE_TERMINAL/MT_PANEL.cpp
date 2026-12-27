// The panel geometry lives in its own translation unit, as in the
// reference (three module objects): the terminal constructs the panels
// through external calls, which is what makes VC6 keep the constructor
// unwind frame in CreateEntity.
#include <windows.h>
#include <string.h>
#include "MESSAGE_TERMINAL.h"

PANEL::PANEL()
{
    m_owner = 0;
    m_handle = 0;
    memset(&m_destRect, 0, sizeof(m_destRect));
}

// Draw the panel's two triangles through the owner's SERVICE::DrawProjectedTriangles.
void PANEL::Draw()
{
    if (!m_owner)
        return;

    m_owner->DrawProjectedTriangles((dword)&m_face[0], (dword)m_handle);
    m_owner->DrawProjectedTriangles((dword)&m_face[3], (dword)m_handle);
}

// Place the panel on a rectangle and fill in its vertices. Returns 0 when the
// owner or the handle is missing.
dword PANEL::Setup(long handle, RECT destRect, SERVICE *owner)
{
    m_owner = owner;

    if (!owner)
        return 0;

    m_handle = handle;

    if (handle < 0)
        return 0;

    m_destRect = destRect;

    memset(&m_face[0], 0, sizeof(m_face));

    for (int i = 0; i < 6; ++i)
    {
        m_face[i].color = 0x0FFFFFF;
        m_face[i].back = 0xFF000000;
        m_face[i].v = 0.5f;
        m_face[i].u = 0.99999f;
    }

    m_face[0].x = (float)m_destRect.left;
    m_face[0].y = (float)m_destRect.top;
    m_face[1].x = (float)m_destRect.left;
    m_face[1].y = (float)m_destRect.bottom;
    m_face[2].x = (float)m_destRect.right;
    m_face[2].y = (float)m_destRect.top;
    m_face[3].x = (float)m_destRect.right;
    m_face[3].y = (float)m_destRect.top;
    m_face[4].x = (float)m_destRect.left;
    m_face[4].y = (float)m_destRect.bottom;
    m_face[5].x = (float)m_destRect.right;
    m_face[5].y = (float)m_destRect.bottom;

    float gradientStep = 0.4f / (float)(m_destRect.right - m_destRect.left);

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
dword PANEL::SetupTextured(long texture, RECT destRect, SERVICE *owner, RECT textureRect, RECT sourceRect)
{
    if (!Setup(texture, destRect, owner))
        return 0;

    float gradientStep = 0.4f / (float)(m_destRect.right - m_destRect.left);

    m_textureRect = textureRect;
    m_sourceRect = sourceRect;
    float uvLeft = (float)m_sourceRect.left / (float)m_textureRect.right;
    float uvRight = (float)m_sourceRect.right / (float)m_textureRect.right;
    float uvTop = (float)m_sourceRect.top / (float)m_textureRect.bottom;
    float uvBottom = (float)m_sourceRect.bottom / (float)m_textureRect.bottom;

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
void PANEL::SetRect(RECT *destRect)
{
    m_destRect = *destRect;

    m_face[0].x = (float)m_destRect.left;
    m_face[0].y = (float)m_destRect.top;
    m_face[1].x = (float)m_destRect.left;
    m_face[1].y = (float)m_destRect.bottom;
    m_face[2].x = (float)m_destRect.right;
    m_face[2].y = (float)m_destRect.top;
    m_face[3].x = (float)m_destRect.right;
    m_face[3].y = (float)m_destRect.top;
    m_face[4].x = (float)m_destRect.left;
    m_face[4].y = (float)m_destRect.bottom;
    m_face[5].x = (float)m_destRect.right;
    m_face[5].y = (float)m_destRect.bottom;

    Draw();
}

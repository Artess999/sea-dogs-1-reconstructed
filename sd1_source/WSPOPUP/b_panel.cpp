#include <windows.h>
#include <string.h>
#include "WSPOPUP.h"

WSPOPUP_PANEL::WSPOPUP_PANEL()
{
    m_owner = 0;
    m_handle = 0;
    memset(&m_destRect, 0, sizeof(m_destRect));
}

dword WSPOPUP_PANEL::Setup(long handle, RECT rect, SERVICE *owner)
{
    m_owner = owner;

    if (!owner)
        return 0;

    m_handle = handle;

    if (handle < 0)
        return 0;

    m_destRect = rect;

    memset(&m_face[0], 0, sizeof(m_face));

    for (int faceIndex = 0; faceIndex < 6; ++faceIndex)
    {
        m_face[faceIndex].color = 0x0FFFFFF;
        m_face[faceIndex].back = 0xFF000000;
        m_face[faceIndex].v = 0.5f;
        m_face[faceIndex].u = 0.99999f;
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

    float uvOffset = 0.4f / (float)(m_destRect.right - m_destRect.left);

    m_face[0].a = uvOffset;
    m_face[0].b = uvOffset;
    m_face[1].a = uvOffset;
    m_face[1].b = uvOffset + 1.0f;
    m_face[2].a = uvOffset + 1.0f;
    m_face[2].b = uvOffset;
    m_face[3].a = uvOffset + 1.0f;
    m_face[3].b = uvOffset;
    m_face[4].a = uvOffset;
    m_face[4].b = uvOffset + 1.0f;
    m_face[5].a = uvOffset + 1.0f;
    m_face[5].b = uvOffset + 1.0f;

    return 1;
}

dword WSPOPUP_PANEL::SetupTextured(long texture, RECT destRect, SERVICE *owner, RECT textureRect, RECT sourceRect)
{
    if (!Setup(texture, destRect, owner))
        return 0;

    float uvOffset = 0.4f / (float)(m_destRect.right - m_destRect.left);

    m_textureRect = textureRect;
    m_sourceRect = sourceRect;
    float uLeft = (float)m_sourceRect.left / (float)m_textureRect.right;
    float uRight = (float)m_sourceRect.right / (float)m_textureRect.right;
    float vTop = (float)m_sourceRect.top / (float)m_textureRect.bottom;
    float vBottom = (float)m_sourceRect.bottom / (float)m_textureRect.bottom;

    m_face[0].a = uvOffset + uLeft;
    m_face[0].b = uvOffset + vTop;
    m_face[1].a = uvOffset + uLeft;
    m_face[1].b = uvOffset + vBottom;
    m_face[2].a = uvOffset + uRight;
    m_face[2].b = uvOffset + vTop;
    m_face[3].a = uvOffset + uRight;
    m_face[3].b = uvOffset + vTop;
    m_face[4].a = uvOffset + uLeft;
    m_face[4].b = uvOffset + vBottom;
    m_face[5].a = uvOffset + uRight;
    m_face[5].b = uvOffset + vBottom;

    return 1;
}

void WSPOPUP_PANEL::SetRect(RECT *rect)
{
    m_destRect = *rect;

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

    if (m_owner)
    {
        m_owner->DrawProjectedTriangles((dword)&m_face[0], (dword)m_handle);
        m_owner->DrawProjectedTriangles((dword)&m_face[3], (dword)m_handle);
    }
}

#include <windows.h>
#include <string.h>
#include "WSPOPUP.h"

WSPOPUP_PANEL::WSPOPUP_PANEL()
{
    m_owner = 0;
    m_handle = 0;
    memset(&m_rectA, 0, sizeof(m_rectA));
}

dword WSPOPUP_PANEL::Setup(long handle, RECT rc, SERVICE * owner)
{
    m_owner = owner;

    if (!owner)
        return 0;

    m_handle = handle;

    if (handle < 0)
        return 0;

    m_rectA = rc;

    memset(&m_face[0], 0, sizeof(m_face));

    for (int i = 0; i < 6; ++i)
    {
        m_face[i].color = 0x0FFFFFF;
        m_face[i].back = 0xFF000000;
        m_face[i].v = 0.5f;
        m_face[i].u = 0.99999f;
    }

    m_face[0].x = (float)m_rectA.left;
    m_face[0].y = (float)m_rectA.top;
    m_face[1].x = (float)m_rectA.left;
    m_face[1].y = (float)m_rectA.bottom;
    m_face[2].x = (float)m_rectA.right;
    m_face[2].y = (float)m_rectA.top;
    m_face[3].x = (float)m_rectA.right;
    m_face[3].y = (float)m_rectA.top;
    m_face[4].x = (float)m_rectA.left;
    m_face[4].y = (float)m_rectA.bottom;
    m_face[5].x = (float)m_rectA.right;
    m_face[5].y = (float)m_rectA.bottom;

    float k = 0.4f / (float)(m_rectA.right - m_rectA.left);

    m_face[0].a = k;
    m_face[0].b = k;
    m_face[1].a = k;
    m_face[1].b = k + 1.0f;
    m_face[2].a = k + 1.0f;
    m_face[2].b = k;
    m_face[3].a = k + 1.0f;
    m_face[3].b = k;
    m_face[4].a = k;
    m_face[4].b = k + 1.0f;
    m_face[5].a = k + 1.0f;
    m_face[5].b = k + 1.0f;

    return 1;
}

dword WSPOPUP_PANEL::SetupTextured(long texture, RECT rcA, SERVICE * owner,
                                   RECT rcB, RECT rcC)
{
    if (!Setup(texture, rcA, owner))
        return 0;

    float k = 0.4f / (float)(m_rectA.right - m_rectA.left);

    m_rectB = rcB;
    m_rectC = rcC;
    float u1 = (float)m_rectC.left / (float)m_rectB.right;
    float u2 = (float)m_rectC.right / (float)m_rectB.right;
    float v1 = (float)m_rectC.top / (float)m_rectB.bottom;
    float v2 = (float)m_rectC.bottom / (float)m_rectB.bottom;

    m_face[0].a = k + u1;
    m_face[0].b = k + v1;
    m_face[1].a = k + u1;
    m_face[1].b = k + v2;
    m_face[2].a = k + u2;
    m_face[2].b = k + v1;
    m_face[3].a = k + u2;
    m_face[3].b = k + v1;
    m_face[4].a = k + u1;
    m_face[4].b = k + v2;
    m_face[5].a = k + u2;
    m_face[5].b = k + v2;

    return 1;
}

void WSPOPUP_PANEL::SetRect(RECT * rc)
{
    m_rectA = *rc;

    m_face[0].x = (float)m_rectA.left;
    m_face[0].y = (float)m_rectA.top;
    m_face[1].x = (float)m_rectA.left;
    m_face[1].y = (float)m_rectA.bottom;
    m_face[2].x = (float)m_rectA.right;
    m_face[2].y = (float)m_rectA.top;
    m_face[3].x = (float)m_rectA.right;
    m_face[3].y = (float)m_rectA.top;
    m_face[4].x = (float)m_rectA.left;
    m_face[4].y = (float)m_rectA.bottom;
    m_face[5].x = (float)m_rectA.right;
    m_face[5].y = (float)m_rectA.bottom;

    if (m_owner)
    {
        m_owner->v12(&m_face[0], (dword)m_handle);
        m_owner->v12(&m_face[3], (dword)m_handle);
    }
}

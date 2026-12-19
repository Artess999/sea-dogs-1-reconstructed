#include <windows.h>
#include "face.h"
#include <string.h>
#include "TARGET.h"

TARGET_BASE::TARGET_BASE()
{
    memset(m_matrix.m, 0, sizeof(m_matrix.m));
    memset(m_104, 0, sizeof(m_104));
    memset(m_value, 0, sizeof(m_value));
    m_18 = 1;
    m_handle = -1;
}

dword TARGET_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword TARGET_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword TARGET_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword TARGET_BASE::Set6(float v0, float v1, float v2, float v3, float v4,
                        float v5)
{
    m_value[0] = v0;
    m_value[1] = v1;
    m_value[2] = v2;
    m_value[3] = v3;
    m_value[4] = v4;
    m_value[5] = v5;
    return 1;
}

dword TARGET_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

dword TARGET_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

// 0x100037B0: fills one face record (color arrives in edx).
void __fastcall SetupFace(TEXTURED_FACE * face, int color, float x, float y,
                          float u, float v, float a, float b, int back)
{
    face->x = x;
    face->y = y;
    face->u = u;
    face->a = a;
    face->b = b;
    face->v = v;
    face->color = color;
    face->back = back;
}

// ---------------------------------------------------------------------------
// TARGET_PANEL
// ---------------------------------------------------------------------------

TARGET_PANEL::TARGET_PANEL()
{
    m_owner = 0;
    m_handle = 0;
    memset(&m_rectA, 0, sizeof(m_rectA));
}

void TARGET_PANEL::Draw()
{
    if (!m_owner)
        return;

    m_owner->v12(&m_face[0], (dword)m_handle);
    m_owner->v12(&m_face[3], (dword)m_handle);
}

dword TARGET_PANEL::Setup(long handle, RECT rc, TARGET_SERVICE * owner)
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

dword TARGET_PANEL::SetupTextured(long texture, RECT rcA, TARGET_SERVICE * owner,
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

// ---------------------------------------------------------------------------
// TARGET_SYSTEMDATA
// ---------------------------------------------------------------------------

dword TARGET_SYSTEMDATA::GetItemCount(dword index)
{
    if ((int)index < 0 || (int)index >= 0x80)
        return 0;
    return m_itemCounts[index];
}

int TARGET_SYSTEMDATA::FindTypeA(char * name)
{
    if (!m_typeNamesA)
        return -1;

    for (int i = 0; i < 0x80; ++i)
    {
        if (!&m_typeNamesA[i][0])
            break;
        if (_strcmpi(name, m_typeNamesA[i]) == 0)
            return i;
    }
    return -1;
}

int TARGET_SYSTEMDATA::FindTypeB(char * name)
{
    if (!m_typeNamesB)
        return -1;

    for (int i = 0; i < 0x80; ++i)
    {
        if (!&m_typeNamesB[i][0])
            break;
        if (_strcmpi(name, m_typeNamesB[i]) == 0)
            return i;
    }
    return -1;
}

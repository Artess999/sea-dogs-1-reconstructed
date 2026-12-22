#include <windows.h>
#include "face.h"
#include <string.h>
#include "TARGET.h"

TARGET_BASE::TARGET_BASE()
{
    memset(m_matrix.m, 0, sizeof(m_matrix.m));
    memset(unk_104, 0, sizeof(unk_104));
    memset(m_value, 0, sizeof(m_value));
    unk_18 = 1;
    m_handle = -1;
}

dword TARGET_BASE::Init(void *api)
{
    m_flags = 0x10;
    return 1;
}

dword TARGET_BASE::Execute(dword delta)
{
    return 0;
}

dword TARGET_BASE::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword TARGET_BASE::SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5)
{
    m_value[0] = value0;
    m_value[1] = value1;
    m_value[2] = value2;
    m_value[3] = value3;
    m_value[4] = value4;
    m_value[5] = value5;
    return 1;
}

dword TARGET_BASE::SetValue(dword index, float value)
{
    m_value[index] = value;
    return 1;
}

long TARGET_BASE::Realize(dword delta, long viewIndex)
{
    return 1;
}

// 0x100037B0: fills one face record (color arrives in edx).
void __fastcall SetupFace(TEXTURED_FACE *face, int color, float x, float y, float u, float v, float a, float b,
                          int back)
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
    memset(&m_destRect, 0, sizeof(m_destRect));
}

void TARGET_PANEL::Draw()
{
    if (!m_owner)
        return;

    m_owner->DrawProjectedTriangles((dword)&m_face[0], (dword)m_handle);
    m_owner->DrawProjectedTriangles((dword)&m_face[3], (dword)m_handle);
}

dword TARGET_PANEL::Setup(long texture, RECT rect, SERVICE *owner)
{
    m_owner = owner;

    if (!owner)
        return 0;

    m_handle = texture;

    if (texture < 0)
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

    float uvBias = 0.4f / (float)(m_destRect.right - m_destRect.left);

    m_face[0].a = uvBias;
    m_face[0].b = uvBias;
    m_face[1].a = uvBias;
    m_face[1].b = uvBias + 1.0f;
    m_face[2].a = uvBias + 1.0f;
    m_face[2].b = uvBias;
    m_face[3].a = uvBias + 1.0f;
    m_face[3].b = uvBias;
    m_face[4].a = uvBias;
    m_face[4].b = uvBias + 1.0f;
    m_face[5].a = uvBias + 1.0f;
    m_face[5].b = uvBias + 1.0f;

    return 1;
}

dword TARGET_PANEL::SetupTextured(long texture, RECT destRect, SERVICE *owner, RECT textureRect, RECT sourceRect)
{
    if (!Setup(texture, destRect, owner))
        return 0;

    float uvBias = 0.4f / (float)(m_destRect.right - m_destRect.left);

    m_textureRect = textureRect;
    m_sourceRect = sourceRect;
    float uLeft = (float)m_sourceRect.left / (float)m_textureRect.right;
    float uRight = (float)m_sourceRect.right / (float)m_textureRect.right;
    float vTop = (float)m_sourceRect.top / (float)m_textureRect.bottom;
    float vBottom = (float)m_sourceRect.bottom / (float)m_textureRect.bottom;

    m_face[0].a = uvBias + uLeft;
    m_face[0].b = uvBias + vTop;
    m_face[1].a = uvBias + uLeft;
    m_face[1].b = uvBias + vBottom;
    m_face[2].a = uvBias + uRight;
    m_face[2].b = uvBias + vTop;
    m_face[3].a = uvBias + uRight;
    m_face[3].b = uvBias + vTop;
    m_face[4].a = uvBias + uLeft;
    m_face[4].b = uvBias + vBottom;
    m_face[5].a = uvBias + uRight;
    m_face[5].b = uvBias + vBottom;

    return 1;
}

// ---------------------------------------------------------------------------
// TARGET_SYSTEMDATA
// ---------------------------------------------------------------------------

dword TARGET_SYSTEMDATA::GetItemCount(dword itemIndex)
{
    if ((int)itemIndex < 0 || (int)itemIndex >= 0x80)
        return 0;
    return m_profile.m_items[itemIndex];
}

int TARGET_SYSTEMDATA::FindGoodsType(char *name)
{
    if (!m_goodsTypeNames)
        return -1;

    for (int typeIndex = 0; typeIndex < 0x80; ++typeIndex)
    {
        if (!&m_goodsTypeNames[typeIndex][0])
            break;
        if (_strcmpi(name, m_goodsTypeNames[typeIndex]) == 0)
            return typeIndex;
    }
    return -1;
}

int TARGET_SYSTEMDATA::FindItemType(char *name)
{
    if (!m_itemTypeNames)
        return -1;

    for (int typeIndex = 0; typeIndex < 0x80; ++typeIndex)
    {
        if (!&m_itemTypeNames[typeIndex][0])
            break;
        if (_strcmpi(name, m_itemTypeNames[typeIndex]) == 0)
            return typeIndex;
    }
    return -1;
}

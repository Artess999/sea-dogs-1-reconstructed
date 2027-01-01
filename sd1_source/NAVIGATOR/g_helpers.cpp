#include <windows.h>
#include "face.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"
#include "ship_entity.h"

const char *IDF::NavParseInt(int *out, const char *text)
{
    if (!text)
    {
        *out = 0;
        return 0;
    }
    char buffer[256];
    buffer[0] = text[0];
    int i = 0;
    const char *cursor = text;
    for (;;)
    {
        if (buffer[i] == ' ')
            break;
        if (!*cursor)
        {
            buffer[i] = 0;
            *out = atoi(buffer);
            return 0;
        }
        ++i;
        ++cursor;
        if (i > 64)
        {
            *out = 0;
            return 0;
        }
        buffer[i] = *cursor;
    }
    buffer[i] = 0;
    *out = atoi(buffer);
    return text + i + 1;
}

const char *IDF::NavParseFloat(float *out, const char *text)
{
    if (!text)
    {
        *out = 0.0f;
        return 0;
    }
    char buffer[256];
    buffer[0] = text[0];
    int i = 0;
    const char *cursor = text;
    for (;;)
    {
        if (buffer[i] == ' ')
            break;
        if (!*cursor)
        {
            buffer[i] = 0;
            *out = (float)atof(buffer);
            return 0;
        }
        ++i;
        ++cursor;
        if (i > 64)
        {
            *out = 0.0f;
            return 0;
        }
        buffer[i] = *cursor;
    }
    buffer[i] = 0;
    *out = (float)atof(buffer);
    return text + i + 1;
}

static __inline int NavFloatBits(float value)
{
    union
    {
        float floatValue;
        int intValue;
    } bits;

    bits.floatValue = value;
    return bits.intValue;
}

void NAVIGATOR::BuildQuad(NAV_QUAD_RECT rect, D3D_TLVERTEX *verts)
{
    memset(verts, 0, sizeof(*verts) * 6);
    for (int i = 0; i < 6; ++i)
    {
        verts[i].color = 0x00FFFFFF;
        verts[i].color2 = 0xFF000000;
        verts[i].rhw = 0.5f;
        verts[i].z = 0.99998999f;
    }
    verts[0].x = rect.left;
    verts[0].y = rect.bottom;
    verts[0].u = 0.0f;
    verts[0].v = 0.0f;
    verts[1].x = rect.left;
    verts[1].y = rect.top;
    verts[1].u = 0.0f;
    verts[1].v = 1.0f;
    verts[2].x = rect.right;
    verts[2].y = rect.bottom;
    verts[2].u = 1.0f;
    verts[2].v = 0.0f;
    verts[3].x = rect.right;
    verts[3].y = rect.bottom;
    verts[3].u = 1.0f;
    verts[3].v = 0.0f;
    verts[4].x = rect.left;
    verts[4].y = rect.top;
    verts[4].u = 0.0f;
    verts[4].v = 1.0f;
    verts[5].x = rect.right;
    verts[5].y = rect.top;
    verts[5].u = 1.0f;
    verts[5].v = 1.0f;
}

void NAVIGATOR::BuildQuadColor(NAV_QUAD_RECT rect, NAV_QUAD_UV uv, D3D_TLVERTEX *verts)
{
    memset(verts, 0, sizeof(*verts) * 6);
    for (int i = 0; i < 6; ++i)
    {
        verts[i].color = 0x00FFFFFF;
        verts[i].color2 = 0xFF000000;
        verts[i].rhw = 0.5f;
        verts[i].z = 0.99998999f;
    }
    verts[0].x = rect.left;
    verts[0].y = rect.bottom;
    verts[0].u = uv.uLeft;
    verts[0].v = uv.vBottom;
    verts[1].x = rect.left;
    verts[1].y = rect.top;
    verts[1].u = uv.uLeft;
    verts[1].v = uv.vTop;
    verts[2].x = rect.right;
    verts[2].y = rect.bottom;
    verts[2].u = uv.uRight;
    verts[2].v = uv.vBottom;
    verts[3].x = rect.right;
    verts[3].y = rect.bottom;
    verts[3].u = uv.uRight;
    verts[3].v = uv.vBottom;
    verts[4].x = rect.left;
    verts[4].y = rect.top;
    verts[4].u = uv.uLeft;
    verts[4].v = uv.vTop;
    verts[5].x = rect.right;
    verts[5].y = rect.top;
    verts[5].u = uv.uRight;
    verts[5].v = uv.vTop;
}

void NAVIGATOR::BuildQuadU(NAV_QUAD_RECT rect, NAV_QUAD_UV uv, D3D_TLVERTEX *verts, float clipX)
{
    memset(verts, 0, sizeof(*verts) * 6);
    for (int i = 0; i < 6; ++i)
    {
        verts[i].color = 0x00FFFFFF;
        verts[i].color2 = 0xFF000000;
        verts[i].rhw = 0.5f;
        verts[i].z = 0.99998999f;
    }
    float width = rect.right - rect.left;
    float du = uv.uRight - uv.uLeft;
    float clipFraction = (rect.left < clipX) ? (rect.right - clipX) / width : 1.0f;
    float clippedX = rect.right - clipFraction * width;
    float clippedU = uv.uRight - clipFraction * du;
    verts[0].x = clippedX;
    verts[0].y = rect.bottom;
    verts[0].u = clippedU;
    verts[0].v = uv.vBottom;
    verts[1].x = clippedX;
    verts[1].y = rect.top;
    verts[1].u = clippedU;
    verts[1].v = uv.vTop;
    verts[2].x = rect.right;
    verts[2].y = rect.bottom;
    verts[2].u = uv.uRight;
    verts[2].v = uv.vBottom;
    verts[3].x = rect.right;
    verts[3].y = rect.bottom;
    verts[3].u = uv.uRight;
    verts[3].v = uv.vBottom;
    verts[4].x = clippedX;
    verts[4].y = rect.top;
    verts[4].u = clippedU;
    verts[4].v = uv.vTop;
    verts[5].x = rect.right;
    verts[5].y = rect.top;
    verts[5].u = uv.uRight;
    verts[5].v = uv.vTop;
}

void NAVIGATOR::BuildQuadU2(NAV_QUAD_RECT rect, NAV_QUAD_UV uv, D3D_TLVERTEX *verts, float clipX)
{
    memset(verts, 0, sizeof(*verts) * 6);
    for (int i = 0; i < 6; ++i)
    {
        verts[i].color = 0x00FFFFFF;
        verts[i].color2 = 0xFF000000;
        verts[i].rhw = 0.5f;
        verts[i].z = 0.99998999f;
    }
    float width = rect.left - rect.right;
    float du = uv.uRight - uv.uLeft;
    float clipFraction = (rect.left > clipX) ? (clipX - rect.right) / width : 1.0f;
    float clippedX = clipFraction * width + rect.right;
    float clippedU = uv.uRight - clipFraction * du;
    verts[0].x = clippedX;
    verts[0].y = rect.bottom;
    verts[0].u = clippedU;
    verts[0].v = uv.vBottom;
    verts[1].x = clippedX;
    verts[1].y = rect.top;
    verts[1].u = clippedU;
    verts[1].v = uv.vTop;
    verts[2].x = rect.right;
    verts[2].y = rect.bottom;
    verts[2].u = uv.uRight;
    verts[2].v = uv.vBottom;
    verts[3].x = rect.right;
    verts[3].y = rect.bottom;
    verts[3].u = uv.uRight;
    verts[3].v = uv.vBottom;
    verts[4].x = clippedX;
    verts[4].y = rect.top;
    verts[4].u = clippedU;
    verts[4].v = uv.vTop;
    verts[5].x = rect.right;
    verts[5].y = rect.top;
    verts[5].u = uv.uRight;
    verts[5].v = uv.vTop;
}

void NAVIGATOR::BuildQuadRot(NAV_QUAD_RECT rect, NAV_QUAD_UV uv, D3D_TLVERTEX *verts, int clipY)
{
    memset(verts, 0, sizeof(*verts) * 6);
    for (int i = 0; i < 6; ++i)
    {
        verts[i].color = 0x00FFFFFF;
        verts[i].color2 = 0xFF000000;
        verts[i].rhw = 0.5f;
        verts[i].z = 0.99998999f;
    }
    float height = rect.top - rect.bottom;
    float dv = uv.vTop - uv.vBottom;
    float clipFraction = (rect.top > (float)clipY) ? ((float)clipY - rect.bottom) / height : 1.0f;
    float clippedY = clipFraction * height + rect.bottom;
    float clippedV = clipFraction * dv + uv.vBottom;
    verts[0].x = rect.left;
    verts[0].y = rect.bottom;
    verts[0].u = uv.uLeft;
    verts[0].v = uv.vBottom;
    verts[1].x = rect.left;
    verts[1].y = clippedY;
    verts[1].u = uv.uLeft;
    verts[1].v = clippedV;
    verts[2].x = rect.right;
    verts[2].y = rect.bottom;
    verts[2].u = uv.uRight;
    verts[2].v = uv.vBottom;
    verts[3].x = rect.right;
    verts[3].y = rect.bottom;
    verts[3].u = uv.uRight;
    verts[3].v = uv.vBottom;
    verts[4].x = rect.left;
    verts[4].y = clippedY;
    verts[4].u = uv.uLeft;
    verts[4].v = clippedV;
    verts[5].x = rect.right;
    verts[5].y = clippedY;
    verts[5].u = uv.uRight;
    verts[5].v = clippedV;
}

void NAVIGATOR::BuildRotatedQuad(NAV_QUAD_BASE rect, float offsetX, float offsetY, float cosAngle, float sinAngle,
                                 D3D_TLVERTEX *verts)
{
    float halfWidth = rect.width * 0.5f;
    float xs[NAVIGATOR_COMPASS_CORNER_COUNT];
    float ys[NAVIGATOR_COMPASS_CORNER_COUNT];
    float us[NAVIGATOR_COMPASS_CORNER_COUNT];
    float vs[NAVIGATOR_COMPASS_CORNER_COUNT];
    us[0] = 0.0f;
    us[1] = 1.0f;
    us[2] = 1.0f;
    us[3] = 0.0f;
    vs[0] = 0.0f;
    vs[1] = 0.0f;
    vs[2] = 1.0f;
    vs[3] = 1.0f;
    memset(verts, 0, sizeof(*verts) * 6);
    xs[0] = rect.originX - halfWidth;
    xs[1] = rect.width - halfWidth;
    xs[2] = rect.width - halfWidth;
    xs[3] = rect.originX - halfWidth;
    float halfHeight = rect.height * 0.5f;
    ys[0] = rect.originY - halfHeight;
    ys[1] = rect.originY - halfHeight;
    ys[2] = rect.height - halfHeight;
    ys[3] = rect.height - halfHeight;
    for (int i = 0; i < (int)(NAVIGATOR_COMPASS_CORNER_COUNT); ++i)
    {
        verts[i].color = 0x00FFFFFF;
        verts[i].color2 = 0xFF000000;
        verts[i].rhw = 0.5f;
        verts[i].z = 0.99998999f;
        verts[i].x = xs[i];
        verts[i].y = ys[i];
        float &x = verts[i].x;
        float &y = verts[i].y;
        float ny = cosAngle * y - sinAngle * x;
        float nx = sinAngle * y;
        nx = nx + cosAngle * x;
        x = nx;
        y = ny;
        x += offsetX;
        y += offsetY;
        verts[i].u = us[i];
        verts[i].v = vs[i];
    }
    memcpy(&verts[4], &verts[0], sizeof(*verts));
}

int NAVIGATOR::UpdateCompassUV(int id, void *, float scale)
{
    SHIP *ship = (SHIP *)m_api->GetEntity((dword)id);
    if (!ship)
        return 0;
    float offsetU = ship->m_matrix.m[12] / m_map.m_worldToMapScale * 0.00390625f;
    float offsetV = ship->m_matrix.m[14] / m_map.m_worldToMapScale * 0.00390625f;
    double ang = (double)ship->m_value[4] + 3.141592653589793;
    float cosScaled = (float)(cos(ang) * scale);
    float sinScaled = (float)(sin(ang) * scale);
    for (int i = 0; i < NAVIGATOR_COMPASS_VERTEX_COUNT; ++i)
    {
        float du = m_map.m_compassSrc[i].u - 0.5f;
        float negDu = -du;
        float dv = m_map.m_compassSrc[i].v - 0.5f;
        m_map.m_compassA[i].u = dv * sinScaled + negDu * cosScaled + offsetU + 0.5f;
        m_map.m_compassA[i].v = negDu * sinScaled - dv * cosScaled + 0.5f - offsetV;
        m_map.m_compassB[i].u = dv * sinScaled + negDu * cosScaled + 0.5f;
        m_map.m_compassB[i].v = negDu * sinScaled - dv * cosScaled + 0.5f;
    }
    return 1;
}

int NAVIGATOR::RotateCompassUV(int id, void *)
{
    SHIP *ship = (SHIP *)m_api->GetEntity((dword)id);
    if (!ship)
        return 0;
    double ang = (double)ship->m_value[4] + 3.141592653589793;
    float cosAngle = (float)cos(ang);
    float sinAngle = (float)sin(ang);
    for (int i = 0; i < NAVIGATOR_COMPASS_VERTEX_COUNT; ++i)
    {
        float du = m_map.m_compassSrc[i].u - 0.5f;
        float negDu = -du;
        float dv = m_map.m_compassSrc[i].v - 0.5f;
        m_map.m_compassB[i].u = dv * sinAngle + negDu * cosAngle + 0.5f;
        m_map.m_compassB[i].v = negDu * sinAngle - dv * cosAngle + 0.5f;
    }
    return 1;
}

int NAVIGATOR::UpdateModeText(int mode, int musicIndex)
{
    int result = m_soundService->IsMusicEnabled();
    if (result)
    {
        char pendingText[256];
        char currentText[256];
        switch (mode)
        {
            case NAV_MODE_TEXT_MUSIC:
                strcpy(pendingText, m_world.m_musicNames[musicIndex]);
                break;
            case NAV_MODE_TEXT_WIN:
                strcpy(pendingText, "Win");
                break;
            case NAV_MODE_TEXT_DIE:
                strcpy(pendingText, "Die");
                break;
            default:
                break;
        }
        m_soundService->GetMusicProgress((dword)currentText);
        result = _strcmpi(currentText, pendingText);
        if (result)
        {
            bool send = true;
            int musicSlot;
            if (mode == NAV_MODE_TEXT_MUSIC)
            {
                for (musicSlot = 0; musicSlot < NAVIGATOR_MUSIC_COUNT; ++musicSlot)
                {
                    result = _strcmpi(currentText, m_world.m_musicNames[musicSlot]);
                    if (!result)
                    {
                        send = false;
                        break;
                    }
                }
                if (musicSlot < NAVIGATOR_MUSIC_COUNT)
                    send = false;
            }
            if (send)
            {
                m_dispatch->Send_Message(MSG_CORE_SET_STATUS_MESSAGE, 5, 0, "sll", strlen(pendingText) + 1, pendingText,
                                         0, 0);
                result = (int)m_dispatch->Send_Message(MSG_CORE_SET_STATUS_MESSAGE, 5, 0, "sll",
                                                       strlen(m_world.m_statusText) + 1, m_world.m_statusText, 9, 0);
            }
        }
    }
    return result;
}

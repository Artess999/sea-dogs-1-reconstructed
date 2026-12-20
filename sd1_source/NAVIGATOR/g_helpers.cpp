#include <windows.h>
#include "face.h"
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

const char *NAVIGATOR_IDF::NavParseInt(int *out, const char *text)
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

const char *NAVIGATOR_IDF::NavParseFloat(float *out, const char *text)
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
        float f;
        int i;
    } bits;

    bits.f = value;
    return bits.i;
}

void __stdcall BuildQuad(float left, float right, float top, float bottom, D3D_TLVERTEX *verts)
{
    memset(verts, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        verts[i].color = 0x00FFFFFF;
        verts[i].color2 = 0xFF000000;
        verts[i].rhw = 0.5f;
        verts[i].z = 0.99998999f;
    }
    verts[0].x = left;
    verts[0].y = bottom;
    verts[0].u = 0.0f;
    verts[0].v = 0.0f;
    verts[1].x = left;
    verts[1].y = top;
    verts[1].u = 0.0f;
    verts[1].v = 1.0f;
    verts[2].x = right;
    verts[2].y = bottom;
    verts[2].u = 1.0f;
    verts[2].v = 0.0f;
    verts[3].x = right;
    verts[3].y = bottom;
    verts[3].u = 1.0f;
    verts[3].v = 0.0f;
    verts[4].x = left;
    verts[4].y = top;
    verts[4].u = 0.0f;
    verts[4].v = 1.0f;
    verts[5].x = right;
    verts[5].y = top;
    verts[5].u = 1.0f;
    verts[5].v = 1.0f;
}

void __stdcall BuildQuadColor(float left, float right, float top, float bottom, float uLeft, float uRight, float vTop,
                              float vBottom, D3D_TLVERTEX *verts)
{
    memset(verts, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        verts[i].color = 0x00FFFFFF;
        verts[i].color2 = 0xFF000000;
        verts[i].rhw = 0.5f;
        verts[i].z = 0.99998999f;
    }
    verts[0].x = left;
    verts[0].y = bottom;
    verts[0].u = uLeft;
    verts[0].v = vBottom;
    verts[1].x = left;
    verts[1].y = top;
    verts[1].u = uLeft;
    verts[1].v = vTop;
    verts[2].x = right;
    verts[2].y = bottom;
    verts[2].u = uRight;
    verts[2].v = vBottom;
    verts[3].x = right;
    verts[3].y = bottom;
    verts[3].u = uRight;
    verts[3].v = vBottom;
    verts[4].x = left;
    verts[4].y = top;
    verts[4].u = uLeft;
    verts[4].v = vTop;
    verts[5].x = right;
    verts[5].y = top;
    verts[5].u = uRight;
    verts[5].v = vTop;
}

void __stdcall BuildQuadU(float left, float right, float top, float bottom, float uLeft, float uRight, float vTop,
                          float vBottom, D3D_TLVERTEX *verts, float clipX)
{
    memset(verts, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        verts[i].color = 0x00FFFFFF;
        verts[i].color2 = 0xFF000000;
        verts[i].rhw = 0.5f;
        verts[i].z = 0.99998999f;
    }
    float width = right - left;
    float du = uRight - uLeft;
    float t = (left < clipX) ? (right - clipX) / width : 1.0f;
    float x0 = right - t * width;
    float u0 = uRight - t * du;
    verts[0].x = x0;
    verts[0].y = bottom;
    verts[0].u = u0;
    verts[0].v = vBottom;
    verts[1].x = x0;
    verts[1].y = top;
    verts[1].u = u0;
    verts[1].v = vTop;
    verts[2].x = right;
    verts[2].y = bottom;
    verts[2].u = uRight;
    verts[2].v = vBottom;
    verts[3].x = right;
    verts[3].y = bottom;
    verts[3].u = uRight;
    verts[3].v = vBottom;
    verts[4].x = x0;
    verts[4].y = top;
    verts[4].u = u0;
    verts[4].v = vTop;
    verts[5].x = right;
    verts[5].y = top;
    verts[5].u = uRight;
    verts[5].v = vTop;
}

void __stdcall BuildQuadU2(float left, float right, float top, float bottom, float uLeft, float uRight, float vTop,
                           float vBottom, D3D_TLVERTEX *verts, float clipX)
{
    memset(verts, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        verts[i].color = 0x00FFFFFF;
        verts[i].color2 = 0xFF000000;
        verts[i].rhw = 0.5f;
        verts[i].z = 0.99998999f;
    }
    float width = left - right;
    float du = uRight - uLeft;
    float t = (left > clipX) ? (clipX - right) / width : 1.0f;
    float x0 = t * width + right;
    float u0 = uRight - t * du;
    verts[0].x = x0;
    verts[0].y = bottom;
    verts[0].u = u0;
    verts[0].v = vBottom;
    verts[1].x = x0;
    verts[1].y = top;
    verts[1].u = u0;
    verts[1].v = vTop;
    verts[2].x = right;
    verts[2].y = bottom;
    verts[2].u = uRight;
    verts[2].v = vBottom;
    verts[3].x = right;
    verts[3].y = bottom;
    verts[3].u = uRight;
    verts[3].v = vBottom;
    verts[4].x = x0;
    verts[4].y = top;
    verts[4].u = u0;
    verts[4].v = vTop;
    verts[5].x = right;
    verts[5].y = top;
    verts[5].u = uRight;
    verts[5].v = vTop;
}

void __stdcall BuildQuadRot(float left, float right, float top, float bottom, float uLeft, float uRight, float vTop,
                            float vBottom, D3D_TLVERTEX *verts, int clipY)
{
    memset(verts, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        verts[i].color = 0x00FFFFFF;
        verts[i].color2 = 0xFF000000;
        verts[i].rhw = 0.5f;
        verts[i].z = 0.99998999f;
    }
    float height = top - bottom;
    float dv = vTop - vBottom;
    float t = (top > (float)clipY) ? ((float)clipY - bottom) / height : 1.0f;
    float y0 = t * height + bottom;
    float clippedV = t * dv + vBottom;
    verts[0].x = left;
    verts[0].y = bottom;
    verts[0].u = uLeft;
    verts[0].v = vBottom;
    verts[1].x = left;
    verts[1].y = y0;
    verts[1].u = uLeft;
    verts[1].v = clippedV;
    verts[2].x = right;
    verts[2].y = bottom;
    verts[2].u = uRight;
    verts[2].v = vBottom;
    verts[3].x = right;
    verts[3].y = bottom;
    verts[3].u = uRight;
    verts[3].v = vBottom;
    verts[4].x = left;
    verts[4].y = y0;
    verts[4].u = uLeft;
    verts[4].v = clippedV;
    verts[5].x = right;
    verts[5].y = y0;
    verts[5].u = uRight;
    verts[5].v = clippedV;
}

void __stdcall BuildRotatedQuad(float originX, float width, float height, float originY, float offsetX, float offsetY,
                                float cosAngle, float sinAngle, D3D_TLVERTEX *verts)
{
    float halfWidth = width * 0.5f;
    memset(verts, 0, 0xC0);
    float xs[4];
    xs[0] = originX - halfWidth;
    xs[1] = width - halfWidth;
    xs[2] = width - halfWidth;
    xs[3] = originX - halfWidth;
    float halfHeight = height * 0.5f;
    float ys[4];
    ys[0] = originY - halfHeight;
    ys[1] = originY - halfHeight;
    ys[2] = height - halfHeight;
    ys[3] = height - halfHeight;
    float us[4];
    us[0] = 0.0f;
    us[1] = 1.0f;
    us[2] = 1.0f;
    us[3] = 0.0f;
    float vs[4];
    vs[0] = 0.0f;
    vs[1] = 0.0f;
    vs[2] = 1.0f;
    vs[3] = 1.0f;
    for (int i = 0; i < 4; ++i)
    {
        verts[i].color = 0x00FFFFFF;
        verts[i].color2 = 0xFF000000;
        verts[i].rhw = 0.5f;
        verts[i].z = 0.99998999f;
        verts[i].x = xs[i];
        verts[i].y = ys[i];
        verts[i].u = us[i];
        verts[i].v = vs[i];
        float ny = offsetY + cosAngle * verts[i].y - sinAngle * verts[i].x;
        verts[i].x = offsetX + cosAngle * verts[i].x + sinAngle * verts[i].y;
        verts[i].y = ny;
    }
    memcpy(&verts[4], &verts[0], 0x20);
}

int NAVIGATOR::UpdateCompassUV(int id, void *, float scale)
{
    SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)id);
    if (!e)
        return 0;
    float offsetU = e->m_matrix[12] / m_map.m_worldToMapScale * 0.00390625f;
    float offsetV = e->m_matrix[14] / m_map.m_worldToMapScale * 0.00390625f;
    double ang = (double)e->m_value[4] + 3.141592653589793;
    float cosScaled = (float)(cos(ang) * scale);
    float sinScaled = (float)(sin(ang) * scale);
    for (int i = 0; i < 84; ++i)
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
    SHIP_API *e = (SHIP_API *)m_api->GetEntity((dword)id);
    if (!e)
        return 0;
    double ang = (double)e->m_value[4] + 3.141592653589793;
    float cosAngle = (float)cos(ang);
    float sinAngle = (float)sin(ang);
    for (int i = 0; i < 84; ++i)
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
            case 1:
                strcpy(pendingText, m_world.m_musicNames[musicIndex]);
                break;
            case 2:
                strcpy(pendingText, g_musicModeWinText);
                break;
            case 3:
                strcpy(pendingText, g_musicModeDieText);
                break;
            default:
                break;
        }
        m_soundService->GetMusicProgress((dword)currentText);
        result = _strcmpi(currentText, pendingText);
        if (result)
        {
            bool send = true;
            if (mode == 1)
            {
                for (int musicSlot = 0; musicSlot < 4; ++musicSlot)
                {
                    result = _strcmpi(currentText, m_world.m_musicNames[musicSlot]);
                    if (!result)
                    {
                        send = false;
                        break;
                    }
                }
            }
            if (send)
            {
                m_dispatch->Send_Message(517, 5, 0, g_pendingMusicEventFormat, strlen(pendingText) + 1, pendingText, 0,
                                         0);
                result = (int)m_dispatch->Send_Message(517, 5, 0, g_statusMusicEventFormat,
                                                       strlen(m_world.m_statusText) + 1, m_world.m_statusText, 9, 0);
            }
        }
    }
    return result;
}

#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

const char * __stdcall NavParseInt(int * out, const char * text)
{
    if (!text)
    {
        *out = 0;
        return 0;
    }
    char buffer[256];
    buffer[0] = text[0];
    if (buffer[0] == ' ')
    {
        buffer[0] = 0;
        *out = atoi(buffer);
        return text + 1;
    }
    int i = 0;
    const char * p = text;
    for (;;)
    {
        if (!*p)
        {
            buffer[i] = 0;
            *out = atoi(buffer);
            return 0;
        }
        ++i;
        ++p;
        if (i > 64)
            break;
        buffer[i] = *p;
        if (*p == ' ')
        {
            buffer[i] = 0;
            *out = atoi(buffer);
            return text + i + 1;
        }
    }
    *out = 0;
    return 0;
}

const char * __stdcall NavParseFloat(float * out, const char * text)
{
    if (!text)
    {
        *out = 0.0f;
        return 0;
    }
    char buffer[256];
    buffer[0] = text[0];
    if (buffer[0] == ' ')
    {
        buffer[0] = 0;
        *out = (float)atof(buffer);
        return text + 1;
    }
    int i = 0;
    const char * p = text;
    for (;;)
    {
        if (!*p)
        {
            buffer[i] = 0;
            *out = (float)atof(buffer);
            return 0;
        }
        ++i;
        ++p;
        if (i > 64)
            break;
        buffer[i] = *p;
        if (*p == ' ')
        {
            buffer[i] = 0;
            *out = (float)atof(buffer);
            return text + i + 1;
        }
    }
    *out = 0.0f;
    return 0;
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

void __stdcall BuildQuad(float a1, float a2, float a3, float a4,
                        NAV_VERTEX * v)
{
    memset(v, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        v[i].color = 0x00FFFFFF;
        v[i].color2 = 0xFF000000;
        v[i].rhw = 0.5f;
        v[i].z = 0.99998999f;
    }
    v[0].x = a1;
    v[0].y = a4;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].x = a1;
    v[1].y = a3;
    v[1].u = 0.0f;
    v[1].v = 1.0f;
    v[2].x = a2;
    v[2].y = a4;
    v[2].u = 1.0f;
    v[2].v = 0.0f;
    v[3].x = a2;
    v[3].y = a4;
    v[3].u = 1.0f;
    v[3].v = 0.0f;
    v[4].x = a1;
    v[4].y = a3;
    v[4].u = 0.0f;
    v[4].v = 1.0f;
    v[5].x = a2;
    v[5].y = a3;
    v[5].u = 1.0f;
    v[5].v = 1.0f;
}

void __stdcall BuildQuadColor(float a1, float a2, float a3, float a4,
                             float a5, float a6, float a7, float a8,
                             NAV_VERTEX * v)
{
    memset(v, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        v[i].color = 0x00FFFFFF;
        v[i].color2 = 0xFF000000;
        v[i].rhw = 0.5f;
        v[i].z = 0.99998999f;
    }
    v[0].x = a1;
    v[0].y = a4;
    v[0].u = a5;
    v[0].v = a8;
    v[1].x = a1;
    v[1].y = a3;
    v[1].u = a5;
    v[1].v = a7;
    v[2].x = a2;
    v[2].y = a4;
    v[2].u = a6;
    v[2].v = a8;
    v[3].x = a2;
    v[3].y = a4;
    v[3].u = a6;
    v[3].v = a8;
    v[4].x = a1;
    v[4].y = a3;
    v[4].u = a5;
    v[4].v = a7;
    v[5].x = a2;
    v[5].y = a3;
    v[5].u = a6;
    v[5].v = a7;
}

void __stdcall BuildQuadU(float a1, float a2, float a3, float a4,
                          float a5, float a6, float a7, float a8,
                          NAV_VERTEX * v, float a10)
{
    memset(v, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        v[i].color = 0x00FFFFFF;
        v[i].color2 = 0xFF000000;
        v[i].rhw = 0.5f;
        v[i].z = 0.99998999f;
    }
    float width = a2 - a1;
    float du = a6 - a5;
    float t = (a1 < a10) ? (a2 - a10) / width : 1.0f;
    float x0 = a2 - t * width;
    float u0 = a6 - t * du;
    v[0].x = x0;
    v[0].y = a4;
    v[0].u = u0;
    v[0].v = a8;
    v[1].x = x0;
    v[1].y = a3;
    v[1].u = u0;
    v[1].v = a7;
    v[2].x = a2;
    v[2].y = a4;
    v[2].u = a6;
    v[2].v = a8;
    v[3].x = a2;
    v[3].y = a4;
    v[3].u = a6;
    v[3].v = a8;
    v[4].x = x0;
    v[4].y = a3;
    v[4].u = u0;
    v[4].v = a7;
    v[5].x = a2;
    v[5].y = a3;
    v[5].u = a6;
    v[5].v = a7;
}

void __stdcall BuildQuadU2(float a1, float a2, float a3, float a4,
                           float a5, float a6, float a7, float a8,
                           NAV_VERTEX * v, float a10)
{
    memset(v, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        v[i].color = 0x00FFFFFF;
        v[i].color2 = 0xFF000000;
        v[i].rhw = 0.5f;
        v[i].z = 0.99998999f;
    }
    float width = a1 - a2;
    float du = a6 - a5;
    float t = (a1 > a10) ? (a10 - a2) / width : 1.0f;
    float x0 = t * width + a2;
    float u0 = a6 - t * du;
    v[0].x = x0;
    v[0].y = a4;
    v[0].u = u0;
    v[0].v = a8;
    v[1].x = x0;
    v[1].y = a3;
    v[1].u = u0;
    v[1].v = a7;
    v[2].x = a2;
    v[2].y = a4;
    v[2].u = a6;
    v[2].v = a8;
    v[3].x = a2;
    v[3].y = a4;
    v[3].u = a6;
    v[3].v = a8;
    v[4].x = x0;
    v[4].y = a3;
    v[4].u = u0;
    v[4].v = a7;
    v[5].x = a2;
    v[5].y = a3;
    v[5].u = a6;
    v[5].v = a7;
}

void __stdcall BuildQuadRot(float a1, float a2, float a3, float a4,
                            float a5, float a6, float a7, float a8,
                            NAV_VERTEX * v, int a10)
{
    memset(v, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        v[i].color = 0x00FFFFFF;
        v[i].color2 = 0xFF000000;
        v[i].rhw = 0.5f;
        v[i].z = 0.99998999f;
    }
    float height = a3 - a4;
    float dv = a7 - a8;
    float t = (a3 > (float)a10) ? ((float)a10 - a4) / height : 1.0f;
    float y0 = t * height + a4;
    float v0 = t * dv + a8;
    v[0].x = a1;
    v[0].y = a4;
    v[0].u = a5;
    v[0].v = a8;
    v[1].x = a1;
    v[1].y = y0;
    v[1].u = a5;
    v[1].v = v0;
    v[2].x = a2;
    v[2].y = a4;
    v[2].u = a6;
    v[2].v = a8;
    v[3].x = a2;
    v[3].y = a4;
    v[3].u = a6;
    v[3].v = a8;
    v[4].x = a1;
    v[4].y = y0;
    v[4].u = a5;
    v[4].v = v0;
    v[5].x = a2;
    v[5].y = y0;
    v[5].u = a6;
    v[5].v = v0;
}

void __stdcall BuildRotatedQuad(float a1, float a2, float a3, float a4,
                                float a5, float a6, float a7, float a8,
                                NAV_VERTEX * v)
{
    float halfWidth = a2 * 0.5f;
    memset(v, 0, 0xC0);
    float xs[4];
    xs[0] = a1 - halfWidth;
    xs[1] = a2 - halfWidth;
    xs[2] = a2 - halfWidth;
    xs[3] = a1 - halfWidth;
    float halfHeight = a3 * 0.5f;
    float ys[4];
    ys[0] = a4 - halfHeight;
    ys[1] = a4 - halfHeight;
    ys[2] = a3 - halfHeight;
    ys[3] = a3 - halfHeight;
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
        v[i].color = 0x00FFFFFF;
        v[i].color2 = 0xFF000000;
        v[i].rhw = 0.5f;
        v[i].z = 0.99998999f;
        v[i].x = xs[i];
        v[i].y = ys[i];
        v[i].u = us[i];
        v[i].v = vs[i];
        float ny = a6 + a7 * v[i].y - a8 * v[i].x;
        v[i].x = a5 + a7 * v[i].x + a8 * v[i].y;
        v[i].y = ny;
    }
    memcpy(&v[4], &v[0], 0x20);
}

int NAVIGATOR::UpdateCompassUV(int id, void *, float scale)
{
    NAV_ENTITY_OBJ * e = m_api->a40((dword)id);
    if (!e)
        return 0;
    float v7 = e->m_screenX / m_map.m_worldToMapScale * 0.00390625f;
    float v8 = e->m_screenZ / m_map.m_worldToMapScale * 0.00390625f;
    double ang = (double)e->m_angle + 3.141592653589793;
    float v17 = (float)(cos(ang) * scale);
    float v11 = (float)(sin(ang) * scale);
    for (int i = 0; i < 84; ++i)
    {
        float v12 = m_map.m_compassSrc[i].u - 0.5f;
        float v13 = -v12;
        float v14 = m_map.m_compassSrc[i].v - 0.5f;
        m_map.m_compassA[i].u = v14 * v11 + v13 * v17 + v7 + 0.5f;
        m_map.m_compassA[i].v = v13 * v11 - v14 * v17 + 0.5f - v8;
        m_map.m_compassB[i].u = v14 * v11 + v13 * v17 + 0.5f;
        m_map.m_compassB[i].v = v13 * v11 - v14 * v17 + 0.5f;
    }
    return 1;
}

int NAVIGATOR::RotateCompassUV(int id, void *)
{
    NAV_ENTITY_OBJ * e = m_api->a40((dword)id);
    if (!e)
        return 0;
    double ang = (double)e->m_angle + 3.141592653589793;
    float c = (float)cos(ang);
    float s = (float)sin(ang);
    for (int i = 0; i < 84; ++i)
    {
        float v9 = m_map.m_compassSrc[i].u - 0.5f;
        float v10 = -v9;
        float v11 = m_map.m_compassSrc[i].v - 0.5f;
        m_map.m_compassB[i].u = v11 * s + v10 * c + 0.5f;
        m_map.m_compassB[i].v = v10 * s - v11 * c + 0.5f;
    }
    return 1;
}

int NAVIGATOR::UpdateModeText(int a2, int a3)
{
    int result = m_service3->s10();
    if (result)
    {
        char String2[256];
        char String1[256];
        switch (a2)
        {
        case 1:
            strcpy(String2, m_world.m_musicNames[a3]);
            break;
        case 2:
            strcpy(String2, aWin);
            break;
        case 3:
            strcpy(String2, aDie);
            break;
        default:
            break;
        }
        m_service3->s07(String1);
        result = _strcmpi(String1, String2);
        if (result)
        {
            bool send = true;
            if (a2 == 1)
            {
                for (int v6 = 0; v6 < 4; ++v6)
                {
                    result = _strcmpi(String1, m_world.m_musicNames[v6]);
                    if (!result)
                    {
                        send = false;
                        break;
                    }
                }
            }
            if (send)
            {
                m_dispatch->a46( 517, 5, 0, aSll_1,
                                          strlen(String2) + 1, String2, 0, 0);
                result = m_dispatch->a46( 517, 5, 0, aSll_2,
                                          strlen(m_world.m_statusText) + 1,
                                          m_world.m_statusText, 9, 0);
            }
        }
    }
    return result;
}

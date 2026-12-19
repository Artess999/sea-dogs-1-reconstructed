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
    int bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static void InitQuadVertices(NAV_VERTEX * v)
{
    for (int i = 0; i < 6; ++i)
    {
        v[i].color = 0x00FFFFFF;
        v[i].color2 = 0xFF000000;
        v[i].unk_0C = 0x3F000000;
        v[i].unk_08 = 0x3F7FFF58;
    }
}

int __stdcall BuildQuad(float a1, float a2, float a3, float a4, NAV_VERTEX * v)
{
    memset(v, 0, 0xC0);
    InitQuadVertices(v);
    v[2].x = a2;
    v[2].y = a4;
    v[0].y = a4;
    v[3].x = a2;
    v[3].y = a4;
    v[0].x = a1;
    v[0].u = 0.0f;
    v[0].v = 0.0f;
    v[1].x = a1;
    v[1].u = 0.0f;
    v[2].v = 0.0f;
    v[3].v = 0.0f;
    v[4].u = 0.0f;
    v[4].x = a1;
    v[1].y = a3;
    v[5].x = a2;
    v[1].v = 1.0f;
    v[2].u = 1.0f;
    v[3].u = 1.0f;
    v[4].v = 1.0f;
    v[5].y = a3;
    v[5].u = 1.0f;
    v[5].v = 1.0f;
    return 0x3F800000;
}

int __stdcall BuildQuadColor(float a1, float a2, float a3, float a4,
                             float a5, float a6, float a7, float a8,
                             NAV_VERTEX * v)
{
    memset(v, 0, 0xC0);
    InitQuadVertices(v);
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
    return NavFloatBits(a6);
}

int __stdcall BuildQuadU(float a1, float a2, float a3, float a4,
                         float a5, float a6, float a7, float a8,
                         NAV_VERTEX * v, float a10)
{
    memset(v, 0, 0xC0);
    InitQuadVertices(v);
    double v12 = (double)a2 - a1;
    double v13;
    if (a1 >= (double)a10)
        v13 = 1.0;
    else
        v13 = ((double)a2 - a10) / v12;
    v[0].y = a4;
    float v16 = (float)((double)a2 - v13 * v12);
    v[0].x = v16;
    v[0].v = a8;
    v[1].x = v16;
    v[1].y = a3;
    v[1].v = a7;
    v[2].x = a2;
    v[2].y = a4;
    v[2].u = a6;
    v[2].v = a8;
    v[3].x = a2;
    v[3].y = a4;
    v[3].u = a6;
    v[3].v = a8;
    v[4].x = v16;
    v[4].y = a3;
    v[4].v = a7;
    double v14 = (double)a6 - v13 * ((double)a6 - a5);
    v[0].u = (float)v14;
    v[1].u = (float)v14;
    v[4].u = (float)v14;
    v[5].x = a2;
    v[5].y = a3;
    v[5].u = a6;
    v[5].v = a7;
    return NavFloatBits(a7);
}

int __stdcall BuildQuadU2(float a1, float a2, float a3, float a4,
                          float a5, float a6, float a7, float a8,
                          NAV_VERTEX * v, float a10)
{
    memset(v, 0, 0xC0);
    InitQuadVertices(v);
    double v12 = (double)a1 - a2;
    double v13;
    if (a1 <= (double)a10)
        v13 = 1.0;
    else
        v13 = ((double)a10 - a2) / v12;
    v[0].y = a4;
    float v16 = (float)(v13 * v12 + a2);
    v[0].x = v16;
    v[0].v = a8;
    v[1].x = v16;
    v[1].y = a3;
    v[1].v = a7;
    v[2].x = a2;
    v[2].y = a4;
    v[2].u = a6;
    v[2].v = a8;
    v[3].x = a2;
    v[3].y = a4;
    v[3].u = a6;
    v[3].v = a8;
    v[4].x = v16;
    v[4].y = a3;
    v[4].v = a7;
    double v14 = (double)a6 - v13 * ((double)a6 - a5);
    v[0].u = (float)v14;
    v[1].u = (float)v14;
    v[4].u = (float)v14;
    v[5].x = a2;
    v[5].y = a3;
    v[5].u = a6;
    v[5].v = a7;
    return NavFloatBits(a7);
}

int __stdcall BuildQuadRot(float a1, float a2, float a3, float a4,
                           float a5, float a6, float a7, float a8,
                           NAV_VERTEX * v, int a10)
{
    memset(v, 0, 0xC0);
    InitQuadVertices(v);
    double v13 = (double)a3 - a4;
    double v14 = (double)a10;
    double v15;
    if (a3 <= (double)a10)
        v15 = 1.0;
    else
        v15 = (v14 - a4) / v13;
    v[0].x = a1;
    v[0].y = a4;
    v[0].u = a5;
    v[0].v = a8;
    v[1].x = a1;
    float v18 = (float)(v15 * v13 + a4);
    v[1].u = a5;
    v[1].y = v18;
    v[2].y = a4;
    v[2].x = a2;
    v[2].v = a8;
    v[2].u = a6;
    v[3].y = a4;
    v[3].x = a2;
    v[3].v = a8;
    v[3].u = a6;
    v[4].y = v18;
    v[4].x = a1;
    v[5].x = a2;
    v[4].u = a5;
    v[5].u = a6;
    v[5].y = v18;
    double v17 = v15 * ((double)a7 - a8) + a8;
    v[1].v = (float)v17;
    v[4].v = (float)v17;
    v[5].v = (float)v17;
    return NavFloatBits(a6);
}

float * __stdcall BuildRotatedQuad(float a1, float a2, float a3, float a4,
                                   float a5, float a6, float a7, float a8,
                                   NAV_VERTEX * v)
{
    float v17 = a2 * 0.5f;
    memset(v, 0, 0xC0);
    float xs[4];
    xs[0] = a1 - v17;
    xs[1] = a2 - v17;
    xs[2] = a2 - v17;
    xs[3] = a1 - v17;
    float v10 = a3 * 0.5f;
    float ys[4];
    ys[0] = a4 - v10;
    ys[1] = ys[0];
    ys[2] = a3 - v10;
    ys[3] = a3 - v10;
    float us[4];
    us[0] = 0.0f;
    us[1] = 0.0f;
    us[2] = 1.0f;
    us[3] = 1.0f;
    float vs[4];
    vs[0] = 0.0f;
    vs[1] = 0.0f;
    vs[2] = 1.0f;
    vs[3] = 1.0f;
    for (int i = 0; i < 4; ++i)
    {
        NAV_VERTEX * p = &v[i];
        p->x = xs[i];
        p->y = ys[i];
        p->unk_08 = 0x3F7FFF58;
        p->unk_0C = 0x3F000000;
        p->color = 0x00FFFFFF;
        p->color2 = 0xFF000000;
        p->u = us[i];
        p->v = vs[i];
        float nx = (float)(a7 * (double)p->y + a8 * (double)p->x);
        float ny = (float)(a7 * (double)p->y - a8 * (double)p->x);
        p->x = a5 + nx;
        p->y = a6 + ny;
    }
    memcpy(&v[4], &v[0], 0x20);
    return &v[4].y;
}

int NAVIGATOR::UpdateCompassUV(int id, void *, float scale)
{
    NAV_ENTITY_OBJ * e = m_api->a40((dword)id);
    if (!e)
        return 0;
    double v7 = (double)e->m_x / m_map.m_o7312C * 0.00390625;
    double v8 = (double)e->m_y / m_map.m_o7312C * 0.00390625;
    double ang = (double)e->m_150 + 3.141592653589793;
    double v17 = cos(ang) * scale;
    double v11 = sin(ang) * scale;
    for (int i = 0; i < 84; ++i)
    {
        double v12 = (double)m_map.m_compassSrc[i].u - 0.5;
        double v13 = -v12;
        double v14 = (double)m_map.m_compassSrc[i].v - 0.5;
        double v15 = v14 * v11 + v13 * v17;
        double v16 = v13 * v11 - v14 * v17;
        m_map.m_compassA[i].u = (float)(v15 + v7 + 0.5);
        m_map.m_compassA[i].v = (float)(v16 + 0.5 - v8);
        m_map.m_compassB[i].u = (float)(v15 + 0.5);
        m_map.m_compassB[i].v = (float)(v16 + 0.5);
    }
    return 1;
}

int NAVIGATOR::RotateCompassUV(int id, void *)
{
    NAV_ENTITY_OBJ * e = m_api->a40((dword)id);
    if (!e)
        return 0;
    double ang = (double)e->m_150 + 3.141592653589793;
    double c = cos(ang);
    double s = sin(ang);
    for (int i = 0; i < 84; ++i)
    {
        double v9 = (double)m_map.m_compassSrc[i].u - 0.5;
        double v10 = -v9;
        double v11 = (double)m_map.m_compassSrc[i].v - 0.5;
        m_map.m_compassB[i].u = (float)(v11 * s + v10 * c + 0.5);
        m_map.m_compassB[i].v = (float)(v10 * s - v11 * c + 0.5);
    }
    return 1;
}

int NAVIGATOR::UpdateModeText(int a2, int a3)
{
    int result = m_service3->s10();
    if (!result)
        return result;
    const char * v5 = 0;
    char String2[256];
    char String1[256];
    switch (a2)
    {
    case 1:
        v5 = m_world.m_o55DB0[a3];
        break;
    case 2:
        v5 = aWin;
        break;
    case 3:
        v5 = aDie;
        break;
    default:
        break;
    }
    if (v5)
        strcpy(String2, v5);
    m_service3->s07(String1);
    result = _strcmpi(String1, String2);
    if (result)
    {
        bool send = true;
        if (a2 == 1)
        {
            int v6 = 0;
            while (v6 < 4)
            {
                result = _strcmpi(String1, m_world.m_o55DB0[v6]);
                if (!result)
                {
                    send = false;
                    break;
                }
                ++v6;
            }
        }
        if (send)
        {
            m_dispatch->a46( 517, 5, 0, aSll_1,
                                      strlen(String2) + 1, String2, 0);
            return m_dispatch->a46( 517, 5, 0, aSll_2,
                                             strlen(m_world.m_o55CB0) + 1,
                                             m_world.m_o55CB0, 9);
        }
    }
    return result;
}

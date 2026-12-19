#include <windows.h>
#include <math.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

int __stdcall BuildQuad(float a1, float a2, float a3, float a4, NAV_VERTEX * v)
{
    memset(v, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        v[i].unk_08 = 0x3F7FFF58;
        v[i].unk_0C = 0x3F000000;
        v[i].color = 0x00FFFFFF;
        v[i].color2 = 0xFF000000;
    }
    v[0].x = a1; v[0].y = a4;
    v[1].x = a1; v[1].y = a3;
    v[2].x = a2; v[2].y = a4;
    v[3].x = a2; v[3].y = a4;
    v[4].x = a1; v[4].y = a3;
    v[5].x = a2; v[5].y = a3;
    v[0].u = 0.0f; v[0].v = 0.0f;
    v[1].u = 0.0f; v[1].v = 1.0f;
    v[2].u = 1.0f; v[2].v = 0.0f;
    v[3].u = 1.0f; v[3].v = 0.0f;
    v[4].u = 0.0f; v[4].v = 1.0f;
    v[5].u = 1.0f; v[5].v = 1.0f;
    return 0x3F800000;
}

int __stdcall BuildQuadColor(float a1, float a2, float a3, float a4,
                             float a5, float a6, float a7, float a8,
                             NAV_VERTEX * v)
{
    memset(v, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        v[i].unk_08 = 0x3F7FFF58;
        v[i].unk_0C = 0x3F000000;
        v[i].color = 0x00FFFFFF;
        v[i].color2 = 0xFF000000;
    }
    v[0].x = a1; v[0].y = a4; v[0].u = a5; v[0].v = a8;
    v[1].x = a1; v[1].y = a3; v[1].u = a5; v[1].v = a7;
    v[2].x = a2; v[2].y = a4; v[2].u = a6; v[2].v = a8;
    v[3].x = a2; v[3].y = a4; v[3].u = a6; v[3].v = a8;
    v[4].x = a1; v[4].y = a3; v[4].u = a5; v[4].v = a7;
    v[5].x = a2; v[5].y = a3; v[5].u = a6; v[5].v = a7;
    return 0;
}

int __stdcall BuildQuadU(float a1, float a2, float a3, float a4,
                         float a5, float a6, float a7, float a8,
                         NAV_VERTEX * v, float a10)
{
    memset(v, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        v[i].unk_08 = 0x3F7FFF58;
        v[i].unk_0C = 0x3F000000;
        v[i].color = 0x00FFFFFF;
        v[i].color2 = 0xFF000000;
    }
    double v12 = (double)a2 - a1;
    double v13;
    if (a1 >= (double)a10)
        v13 = 1.0;
    else
        v13 = ((double)a2 - a10) / v12;
    float v16 = (float)((double)a2 - v13 * v12);
    v[0].x = v16; v[0].y = a4; v[0].u = a5; v[0].v = a8;
    v[1].x = v16; v[1].y = a3; v[1].u = a5; v[1].v = a7;
    v[2].x = a2; v[2].y = a4; v[2].u = a6; v[2].v = a8;
    v[3].x = a2; v[3].y = a4; v[3].u = a6; v[3].v = a8;
    v[4].x = v16; v[4].y = a3; v[4].u = a5; v[4].v = a7;
    v[5].x = a2; v[5].y = a3; v[5].u = a6; v[5].v = a7;
    float v14 = (float)((double)a6 - v13 * ((double)a6 - a5));
    v[0].u = v14; v[0].v = a8;
    v[1].u = v14; v[1].v = a7;
    v[2].u = a6; v[2].v = a8;
    v[3].u = a6; v[3].v = a8;
    v[4].u = v14; v[4].v = a7;
    v[5].u = a6; v[5].v = a7;
    return (int)a6;
}

int __stdcall BuildQuadU2(float a1, float a2, float a3, float a4,
                          float a5, float a6, float a7, float a8,
                          NAV_VERTEX * v, float a10)
{
    memset(v, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        v[i].unk_08 = 0x3F7FFF58;
        v[i].unk_0C = 0x3F000000;
        v[i].color = 0x00FFFFFF;
        v[i].color2 = 0xFF000000;
    }
    double v12 = (double)a1 - a2;
    double v13;
    if (a1 <= (double)a10)
        v13 = 1.0;
    else
        v13 = ((double)a10 - a2) / v12;
    float v16 = (float)(v13 * v12 + a2);
    v[0].x = v16; v[0].y = a4;
    v[1].x = v16; v[1].y = a3;
    v[2].x = a2; v[2].y = a4;
    v[3].x = a2; v[3].y = a4;
    v[4].x = v16; v[4].y = a3;
    v[5].x = a2; v[5].y = a3;
    v[0].u = a5; v[0].v = a8;
    v[1].u = a5; v[1].v = a7;
    v[2].u = a6; v[2].v = a8;
    v[3].u = a6; v[3].v = a8;
    v[4].u = a5; v[4].v = a7;
    v[5].u = a6; v[5].v = a7;
    float v14 = (float)((double)a6 - v13 * ((double)a6 - a5));
    v[0].u = v14; v[0].v = a8;
    v[1].u = v14; v[1].v = a7;
    v[2].u = a6; v[2].v = a8;
    v[3].u = a6; v[3].v = a8;
    v[4].u = v14; v[4].v = a7;
    v[5].u = a6; v[5].v = a7;
    return (int)a6;
}

int __stdcall BuildQuadRot(float a1, float a2, float a3, float a4,
                           float a5, float a6, float a7, float a8,
                           NAV_VERTEX * v, float a10)
{
    memset(v, 0, 0xC0);
    for (int i = 0; i < 6; ++i)
    {
        v[i].unk_08 = 0x3F7FFF58;
        v[i].unk_0C = 0x3F000000;
        v[i].color = 0x00FFFFFF;
        v[i].color2 = 0xFF000000;
    }
    double v13 = (double)a3 - a4;
    double v15;
    if (a3 <= (double)a10)
        v15 = 1.0;
    else
        v15 = ((double)a10 - a4) / v13;
    float v18 = (float)(v15 * v13 + a4);
    v[0].x = a1; v[0].y = a4; v[0].u = a5; v[0].v = a8;
    v[1].x = a1; v[1].y = v18; v[1].u = a5; v[2].v = a8;
    v[2].x = a2; v[2].y = a4; v[2].u = a6; v[2].v = a8;
    v[3].x = a2; v[3].y = a4; v[3].u = a6; v[3].v = a8;
    v[4].x = a1; v[4].y = v18; v[4].u = a5; v[4].v = a8;
    v[5].x = a2; v[5].y = v18; v[5].u = a6; v[5].v = a8;
    float v17 = (float)(v15 * ((double)a7 - a8) + a8);
    v[1].v = v17;
    v[4].v = v17;
    v[5].v = v17;
    return (int)a6;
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
    float v19 = a4 - a3 * 0.5f;
    float ys[4];
    ys[0] = v19;
    ys[1] = v19;
    ys[2] = a3 - a3 * 0.5f;
    ys[3] = a3 - a3 * 0.5f;
    float us[4];
    us[0] = 0.0f; us[1] = 1.0f; us[2] = 1.0f; us[3] = 0.0f;
    float vs[4];
    vs[0] = 0.0f; vs[1] = 0.0f; vs[2] = 1.0f; vs[3] = 1.0f;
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
        float nx = a7 * p->y + a8 * p->x + a5;
        float ny = a7 * p->y - a8 * p->x + a6;
        p->x = nx;
        p->y = ny;
    }
    v[4] = v[0];
    return (float *)v;
}

int NAVIGATOR::UpdateCompassUV(int id, int unused, float scale)
{
    (void)unused;
    void *e = m_api->a40((dword)id);
    if (!e)
        return (int)e;
    float *ship = (float *)e;
    float v7 = ship[0xB4 / 4] / m_map.m_o7312C * 0.00390625f;
    float v8 = ship[0xBC / 4] / m_map.m_o7312C * 0.00390625f;
    double ang = ship[0x150 / 4] + 3.141592653589793;
    float v17 = (float)(cos(ang) * scale);
    float v11 = (float)(sin(ang) * scale);
    for (int i = 0; i < 84; ++i)
    {
        float u = m_map.m_compassSrc[i].u - 0.5f;
        float v = m_map.m_compassSrc[i].v - 0.5f;
        float nx = (float)((double)v * v11 + (double)(-u) * v17);
        float ny = (float)((double)(-u) * v11 - (double)v * v17);
        m_map.m_compassA[i].u = (float)((double)nx + v7 + 0.5);
        m_map.m_compassA[i].v = (float)((double)ny + 0.5 - v8);
        m_map.m_compassB[i].u = nx + 0.5f;
        m_map.m_compassB[i].v = ny + 0.5f;
    }
    return 1;
}

int NAVIGATOR::RotateCompassUV(int id, int unused)
{
    (void)unused;
    void *e = m_api->a40((dword)id);
    if (!e)
        return (int)e;
    float *ship = (float *)e;
    double ang = ship[0x150 / 4] + 3.141592653589793;
    float c = (float)cos(ang);
    float s = (float)sin(ang);
    for (int i = 0; i < 84; ++i)
    {
        float u = m_map.m_compassSrc[i].u - 0.5f;
        float v = m_map.m_compassSrc[i].v - 0.5f;
        float nu = (float)((double)v * s + (double)(-u) * c + 0.5);
        float nv = (float)((double)(-u) * s - (double)v * c + 0.5);
        m_map.m_compassB[i].u = nu;
        m_map.m_compassB[i].v = nv;
    }
    return 1;
}

int NAVIGATOR::UpdateModeText(int a2, int a3)
{
    int result = m_service3->s10();
    if (!result)
        return result;
    const char * v5;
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
        goto LABEL9;
    }
    strcpy(String2, v5);
LABEL9:
    m_service3->s07(String1);
    result = _strcmpi(String1, String2);
    if (result)
    {
        if (a2 == 1)
        {
            int v6 = 0;
            const char * v7 = m_world.m_o55DB0[0];
            while (1)
            {
                result = _strcmpi(String1, v7);
                if (!result)
                    break;
                ++v6;
                v7 += 64;
                if (v6 >= 4)
                    goto LABEL14;
            }
        }
        else
        {
LABEL14:
            VAPI_EVENT_OF(m_dispatch)(m_dispatch, 517, 5, 0, aSll_1,
                                      strlen(String2) + 1, String2, 0);
            return VAPI_EVENT_OF(m_dispatch)(m_dispatch, 517, 5, 0, aSll_2,
                                             strlen(m_world.m_o55CB0) + 1,
                                             m_world.m_o55CB0, 9);
        }
    }
    return result;
}

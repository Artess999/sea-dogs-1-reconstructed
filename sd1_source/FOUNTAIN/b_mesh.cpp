#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "FOUNTAIN.h"

// FOUNTAIN.dll: module-global geometry, texture groups and draw submission
// (one translation unit).

FOUNTAIN_TEXGROUP g_tex1[3] =
{
    { 1, { 0, 0, 0 }, 16, { "vsplesk.tf", 0, 0, 0 }, { 0xFFFFFFFF, 0, 0, 0 } },
    { 1, { 0, 0, 0 }, 16, { "vsplesk_1.tf", 0, 0, 0 }, { 0xFFFFFFFF, 0, 0, 0 } },
    { 1, { 0, 0, 0 }, 16, { "vsplesk_2.tf", 0, 0, 0 }, { 0xFFFFFFFF, 0, 0, 0 } }
};

FOUNTAIN_TEXGROUP g_tex2[3] =
{
    { 1, { 0, 0, 0 }, 16, { "fountan.tf", 0, 0, 0 }, { 0xFFFFFFFF, 0, 0, 0 } },
    { 1, { 0, 0, 0 }, 16, { "fountan.tf", 0, 0, 0 }, { 0xFFFFFFFF, 0, 0, 0 } },
    { 1, { 0, 0, 0 }, 16, { "fountan.tf", 0, 0, 0 }, { 0xFFFFFFFF, 0, 0, 0 } }
};

FOUNTAIN_MESH::FOUNTAIN_MESH()
{
    srand(GetTickCount() ^ (unsigned int)this);

    double angle = 0.0;
    volatile float * vp = (volatile float *)&m_template[0].u;
    volatile float * wp = (volatile float *)&m_template[16].y;
    dword * tp = (dword *)&m_tri[0].i1;

    for (int i = 2; i < 18; i += 4)
    {
        float cs = (float)(cos(angle) * 0.5);
        float sn = (float)(sin(angle) * 0.5);

        vp[-6] = cs * 0.075f;
        vp[-5] = 0.0f;
        vp[-4] = sn * 0.075f;
        vp[0] = 0.0f;
        vp[1] = 0.25f;

        vp[4] = -vp[-6];
        vp[5] = 0.0f;
        vp[6] = -vp[-4];
        vp[10] = 0.25f;
        vp[11] = 0.25f;

        vp[14] = -vp[-6];
        vp[15] = 0.105f;
        vp[16] = -vp[-4];
        vp[20] = 0.25f;
        vp[21] = 0.005f;

        vp[24] = vp[-6];
        vp[25] = 0.105f;
        vp[26] = vp[-4];
        vp[30] = 0.0f;
        vp[31] = 0.005f;

        wp[-1] = vp[-6] * 1.2f;
        wp[0] = 0.005f;
        wp[1] = vp[-4] * 1.2f;
        wp[5] = (0.5f - cs * 1.05f) * 0.25f;
        wp[6] = (0.5f - sn * 1.05f) * 0.25f;

        wp[39] = vp[4] * 1.2f;
        wp[40] = 0.005f;
        wp[41] = vp[6] * 1.2f;
        wp[45] = (cs * 1.05f + 0.5f) * 0.25f;
        wp[46] = (sn * 1.05f + 0.5f) * 0.25f;

        tp[-1] = i - 2;
        tp[0] = i - 1;
        tp[1] = i;
        tp[2] = 0;

        tp[3] = i + 1;
        tp[4] = i - 2;
        tp[5] = i;
        tp[6] = 0;

        angle += 0.7853981633974475;
        vp += 40;
        wp += 10;
        tp += 8;
    }

    FOUNTAIN_VERTEX * c = &m_template[24];
    c->u = 0.125f;
    c->v = 0.125f;
    c->x = 0.0f;
    c->y = 0.01f;
    c->z = 0.0f;

    for (int k = 0; k < 8; k++)
    {
        FOUNTAIN_TRI * ft = &m_tri[8 + k];
        ft->i0 = k + 16;
        ft->i1 = 24;
        ft->i2 = ((k + 1) % 8) + 16;
        ft->texture = 0;
    }

    for (int m = 0; m < 25; m++)
        m_template[m].color2 = 0xFF000000;

    m_pTris = m_tri;
    m_14 = 0;
    m_00 = 0;
    m_18 = 0;
    m_verts = m_work;
    m_triCount = 16;
    m_vertCount = 25;
}

FOUNTAIN_MESH::~FOUNTAIN_MESH()
{
}

void FOUNTAIN_MESH::LoadTextures(SERVICE * renderer)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < g_tex1[i].count; j++)
            g_tex1[i].handles[j] = renderer->v06(g_tex1[i].names[j]);

        for (int k = 0; k < g_tex2[i].count; k++)
            g_tex2[i].handles[k] = renderer->v06(g_tex2[i].names[k]);
    }
}

int FOUNTAIN_MESH::RandType()
{
    return rand() % 3;
}

void FOUNTAIN_MESH::Render(FOUNTAIN_PARTICLE * particle, FOUNTAIN_SEA * sea)
{
    float t = particle->AgeClamped() * g_tex1[particle->type].frames;
    int sheet = (int)(t * 0.0625f);
    int frame = (int)(t - (float)(16 * sheet));
    float uoff = (float)(frame % 4) * 0.25f;
    float voff = (float)(frame / 4) * 0.25f;

    float h = sea->GetHeight(particle->x, particle->y);

    memcpy(m_work, m_template, sizeof(m_work));

    float * vp = &m_work[0].y;
    for (int i = 0; i < 16; i++, vp += 10)
    {
        vp[-1] += particle->x;
        vp[0] += h;
        vp[1] += particle->y;
        vp[5] += uoff;
        vp[6] += voff;
        ((dword *)vp)[7] = particle->color;
    }

    float * wp = &m_work[16].x;
    for (int j = 0; j < 9; j++, wp += 10)
    {
        wp[0] += particle->x;
        wp[1] = sea->GetHeight(particle->x, particle->y) + 0.008f;
        wp[2] += particle->y;
        wp[6] += uoff;
        wp[7] += voff;
        ((dword *)wp)[8] = particle->color;
    }

    dword handle1 = g_tex1[particle->type].handles[sheet];
    for (int k = 0; k < 8; k++)
        m_tri[k].texture = handle1;

    dword handle2 = g_tex2[particle->type].handles[sheet];
    for (int m = 8; m < 16; m++)
        m_tri[m].texture = handle2;
}

void FOUNTAIN_MESH::Submit(SERVICE * renderer)
{
    renderer->v13(this);
}

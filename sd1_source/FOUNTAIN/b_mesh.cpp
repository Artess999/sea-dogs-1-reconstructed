#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "FOUNTAIN.h"

// FOUNTAIN.dll: module-global geometry, texture groups and draw submission
// (one translation unit).

FOUNTAIN_TEXGROUP g_tex1[3] = { { 1, { 0, 0, 0 }, 16, { "vsplesk.tf", 0, 0, 0 }, { 0xFFFFFFFF, 0, 0, 0 } },
                                { 1, { 0, 0, 0 }, 16, { "vsplesk_1.tf", 0, 0, 0 }, { 0xFFFFFFFF, 0, 0, 0 } },
                                { 1, { 0, 0, 0 }, 16, { "vsplesk_2.tf", 0, 0, 0 }, { 0xFFFFFFFF, 0, 0, 0 } } };

FOUNTAIN_TEXGROUP g_tex2[3] = { { 1, { 0, 0, 0 }, 16, { "fountan.tf", 0, 0, 0 }, { 0xFFFFFFFF, 0, 0, 0 } },
                                { 1, { 0, 0, 0 }, 16, { "fountan.tf", 0, 0, 0 }, { 0xFFFFFFFF, 0, 0, 0 } },
                                { 1, { 0, 0, 0 }, 16, { "fountan.tf", 0, 0, 0 }, { 0xFFFFFFFF, 0, 0, 0 } } };

FOUNTAIN_MESH::FOUNTAIN_MESH()
{
    srand(GetTickCount() ^ (unsigned int)this);

    double angle = 0.0;

    for (int i = 2; i < 18; i += 4)
    {
        int base = i - 2;
        int t = (i - 2) / 4;
        int triIndex = (i - 2) / 2;
        float cs = (float)(cos(angle) * 0.5);
        float sn = (float)(sin(angle) * 0.5);

        m_template[base + 0].x = cs * 0.075f;
        m_template[base + 0].y = 0.0f;
        m_template[base + 0].z = sn * 0.075f;
        m_template[base + 0].u = 0.0f;
        m_template[base + 0].v = 0.25f;

        m_template[base + 1].x = -m_template[base + 0].x;
        m_template[base + 1].y = 0.0f;
        m_template[base + 1].z = -m_template[base + 0].z;
        m_template[base + 1].u = 0.25f;
        m_template[base + 1].v = 0.25f;

        m_template[base + 2].x = -m_template[base + 0].x;
        m_template[base + 2].y = 0.105f;
        m_template[base + 2].z = -m_template[base + 0].z;
        m_template[base + 2].u = 0.25f;
        m_template[base + 2].v = 0.005f;

        m_template[base + 3].x = m_template[base + 0].x;
        m_template[base + 3].y = 0.105f;
        m_template[base + 3].z = m_template[base + 0].z;
        m_template[base + 3].u = 0.0f;
        m_template[base + 3].v = 0.005f;

        m_template[16 + t].x = m_template[base + 0].x * 1.2f;
        m_template[16 + t].y = 0.005f;
        m_template[16 + t].z = m_template[base + 0].z * 1.2f;
        m_template[16 + t].u = (0.5f - cs * 1.05f) * 0.25f;
        m_template[16 + t].v = (0.5f - sn * 1.05f) * 0.25f;

        m_template[20 + t].x = m_template[base + 1].x * 1.2f;
        m_template[20 + t].y = 0.005f;
        m_template[20 + t].z = m_template[base + 1].z * 1.2f;
        m_template[20 + t].u = (cs * 1.05f + 0.5f) * 0.25f;
        m_template[20 + t].v = (sn * 1.05f + 0.5f) * 0.25f;

        m_tri[triIndex].i0 = i - 2;
        m_tri[triIndex].i1 = i - 1;
        m_tri[triIndex].i2 = i;
        m_tri[triIndex].texture = 0;

        m_tri[triIndex + 1].i0 = i + 1;
        m_tri[triIndex + 1].i1 = i - 2;
        m_tri[triIndex + 1].i2 = i;
        m_tri[triIndex + 1].texture = 0;

        angle += 0.7853981633974475;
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
    float framePos = t - (float)(16 * sheet);
    int frame = (int)framePos;
    float uoff = (float)(frame % 4) * 0.25f;
    float voff = (float)(frame / 4) * 0.25f;

    float h = sea->GetHeight(particle->x, particle->y);

    memcpy(m_work, m_template, sizeof(m_work));

    for (int i = 0; i < 16; i++)
    {
        m_work[i].x += particle->x;
        m_work[i].y += h;
        m_work[i].z += particle->y;
        m_work[i].u += uoff;
        m_work[i].v += voff;
        m_work[i].color = particle->color;
    }

    for (int j = 0; j < 9; j++)
    {
        m_work[16 + j].x += particle->x;
        m_work[16 + j].y = sea->GetHeight(particle->x, particle->y) + 0.008f;
        m_work[16 + j].z += particle->y;
        m_work[16 + j].u += uoff;
        m_work[16 + j].v += voff;
        m_work[16 + j].color = particle->color;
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

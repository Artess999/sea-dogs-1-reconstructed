#include <windows.h>
#include <math.h>
#include "CAMERA_FOLLOW.h"

int CAMERA_FOLLOW_CONTROLS::Find(int type, int code)
{
    int i;
    for (i = 0; i < 0x60; ++i)
    {
        CAMERA_CONTROL_ENTRY *e = &m_entries[i];
        if (e->unk_00 == (dword)type &&
            (e->unk_0C == (dword)code || e->unk_10 == (dword)code))
            return i;
    }
    return -1;
}

float CAMERA_FOLLOW::trace(long geoid, Vertex3DF ** _vrt,
                           Triangle3DF ** _trg, CVECTOR * pos)
{
    try
    {
        Triangle3DF *tris;
        Vertex3DF *verts;
        int tri;
        CAMERA_MESH_INFO *mesh;
        mesh = m_1F8->s21(&verts, (unsigned short **)&tris,
                          (dword)geoid, 0);
        tri = 0;
        while (tri < mesh->count)
        {
            int edge;
            for (edge = 0; edge < 3; ++edge)
            {
                Vertex3DF *v0 = &verts[tris[tri].v[edge]];
                Vertex3DF *v1;
                if (edge == 2)
                    v1 = &verts[tris[tri].v[0]];
                else
                    v1 = &verts[tris[tri].v[edge + 1]];
                Vertex3DF *v2;
                if (edge == 0)
                    v2 = &verts[tris[tri].v[2]];
                else
                    v2 = &verts[tris[tri].v[edge - 1]];
                CVECTOR d = CVECTOR(pos->x - v0->pos.x, 0.0f,
                                    pos->z - v0->pos.z);
                CVECTOR e = CVECTOR(v1->pos.x - v0->pos.x, 0.0f,
                                    v1->pos.z - v0->pos.z);
                CVECTOR f = CVECTOR(v2->pos.x - v0->pos.x, 0.0f,
                                    v2->pos.z - v0->pos.z);
                CVECTOR ed = e ^ d;
                CVECTOR ef = e ^ f;
                if (ed.y * ef.y < 0.0)
                    break;
            }

            if (edge == 3)
            {
                Vertex3DF *va = &verts[tris[tri].v[0]];
                Vertex3DF *vb = &verts[tris[tri].v[1]];
                CVECTOR ab = vb->pos - va->pos;
                Vertex3DF *vc = &verts[tris[tri].v[2]];
                CVECTOR ac = vc->pos - va->pos;
                CVECTOR n = ab ^ ac;
                float len = (float)sqrt(~n);
                CVECTOR norm = n / len;
                CVECTOR a = va->pos;
                float plane = norm | a;
                *_vrt = verts;
                *_trg = &tris[tri];
                float v29 = norm.x * pos->x - norm.y +
                            norm.z * pos->z - plane;
                float v83 = norm.y + norm.z * pos->z +
                            norm.x * pos->x - plane;
                return (v29 + v29) / (v29 - v83) - 1.0f;
            }
            ++tri;
        }
        return 999.9990234375f;
    }
    catch (char *e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcTraceName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcTraceName);
        throw;
    }
}

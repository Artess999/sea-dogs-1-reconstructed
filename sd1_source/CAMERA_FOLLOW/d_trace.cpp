#include <windows.h>
#include <math.h>
#include "CAMERA_FOLLOW.h"

CVECTOR::CVECTOR(float _x, float _y, float _z)
{
    x = _x;
    y = _y;
    z = _z;
}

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
        Vertex3DF *verts;
        unsigned short *rawIdx;
        CAMERA_MESH_INFO *mesh =
            m_1F8->s21(&verts, &rawIdx, (dword)geoid, 0);
        Triangle3DF *tris = (Triangle3DF *)rawIdx;
        int tri = 0;
        for (;;)
        {
            if (mesh->count <= tri)
                return 999.9990234375f;

            int edge;
            for (edge = 0; edge < 3; ++edge)
            {
                Vertex3DF *v0 = &verts[tris[tri].v[edge]];
                Vertex3DF *v1 = (edge == 2)
                    ? &verts[tris[tri].v[0]]
                    : &verts[tris[tri].v[edge + 1]];
                Vertex3DF *v2 = (edge == 0)
                    ? &verts[tris[tri].v[2]]
                    : &verts[tris[tri].v[edge - 1]];
                CVECTOR d;
                d.x = pos->x - v0->x;
                d.y = 0.0f;
                d.z = pos->z - v0->z;
                CVECTOR e;
                e.x = v1->x - v0->x;
                e.y = 0.0f;
                e.z = v1->z - v0->z;
                CVECTOR f;
                f.x = v2->x - v0->x;
                f.y = 0.0f;
                f.z = v2->z - v0->z;
                if ((e ^ d).y * (e ^ f).y < 0.0f)
                    break;
            }

            if (edge == 3)
            {
                Vertex3DF *va = &verts[tris[tri].v[0]];
                Vertex3DF *vb = &verts[tris[tri].v[1]];
                Vertex3DF *vc = &verts[tris[tri].v[2]];
                CVECTOR a;
                a.x = va->x; a.y = va->y; a.z = va->z;
                CVECTOR b;
                b.x = vb->x; b.y = vb->y; b.z = vb->z;
                CVECTOR c;
                c.x = vc->x; c.y = vc->y; c.z = vc->z;
                CVECTOR ab = b - a;
                CVECTOR ac = c - a;
                CVECTOR n = ab ^ ac;
                float len = (float)sqrt(~n);
                CVECTOR norm = n / len;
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

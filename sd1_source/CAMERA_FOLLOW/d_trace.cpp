#include <windows.h>
#include "log.h"
#include <math.h>
#include "CAMERA_FOLLOW.h"

int CAMERA_FOLLOW_CONTROLS::Find(int type, int code)
{
    int i;
    for (i = 0; i < 0x60; ++i)
    {
        if (m_entries[i].unk_00 == (dword)type &&
            (m_entries[i].unk_0C == (dword)code ||
             m_entries[i].unk_10 == (dword)code))
            return i;
    }
    return -1;
}

float CAMERA_FOLLOW::trace(long geoid, Vertex3DF ** _vrt,
                           Triangle3DF ** _trg, CVECTOR * pos)
{
    try
    {
        Triangle3DF *triangles;
        Vertex3DF *verts;
        int t;
        CAMERA_MESH_INFO *model;
        model = m_1F8->s21(&verts, (unsigned short **)&triangles,
                           (dword)geoid, 0);
        t = 0;
        while (t < model->count)
        {
            int edge;
            for (edge = 0; edge < 3; ++edge)
            {
                Vertex3DF *v0 = &verts[triangles[t].v[edge]];
                Vertex3DF *v1;
                if (edge == 2)
                    v1 = &verts[triangles[t].v[0]];
                else
                    v1 = &verts[triangles[t].v[edge + 1]];
                Vertex3DF *v2;
                if (edge == 0)
                    v2 = &verts[triangles[t].v[2]];
                else
                    v2 = &verts[triangles[t].v[edge - 1]];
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
                Vertex3DF *vpos = &verts[triangles[t].v[0]];
                Vertex3DF *p = &verts[triangles[t].v[1]];
                CVECTOR a = CVECTOR(p->pos.x - vpos->pos.x,
                                    p->pos.y - vpos->pos.y,
                                    p->pos.z - vpos->pos.z);
                p = &verts[triangles[t].v[2]];
                CVECTOR b = CVECTOR(p->pos.x - vpos->pos.x,
                                    p->pos.y - vpos->pos.y,
                                    p->pos.z - vpos->pos.z);
                CVECTOR norm = !(a ^ b);
                float plane = norm | CVECTOR(vpos->pos.x, vpos->pos.y,
                                             vpos->pos.z);
                float dist = norm.x * pos->x - norm.y +
                             norm.z * pos->z - plane;
                float tmp = norm.y + norm.z * pos->z +
                            norm.x * pos->x - plane;
                *_vrt = verts;
                *_trg = &triangles[t];
                return (dist + dist) / (dist - tmp) - 1.0f;
            }
            ++t;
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

#include <windows.h>
#include "log.h"
#include <math.h>
#include "CAMERA_FOLLOW.h"

CVECTOR CAMERA_FOLLOW::Move(CVECTOR prev_pos, CVECTOR pos)
{
    try
    {
        CVECTOR eps = CVECTOR(0.03f);
        CVECTOR zero = CVECTOR(0.0f);

        CAMERA_MESH_ENTRY *list;
        int count;
        int i;
        list = m_1F8->s31(&pos, &zero, &eps, &count, 24, m_targetIds);
        if (!list)
            return pos;

        for (i = 0; i < count; ++i)
        {
            CAMERA_ENTITY *e =
                (CAMERA_ENTITY *)m_1F4->v40(list[i].id);
            dword oldState = m_1F8->s25(e->handle, 0);
            Vertex3DF *verts;
            Triangle3DF *tris;
            CAMERA_MESH_INFO *mesh = m_1F8->s21(
                &verts, (unsigned short **)&tris, e->handle,
                list[i].info >> 16);
            m_1F8->s25(e->handle, oldState);
            if (!mesh)
                throw g_geometryError;

            int tri = (int)(list[i].info & 0xFFFF);
            Vertex3DF *va = &verts[tris[tri].v[0]];
            Vertex3DF *vb = &verts[tris[tri].v[1]];
            Vertex3DF *vc = &verts[tris[tri].v[2]];

            CVECTOR a;
            a.x = va->pos.x * e->matrix[0] + va->pos.y * e->matrix[4] +
                  va->pos.z * e->matrix[8] + e->matrix[12];
            a.y = va->pos.x * e->matrix[1] + va->pos.y * e->matrix[5] +
                  va->pos.z * e->matrix[9] + e->matrix[13];
            a.z = va->pos.x * e->matrix[2] + va->pos.y * e->matrix[6] +
                  va->pos.z * e->matrix[10] + e->matrix[14];

            CVECTOR b;
            b.x = vb->pos.x * e->matrix[0] + vb->pos.y * e->matrix[4] +
                  vb->pos.z * e->matrix[8] + e->matrix[12];
            b.y = vb->pos.x * e->matrix[1] + vb->pos.y * e->matrix[5] +
                  vb->pos.z * e->matrix[9] + e->matrix[13];
            b.z = vb->pos.x * e->matrix[2] + vb->pos.y * e->matrix[6] +
                  vb->pos.z * e->matrix[10] + e->matrix[14];

            CVECTOR c;
            c.x = vc->pos.x * e->matrix[0] + vc->pos.y * e->matrix[4] +
                  vc->pos.z * e->matrix[8] + e->matrix[12];
            c.y = vc->pos.x * e->matrix[1] + vc->pos.y * e->matrix[5] +
                  vc->pos.z * e->matrix[9] + e->matrix[13];
            c.z = vc->pos.x * e->matrix[2] + vc->pos.y * e->matrix[6] +
                  vc->pos.z * e->matrix[10] + e->matrix[14];

            CVECTOR cr = (b - a) ^ (c - a);
            float len = (float)sqrt(~cr);
#pragma inline_depth(0)
            CVECTOR norm = CVECTOR(cr.x / len, cr.y / len, cr.z / len);
#pragma inline_depth()
            float plane = norm.x * a.x + norm.y * a.y + norm.z * a.z;

            CVECTOR dir = CVECTOR(pos.x - prev_pos.x, pos.y - prev_pos.y,
                                  pos.z - prev_pos.z);
            CVECTOR farPos = prev_pos + dir * 99.9f;
            float dPrev = prev_pos.x * norm.x + prev_pos.y * norm.y +
                          prev_pos.z * norm.z - plane;
            float dFar = farPos.x * norm.x + farPos.y * norm.y +
                         farPos.z * norm.z - plane;
            if (dFar * dPrev < 0.0f)
            {
                CVECTOR delta = CVECTOR(farPos.x - prev_pos.x,
                                        farPos.y - prev_pos.y,
                                        farPos.z - prev_pos.z);
                float t = dPrev / (dPrev - dFar);
                CVECTOR off = delta * t;
                float offLen = (float)sqrt(~off);
                float dirLen = (float)sqrt(~dir);
                CVECTOR v = norm * dPrev + off;
                CVECTOR cand = prev_pos + v * dirLen / offLen;

                int count2;
                CAMERA_MESH_ENTRY *hit = m_1F8->s31(
                    &cand, &zero, &eps, &count2, 0x1c, m_targetIds);
                if (!hit)
                    return cand;
            }
        }
        return prev_pos;
    }
    catch (char *e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcMoveName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcMoveName);
        throw;
    }
}

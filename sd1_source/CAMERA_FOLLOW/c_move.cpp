#include <windows.h>
#include <math.h>
#include "CAMERA_FOLLOW.h"

CVECTOR CAMERA_FOLLOW::Move(CVECTOR prev_pos, CVECTOR pos)
{
    try
    {
        CVECTOR eps;
        eps.x = 0.03f;
        eps.y = 0.03f;
        eps.z = 0.03f;
        CVECTOR zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;

        int count;
        CAMERA_MESH_ENTRY *list = m_1F8->s31(&pos, &zero, &eps, &count,
                                              24, m_targetIds);
        if (!list)
            return pos;

        int i;
        for (i = 0; i < count; ++i)
        {
            CAMERA_ENTITY *e =
                (CAMERA_ENTITY *)m_1F4->v40(list[i].id);
            dword oldState = m_1F8->s25(e->handle, 0);
            Vertex3DF *verts;
            unsigned short *rawIdx;
            CAMERA_MESH_INFO *mesh = m_1F8->s21(
                &verts, &rawIdx, e->handle, list[i].info >> 16);
            m_1F8->s25(e->handle, oldState);
            if (!mesh)
                throw g_geometryError;

            Triangle3DF *tris = (Triangle3DF *)rawIdx;
            int tri = (int)(list[i].info & 0xFFFF);
            Vertex3DF *va = &verts[tris[tri].v[0]];
            Vertex3DF *vb = &verts[tris[tri].v[1]];
            Vertex3DF *vc = &verts[tris[tri].v[2]];

            CVECTOR a;
            a.x = va->x * e->matrix[0] + va->y * e->matrix[4] +
                  va->z * e->matrix[8] + e->matrix[12];
            a.y = va->x * e->matrix[1] + va->y * e->matrix[5] +
                  va->z * e->matrix[9] + e->matrix[13];
            a.z = va->x * e->matrix[2] + va->y * e->matrix[6] +
                  va->z * e->matrix[10] + e->matrix[14];

            CVECTOR b;
            b.x = vb->x * e->matrix[0] + vb->y * e->matrix[4] +
                  vb->z * e->matrix[8] + e->matrix[12];
            b.y = vb->x * e->matrix[1] + vb->y * e->matrix[5] +
                  vb->z * e->matrix[9] + e->matrix[13];
            b.z = vb->x * e->matrix[2] + vb->y * e->matrix[6] +
                  vb->z * e->matrix[10] + e->matrix[14];

            CVECTOR c;
            c.x = vc->x * e->matrix[0] + vc->y * e->matrix[4] +
                  vc->z * e->matrix[8] + e->matrix[12];
            c.y = vc->x * e->matrix[1] + vc->y * e->matrix[5] +
                  vc->z * e->matrix[9] + e->matrix[13];
            c.z = vc->x * e->matrix[2] + vc->y * e->matrix[6] +
                  vc->z * e->matrix[10] + e->matrix[14];

            CVECTOR cr = (b - a) ^ (c - a);
            float len = (float)sqrt(cr.x * cr.x + cr.y * cr.y +
                                    cr.z * cr.z);
            CVECTOR norm = CVECTOR(cr.x / len, cr.y / len, cr.z / len);
            float plane = norm.z * a.z + norm.y * a.y + norm.x * a.x;

            CVECTOR dir = pos - prev_pos;
            CVECTOR farPos = prev_pos + dir * 99.9f;
            float dPrev = prev_pos.x * norm.x + prev_pos.y * norm.y +
                          prev_pos.z * norm.z - plane;
            float dFar = farPos.x * norm.x + farPos.y * norm.y +
                         farPos.z * norm.z - plane;
            if (dFar * dPrev < 0.0f)
            {
                CVECTOR delta = farPos - prev_pos;
                float t = dPrev / (dPrev - dFar);
                CVECTOR off = delta * t;
                float offLen = (float)sqrt(off.x * off.x + off.y * off.y +
                                           off.z * off.z);
                float dirLen = (float)sqrt(dir.x * dir.x + dir.y * dir.y +
                                           dir.z * dir.z);
                CVECTOR v;
                v.x = norm.x * dPrev + off.x;
                v.y = norm.y * dPrev + off.y;
                v.z = norm.z * dPrev + off.z;
                CVECTOR cand;
                cand.x = prev_pos.x + v.x * dirLen / offLen;
                cand.y = prev_pos.y + v.y * dirLen / offLen;
                cand.z = prev_pos.z + v.z * dirLen / offLen;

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

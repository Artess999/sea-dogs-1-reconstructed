#include <windows.h>
#include "engine_views.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <io.h>
#include "VideoCamera.h"

static char g_ll[] = "ll";
static char g_target[] = "target";
static char g_island[] = "island";
static char g_model[] = "model";
static char g_fort[] = "fort";
static char g_sea[] = "sea";
static char g_lKeyDown[] = "l";
static char g_llEnter[] = "ll";
static char g_llLeave[] = "ll";
static char g_ship[] = "ship";
static char g_fireFmt[] = "l_fff_fff_ff";
static char g_cannonball[] = "cannonball";
static char g_videoFmt[] = "video_%x.avi";
static char g_lRecordStart[] = "l";
static char g_lRecordStop[] = "l";
static char g_lKeyUp[] = "l";
static char g_llMsg[] = "ll";
static char g_targetMsg[] = "target";
static char g_llMsg2[] = "ll";
static char g_seaMsg[] = "sea";

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new VideoCamera;
}

VideoCamera::~VideoCamera()
{
    m_api->v62(0, m_04, 0);
}

float VideoCamera::Collide(dword handle, float **outVerts, dword **outIdx, float *point)
{
    float *verts;
    unsigned short *idx;
    VIDEO_MESH_INFO *mesh = (VIDEO_MESH_INFO *)m_service->s21(&verts, &idx, handle, 0);
    int count = mesh->count;
    if (count <= 0)
        return 999.99902f;

    int triBase = 0;
    for (int tri = 0; tri < count; ++tri)
    {
        unsigned short *t = idx + triBase;
        int edge = 0;
        for (;;)
        {
            unsigned short *cur = idx + triBase + edge;
            int curr = *cur;
            float *v8 = verts + curr * 10;
            float *v9;
            if (edge == 2)
                v9 = verts + t[0] * 10;
            else
                v9 = verts + t[edge + 1] * 10;
            int prev;
            if (edge == 0)
                prev = t[2];
            else
                prev = *(cur - 1);
            float *v14 = verts + prev * 10;

            float v12 = point[0] - v8[0];
            float v13 = point[2] - v8[2];
            float v38 = v9[0] - v8[0];
            float v40 = v9[2] - v8[2];
            float v35 = v14[0] - v8[0];
            float v37 = v14[2] - v8[2];

            if ((v40 * v35 - v37 * v38) * (v12 * v40 - v13 * v38) >= 0.0)
            {
                ++edge;
                if (edge < 3)
                    continue;
            }
            if (edge == 3)
            {
                unsigned short *v16 = idx + triBase;
                float *va = verts + v16[0] * 10;
                float *vb = verts + v16[1] * 10;
                float *vc = verts + v16[2] * 10;

                float v17 = vb[0] - va[0];
                float v18 = vb[1] - va[1];
                float v20 = vb[2] - va[2];
                float v38b = vc[0] - va[0];
                float v39b = vc[1] - va[1];
                float v22 = vc[2] - va[2];
                float v35b = v22 * v18 - v39b * v20;
                float v36 = v20 * v38b - v22 * v17;
                float v23 = v17 * v39b - v18 * v38b;
                float v24 = (float)sqrt(v23 * v23 + v36 * v36 + v35b * v35b);
                float nx = v35b / v24;
                float ny = v36 / v24;
                float nz = v23 / v24;
                float plane = va[2] * nz + va[1] * ny + nx * va[0];
                *outVerts = verts;
                *outIdx = (dword *)v16;
                float v43 = nx * point[0];
                float v28 = nz * point[2];
                float v29 = v43 - ny + v28 - plane;
                return (v29 + v29) / (v29 - (ny + v28 + v43 - plane)) - 1.0f;
            }
            break;
        }
        triBase += 3;
    }
    return 999.99902f;
}

dword VideoCamera::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (VIDEO_SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_service3 = (VIDEO_SERVICE *)m_api->v59(m_api->v50(), 3);
    if (!m_service3)
        return 0;

    m_service1 = (VIDEO_SERVICE *)m_api->v59(m_api->v50(), 1);

    m_1C0 = VIDEO_VEC3(0.0f, 0.0f, 0.0f);
    m_1B4 = VIDEO_VEC3(0.0f, 0.0f, 0.0f);

    m_flags = 0x15;
    m_40 = 5;
    m_168 = 2.0f;
    m_158 = 0.002f;
    m_164 = -1;
    m_160 = -1;
    m_15C = -1;
    m_1AC = 1;
    m_1AD = 0;
    m_values.pos[0] = 0.0f;
    m_values.pos[1] = 0.2f;
    m_values.pos[2] = 0.0f;
    m_1B0 = 1.0f;
    m_1D0 = 0.03f;

    m_api->v77(2, 0);
    m_api->v62(1, m_04, 2);

    VIDEO_VIEW_DESC desc;
    desc.mode = 4;
    desc.handle = m_04;
    desc.flag = -1;
    m_1CC = -1;
    m_1D4 = 1.2f;
    m_1E0 = 1;
    m_1D9 = 0;
    m_1D8 = 0;
    m_1DC = 0;
    m_api->v71(0, &desc);

    m_270 = 0;
    VIDEO_MODE *mode = (VIDEO_MODE *)m_service->s08(-1);
    m_1EC = mode->pitch;
    m_1E4 = mode->width;
    m_1E8 = mode->height;
    switch (mode->bpp)
    {
        case 16:
            mode->flag5C = 0x7F0;
            m_1F0 = 2;
            break;
        case 24:
            m_1F0 = 3;
            break;
        case 32:
            m_1F0 = 4;
            break;
        default:
            m_1F0 = -1;
            break;
    }

    m_hud.InitFont(mode->width, mode->height);
    return 1;
}

#pragma optimize("y", off)

dword VideoCamera::Realize(dword delta)
{
    if (m_270)
    {
        unsigned int *pixels = (unsigned int *)m_service1->s11(-1);
        m_writer.Frame(pixels, (int)m_1EC, (int)m_1F0);
        m_service1->s09(-1, pixels);
        if (!m_writer.WriteFrame())
        {
            m_270 = 0;
            m_writer.Close();
        }
    }

    float local_10 = m_1C0.x;
    float local_c = m_1C0.y;
    float local_8 = m_1C0.z;

    m_hud.Tick((int)delta);
    float dt = (float)delta * 0.001f;

    if (m_1CC > 0 && m_1D4 != 1.2f)
    {
        (VAPI_EVENT_OF(m_api))(m_api, 13, m_1CC, -1, g_ll, 0, 0);
    }

    if ((m_1AD == 0 && m_15C != -1) || (m_1DC & 1) == 0)
    {
        m_1D4 = m_1D4 + dt * 1.5f;
        if (m_1D4 > 1.2f)
            m_1D4 = 1.2f;
    }
    else
    {
        m_1D4 = m_1D4 - dt * 1.5f;
        if (m_1D4 < 0.3f)
            m_1D4 = 0.3f;
    }

    if (m_1AD == 0)
        m_service->s15(0.1f);
    else
        m_service->s15(0.2f - (m_1D4 - 0.3f) * 0.2111111f);

    VIDEO_VIEW_DESC desc;
    desc.mode = 8;
    desc.scale = m_1D4;
    m_api->v71(0, &desc);

    VIDEO_VEC3 viewVec;
    viewVec.x = m_104[0];
    viewVec.y = m_104[1];
    viewVec.z = m_104[2];
    VIDEO_VEC3 posVec;
    posVec.x = m_matrix[12];
    posVec.y = m_matrix[13];
    posVec.z = m_matrix[14];
    m_service3->s05(posVec, viewVec);

    if (m_1AD != 0)
    {
        VIDEO_ENTITY *obj = (VIDEO_ENTITY *)m_api->v40((dword)m_164);
        if (m_1AC != 0 && obj != 0)
        {
            local_10 = m_1C0.x;
            local_c = m_1C0.y;
            local_8 = m_1C0.z;
            if (m_1D8)
            {
                local_10 += (float)sin(m_values.yaw) * dt * 0.15f;
                local_8 += (float)cos(m_values.yaw) * dt * 0.15f;
            }
            if (m_1D9)
            {
                local_10 -= (float)sin(m_values.yaw) * dt * 0.15f;
                local_8 -= (float)cos(m_values.yaw) * dt * 0.15f;
            }
            if (m_1DC & 2)
            {
                m_1D0 = dt * 0.06f + m_1D0;
                if (m_1D0 > 0.06f)
                    m_1D0 = 0.06f;
            }
            if (m_1DC & 4)
            {
                m_1D0 = m_1D0 - dt * 0.06f;
                if (m_1D0 < 0.0f)
                    m_1D0 = 0.0f;
            }

            float point[3];
            point[0] = local_10;
            point[1] = local_c;
            point[2] = local_8;
            float *verts;
            dword *idx;
            float res = Collide(obj->handle, &verts, &idx, point);

            if (1.0f < res)
            {
                float bestT = 1.0f;
                long parts = m_service->s20(obj->handle);
                for (int part = 0; part < parts; ++part)
                {
                    float *meshVerts;
                    unsigned short *meshIdx;
                    VIDEO_MESH_INFO *mesh =
                        (VIDEO_MESH_INFO *)m_service->s21(&meshVerts, &meshIdx, obj->handle, (dword)part);
                    int triCount = mesh->count;
                    if (triCount > 0)
                    {
                        int base = 0;
                        for (int t = 0; t < triCount; ++t)
                        {
                            for (int k = 0; k < 3; ++k)
                            {
                                int curr = meshIdx[base + k];
                                int other = meshIdx[base + ((k + 1) % 3)];
                                float *vc = meshVerts + curr * 10;
                                float *vo = meshVerts + other * 10;
                                float vx = vc[0];
                                float vz = vc[2];
                                float ox = vo[0];
                                float oz = vo[2];

                                float e40 = ox - vx;
                                float e88 = -(oz - vz);
                                float elen = (float)sqrt(e88 * e88 + e40 * e40 + 0.0f);
                                float n48 = e88 / elen;
                                float n44 = 0.0f / elen;
                                float n40 = e40 / elen;
                                float plane = n40 * vz + n48 * vx;
                                float dTarget = (n48 * local_10 + n40 * local_8 + n44 * local_c) - plane;
                                float dCur = (n48 * m_1C0.x + n44 * m_1C0.y + n40 * m_1C0.z) - plane;
                                float tHit = dTarget / (dTarget - dCur);
                                float nx = n48;
                                float ny = n44;
                                float nz = n40;

                                if (0.0 <= tHit && tHit <= bestT)
                                {
                                    float e3 = 0.0f - (m_1C0.z - local_8);
                                    float f4 = (m_1C0.x - local_10) - 0.0f;
                                    float fl = (float)sqrt(e3 * e3 + f4 * f4 + 0.0f);
                                    float b4 = e3 / fl;
                                    float b0 = 0.0f / fl;
                                    float c4 = f4 / fl;
                                    float f6 = b4 * local_10 + c4 * local_8 + b0 * local_c;
                                    float f5 = (c4 * vz + b4 * vx + 0.0f) - f6;
                                    float f5b = f5 / (f5 - ((c4 * oz + b4 * ox + 0.0f) - f6));
                                    if (0.0 <= f5b && f5b <= 1.0)
                                    {
                                        if (0.0 < dCur)
                                        {
                                            nx = -nx;
                                            ny = -ny;
                                            nz = -nz;
                                        }
                                        float dx = m_1C0.x - local_10;
                                        float dy = m_1C0.y - local_c;
                                        float dz = m_1C0.z - local_8;
                                        float c4x = nx * 1.01f;
                                        float c0y = ny * 1.01f;
                                        float cb = nz * 1.01f;
                                        float tmp = dx * tHit * nx + dy * tHit * ny + dz * tHit * nz;
                                        float p54 = c4x * tmp;
                                        float p50 = c0y * tmp;
                                        float hitx = p54 + local_10;
                                        float hity = p50 + local_c;
                                        float hitz = tmp * cb + local_8;
                                        bestT = tHit;
                                        point[0] = hitx;
                                        point[1] = hity;
                                        point[2] = hitz;
                                    }
                                }
                            }
                            base += 3;
                        }
                    }
                }
                local_10 = point[0];
                local_c = point[1];
                local_8 = point[2];
                res = Collide(obj->handle, &verts, &idx, point);
                if (1.0f < res)
                {
                    local_10 = m_1C0.x;
                    local_c = m_1C0.y;
                    local_8 = m_1C0.z;
                }
                else
                {
                    local_c = res + m_1D0;
                }
            }
            else
            {
                local_c = res + m_1D0;
            }

            m_values.pos[0] = local_10;
            m_values.pos[2] = local_8;
            m_values.pos[1] = local_c;
            m_service->s37(m_04);
            dword targetId = m_api->v42(g_target, 0);
            m_service->s37(targetId);
            m_1C0.x = local_10;
            m_1C0.y = local_c;
            m_1C0.z = local_8;
            return 1;
        }
        return 1;
    }

    int n = 0;
    int id = (int)m_api->v42(g_island, 0);
    if (id != -1)
    {
        VIDEO_ENTITY *e = (VIDEO_ENTITY *)m_api->v40((dword)id);
        m_targetIds[n++] = (long)e->id;
    }
    id = (int)m_api->v42(g_model, 0);
    if (id != -1)
    {
        VIDEO_ENTITY *e = (VIDEO_ENTITY *)m_api->v40((dword)id);
        m_targetIds[n++] = (long)e->id;
    }
    id = (int)m_api->v42(g_fort, 0);
    if (id != -1)
    {
        VIDEO_ENTITY *e = (VIDEO_ENTITY *)m_api->v40((dword)id);
        m_targetIds[n++] = (long)e->id;
    }
    m_targetIds[n] = -1;
    m_targetIds[n + 1] = m_160;
    m_targetIds[n + 2] = -1;

    if (m_160 == -1)
    {
        VIDEO_ENTITY *e = (VIDEO_ENTITY *)m_api->v40((dword)m_15C);
        if (e)
        {
            m_values.pos[1] = 0.5f;
            m_160 = m_15C;
            m_values.pos[0] = e->pos[0] - (float)sin(m_values.yaw) * m_168;
            m_values.pos[2] = e->pos[2] - (float)cos(m_values.yaw) * m_168;
        }
    }

    if (m_1E0 == 1)
    {
        VIDEO_ENTITY *e = (VIDEO_ENTITY *)m_api->v40((dword)m_15C);
        if (e)
        {
            m_1C0.x = e->pos[0];
            m_1C0.y = e->pos[1];
            m_1C0.z = e->pos[2];
            m_1E0 = 0;
        }
    }

    VIDEO_ENTITY *obj = (VIDEO_ENTITY *)m_api->v40((dword)m_15C);
    if (obj == 0)
    {
        float speed = 0.5f;
        if (GetAsyncKeyState(0x10) != 0)
            speed = 2.0f;
        local_10 = m_1C0.x;
        local_c = m_1C0.y;
        local_8 = m_1C0.z;
        if (m_1D8)
        {
            local_10 += (float)sin(m_values.yaw) * speed * dt;
            local_8 += (float)cos(m_values.yaw) * speed * dt;
        }
        if (m_1D9)
        {
            local_10 -= (float)sin(m_values.yaw) * speed * dt;
            local_8 -= (float)cos(m_values.yaw) * speed * dt;
        }
        if (m_1DC & 8)
        {
            local_10 -= (float)cos(m_values.yaw) * speed * dt;
            local_8 += (float)sin(m_values.yaw) * speed * dt;
        }
        if (m_1DC & 0x10)
        {
            local_10 += (float)cos(m_values.yaw) * speed * dt;
            local_8 -= (float)sin(m_values.yaw) * speed * dt;
        }
        if (m_1DC & 4)
            local_c -= speed * dt;
        if (m_1DC & 2)
            local_c += speed * dt;
    }
    else
    {
        m_168 =
            (m_1B0 + 2.0f
             - (float)fabs(obj->matrix[0] * m_matrix[8] + obj->matrix[1] * m_matrix[9] + obj->matrix[2] * m_matrix[10]))
            * obj->radius;
        m_service->s37(m_04);
        local_10 = obj->matrix[12] - m_168 * m_matrix[8];
        local_c = obj->matrix[13] - m_168 * m_matrix[9];
        local_8 = obj->matrix[14] - m_168 * m_matrix[10];
        if (m_api->v78(0) == 2)
        {
            if (m_1D9)
            {
                m_1B0 = dt + dt + m_1B0;
                if (m_1B0 > 2.0f)
                    m_1B0 = 2.0f;
            }
            if (m_1D8)
            {
                m_1B0 = m_1B0 - (dt + dt);
                if (m_1B0 < 0.0)
                    m_1B0 = 0.0f;
            }
        }
        int seaId = (int)m_api->v42(g_sea, 0);
        SEA_HEIGHT_API *sea = (SEA_HEIGHT_API *)m_api->v40((dword)seaId);
        if (sea)
        {
            float h = sea->GetHeight(local_10, local_8) + 0.1f;
            if (local_c < h)
                local_c = h;
        }
    }

    for (int iter = 0; iter < 10; ++iter)
    {
        float dx = m_1C0.x - local_10;
        float dy = m_1C0.y - local_c;
        float dz = m_1C0.z - local_8;
        if ((float)sqrt(dx * dx + dy * dy + dz * dz) <= 0.03f)
        {
            VIDEO_VEC3 cur;
            cur.x = m_1C0.x;
            cur.y = m_1C0.y;
            cur.z = m_1C0.z;
            VIDEO_VEC3 tgt;
            tgt.x = local_10;
            tgt.y = local_c;
            tgt.z = local_8;
            VIDEO_VEC3 hit = MoveTo(cur, tgt);
            local_10 = hit.x;
            local_c = hit.y;
            local_8 = hit.z;
            break;
        }
        float tx = local_10 - m_1C0.x;
        float ty = local_c - m_1C0.y;
        float tz = local_8 - m_1C0.z;
        float len = (float)sqrt(tx * tx + ty * ty + tz * tz);
        float nx = tx / len;
        float ny = ty / len;
        float nz = tz / len;
        VIDEO_VEC3 cur;
        cur.x = m_1C0.x;
        cur.y = m_1C0.y;
        cur.z = m_1C0.z;
        VIDEO_VEC3 cand;
        cand.x = nx * 0.03f + m_1C0.x;
        cand.y = ny * 0.03f + m_1C0.y;
        cand.z = nz * 0.03f + m_1C0.z;
        VIDEO_VEC3 moved = MoveTo(cur, cand);
        m_1C0.x = moved.x;
        m_1C0.y = moved.y;
        m_1C0.z = moved.z;
    }

    float ddx = m_1C0.x - local_10;
    float ddy = m_1C0.y - local_c;
    float ddz = m_1C0.z - local_8;
    if (0.03f < (float)sqrt(ddx * ddx + ddy * ddy + ddz * ddz))
    {
        local_10 = m_1C0.x;
        local_c = m_1C0.y;
        local_8 = m_1C0.z;
        if (obj != 0)
        {
            float dx = obj->matrix[12] - local_10;
            float dz = obj->matrix[14] - local_8;
            float len1 = (float)sqrt(dx * dx + dz * dz);
            float nx = dx / len1;
            float ny = 0.0f / len1;
            float nz = dz / len1;
            m_values.yaw = (nx < 0.0f) ? (float)(-acos(nz)) : (float)acos(nz);
            float dx2 = obj->matrix[12] - local_10;
            float dy2 = obj->matrix[13] - local_c;
            float dz2 = obj->matrix[14] - local_8;
            float len2 = (float)sqrt(dx2 * dx2 + dy2 * dy2 + dz2 * dz2);
            float ux2 = dx2 / len2;
            float uy2 = dy2 / len2;
            float uz2 = dz2 / len2;
            m_values.pitch = (float)acos(uz2 * nz + uy2 * ny + ux2 * nx);
        }
    }

    m_1C0.x = local_10;
    m_1C0.y = local_c;
    m_1C0.z = local_8;
    m_values.pos[0] = local_10;
    m_values.pos[1] = local_c;
    m_values.pos[2] = local_8;
    return 1;
}

#pragma optimize("y", on)

dword VideoCamera::f5(dword msg, dword wparam, dword lparam)
{
    switch (msg)
    {
        case 0x100:
        {
            switch (wparam)
            {
                case 17:
                    m_1DC |= 1u;
                    if (!m_1AD)
                        return 0;
                    (VAPI_EVENT_OF(m_api))(m_api, 14, m_1CC, -1, g_lKeyDown, 1);
                    return 0;

                case 70:
                {
                    if (m_1AD)
                        return 0;
                    if (m_15C == -1)
                    {
                        VIDEO_ENTITY *e = (VIDEO_ENTITY *)m_api->v40((dword)m_160);
                        m_15C = m_160;
                        if (!e)
                            return 0;
                        m_168 = (m_1B0 + 2.0f
                                 - (float)fabs(e->matrix[0] * m_matrix[8] + e->matrix[1] * m_matrix[9]
                                               + e->matrix[2] * m_matrix[10]))
                                * e->radius;
                        m_service->s37(m_04);
                        m_values.pos[0] = e->matrix[12] - m_168 * m_matrix[8];
                        m_values.pos[1] = e->matrix[13] - m_168 * m_matrix[9];
                        m_values.pos[2] = e->matrix[14] - m_168 * m_matrix[10];
                        return 0;
                    }
                    m_15C = -1;
                    return 0;
                }

                case 81:
                {
                    m_15C = m_160;
                    if (m_1AD)
                    {
                        m_1AD = 0;
                        if (m_1CC > 0)
                            (VAPI_EVENT_OF(m_api))(m_api, 13, m_1CC, -1, g_llEnter, 0, 0);
                        VIDEO_ENTITY *oldObj = (VIDEO_ENTITY *)m_api->v40((dword)m_20);
                        m_1B4.x = m_values.pos[0];
                        m_1B4.y = m_values.pos[1];
                        m_1B4.z = m_values.pos[2];
                        m_20 = -1;
                        VIDEO_ENTITY *newObj = (VIDEO_ENTITY *)m_api->v40((dword)m_15C);
                        if (!newObj)
                            return 0;
                        m_168 = (m_1B0 + 2.0f
                                 - (float)fabs(newObj->matrix[0] * m_matrix[8] + newObj->matrix[1] * m_matrix[9]
                                               + newObj->matrix[2] * m_matrix[10]))
                                * newObj->radius;
                        m_service->s37(m_04);
                        m_1C0.x = oldObj->matrix[8] * m_values.pos[2] + oldObj->matrix[4] * m_values.pos[1]
                                  + oldObj->matrix[0] * m_values.pos[0] + oldObj->matrix[12];
                        m_1C0.y = oldObj->matrix[9] * m_values.pos[2] + oldObj->matrix[5] * m_values.pos[1]
                                  + oldObj->matrix[1] * m_values.pos[0] + oldObj->matrix[13];
                        m_1C0.z = oldObj->matrix[10] * m_values.pos[2] + oldObj->matrix[6] * m_values.pos[1]
                                  + oldObj->matrix[2] * m_values.pos[0] + oldObj->matrix[14];
                        m_values.pos[0] = newObj->matrix[12] - m_168 * m_matrix[8];
                        m_values.pos[1] = newObj->matrix[13] - m_168 * m_matrix[9];
                        m_values.pos[2] = newObj->matrix[14] - m_168 * m_matrix[10];
                        return 0;
                    }
                    VIDEO_ENTITY *e = (VIDEO_ENTITY *)m_api->v40((dword)m_164);
                    if (!e)
                        return 0;
                    if (m_1B4.x + m_1B4.y + m_1B4.z == 0.0)
                    {
                        float *verts;
                        unsigned short *idx;
                        m_service->s21(&verts, &idx, e->handle, 0);
                        float sz = 0;
                        float sy = 0;
                        float sx = 0;
                        for (int i = 0; i < 3; ++i)
                        {
                            int idxv = idx[i];
                            sx += verts[idxv * 10 + 0];
                            sy += verts[idxv * 10 + 1];
                            sz += verts[idxv * 10 + 2];
                        }
                        m_values.pos[0] = sx * 0.33333334f;
                        m_values.pos[1] = sy * 0.33333334f;
                        m_values.pos[2] = sz * 0.33333334f;
                    }
                    else
                    {
                        m_values.pos[0] = m_1B4.x;
                        m_values.pos[1] = m_1B4.y;
                        m_values.pos[2] = m_1B4.z;
                    }
                    m_1C0.x = m_values.pos[0];
                    m_1C0.y = m_values.pos[1];
                    m_1C0.z = m_values.pos[2];
                    m_20 = m_164;
                    m_1AD = 1;
                    (VAPI_EVENT_OF(m_api))(m_api, 13, m_1CC, -1, g_llLeave, 1, 0);
                    return 0;
                }

                case 84:
                {
                    dword id = m_api->v42(g_ship, 0);
                    VIDEO_ENTITY *e;
                    for (;;)
                    {
                        e = (VIDEO_ENTITY *)m_api->v40(id);
                        if (e)
                        {
                            VIDEO_OWNER *owner = e->owner;
                            if (owner && owner->state == 1)
                                break;
                        }
                        id = m_api->v43();
                        if ((long)id <= 0)
                            return 0;
                    }
                    e->pos[0] = m_values.pos[0];
                    e->pos[2] = m_values.pos[2];
                    e->yaw = m_values.yaw;
                    return 0;
                }

                case 96:
                {
                    dword ev = (VAPI_EVENT_RET_OF(m_api))(m_api, 14, 0, m_160, g_fireFmt, m_04, m_matrix[12],
                                                          m_matrix[13], m_matrix[14], -m_104[0], m_104[1], 8.0, 50.0);
                    m_api->v35(g_cannonball, (dword)-1, ev);
                    return 0;
                }

                case 98:
                    m_1DC |= 4u;
                    return 0;
                case 100:
                    m_1DC |= 8u;
                    return 0;
                case 102:
                    m_1DC |= 0x10u;
                    return 0;
                case 104:
                    m_1DC |= 2u;
                    return 0;

                case 115:
                {
                    if (m_270 || m_1F0 == -1)
                        return 0;
                    int i = 0;
                    while (true)
                    {
                        sprintf(m_filename, g_videoFmt, i);
                        if (_access(m_filename, 0) == -1)
                            break;
                        ++i;
                    }
                    SHORT shift = GetAsyncKeyState(0x10);
                    bool shiftDown = shift != 0;
                    if (shiftDown)
                        ShowCursor(1);
                    m_270 = m_writer.Open(m_filename, m_1E4, m_1E8, (byte)shiftDown);
                    if (shiftDown)
                        ShowCursor(0);
                    m_api->v77(0, 0);
                    if (!m_270)
                        return 0;
                    void *evObj = m_api->v60(-1);
                    (VAPI_EVENT_OF((VAPI *)evObj))((VAPI *)evObj, 0x23, 2, -1, g_lRecordStart, 40);
                    return 0;
                }

                case 116:
                {
                    if (!m_270)
                        return 0;
                    void *evObj = m_api->v60(-1);
                    (VAPI_EVENT_OF((VAPI *)evObj))((VAPI *)evObj, 0x23, 2, -1, g_lRecordStop, -1);
                    m_writer.Close();
                    m_270 = 0;
                    return 0;
                }

                default:
                    return 0;
            }
        }

        case 0x101:
        {
            switch (wparam)
            {
                case 17:
                    m_1DC &= ~1u;
                    (VAPI_EVENT_OF(m_api))(m_api, 14, m_1CC, -1, g_lKeyUp, 0);
                    return 0;
                case 98:
                    m_1DC &= ~4u;
                    return 0;
                case 100:
                    m_1DC &= ~8u;
                    return 0;
                case 102:
                    m_1DC &= ~0x10u;
                    return 0;
                case 104:
                    m_1DC &= ~2u;
                    return 0;
                default:
                    return 0;
            }
        }

        case 0x200:
        {
            if (!m_1AC)
                return 0;
            VIDEO_ENTITY *obj = (VIDEO_ENTITY *)m_api->v40((dword)m_15C);
            dword point[2];
            m_api->v78(point);
            float zoom = (m_1D4 - 0.3f) * 0.8333333f + 0.25f;
            long dx = (long)(lparam & 0xFFFF) - (long)point[0];
            long dy = (long)(lparam >> 16) - (long)point[1];
            float ax = (float)dx * zoom * m_158;
            float ay = (float)dy * zoom * m_158;
            if (m_1AD)
            {
                m_values.yaw = ax + m_values.yaw;
                m_values.pitch = (float)dy * zoom * m_158 + m_values.pitch;
                if (m_values.pitch > 0.67f)
                    m_values.pitch = 0.67f;
                if (m_values.pitch < -1.6f)
                    m_values.pitch = -1.6f;
                return 0;
            }
            m_values.yaw = ax + m_values.yaw;
            if (!obj)
            {
                m_values.pitch = ay + m_values.pitch;
                return 0;
            }
            m_values.pitch = ay * 0.5f + m_values.pitch;
            if (m_values.pitch > 0.32f)
                m_values.pitch = 0.32f;
            if (m_values.pitch < -0.4f)
                m_values.pitch = -0.4f;
            return 0;
        }

        case 0x201:
            m_1D8 = 1;
            return 0;

        case 0x202:
            m_1D8 = 0;
            return 0;

        case 0x204:
            m_1D9 = 1;
            return 0;

        case 0x205:
            m_1D9 = 0;
            return 0;

        case 0x207:
            if (m_api->v78(0) == 1)
            {
                m_api->v77(2, 0);
                m_1AC = 1;
            }
            else
            {
                m_api->v77(1, 0);
                m_1AC = 0;
            }
            return 0;

        default:
            return 0;
    }
}

dword VideoCamera::ProcessMessage(MESSAGE *message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    VIDEO_MESSAGE_CURSOR cursor;
    cursor.words = &message->reserved;

    switch (head.type)
    {
        case 0x0E:
        {
            memcpy(&m_1C0, cursor.words, sizeof(m_1C0));
            m_values.pos[0] = m_1C0.x;
            m_values.pos[1] = m_1C0.y;
            m_values.pos[2] = m_1C0.z;
            m_values.pitch = cursor.floats[3];
            m_values.yaw = cursor.floats[4];
            m_values.roll = cursor.floats[5];
            return 1;
        }

        case 0x13:
        {
            m_1AD = 0;
            if (m_1CC > 0)
                (VAPI_EVENT_OF(m_api))(m_api, 13, m_1CC, -1, g_llMsg2, 0, 0);
            m_1B4 = VIDEO_VEC3(m_values.pos[0], m_values.pos[1], m_values.pos[2]);
            m_20 = -1;

            VIDEO_ENTITY *obj = (VIDEO_ENTITY *)m_api->v40((dword)m_15C);
            if (obj)
            {
                m_168 = (m_1B0 + 2.0f
                         - (float)fabs(obj->matrix[1] * m_matrix[9] + obj->matrix[0] * m_matrix[8]
                                       + obj->matrix[2] * m_matrix[10]))
                        * obj->radius;
                m_service->s37(m_04);
                m_values.pos[0] = obj->matrix[12] - m_168 * m_matrix[8];
                m_values.pos[1] = obj->matrix[13] - m_168 * m_matrix[9];
                m_values.pos[2] = obj->matrix[14] - m_168 * m_matrix[10];

                int seaId = (int)m_api->v42(g_seaMsg, 0);
                SEA_HEIGHT_API *sea = (SEA_HEIGHT_API *)m_api->v40((dword)seaId);
                if (sea)
                {
                    float h = sea->GetHeight(m_values.pos[0], m_values.pos[2]) + 0.1f;
                    if (m_values.pos[1] < h)
                        m_values.pos[1] = h;
                }
            }

            VIDEO_VIEW *view = (VIDEO_VIEW *)m_api->v75(0);
            if (!view)
                return 1;

            float x = m_values.pos[0];
            float y = m_values.pos[1];
            float z = m_values.pos[2];
            view->x = x;
            view->y = y;
            view->z = z;

            if (obj)
            {
                float dx = obj->matrix[12] - view->x;
                float dy = y - view->y;
                float dz = obj->matrix[14] - view->z;
                float len1 = (float)sqrt(dz * dz + dy * dy + dx * dx);
                float nx = dx / len1;
                float ny = dy / len1;
                float nz = dz / len1;
                m_values.yaw = (nx < 0.0f) ? (float)(-acos(nz)) : (float)acos(nz);
                float dx2 = obj->matrix[12] - view->x;
                float dy2 = obj->matrix[13] - view->y;
                float dz2 = obj->matrix[14] - view->z;
                float len2 = (float)sqrt(dz2 * dz2 + dy2 * dy2 + dx2 * dx2);
                float ux2 = dx2 / len2;
                float uy2 = dy2 / len2;
                float uz2 = dz2 / len2;
                m_values.pitch = (float)acos(uz2 * nz + uy2 * ny + ux2 * nx);
            }

            view->pitch = m_values.pitch;
            view->yaw = m_values.yaw;
            view->roll = m_values.roll;
            return 1;
        }

        case 0x14:
            m_158 = cursor.floats[0];
            return 1;

        case 0x17:
            m_api->v77(2, 0);
            return 1;

        case 0x7EA:
        {
            if (cursor.words[0] != 0)
            {
                m_164 = (long)cursor.words[1];
                return 1;
            }
            m_15C = (long)cursor.words[1];
            m_160 = (long)cursor.words[1];
            if (m_1CC < 0)
            {
                m_1CC = (long)m_api->v35(g_targetMsg, 0x40, 0);
                if (m_15C > 0 && m_1CC > 0)
                {
                    VIDEO_ENTITY *dst = (VIDEO_ENTITY *)m_api->v40((dword)m_1CC);
                    VIDEO_ENTITY *src = (VIDEO_ENTITY *)m_api->v40((dword)m_15C);
                    if (dst && src)
                    {
                        dst->owner = src->owner;
                        return 1;
                    }
                }
            }
            return 1;
        }

        case 0x7ED:
            (VAPI_EVENT_OF(m_api))(m_api, 13, m_1CC, -1, g_llMsg, cursor.words[0], 0);
            return 1;

        default:
            return 1;
    }
}

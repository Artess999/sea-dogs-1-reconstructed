#include <windows.h>
#include <math.h>
#include "CAMERA_FOLLOW.h"

static const char g_funcExecuteName[] = "Camera::Execute(DWORD time)";
static const char g_funcProcessName[] =
    "Camera::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)";
static const char g_funcProcessDataName[] =
    "Camera::ProcessMessage(BYTE* pData)";
const char g_funcMoveName[] =
    "Camera::Move(CVECTOR prev_pos, CVECTOR pos)";
const char g_funcTraceName[] =
    "Camera::trace(long geoid, Vertex3DF** _vrt, Triangle3DF** _trg, CVECTOR *pos)";

// Module string data, declaration order matches the reference .data block.
static char g_ll[] = "ll";
static char g_target[] = "target";
static char g_island[] = "island";
static char g_model[] = "model";
static char g_fort[] = "fort";
static char g_sea[] = "sea";
static char g_coordinator[] = "coordinator";
static char g_ship[] = "ship";
static char g_ballistic[] = "ballistic";
static char g_fireFmt[] = "l_fff_ff_ff";
static char g_llA[] = "ll";
static char g_llB[] = "ll";
static char g_lA[] = "l";
static char g_lB[] = "l";
static char g_llC[] = "ll";
static char g_targetMsg[] = "target";
static char g_llD[] = "ll";
static char g_seaMsg[] = "sea";
char g_geometryError[] = "a head of geometry does not exists";
static char g_llE[] = "ll";

void *g_log = 0;
static char g_eventData[4];

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new CAMERA_FOLLOW;
}

dword CAMERA_FOLLOW::Init(void * _API)
{
    CAMERA_FOLLOW_API *api = (CAMERA_FOLLOW_API *)_API;
    g_log = api->v12();
    m_1F4 = api;
    if (!m_1F4)
        return 0;

    m_1F8 = (CAMERA_FOLLOW_SERVICE *)m_1F4->v59(m_1F4->v50(2));
    if (!m_1F8)
        return 0;

    m_1FC = (CAMERA_FOLLOW_VIEW_API *)m_1F4->v59(m_1F4->v50(3));
    if (!m_1FC)
        return 0;

    void *sys = m_1F4->v60((void *)-1);
    if (!sys)
        return 0;

    m_200 = (CAMERA_FOLLOW_CONTROLS *)
        (VAPI_EVENT_OF((VAPI_DISPATCH_OBJECT *)sys))(sys, 0xBD4, 0, 0,
                                                     g_eventData);

    m_1C4.x = 0.0f;
    m_1C4.y = 0.0f;
    m_1C4.z = 0.0f;
    m_1B8.x = 0.0f;
    m_1B8.y = 0.0f;
    m_1B8.z = 0.0f;

    m_flags = 0x15;
    m_40 = 1;
    m_16C = 2.0f;
    m_15C = 0.002f;
    m_168 = -1;
    m_164 = -1;
    m_160 = -1;
    m_1B0 = 1;
    m_1B1 = 0;
    m_1B2 = 0;
    m_values.pos[0] = 0.0f;
    m_values.pos[1] = 0.2f;
    m_values.pos[2] = 0.0f;
    m_1B4 = 1.0f;
    m_1D4 = 0.03f;

    m_1F4->v77(2, 0);
    m_1F4->v62(1, m_04, 2);

    CAMERA_VIEW_DESC desc;
    desc.mode = 4;
    desc.handle = m_04;
    desc.flag = -1;
    m_1D0 = -1;
    m_1D8 = 1.2f;
    m_1E4 = 1;
    m_1DD = 0;
    m_1DC = 0;
    m_1E0 = 0;
    m_1F4->v71(0, &desc);

    m_158 = m_1F4->v31();
    if (!m_158)
        return 0;
    m_1EC = 0.0f;
    m_1F0 = 0;
    return 1;
}

dword CAMERA_FOLLOW::Realize(dword delta)
{
    try
    {
        float dt = (float)delta * 0.001f;
        if (m_1D0 > 0 && m_1D8 != 1.2f)
        {
            (VAPI_EVENT_OF((VAPI_DISPATCH_OBJECT *)m_1F4))(
                m_1F4, 13, m_1D0, -1, g_ll, 0, 0);
        }

        if ((m_1B1 == 0 && m_160 != -1) || (m_1E0 & 1) == 0)
        {
            m_1D8 = m_1D8 + dt * 1.5f;
            if (m_1D8 > 1.2f)
                m_1D8 = 1.2f;
        }
        else
        {
            m_1D8 = m_1D8 - dt * 1.5f;
            if (m_1D8 < 0.3f)
                m_1D8 = 0.3f;
        }

        if (m_1B1)
            m_1F8->s15(0.2f - (m_1D8 - 0.3f) * 0.2111111f);

        CAMERA_VIEW_DESC desc;
        desc.mode = 8;
        desc.scale = m_1D8;
        m_1F4->v71(0, &desc);

        CVECTOR angles;
        angles.x = m_104[0];
        angles.y = m_104[1];
        angles.z = m_104[2];
        CVECTOR viewPos;
        viewPos.x = m_matrix[12];
        viewPos.y = m_matrix[13];
        viewPos.z = m_matrix[14];
        m_1FC->v05(viewPos, angles);

        if (m_1B1 == 0)
        {
            int n = 0;
            int id = (int)m_1F4->v42(g_island, 0);
            if (id != -1)
            {
                CAMERA_ENTITY *e = (CAMERA_ENTITY *)m_1F4->v40((dword)id);
                m_targetIds[n++] = e->id;
            }
            id = (int)m_1F4->v42(g_model, 0);
            if (id != -1)
            {
                CAMERA_ENTITY *e = (CAMERA_ENTITY *)m_1F4->v40((dword)id);
                m_targetIds[n++] = e->id;
            }
            id = (int)m_1F4->v42(g_fort, 0);
            if (id != -1)
            {
                CAMERA_ENTITY *e = (CAMERA_ENTITY *)m_1F4->v40((dword)id);
                m_targetIds[n++] = e->id;
            }
            m_targetIds[n++] = -1;
            m_targetIds[n++] = m_164;
            m_targetIds[n++] = -1;

            if (m_164 == -1)
            {
                CAMERA_ENTITY *e =
                    (CAMERA_ENTITY *)m_1F4->v40((dword)m_160);
                if (e)
                {
                    m_values.pos[0] = e->pos[0] -
                        (float)sin(m_values.yaw) * m_16C;
                    m_values.pos[1] = 0.5f;
                    m_values.pos[2] = e->pos[2] -
                        (float)cos(m_values.yaw) * m_16C;
                    m_164 = m_160;
                }
            }

            if (m_1E4 == 1)
            {
                CAMERA_ENTITY *e =
                    (CAMERA_ENTITY *)m_1F4->v40((dword)m_160);
                if (e)
                {
                    m_1C4.x = e->pos[0];
                    m_1C4.y = e->pos[1];
                    m_1C4.z = e->pos[2];
                    m_1E4 = 0;
                }
            }

            CVECTOR localPos;
            localPos.x = m_1C4.x;
            localPos.y = m_1C4.y;
            localPos.z = m_1C4.z;

            CAMERA_ENTITY *obj =
                (CAMERA_ENTITY *)m_1F4->v40((dword)m_160);
            if (obj == 0)
            {
                float speed = 0.5f;
                if (m_1E0 & 0x20)
                    speed = 2.0f;
                if (m_1DC)
                {
                    localPos.x += (float)sin(m_values.yaw) * speed * dt;
                    localPos.z += (float)cos(m_values.yaw) * speed * dt;
                }
                if (m_1DD)
                {
                    localPos.x -= (float)sin(m_values.yaw) * speed * dt;
                    localPos.z -= (float)cos(m_values.yaw) * speed * dt;
                }
                if (m_1E0 & 8)
                {
                    localPos.x -= (float)cos(m_values.yaw) * speed * dt;
                    localPos.z += (float)sin(m_values.yaw) * speed * dt;
                }
                if (m_1E0 & 0x10)
                {
                    localPos.x += (float)cos(m_values.yaw) * speed * dt;
                    localPos.z -= (float)sin(m_values.yaw) * speed * dt;
                }
                if (m_1E0 & 4)
                    localPos.y -= speed * dt;
                if (m_1E0 & 2)
                    localPos.y += speed * dt;
            }
            else
            {
                if (m_1B2)
                    m_values.yaw = obj->yaw - m_1E8;

                float dot = obj->matrix[0] * m_matrix[8] +
                            obj->matrix[1] * m_matrix[9] +
                            obj->matrix[2] * m_matrix[10];
                m_16C = (m_1B4 + 2.0f - (float)fabs(dot)) * obj->radius;
                m_1F8->s37(m_04);
                localPos.x = obj->matrix[12] - m_16C * m_matrix[8];
                localPos.y = obj->matrix[13] - m_16C * m_matrix[9];
                localPos.z = obj->matrix[14] - m_16C * m_matrix[10];

                if (m_1F4->v78(0) == 2)
                {
                    if (m_1DD)
                    {
                        m_1B4 = dt + dt + m_1B4;
                        float limit = 1.0f / obj->radius;
                        if (limit < m_1B4)
                            m_1B4 = limit;
                    }
                    if (m_1DC)
                    {
                        m_1B4 = m_1B4 - (dt + dt);
                        if (m_1B4 < 0.0f)
                            m_1B4 = 0.0f;
                    }
                }

                int seaId = (int)m_1F4->v42(g_sea, 0);
                CAMERA_FOLLOW_SEA *sea =
                    (CAMERA_FOLLOW_SEA *)m_1F4->v40((dword)seaId);
                if (sea)
                {
                    float h = sea->GetHeight(localPos.x, localPos.z) + 0.1f;
                    if (localPos.y < h)
                        localPos.y = h;
                }
            }

            m_1F8->s15(0.03f);

            float dx = m_1C4.x - localPos.x;
            float dy = m_1C4.y - localPos.y;
            float dz = m_1C4.z - localPos.z;
            if ((float)sqrt(dx * dx + dy * dy + dz * dz) < 6.0f)
            {
                CVECTOR dir0;
                dir0.x = 0.0f;
                dir0.y = 0.0f;
                dir0.z = 0.0f;
                CVECTOR dir1;
                dir1.x = 0.03f;
                dir1.y = 0.03f;
                dir1.z = 0.03f;
                int count;
                CAMERA_MESH_ENTRY *found = m_1F8->s31(
                    &m_1C4, &dir0, &dir1, &count, 0x1c, m_targetIds);
                if (found != 0)
                {
                    while (found != 0)
                    {
                        m_1C4.z += 0.03f;
                        found = m_1F8->s31(&m_1C4, &dir0, &dir1, &count,
                                           0x1c, m_targetIds);
                    }
                }

                int iter;
                for (iter = 0; iter < 0x14; ++iter)
                {
                    float ddx = m_1C4.x - localPos.x;
                    float ddy = m_1C4.y - localPos.y;
                    float ddz = m_1C4.z - localPos.z;
                    if ((float)sqrt(ddx * ddx + ddy * ddy + ddz * ddz)
                        <= 0.03f)
                    {
                        CVECTOR moved = Move(m_1C4, localPos);
                        localPos = moved;
                        break;
                    }

                    float tx = localPos.x - m_1C4.x;
                    float ty = localPos.y - m_1C4.y;
                    float tz = localPos.z - m_1C4.z;
                    float len = (float)sqrt(tx * tx + ty * ty + tz * tz);
                    float nx = tx / len;
                    float ny = ty / len;
                    float nz = tz / len;
                    CVECTOR cand;
                    cand.x = nx * 0.03f + m_1C4.x;
                    cand.y = ny * 0.03f + m_1C4.y;
                    cand.z = nz * 0.03f + m_1C4.z;
                    CVECTOR moved = Move(m_1C4, cand);
                    m_1C4 = moved;
                }

                float ex = m_1C4.x - localPos.x;
                float ey = m_1C4.y - localPos.y;
                float ez = m_1C4.z - localPos.z;
                if ((float)sqrt(ex * ex + ey * ey + ez * ez) > 0.03f)
                {
                    localPos.x = m_1C4.x;
                    localPos.y = m_1C4.y;
                    localPos.z = m_1C4.z;
                    if (obj != 0)
                    {
                        float dx1 = obj->matrix[12] - localPos.x;
                        float dz1 = obj->matrix[14] - localPos.z;
                        float len1 = (float)sqrt(dx1 * dx1 + dz1 * dz1);
                        float nx = dx1 / len1;
                        float ny = 0.0f / len1;
                        float nz = dz1 / len1;
                        if (nx < 0.0f)
                            m_values.yaw = -(float)acos(nz);
                        else
                            m_values.yaw = (float)acos(nz);

                        float dx2 = obj->matrix[12] - localPos.x;
                        float dy2 = obj->matrix[13] - localPos.y;
                        float dz2 = obj->matrix[14] - localPos.z;
                        float len2 =
                            (float)sqrt(dx2 * dx2 + dy2 * dy2 + dz2 * dz2);
                        float ux = dx2 / len2;
                        float uy = dy2 / len2;
                        float uz = dz2 / len2;
                        double d = ux * nx + uy * ny + uz * nz;
                        if (d < -1.0)
                            d = -1.0;
                        if (d > 1.0)
                            d = 1.0;
                        m_values.pitch = (float)acos(d);
                    }
                }
            }

            m_values.pos[0] = localPos.x;
            m_values.pos[1] = localPos.y;
            m_values.pos[2] = localPos.z;
            m_1C4 = localPos;
        }
        else
        {
            CAMERA_ENTITY *obj =
                (CAMERA_ENTITY *)m_1F4->v40((dword)m_168);
            if (m_1B0 && obj)
            {
                CAMERA_ENTITY *oldObj =
                    (CAMERA_ENTITY *)m_1F4->v40((dword)m_164);
                if (oldObj)
                {
                    float dot = oldObj->matrix[8] * m_matrix[8] +
                                oldObj->matrix[9] * m_matrix[9] +
                                oldObj->matrix[10] * m_matrix[10];
                    float f = dot - 1.0f;
                    m_values.roll = f * oldObj->roll;
                    m_values.pitch = f * oldObj->pitch + m_1EC;
                }

                CVECTOR localPos;
                localPos.x = m_1C4.x;
                localPos.y = m_1C4.y;
                localPos.z = m_1C4.z;
                float speed = 0.15f;
                if (m_1E0 & 0x20)
                    speed = 0.5f;
                if (m_1B0)
                {
                    if (m_1DC)
                    {
                        localPos.x += (float)sin(m_values.yaw) * speed * dt;
                        localPos.z += (float)cos(m_values.yaw) * speed * dt;
                    }
                    if (m_1B0 && m_1DD)
                    {
                        localPos.x -= (float)sin(m_values.yaw) * speed * dt;
                        localPos.z -= (float)cos(m_values.yaw) * speed * dt;
                    }
                }
                if (m_1E0 & 2)
                {
                    m_1D4 = dt * 0.06f + m_1D4;
                    if (m_1D4 > 0.06f)
                        m_1D4 = 0.06f;
                }
                if (m_1E0 & 4)
                {
                    m_1D4 = m_1D4 - dt * 0.06f;
                    if (m_1D4 < 0.0f)
                        m_1D4 = 0.0f;
                }

                Vertex3DF *outV = 0;
                Triangle3DF *outT = 0;
                float dist = trace(obj->handle, &outV, &outT, &localPos);
                if (1.0f < dist)
                {
                    float bestT = 1.0f;
                    CVECTOR bestPos = localPos;
                    long parts = m_1F8->s20(obj->handle);
                    int part;
                    for (part = 0; part < parts; ++part)
                    {
                        Vertex3DF *meshVerts;
                        unsigned short *meshIdx;
                        CAMERA_MESH_INFO *mesh = m_1F8->s21(
                            &meshVerts, &meshIdx, obj->handle,
                            (dword)part);
                        int triCount = mesh->count;
                        int t;
                        for (t = 0; t < triCount; ++t)
                        {
                            int edge;
                            for (edge = 0; edge < 3; ++edge)
                            {
                                int next = edge + 1;
                                if (next == 3)
                                    next = 0;
                                Vertex3DF *v0 =
                                    &meshVerts[meshIdx[t * 3 + edge]];
                                Vertex3DF *v1 =
                                    &meshVerts[meshIdx[t * 3 + next]];

                                float ez = v1->pos.z - v0->pos.z;
                                float ex = v1->pos.x - v0->pos.x;
                                float nz = -ez;
                                float nx = 0.0f;
                                float ny = 0.0f;
                                float elen = (float)sqrt(nz * nz + ex * ex);
                                nz = nz / elen;
                                ny = 0.0f / elen;
                                nx = ex / elen;
                                float plane = nx * v0->pos.z + nz * v0->pos.x;
                                float dTarget = (nz * localPos.x +
                                                 nx * localPos.z +
                                                 ny * localPos.y) - plane;
                                float dCur = (nz * m_1C4.x +
                                              nx * m_1C4.z +
                                              ny * m_1C4.y) - plane;
                                float tHit = dTarget / (dTarget - dCur);
                                if (0.0f <= tHit && tHit <= bestT)
                                {
                                    float dz2 = m_1C4.z - localPos.z;
                                    float dy2 = m_1C4.y - localPos.y;
                                    float dx2 = m_1C4.x - localPos.x;
                                    float ez2 = 0.0f - dz2;
                                    float ex2 = dx2 - 0.0f;
                                    float len2 = (float)sqrt(ez2 * ez2 +
                                                             ex2 * ex2);
                                    float nz2 = ez2 / len2;
                                    float ny2 = 0.0f / len2;
                                    float nx2 = ex2 / len2;
                                    float plane2 = nx2 * localPos.x +
                                                   nz2 * localPos.z;
                                    float d1 = (nx2 * v0->pos.z + nz2 * v0->pos.x +
                                                ny2 * v0->pos.y) - plane2;
                                    float d2 = (nx2 * v1->pos.z + nz2 * v1->pos.x +
                                                ny2 * v1->pos.y) - plane2;
                                    float t2 = d1 / (d1 - d2);
                                    if (0.0f <= t2 && t2 <= 1.0f)
                                    {
                                        if (0.0f < dCur)
                                        {
                                            nx = -nx;
                                            ny = -ny;
                                            nz = -nz;
                                        }
                                        float dz3 = m_1C4.z - localPos.z;
                                        float dy3 = m_1C4.y - localPos.y;
                                        float dx3 = m_1C4.x - localPos.x;
                                        float hx = dx3 * tHit;
                                        float hy = dy3 * tHit;
                                        float hz = dz3 * tHit;
                                        float nz3 = nz * 1.01f;
                                        float ny3 = ny * 1.01f;
                                        float nx3 = nx * 1.01f;
                                        float dot = hz * nz +
                                                    nx * hx + ny * hy;
                                        float hitx = nx3 * dot + localPos.x;
                                        float hity = ny3 * dot + localPos.y;
                                        float hitz = nz3 * dot + localPos.z;
                                        bestT = tHit;
                                        bestPos.x = hitx;
                                        bestPos.y = hity;
                                        bestPos.z = hitz;
                                    }
                                }
                            }
                        }
                    }

                    localPos = bestPos;
                    dist = trace(obj->handle, &outV, &outT, &localPos);
                    if (1.0f < dist)
                    {
                        localPos.x = m_1C4.x;
                        localPos.y = m_1C4.y;
                        localPos.z = m_1C4.z;
                    }
                    else
                    {
                        localPos.y = dist + m_1D4;
                    }
                }
                else
                {
                    localPos.y = dist + m_1D4;
                }

                m_values.pos[0] = localPos.x;
                m_values.pos[1] = localPos.y;
                m_values.pos[2] = localPos.z;
                m_1F8->s37(m_04);
                dword targetId = m_1F4->v42(g_target, 0);
                m_1F8->s37(targetId);
                m_1C4 = localPos;
            }
        }
        return 1;
    }
    catch (char *e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcExecuteName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcExecuteName);
        throw;
    }
}

dword CAMERA_FOLLOW::f5(dword Msg, dword wParam, dword lParam)
{
    try
    {
        if (!m_1F0)
        {
            m_1F0 = (CAMERA_FOLLOW_COORDINATOR *)
                m_1F4->v40(m_1F4->v42(g_coordinator, 0));
        }

        if (GetAsyncKeyState(0x11) != 0 && Msg == 0x100 && wParam == 'L' &&
            m_1F0 != 0 && (m_1F0->v13(13) & 0x10) != 0)
        {
            dword id = m_1F4->v42(g_ship, 0);
            while (true)
            {
                CAMERA_ENTITY *e = (CAMERA_ENTITY *)m_1F4->v40(id);
                CAMERA_OWNER *owner = e ? e->owner : 0;
                if (e && owner && owner->state == 1)
                {
                    e->pos[0] = m_values.pos[0];
                    e->pos[2] = m_values.pos[2];
                    e->yaw = m_values.yaw;
                    return 0;
                }
                id = m_1F4->v43();
                if ((int)id <= 0)
                    break;
            }
        }

        bool ctrl = GetAsyncKeyState(0x11) != 0;
        if (Msg == 0x100)
        {
            if (ctrl && wParam == 'F')
            {
                if (m_1F0 != 0 && (m_1F0->v13(13) & 0x20) != 0 &&
                    !m_1B1)
                {
                    if (m_160 == -1)
                    {
                        m_160 = m_164;
                        CAMERA_ENTITY *e = (CAMERA_ENTITY *)
                            m_1F4->v40((dword)m_164);
                        if (e)
                        {
                            float dot = e->matrix[0] * m_matrix[8] +
                                        e->matrix[1] * m_matrix[9] +
                                        e->matrix[2] * m_matrix[10];
                            m_16C = (m_1B4 + 2.0f -
                                     (float)fabs(dot)) * e->radius;
                            m_1F8->s37(m_04);
                            m_values.pos[0] = e->matrix[12] -
                                              m_16C * m_matrix[8];
                            m_values.pos[1] = e->matrix[13] -
                                              m_16C * m_matrix[9];
                            m_values.pos[2] = e->matrix[14] -
                                              m_16C * m_matrix[10];
                        }
                    }
                    else
                    {
                        m_160 = -1;
                    }
                }
            }
            else if (wParam == 0x60)
            {
                if (m_1F0 != 0 && (m_1F0->v13(13) & 4) != 0)
                {
                    dword bId = m_1F4->v35(g_ballistic, 0x21, 0);
                    (VAPI_EVENT_OF((VAPI_DISPATCH_OBJECT *)m_1F4))(
                        m_1F4, 0xE, bId, m_04, g_fireFmt, m_34,
                        m_matrix[12], m_matrix[13], m_matrix[14],
                        -m_104[0], m_104[1], 8.0, 50.0);
                }
            }
        }

        if (Msg == 0x100)
        {
            if (m_200->Find(0, (int)wParam) == 9)
            {
                m_160 = m_164;
                if (m_1B1)
                {
                    m_values.yaw = m_104[1];
                    m_values.roll = 0.0f;
                    m_1B1 = 0;
                    if (m_1D0 > 0)
                    {
                        (VAPI_EVENT_OF((VAPI_DISPATCH_OBJECT *)m_1F4))(
                            m_1F4, 13, m_1D0, -1, g_llA, 0, 0);
                    }
                    CAMERA_ENTITY *oldObj = (CAMERA_ENTITY *)
                        m_1F4->v40((dword)m_20);
                    m_20 = -1;
                    m_1B8.x = m_values.pos[0];
                    m_1B8.y = m_values.pos[1];
                    m_1B8.z = m_values.pos[2];
                    CAMERA_ENTITY *newObj = (CAMERA_ENTITY *)
                        m_1F4->v40((dword)m_160);
                    if (newObj)
                    {
                        m_1F8->s37(m_04);
                        float dot = newObj->matrix[0] * m_matrix[8] +
                                    newObj->matrix[1] * m_matrix[9] +
                                    newObj->matrix[2] * m_matrix[10];
                        m_16C = (m_1B4 + 2.0f -
                                 (float)fabs(dot)) * newObj->radius;
                        m_1C4.x = oldObj->matrix[0] * m_values.pos[0] +
                                  oldObj->matrix[4] * m_values.pos[1] +
                                  oldObj->matrix[8] * m_values.pos[2] +
                                  oldObj->matrix[12];
                        m_1C4.y = oldObj->matrix[1] * m_values.pos[0] +
                                  oldObj->matrix[5] * m_values.pos[1] +
                                  oldObj->matrix[9] * m_values.pos[2] +
                                  oldObj->matrix[13];
                        m_1C4.z = oldObj->matrix[2] * m_values.pos[0] +
                                  oldObj->matrix[6] * m_values.pos[1] +
                                  oldObj->matrix[10] * m_values.pos[2] +
                                  oldObj->matrix[14];
                        m_values.pos[0] = newObj->matrix[12] -
                                          m_16C * m_matrix[8];
                        m_values.pos[1] = newObj->matrix[13] -
                                          m_16C * m_matrix[9];
                        m_values.pos[2] = newObj->matrix[14] -
                                          m_16C * m_matrix[10];
                    }
                }
                else
                {
                    CAMERA_ENTITY *e = (CAMERA_ENTITY *)
                        m_1F4->v40((dword)m_168);
                    if (e)
                    {
                        if (m_1B8.y + m_1B8.z + m_1B8.x == 0.0f)
                        {
                            Vertex3DF *verts;
                            unsigned short *idx;
                            m_1F8->s21(&verts, &idx, e->handle, 0);
                            float sx = 0.0f;
                            float sy = 0.0f;
                            float sz = 0.0f;
                            int i;
                            for (i = 0; i < 3; ++i)
                            {
                                Vertex3DF *v = &verts[idx[i]];
                                sx += v->pos.x;
                                sy += v->pos.y;
                                sz += v->pos.z;
                            }
                            m_values.pos[0] = sx * 0.33333334f;
                            m_values.pos[1] = sy * 0.33333334f;
                            m_values.pos[2] = sz * 0.33333334f;
                        }
                        else
                        {
                            m_values.pos[0] = m_1B8.x;
                            m_values.pos[1] = m_1B8.y;
                            m_values.pos[2] = m_1B8.z;
                        }
                        m_1C4.x = m_values.pos[0];
                        m_1C4.y = m_values.pos[1];
                        m_1C4.z = m_values.pos[2];
                        m_20 = m_168;
                        m_1B1 = 1;
                        (VAPI_EVENT_OF((VAPI_DISPATCH_OBJECT *)m_1F4))(
                            m_1F4, 13, m_1D0, -1, g_llB, 1, 0);
                        m_values.yaw = m_values.yaw - e->unk_108;
                    }
                }
            }

            switch (m_200->Find(0, (int)wParam))
            {
            case 0xA:
                m_1DC = 1;
                return 0;
            case 0xB:
                m_1DD = 1;
                return 0;
            case 0x15:
                m_1E0 |= 1;
                if (m_1B1)
                {
                    (VAPI_EVENT_OF((VAPI_DISPATCH_OBJECT *)m_1F4))(
                        m_1F4, 0xE, m_1D0, -1, g_lA, 1);
                }
                return 0;
            case 0x23:
                m_1E0 |= 2;
                break;
            case 0x24:
                m_1E0 |= 4;
                break;
            case 0x25:
                m_1E0 |= 0x20;
                break;
            case 0x28:
            {
                byte old = m_1B2;
                m_1B2 = old == 0;
                if (!old)
                {
                    CAMERA_ENTITY *e = (CAMERA_ENTITY *)
                        m_1F4->v40((dword)m_160);
                    if (e)
                        m_1E8 = e->yaw - m_values.yaw;
                }
                break;
            }
            default:
                return 0;
            }
        }
        else if (Msg == 0x101)
        {
            switch (m_200->Find(0, (int)wParam))
            {
            case 0xA:
                m_1DC = 0;
                break;
            case 0xB:
                m_1DD = 0;
                break;
            case 0x15:
                m_1E0 &= ~1u;
                (VAPI_EVENT_OF((VAPI_DISPATCH_OBJECT *)m_1F4))(
                    m_1F4, 0xE, m_1D0, -1, g_lB, 0);
                break;
            case 0x23:
                m_1E0 &= ~2u;
                break;
            case 0x24:
                m_1E0 &= ~4u;
                break;
            case 0x25:
                m_1E0 &= ~0x20u;
                break;
            default:
                return 0;
            }
        }
        else if (Msg == 0x200 && m_1B0)
        {
            CAMERA_ENTITY *obj =
                (CAMERA_ENTITY *)m_1F4->v40((dword)m_160);
            long point[2];
            m_1F4->v78(point);
            float dx = (float)((long)(lParam & 0xFFFF) - point[0]);
            float dy = (float)((long)(lParam >> 16) - point[1]);
            dword flags = m_158->flags;
            if (flags & 1)
                dx = -dx;
            if (flags & 2)
                dy = -dy;
            float zoom = (m_1D8 - 0.3f) * 0.8333333f + 0.25f;
            dx = zoom * dx;
            dy = zoom * dy;
            dx = dx * m_15C;
            dy = dy * m_15C;
            if (m_1B1)
            {
                m_values.yaw = dx + m_values.yaw;
                m_1EC = m_1EC + dy;
                if (m_1EC > 0.67f)
                    m_1EC = 0.67f;
                if (m_1EC < -1.6f)
                    m_1EC = -1.6f;
            }
            else if (obj)
            {
                if (m_1B2)
                    m_1E8 = m_1E8 - dx;
                else
                    m_values.yaw = dx + m_values.yaw;
                m_values.pitch = dy * 0.5f + m_values.pitch;
                if (m_values.pitch > 0.32f)
                    m_values.pitch = 0.32f;
                if (m_values.pitch < -0.4f)
                    m_values.pitch = -0.4f;
            }
            else
            {
                m_values.yaw = dx + m_values.yaw;
                m_values.pitch = dy + m_values.pitch;
            }
        }
        return 0;
    }
    catch (char *e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcProcessName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcProcessName);
        throw;
    }
}

dword CAMERA_FOLLOW::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;
    try
    {
        CAMERA_FOLLOW_MESSAGE *msg = (CAMERA_FOLLOW_MESSAGE *)message;
        MESSAGE_HEAD head = msg->head;
        switch (head.type)
        {
        case 0x17:
            m_1F4->v77(2, 0);
            return 1;

        case 0x0E:
            m_1C4.x = msg->f[0];
            m_1C4.y = msg->f[1];
            m_1C4.z = msg->f[2];
            m_values.pos[0] = m_1C4.x;
            m_values.pos[1] = m_1C4.y;
            m_values.pos[2] = m_1C4.z;
            m_values.pitch = msg->f[3];
            m_values.yaw = msg->f[4];
            m_values.roll = msg->f[5];
            return 1;

        case 0x14:
            m_15C = msg->f[0];
            return 1;

        case 0x13:
        {
            if (!m_1B1)
                return 1;
            m_1B1 = 0;
            if (m_1D0 > 0)
            {
                (VAPI_EVENT_OF((VAPI_DISPATCH_OBJECT *)m_1F4))(
                    m_1F4, 13, m_1D0, -1, g_llD, 0, 0);
            }
            m_20 = -1;
            m_1B8.x = m_values.pos[0];
            m_1B8.y = m_values.pos[1];
            m_1B8.z = m_values.pos[2];

            CAMERA_ENTITY *obj =
                (CAMERA_ENTITY *)m_1F4->v40((dword)m_160);
            if (obj)
            {
                float dot = obj->matrix[0] * m_matrix[8] +
                            obj->matrix[1] * m_matrix[9] +
                            obj->matrix[2] * m_matrix[10];
                m_16C = (m_1B4 + 2.0f - (float)fabs(dot)) * obj->radius;
                m_1F8->s37(m_04);
                m_values.pos[0] = obj->matrix[12] - m_16C * m_matrix[8];
                m_values.pos[1] = obj->matrix[13] - m_16C * m_matrix[9];
                m_values.pos[2] = obj->matrix[14] - m_16C * m_matrix[10];

                int seaId = (int)m_1F4->v42(g_seaMsg, 0);
                CAMERA_FOLLOW_SEA *sea =
                    (CAMERA_FOLLOW_SEA *)m_1F4->v40((dword)seaId);
                if (sea)
                {
                    float h = sea->GetHeight(m_values.pos[0],
                                             m_values.pos[2]) + 0.1f;
                    if (m_values.pos[1] < h)
                        m_values.pos[1] = h;
                }
            }

            CAMERA_VIEW *view = m_1F4->v75(0);
            if (!view)
                return 1;
            view->x = m_values.pos[0];
            view->y = m_values.pos[1];
            view->z = m_values.pos[2];

            if (obj)
            {
                float y = m_values.pos[1];
                float dx = obj->matrix[12] - view->x;
                float dy = y - view->y;
                float dz = obj->matrix[14] - view->z;
                float len1 = (float)sqrt(dx * dx + dy * dy + dz * dz);
                float nx = dx / len1;
                float ny = dy / len1;
                float nz = dz / len1;
                if (nx < 0.0f)
                    m_values.yaw = -(float)acos(nz);
                else
                    m_values.yaw = (float)acos(nz);

                float dx2 = obj->matrix[12] - view->x;
                float dy2 = obj->matrix[13] - view->y;
                float dz2 = obj->matrix[14] - view->z;
                float len2 =
                    (float)sqrt(dx2 * dx2 + dy2 * dy2 + dz2 * dz2);
                float ux = dx2 / len2;
                float uy = dy2 / len2;
                float uz = dz2 / len2;
                m_values.pitch = (float)acos(uz * nz + uy * ny + ux * nx);
            }
            view->pitch = m_values.pitch;
            view->yaw = m_values.yaw;
            view->roll = m_values.roll;
            return 1;
        }

        case 0x7EA:
        {
            dword first = msg->d[0];
            dword second = msg->d[1];
            if (first != 0)
            {
                m_168 = (long)second;
                CAMERA_ENTITY *e =
                    (CAMERA_ENTITY *)m_1F4->v40(second);
                if (!e)
                    return 1;
                Vertex3DF *verts;
                unsigned short *idx;
                m_1F8->s21(&verts, &idx, e->handle, 0);
                float sx = 0.0f;
                float sy = 0.0f;
                float sz = 0.0f;
                int i;
                for (i = 0; i < 3; ++i)
                {
                    Vertex3DF *v = &verts[idx[i]];
                    sx += v->pos.x;
                    sy += v->pos.y;
                    sz += v->pos.z;
                }
                m_values.pos[0] = sx * 0.33333334f;
                m_values.pos[1] = sy * 0.33333334f;
                m_values.pos[2] = sz * 0.33333334f;
                m_1B8.x = m_values.pos[0];
                m_1B8.y = m_values.pos[1];
                m_1B8.z = m_values.pos[2];
                if (m_1B1 == 1)
                {
                    m_20 = m_168;
                    m_1C4.x = m_1B8.x;
                    m_1C4.y = m_1B8.y;
                    m_1C4.z = m_1B8.z;
                }
            }
            else
            {
                m_160 = (long)second;
                m_164 = (long)second;
                if (m_1D0 < 0)
                {
                    m_1D0 = (long)m_1F4->v35(g_targetMsg, 0x1ff, 0);
                    if (m_160 > 0 && m_1D0 > 0)
                    {
                        CAMERA_ENTITY *dst =
                            (CAMERA_ENTITY *)m_1F4->v40((dword)m_1D0);
                        CAMERA_ENTITY *src =
                            (CAMERA_ENTITY *)m_1F4->v40((dword)m_160);
                        if (dst && src)
                        {
                            dst->owner = src->owner;
                            return 1;
                        }
                    }
                }
            }
            return 1;
        }

        case 0x7ED:
            (VAPI_EVENT_OF((VAPI_DISPATCH_OBJECT *)m_1F4))(
                m_1F4, 13, m_1D0, -1, g_llC, msg->d[0], 0);
            return 1;

        default:
            return 1;
        }
    }
    catch (char *e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcProcessDataName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcProcessDataName);
        throw;
    }
}

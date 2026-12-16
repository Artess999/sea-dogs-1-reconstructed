#include <windows.h>
#include <math.h>
#include "CAM_TWN.h"

static const char g_funcInitName[] = "BOOL CAM_TWN::Init(void * _API)";
static const char g_funcCheckName[] = "int CAM_TWN::CheckZombi()";
static const char g_funcExecuteName[] = "long CAM_TWN::Execute(DWORD time)";
static const char g_funcXyzName[] =
    "void CAM_TWN::xyztoaxay(float x,float y,float z,float x1,float y1,float z1,float* ax,float* ay)";
extern const char g_funcSetVertName[] =
    "void CAM_TWN::SetVertByaXaY(CVECTOR *a,float ax,float ay,float _rad,float _ht,float dx,float dz)";
static const char g_funcProcessName[] =
    "long CAM_TWN::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)";
extern const char g_funcCheckPosName[] =
    "float CAM_TWN::check_pozition(float angle)";
static const char g_funcFreePosName[] =
    "float CAM_TWN::chaek_free_pos(int id1,int id2)";
static const char g_funcProcessDataName[] =
    "long CAM_TWN::ProcessMessage(BYTE* pData)";

static char g_model[] = "model";
static char g_ballCff[] = "ball.cff";
static char g_zombi[] = "zombi";
static char g_drunkard[] = "drunkard";
static char g_manExec[] = "man";
static char g_lOn[] = "l";
static char g_manOn[] = "man";
static char g_lOff[] = "l";
static char g_manOff[] = "man";
static char g_manDead[] = "man";
static char g_manProcA[] = "man";
static char g_manProcB[] = "man";

void *g_log = 0;
CAM_TWN_CONTROLS *g_controls = 0;

union CAM_TWN_WORD
{
    dword d;
    float f;
};

struct CAM_TWN_DATA
{
    MESSAGE_HEAD head;      // +0x00
    CAM_TWN_WORD params[1]; // +0x10
};

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new CAM_TWN;
}

dword CAM_TWN::Init(void * _API)
{
    g_log = (void *)((CAM_TWN_API *)_API)->v12();

    try
    {
        m_api = (CAM_TWN_API *)_API;
        if (!m_api)
            return 0;

        m_flags = 0x15;
        m_40 = 5;

        m_service2 = (SERVICE *)m_api->v59(m_api->v50(2));
        m_view = (CAM_TWN_VIEW *)m_api->v59(m_api->v50(3));

        CAM_TWN_API *sys = (CAM_TWN_API *)m_api->v60((void *)-1);
        if (!sys)
            return 0;

        g_controls = (CAM_TWN_CONTROLS *)sys->v46(0xBD4, 3, 0, 0);
        if (!g_controls)
            return 0;

        unk_334 = 0;
        unk_344 = (dword)-1;
        unk_348 = (dword)-1;
        unk_34C = (dword)-1;
        unk_4F0 = 0;
        unk_40C = 0;
        unk_33C = 0xA0;
        unk_340 = 0x64;
        m_api->v77(2, 0);
        m_api->v78(&unk_33C);
        unk_338 = 1;
        unk_2B8 = 0;
        unk_2CC = 0;
        unk_2D0 = 0;
        unk_2DC = 0;
        unk_3E4 = 0;
        unk_350 = unk_33C;
        unk_354 = unk_340;
        unk_358 = 0;
        unk_374 = 0;
        unk_37C = 0;
        unk_370 = 3.5f;
        unk_378 = 1.5f;
        unk_368 = m_value[3];
        unk_36C = m_value[4];
        unk_35C = (dword)-1;
        unk_360 = (dword)-1;
        unk_384 = 0;
        unk_388 = 0;
        unk_3AC = 0;
        unk_4F8 = 0.0f;
        unk_3A0 = 5.0f;
        unk_3A4 = 2.0f;
        unk_3A8 = 3.0f;
        unk_3E8 = 0.0f;
        m_value[0] = 0.0f;
        m_value[2] = 0.0f;
        m_value[1] = 0.7f;
        unk_404 = 0;
        unk_368 = 0.0f;
        unk_36C = 0.0f;
        unk_368 = m_value[3];
        unk_36C = m_value[4];
        unk_3D0 = 0.0f;
        unk_330 = 0.002f;
        m_man = 0;
        unk_3E7 = 0;
        unk_400 = 0;
        unk_3EC = 1.65f;
        unk_3F8 = 0;
        unk_3FC = 0;
        unk_3F0 = 0;
        unk_408 = 0;
        unk_4FC = 0;
        unk_500 = 0;
        unk_504 = 0;

        m_api->v62(1, m_id, 2);
        return 1;
    }
    catch (char *e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcInitName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcInitName);
        throw;
    }
}

int CAM_TWN::CheckZombi()
{
    try
    {
        CAM_TWN_ENTITY *entity;
        int id;

        for (id = (int)m_api->v42(g_zombi, 0); ; id = (int)m_api->v43())
        {
            entity = (CAM_TWN_ENTITY *)m_api->v40((dword)id);
            if (id <= 0)
                break;

            if ((m_value[2] - entity->z) * (m_value[2] - entity->z) +
                    (m_value[0] - entity->x) * (m_value[0] - entity->x) <
                0.5)
                return 1;
        }

        for (id = (int)m_api->v42(g_drunkard, 0); ; id = (int)m_api->v43())
        {
            entity = (CAM_TWN_ENTITY *)m_api->v40((dword)id);
            if (id <= 0)
                break;

            if ((m_value[2] - entity->z) * (m_value[2] - entity->z) +
                    (m_value[0] - entity->x) * (m_value[0] - entity->x) <
                0.5)
                return 1;
        }

        return 0;
    }
    catch (char *e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcCheckName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcCheckName);
        throw;
    }
}

dword CAM_TWN::Realize(dword time)
{
    (void)time;

    try
    {
        dword context[2];
        context[0] = unk_364;
        context[1] = (dword)-1;

        if (unk_3E4)
        {
            int manId = unk_4F0 ? (int)unk_424
                              : (int)m_api->v42(g_manExec, 0);
            if (manId > 0)
            {
                m_man = (CAM_TWN_ENTITY *)m_api->v40((dword)manId);
                if (!unk_400)
                {
                    CAM_TWN_ENTITY *man =
                        (CAM_TWN_ENTITY *)m_api->v40((dword)manId);
                    m_man = man;
                    m_value[0] = (float)(sin(man->angle +
                                             3.141592653589793) *
                                             0.1f +
                                         man->x);
                    m_value[2] = (float)(cos(man->angle +
                                             3.141592653589793) *
                                             0.1f +
                                         man->z);
                    unk_400 = 1;
                }

                CVECTOR pos;
                CVECTOR angles;

                if (unk_388)
                {
                    CAM_TWN_ENTITY *man = m_man;
                    m_value[0] = m_value[0] - (m_value[0] - man->x);
                    m_value[2] = m_value[2] - (m_value[2] - man->z);
                    m_value[1] = m_value[1] - (m_value[1] - 0.7) * 0.1;
                    m_value[4] = man->angle;
                    m_value[3] += unk_368;
                    if (m_value[3] < -3.141592653589793 / 2.0)
                        m_value[3] = -1.5707964f;
                    if (m_value[3] > 3.141592653589793 / 4.0)
                        m_value[3] = 0.7853982f;

                    pos.x = m_value[0];
                    pos.y = m_value[1];
                    pos.z = m_value[2];
                    angles.x = m_value[3];
                    angles.y = m_value[4];
                    angles.z = m_value[5];
                }
                else
                {
                    if (unk_40C == 0)
                    {
                        unk_3EC += unk_368;
                        if (CheckZombi())
                            unk_3EC = 2.0f;
                        if (unk_3EC < 0.6f)
                            unk_3EC = 0.6f;
                        if (unk_3EC > 0.9f)
                            unk_3EC = 0.9f;

                        float dist = 2.0f;
                        CAM_TWN_ENTITY *man = m_man;
                        CVECTOR p1;
                        p1.x = man->x;
                        p1.y = 0.6f;
                        p1.z = man->z;
                        CVECTOR p2;
                        p2.x = (float)(sin(unk_3D0 + 3.141592653589793) * 2.0 +
                                       man->x);
                        p2.y = 0.6f;
                        p2.z = (float)(cos(unk_3D0 + 3.141592653589793) * 2.0 +
                                       man->z);

                        CVECTOR outVec;
                        float outScalar;
                        float hit = m_service2->v32((float *)&p1, (float *)&p2, &outScalar,
                                               &outScalar, &outScalar,
                                               (float *)&outVec, 1, context);
                        if (hit > 1.0f)
                            dist = 2.0f;
                        else
                            dist = (hit - 0.15f) * 2.0f;
                        if (dist < 0.27)
                            dist = 0.27f;

                        man = m_man;
                        unk_3D0 = man->angle;
                        unk_3C0 = (float)(sin(unk_3D0 + 3.141592653589793) * dist +
                                        man->x);
                        unk_3C4 = 0.0f;
                        unk_3C8 = (float)(cos(unk_3D0 + 3.141592653589793) * dist +
                                        man->z);
                        unk_418 = man->x;
                        unk_41C = 0.7f;
                        unk_420 = man->z;
                    }
                    else
                    {
                        unk_3C0 = unk_410;
                        unk_3C8 = unk_414;
                        unk_3C4 = 1.1f;
                        unk_3EC = 0.0f;
                    }

                    float dx = (unk_3C0 - m_value[0]) * 0.1f;
                    float dz = (unk_3C8 - m_value[2]) * 0.1f;
                    m_value[0] += dx;
                    m_value[2] += dz;
                    float newY = (unk_3EC + unk_3C4 - m_value[1]) *
                                     0.14285715f +
                                 m_value[1];
                    m_value[1] = newY;

                    CVECTOR p1;
                    p1.x = m_value[0];
                    p1.y = newY - 0.2f;
                    p1.z = m_value[2];
                    CVECTOR p2;
                    p2.x = m_value[0];
                    p2.y = newY + 0.25f;
                    p2.z = m_value[2];

                    CVECTOR outVec;
                    float outScalar;
                    float hit = m_service2->v32((float *)&p1, (float *)&p2, &outScalar,
                                           &outScalar, &outScalar,
                                           (float *)&outVec, 1, context);
                    if (hit <= 1.0f)
                    {
                        m_value[1] = m_value[1] -
                                     (p2.y - p1.y) * (1.0f - hit) *
                                         0.14285715f;
                    }

                    xyztoaxay(m_value[0], m_value[1], m_value[2], unk_418,
                              unk_41C, unk_420, &m_value[3], &m_value[4]);

                    CAM_TWN_ENTITY *man = m_man;
                    pos.x = m_value[0];
                    pos.y = m_value[1];
                    pos.z = m_value[2];
                    angles.x = m_value[3];
                    angles.y = m_value[4];
                    angles.z = m_value[5];

                    float ddx = pos.x - man->x;
                    float ddz = pos.z - man->z;
                    float distance = (float)sqrt(ddz * ddz + ddx * ddx);
                    if (distance < 0.27f)
                    {
                        float push = 0.27f - distance;
                        m_value[0] =
                            (float)(sin(m_value[4] + 3.141592653589793) * push +
                                    m_value[0]);
                        m_value[2] =
                            (float)(cos(m_value[4] + 3.141592653589793) * push +
                                    m_value[2]);
                    }
                }

                m_view->v05(pos, angles);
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

void CAM_TWN::xyztoaxay(float x, float y, float z, float x1, float y1,
                        float z1, float * ax, float * ay)
{
    try
    {
        CVECTOR v(x - x1, 0.0f, z - z1);
        v = !v;
        *ay = (float)(atan2(v.x, v.z) + 3.141592653589793);

        v = CVECTOR(y - y1, 0.0f,
                    (float)sqrt((z1 - z) * (z1 - z) +
                                (x1 - x) * (x1 - x)));
        v = !v;
        *ax = (float)atan2(v.x, v.z);
    }
    catch (char *e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcXyzName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcXyzName);
        throw;
    }
}

dword CAM_TWN::f5(dword Msg, dword wParam, dword lParam)
{
    try
    {
        float value;
        m_api->v33(-1.0f, &value);
        if (value != 0.0)
        {
            switch (Msg)
            {
            case 256:
                if (wParam == 0x115)
                {
                    unk_358 = (unk_358 == 0);
                    if (unk_358)
                        m_api->v77(1, 0);
                    else
                        m_api->v77(2, 0);
                }
                else if (wParam == 0x116)
                {
                    unk_358 = 0;
                    m_api->v77(2, 0);
                }
                break;

            case 257:
                if (g_controls->Find(1, (int)wParam) == 0x29)
                {
                    unk_388 = (unk_388 == 0);
                    unk_408 = 1;
                    if (unk_388)
                    {
                        m_api->v46(0x77F, m_api->v42(g_manOn, 0), 0,
                                   g_lOn, 1);
                    }
                    else
                    {
                        m_api->v46(0x77F, m_api->v42(g_manOff, 0), 0,
                                   g_lOff, 0);
                    }
                }
                else if (wParam == 0x53)
                {
                    unk_4F8 -= 0.7853981633974483;
                }
                break;

            case 512:
            {
                dword x = lParam & 0xFFFF;
                dword y = lParam >> 16;
                dword point[2];
                m_api->v78(point);
                unk_350 = point[0];
                unk_354 = point[1];
                long dx = (long)x - (long)point[0];
                unk_36C = (float)dx * 0.002f;
                long dy = (long)y - (long)point[1];
                unk_368 = (float)dy * 0.002f;
                break;
            }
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

float CAM_TWN::chaek_free_pos(int id1, int id2)
{
    try
    {
        dword context[2];
        context[0] = unk_364;
        context[1] = (dword)-1;

        float angles[6] = {-1.5707964f, 1.5707964f, -0.7853982f,
                           0.7853982f,  -2.3561945f, 2.3561945f};

        CAM_TWN_ENTITY *obj1 =
            (CAM_TWN_ENTITY *)m_api->v40((dword)id1);
        CAM_TWN_ENTITY *obj2 =
            (CAM_TWN_ENTITY *)m_api->v40((dword)id2);

        CVECTOR v(obj2->x - obj1->x, 0.0f, obj2->z - obj1->z);
        v = !v;
        float angle = (float)atan2(v.x, v.z);

        CVECTOR a;
        a.x = obj1->x;
        a.z = obj1->z;
        a.y = 0.7f;
        CVECTOR b;
        b.x = obj2->x;
        b.z = obj2->z;
        b.y = 0.7f;
        float radius = 1.1f;

        CVECTOR mid;
        mid.x = obj2->x - (obj2->x - obj1->x) * 0.5f;
        mid.z = obj2->z - (obj2->z - obj1->z) * 0.5f;
        mid.y = 0.94f;

        unk_418 = mid.x;
        unk_41C = 0.7f;
        unk_420 = mid.z;

        CVECTOR c;
        CVECTOR outVec;
        float outScalar;
        int i;
        for (i = 0; i < 6; ++i)
        {
            c.x = (float)(sin(angle + angles[i]) * radius + mid.x);
            c.y = mid.y;
            c.z = (float)(cos(angle + angles[i]) * radius + mid.z);

            float r1 = m_service2->v32((float *)&c, (float *)&mid, &outScalar,
                                  &outScalar, &outScalar, (float *)&outVec, 1,
                                  context);
            float r2 = m_service2->v32((float *)&c, (float *)&a, &outScalar,
                                  &outScalar, &outScalar, (float *)&outVec, 1,
                                  context);
            float r3 = m_service2->v32((float *)&c, (float *)&b, &outScalar,
                                  &outScalar, &outScalar, (float *)&outVec, 1,
                                  context);
            if (r1 > 0.8f)
                r1 = 999.0f;
            if (r2 > 0.8f)
                r2 = 999.0f;
            if (r3 > 0.8f)
                r3 = 999.0f;
            if (r1 > 1.0f && r2 > 1.0f && r3 > 1.0f)
                break;
        }

        if (i >= 6)
            unk_40C = 0;
        unk_410 = c.x;
        unk_414 = c.z;
        return angles[i] + 3.141592653589793;
    }
    catch (char *e)
    {
        ((LOG *)g_log)->v01((void *)e);
        ((LOG *)g_log)->v01((void *)g_funcFreePosName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->v01((void *)g_funcFreePosName);
        throw;
    }
}

dword CAM_TWN::ProcessMessage(MESSAGE * pData)
{
    try
    {
        if (!pData)
            return 0;

        CAM_TWN_DATA *data = (CAM_TWN_DATA *)pData;
        MESSAGE_HEAD head = data->head;
        CAM_TWN_WORD *p = &data->params[0];
        int type = (int)head.type;

        switch (type)
        {
        case 20:
            unk_330 = p[0].f;
            break;

        case 23:
            unk_338 = 1;
            m_api->v77(2, 0);
            break;

        case 2026:
            unk_344 = p[0].d;
            ++p;
            unk_3E0 = p[0].d;
            ++p;
            break;

        case 2434:
            unk_3DC = p[0].d;
            ++p;
            unk_3BC = (CAM_TWN_ENTITY *)m_api->v40(unk_3DC);
            unk_344 = unk_3DC;
            unk_3E4 = 1;
            break;

        case 4554:
            unk_364 = p[0].d;
            ++p;
            unk_3E4 = 1;
            break;

        case 4566:
            unk_35C = p[0].d;
            ++p;
            unk_3E0 = unk_35C;
            break;

        case 5434:
            unk_3E8 = p[0].f;
            ++p;
            break;

        case 9100:
        {
            dword id = p[0].d;
            ++p;
            m_api->v40(id);
            dword manId = m_api->v42(g_manProcA, 0);
            m_api->v40(manId);
            unk_40C = 1;
            unk_3E8 = chaek_free_pos((int)id, (int)manId);
            break;
        }

        case 9111:
            unk_40C = 0;
            if (unk_388)
            {
                unk_388 = 0;
                m_api->v46(0x77F, m_api->v42(g_manProcB, 0), 0, 0, 0);
            }
            break;
        }

        return 1;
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

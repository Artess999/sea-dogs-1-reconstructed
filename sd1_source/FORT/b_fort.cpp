#include <windows.h>
#include "log.h"
#include <stdlib.h>
#include <string.h>
#include "FORT.h"

static const char g_funcInitName[] = "FORT::Init(void * _API)";
static const char g_funcProcessName[] = "FORT::ProcessMessage(LPBYTE pData)";
static const char g_funcExecuteName[] = "FORT::Execute(DWORD Time)";

static char g_smoke[] = "smoke";
static char g_damage[] = "damage";
static char g_fortCannon1[] = "fort_cannon";
static char g_fortCannon2[] = "fort_cannon";
static char g_fort[] = "fort";
static char g_fsll[] = "fsll";
static char g_llFff[] = "ll_fff";
static char g_fhit[] = "fhit";
static char g_fortExecuteSys[] = "FORT::Execute(SystemData[LOGIC_POINTER] == 0)";
static char g_ss[] = "ss";
static char g_explosion[] = "explosion";
char g_lLFffFf[] = "l_l_fff_ff";

static void *g_log = 0;

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    (void)name;
    return new FORT;
}

dword FORT::Init(void *_API)
{
    g_log = (void *)((VAPI *)_API)->v12();

    try
    {
        m_api = (VAPI *)_API;
        if (!m_api)
            return 0;

        m_service2 = (SERVICE *)m_api->v59(m_api->v50(), 2);
        if (!m_service2)
            return 0;

        m_service3 = (SERVICE *)m_api->v59(m_api->v50(), 3);
        if (!m_service3)
            return 0;

        m_flags = 0x19;
        m_40 = 8;
        m_164 = -1;
        m_168 = (long)m_api->v35(g_smoke, 0x21, 0);
        FORT_HANDLE_OBJECT *obj = (FORT_HANDLE_OBJECT *)m_api->v40((dword)m_168);
        if (obj)
            obj->m_owner = m_id;

        for (int i = 0; i < 16; ++i)
            m_records[i].id = -1;

        return 1;
    }
    catch (int e)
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

static FORT_MESSAGE_19 *FortMessage19(MESSAGE *message)
{
    return (FORT_MESSAGE_19 *)message;
}

static FORT_MESSAGE_AA *FortMessageAA(MESSAGE *message)
{
    return (FORT_MESSAGE_AA *)message;
}

dword FORT::ProcessMessage(MESSAGE *message)
{
    try
    {
        float v40 = ((float)rand() * 1.5259255e-5f + 0.5f) * 0.002f;

        if (m_164 == -1)
        {
            m_164 = (long)m_api->v35(g_damage, m_28 + 1, 0);
            FORT_HANDLE_OBJECT *obj = (FORT_HANDLE_OBJECT *)m_api->v40((dword)m_164);
            if (obj)
            {
                obj->m_owner = m_id;
                m_api->v46(0x0E, (dword)m_164, m_id, 0);
            }
        }

        if (!message)
            return 0;

        MESSAGE_HEAD head = message->head;

        switch (head.type)
        {
            case 0x0E:
            {
                char v45 = 0;
                if (!m_50)
                    return 0;

                for (int i = 0; i < 16; ++i)
                {
                    dword v14 = m_50->targets[i];
                    if (!v14)
                        continue;

                    if (UpdateTarget(v14, i))
                        v45 = 1;
                    else
                        m_50->targets[i] = 0;
                }

                if (!v45)
                    m_api->v45(0x3001, m_api->v42(g_fortCannon1, 0), 0, 0);
                else
                    m_api->v45(0x3000, m_api->v42(g_fortCannon2, 0), 0, 0);

                FORT_SYSTEMDATA *sys = m_50;
                strcpy(sys->name, g_fort);
                sys->d_7C0 = 0;
                sys->d_518 = 20000;
                sys->d_51C = 20000;
                sys->f_520 = 1.0f;
                return 0;
            }
            case 0x19:
            {
                dword v39 = FortMessage19(message)->m_10;
                float pos[3];
                pos[0] = FortMessage19(message)->m_14;
                pos[1] = FortMessage19(message)->m_18;
                pos[2] = FortMessage19(message)->m_1C;
                dword v46 = FortMessage19(message)->m_20;
                dword v9 = FortMessage19(message)->m_2C;
                dword v33 = FortMessage19(message)->m_30;
                dword v34 = FortMessage19(message)->m_34;
                dword v47 = FortMessage19(message)->m_38;
                dword v10 = FortMessage19(message)->m_3C;
                float scale = FortMessage19(message)->m_40;

                v40 = scale * v40;
                switch (v47)
                {
                    case 0:
                        break;
                    case 1:
                        v40 *= 0.3f;
                        break;
                    case 2:
                        v40 *= 0.7f;
                        break;
                    case 3:
                        v40 *= 2.5f;
                        break;
                    default:
                        break;
                }

                m_api->v46(0x200, m_34, m_id, g_fsll, v40, 12, pos, v10, m_id);

                dword v21[3];
                float v22[3];
                v21[0] = v9;
                v21[1] = v33;
                v21[2] = v34;
                v22[0] = pos[0];
                v22[1] = pos[1];
                v22[2] = pos[2];

                dword v23 = m_api->v47(0x0E, 0, 0, g_ss, 12, v22, 12, v21);
                m_api->v35(g_explosion, 40, v23);

                if (m_164 != -1)
                {
                    m_api->v46(0x19, (dword)m_164, m_id, g_llFff, v39, v46, pos[0], pos[1], pos[2]);
                }

                m_service3->v01(g_fhit, pos, 0);
                return 0;
            }
            case 0xF0AA:
            {
                float v0 = FortMessageAA(message)->m_10;
                float v1 = FortMessageAA(message)->m_14;
                float v2 = FortMessageAA(message)->m_18;
                float v3 = FortMessageAA(message)->m_1C;
                float v4 = FortMessageAA(message)->m_20;
                FindTarget(v0, v1, v2, v3, v4);
                break;
            }
        }

        return 0;
    }
    catch (int e)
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

dword FORT::f4(dword a, dword b)
{
    (void)a;
    (void)b;

    for (int i = 0; i < 16; ++i)
    {
        if (m_records[i].id >= 0)
            ReleaseTargets(i);
    }

    m_service2->v26(m_id);
    return 0;
}

dword FORT::Realize(dword delta)
{
    (void)delta;

    try
    {
        if (!m_50)
            throw g_fortExecuteSys;

        for (int i = 0; i < 16; ++i)
        {
            if (m_records[i].id >= 0)
                ReleaseTargets(i);
        }
    }
    catch (int e)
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

    return 0;
}

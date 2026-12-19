#include <windows.h>
#include "engine_views.h"
#include "log.h"
#include "vec3.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "CANNON.h"
#include "CANNON_data.h"

LOG *g_log = 0;
KEY_TABLE *g_keyTable = 0;

__declspec(dllexport) Entity *CreateEntity(char * name)
{
    (void)name;
    return new CANNON;
}

dword CANNON::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    try
    {
        g_log = (LOG *)m_api->v12();

        m_service3 = (CANNON_SERVICE3 *)m_api->v59(m_api->v50(), 3);
        if (!m_service3)
            return 0;
        m_service2 = (SERVICE *)m_api->v59(m_api->v50(), 2);
        if (!m_service2)
            return 0;
        m_dispatch = (VAPI_DISPATCH_OBJECT *)m_api->v60((dword)-1);
        if (!m_dispatch)
            return 0;
        g_keyTable = (KEY_TABLE *)VAPI_EVENT_OF(m_dispatch)(
            m_dispatch, 0xBD4, 5, 0, 0);
        m_dispatch2 = (VAPI_DISPATCH_OBJECT *)VAPI_EVENT_OF(m_dispatch)(
            m_dispatch, 0xBCA, 5, 0, 0);
        if (!m_dispatch2)
            return 0;

        m_flags = 0x10;
        m_gunReadyTimer = 0;
        m_33E70 = 0;
        m_ship = 0;
        m_cannonCount = 0;
        m_fortShotCount = 0;
        m_fortShots = 0;
        m_354AC = 0;
        strcpy(m_lastShipName, g_aN);
        memset(m_borts, 0, sizeof(m_borts));
        m_fortId = -1;
        m_fortCannonId = -1;
        m_cameraId = -1;
        m_targetId = -1;
        m_navigatorId = -1;
        m_planeId = -1;
        m_354A0 = 0;
        m_33BC4 = -1;
        m_messageTimer = 0;
        m_message[0] = 0;
        m_api->v62(1, m_id, 0);
        m_api->v64(1, m_id, 1, 15, 4);
        m_api->v64(1, m_id, 2, 15, 4);
        m_api->v64(1, m_id, 1, 15, 8);
        m_api->v64(1, m_id, 2, 15, 8);
        m_flagship = 0;
        memset(m_targets, 0, sizeof(m_targets));
        for (int i0 = 0; i0 < 256; ++i0)
        {
            m_targets[i0].id = (dword)-1;
            m_targets[i0].ship = 0;
        }
        m_targetCount = 0;
        int count = m_api->v38();
        for (int i1 = 0; i1 < count; ++i1)
        {
            CANNON_ENTITY_DESC *desc = (CANNON_ENTITY_DESC *)m_api->v39(i1);
            if (desc && (desc->flags & 0x0C))
                Add_Object((long)desc->id);
        }
        m_354F8 = 0;
        m_planeId = -1;
        m_35518 = rand() % 1000 + 700;
        m_33E68 = 1;
        m_33E6C = 1;
        for (int i2 = 0; i2 < 4; ++i2)
            m_lights[i2].m_service = m_service2;
        m_world.LoadAll();

        int idx = m_world.FindSkill(g_aReloadspeed);
        if (idx >= 0)
        {
            m_3553C = m_world.m_skills[idx].upgradePerPoint;
            m_35540 = m_world.m_skills[idx].minValue;
        }
        idx = m_world.FindSkill(g_aAccuracy);
        if (idx >= 0)
            m_35538 = m_world.m_skills[idx].upgradePerPoint;
        idx = m_world.FindSkill(g_aCoordination);
        if (idx >= 0)
        {
            m_35534 = m_world.m_skills[idx].upgradePerPoint;
            m_35544 = m_world.m_skills[idx].minValue;
            m_35548 = m_world.m_skills[idx].maxValue;
        }
        LoadWeaponTypes();
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("Cannon Init");
        throw;
    }
    catch (...)
    {
        g_log->v01("Cannon Init");
        throw;
    }
}

dword CANNON::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    try
    {
        CANNON_MESSAGE_CURSOR cursor;
        cursor.words = &message->head.id;
        dword messageId = cursor.words[0];
        int messageType = (int)cursor.words[1];
        dword messageSource = cursor.words[2];
        dword command = cursor.words[3];
        cursor.words += 4;
        dword msgWord;
        dword reservedWord;
        VEC3 v1;
        VEC3 v2;
        long direction;
        long wtype;
        float dispers;
        float rtime;
        char *text;
        long objectId;
        switch (messageType)
        {
        case 2028:
        {
            m_ship = m_50;
            msgWord = *cursor.words++;
            text = cursor.chars;
            if (m_ship && strlen(text) &&
                _strcmpi(text, m_ship->m_name))
                UnloadCannons();
            if (strlen(text))
            {
                CANNON_IDF idf;
                if (idf.Open(g_FileName))
                {
                    int rec = idf.FindRecord(g_String1, text);
                    const char *v = idf.GetField(rec, g_aFirerangeModif);
                    m_fireRangeMod = (float)strtod(v, 0);
                    idf.Close();
                    if (m_ship && m_ship->m_1C4 == 1)
                        m_api->v46(2034, m_navigatorId, m_id, g_f_a,
                                   GetMaximumDistance());
                }
            }
            return 1;
        }
        case 3026:
            m_354AC = 1;
            return 1;
        case 2003:
            m_33E70 = 0;
            AcceptStateChanges();
            return 1;
        case 14:
        {
            reservedWord = *cursor.words++;
            msgWord = *cursor.words++;
            v1.x = cursor.floats[0];
            v1.y = cursor.floats[1];
            v1.z = cursor.floats[2];
            cursor.words += 3;
            msgWord = *cursor.words++;
            direction = (long)msgWord;
            v2.x = cursor.floats[0];
            v2.y = cursor.floats[1];
            v2.z = cursor.floats[2];
            cursor.words += 3;
            wtype = (long)*cursor.words++;
            dispers = *cursor.floats++;
            rtime = *cursor.floats++;
            AddCannon(v1, v2, direction, wtype, dispers, rtime);
            return 1;
        }
        case 21:
        {
            if (command == 1)
            {
                msgWord = *cursor.words++;
                objectId = (long)*cursor.words++;
                Add_Object(objectId);
            }
            else if (command == 2)
            {
                msgWord = *cursor.words++;
                objectId = (long)*cursor.words++;
                Del_Object(objectId);
                msgWord = *cursor.words++;
                return 1;
            }
            msgWord = *cursor.words++;
            return 1;
        }
        case 515:
        default:
            break;
        }
        msgWord = *cursor.words++;
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::ProcessMessage(LPBYTE pMData)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::ProcessMessage(LPBYTE pMData)");
        throw;
    }
}

dword CANNON::Realize(dword delta)
{
    try
    {
        m_gunReadyTimer -= (int)delta;
        if (m_gunReadyTimer <= 0)
            m_gunReadyTimer = 0;
        if (m_33E70 && m_ship)
            m_ship = m_50;
        if (!m_flagship)
            m_flagship = (CANNON_SHIP *)VAPI_EVENT_OF(m_dispatch)(
                m_dispatch, 0xBC5, 5, 0, 0);

        if (m_ship)
        {
            int cur = m_ship->m_52C;
            int max = m_ship->m_528;
            if (cur < max && max)
            {
                float ratio = 1.0 - (double)cur / (double)max +
                              1.0 - (double)cur / (double)max + 1.0;
                int reload = (int)(ratio *
                    m_weaponTypes[m_ship->m_554].reloadTime);
                int changed = 0;
                for (int r0 = 0; r0 < 5; ++r0)
                {
                    if (reload != m_borts[r0].m_28)
                    {
                        changed = 1;
                        m_borts[r0].m_28 = reload;
                        m_borts[r0].m_18 = (int)((1.0f -
                            m_ship->m_borts[r0].progress) *
                            ((float)reload - m_35530));
                    }
                }
                if (changed)
                    CalculateAllSkills();
            }
        }

        if (m_ship)
        {
            if (_strcmpi(m_lastShipName, m_ship->m_name))
            {
                UnloadCannons();
                strcpy(m_lastShipName, m_ship->m_name);
                if (m_ship->m_1C4 == 1)
                {
                    if (m_33BC4 >= 0 && m_service3->v12(m_33BC4))
                        m_service3->v03(m_33BC4, 0);
                    m_33BC4 = m_service3->v01(m_lastShipName, 0, 0);
                }
            }
        }

        m_messageTimer -= (int)delta;
        if (strlen(m_message) && m_messageTimer <= 0)
        {
            m_messageTimer = 1400;
            m_service3->v01(m_message, 0, 0);
            m_message[0] = 0;
        }

        if (m_targetId < 0)
            m_targetId = m_api->v42(g_aTarget, 0);
        if (m_cameraId < 0)
            m_cameraId = m_api->v42(g_aCameraFollow, 0);
        if (m_planeId < 0)
            m_planeId = m_api->v42(g_aPlane, 0);
        if (m_navigatorId < 0)
            m_navigatorId = m_api->v42(g_aNavigator, 0);
        if (m_fortCannonId < 0)
            m_fortCannonId = m_api->v42(g_aFortCannon, 0);
        if (m_fortId < 0)
            m_fortId = m_api->v42(g_aFort, 0);
        if (!m_fortShots && m_fortCannonId > 0)
        {
            m_fortShotCount = (dword)m_api->v46(0xCA00, m_fortCannonId, 0,
                                         g_s10013228, &m_fortShots);
        }
        m_35524 = -1;
        for (int r1 = 0; r1 < 4; ++r1)
            m_lights[r1].Update(delta);

        if (m_354A0 && m_ship)
        {
            int camOk = 1;
            CANNON_ENTITY *camera = (CANNON_ENTITY *)m_api->v40(m_cameraId);
            if (!camera)
                return 0;
            double d = (double)camera->m_108 - m_104[1];
            float angle = (float)d;
            if (angle >= 6.283185307179586)
            {
                int k = (int)(angle * 0.15915494309189535);
                angle = (float)(angle - (double)(2 * k) * 3.141592653589793);
            }
            if (angle < 0.0)
            {
                int k = (int)-(angle * 0.15915494309189535);
                angle = (float)((double)(2 * k) * 3.141592653589793 +
                                angle + 6.283185307179586);
            }
            int bort = GetBortFromAngle(angle);
            if (!CheckAngleX(bort, camera->m_104))
                camOk = 0;
            int ok = bort >= 0 && camOk;
            m_api->v46(2029, m_cameraId, (dword)-1, g_l_b, ok);
            int hit = 0;
            if (camOk)
            {
                float ang = CalculateAngleForCannon(bort, camera->m_104);
                float range = m_borts[bort].m_2C * m_fireRangeMod;
                float cs = (float)cos(-ang);
                float sn = (float)sin(-ang);
                CANNON_GUN *gun = &m_guns[GetFirstCannonIdxFromBort(bort)];
                float y = gun->v1.z * m_matrix[9] +
                          gun->v1.y * m_matrix[5] +
                          gun->v1.x * m_matrix[1] + m_matrix[13];
                float t = (float)((sqrt(y * cs * cs * 19.6 /
                                        (range * range) +
                                        sn * cs * (sn * cs)) + sn * cs) /
                                  (9.8000002f / (range * range))) + 0.1f;
                float a = 1.570796326794897 - camera->m_108;
                m_354A4 = (float)(cos(a) * t + m_matrix[12]);
                m_354A8 = (float)(sin(a) * t + m_matrix[14]);
                for (int r2 = 0; r2 < m_targetCount; ++r2)
                {
                    CANNON_TARGET_RECORD *rec = &m_targets[r2];
                    if (rec->id == (dword)m_ship->m_1BC ||
                        rec->id == (dword)m_fortId)
                        continue;
                    CANNON_ENTITY *e = (CANNON_ENTITY *)m_api->v40(rec->id);
                    if (!e)
                        continue;
                    float dx = e->m_140 - m_354A4;
                    float dz = e->m_148 - m_354A8;
                    float dist2 = dz * dz + dx * dx;
                    if (dist2 <= 1.0f)
                    {
                        m_35524 = (int)rec->id;
                        hit = 1;
                        break;
                    }
                }
                float ca = 1.570796326794897 - camera->m_108;
                float cc = (float)cos(ca);
                float ss = (float)sin(ca);
                CANNON_ENTITY *shooter =
                    (CANNON_ENTITY *)m_api->v40((dword)m_ship->m_1BC);
                if (shooter && t > 0.0f && m_fortId >= 0)
                {
                    for (int r3 = 0; r3 < m_fortShotCount; ++r3)
                    {
                        CANNON_FORT_SHOT *shot = &m_fortShots[r3];
                        if (shot->health <= 0.0f)
                            continue;
                        float ray = t;
                        while (ray >= 0.0f)
                        {
                            float px = ray * cc + m_matrix[12];
                            float pz = ray * ss + m_matrix[14];
                            float dx = shot->x - px;
                            float dz = shot->z - pz;
                            float dist2 = dz * dz + dx * dx;
                            if (dist2 <= 0.6f)
                            {
                                m_35524 = m_fortId;
                                hit = 1;
                                break;
                            }
                            ray -= 0.2f;
                            if (ray > -0.2f && ray < 0.0f)
                                ray = 0.0f;
                        }
                        if (hit)
                            break;
                    }
                }
            }
            int valid = bort >= 0 && camOk;
            m_api->v46(13, m_targetId, 0, g_aLl, valid, hit);
        }

        if (!m_33E70)
        {
            AcceptStateChanges();
            return 0;
        }

        int ammo = m_ship->GetItemCount(m_ship->m_name);
        int finished = 0;
        for (int r4 = 0; r4 < 5; ++r4)
        {
            CANNON_BORT *b = &m_borts[r4];
            int old = b->m_18;
            m_ship->m_borts[r4].progress = 1.0f -
                (float)old / ((float)b->m_28 - m_35530);
            if (ammo > 0)
            {
                b->m_18 = old - (int)delta;
                if (b->m_18 <= 0)
                {
                    finished = 1;
                    b->m_18 = 0;
                    for (int j = 0; j < m_cannonCount; ++j)
                    {
                        if (m_guns[j].m_bort == r4)
                            LoadCannon(j);
                    }
                    if (!m_33E6C && old > 0 && m_ship->m_1C4 == 1)
                    {
                        if (r4 == 1)
                            strcpy(m_message, g_aGunreadyleft);
                        else if (r4 == 3)
                            strcpy(m_message, g_aGunreadyright);
                    }
                }
            }
        }
        if (finished)
            m_33E6C = 0;

        int inactiveNoAmmo = 0;
        int inactive = 0;
        for (int r5 = 0; r5 < m_cannonCount; ++r5)
        {
            CANNON_GUN *gun = &m_guns[r5];
            if (ammo <= 0 && !gun->m_active)
                ++inactiveNoAmmo;
            if (!gun->m_active)
                ++inactive;
            if (gun->m_firing > 0)
            {
                gun->m_timer -= (int)delta;
                if (gun->m_timer <= 0)
                {
                    gun->m_firing = 0;
                    FireSingleCannon(r5);
                }
            }
        }
        if (m_ship->m_1C4 != 1 && ammo < inactive)
            inactiveNoAmmo = m_cannonCount;

        if (inactiveNoAmmo == m_cannonCount)
        {
            for (int r6 = 0; r6 < 4; ++r6)
            {
                char *name = g_cannonballs[r6];
                if (m_ship->GetItemCount(name) >= m_cannonCount)
                {
                    if (m_ship->m_1C4 == 1)
                    {
                        if (!strlen(m_ship->m_name))
                            m_33E68 = 1;
                        m_api->v46(2028, m_navigatorId, 0, g_aS_0,
                                   strlen(name) + 1, name);
                    }
                    else
                    {
                        m_api->v46(2028, m_id, 0, g_aS,
                                   strlen(name) + 1, name);
                        if (!strlen(m_ship->m_name))
                            m_33E68 = 1;
                        strcpy(m_ship->m_name, name);
                    }
                    break;
                }
            }
        }

        int type = m_ship->m_1C4;
        if ((type == 0 || type == 2) && (m_ship->m_AC & 2))
        {
            m_35518 -= (int)delta;
            if (m_35518 < 0)
            {
                m_35518 = rand() % 1000 + 700;
                for (int r7 = 0; r7 < 5; ++r7)
                    m_borts[r7].m_24 = 100000.0f;
                Fire();
            }
        }
        return 0;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::Execute(DWORD dtime)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::Execute(DWORD dtime)");
        throw;
    }
}


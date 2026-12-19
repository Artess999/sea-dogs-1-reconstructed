#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "CANNON.h"
#include "CANNON_data.h"

static inline float NormalizeAngleF(float angle)
{
    int k;
    if (angle >= 6.283185307179586)
    {
        k = (int)(angle * 0.15915494309189535);
        angle = (float)(angle - (double)(2 * k) * 3.141592653589793);
    }
    if (angle < 0.0f)
    {
        k = (int)-(angle * 0.15915494309189535);
        angle = (float)((double)(2 * k) * 3.141592653589793 + angle +
                        6.283185307179586);
    }
    return angle;
}

static inline float BearingRaw(float ax, float az, float bx, float bz)
{
    float dx = bx - ax;
    if (dx == 0.0f)
        return 0.0f;
    float dz = bz - az;
    float slope = dz / dx;
    double a = atan2(slope, 1.0);
    if (bx <= ax)
        return (float)(4.71238898038469 - a);
    return (float)(1.570796326794897 - a);
}

float CANNON::CalculateAngleForCannon(int bort, float angle)
{
    try
    {
        float result = -1.0f;
        dword shipId = (dword)m_ship->m_1BC;
        CANNON_ENTITY *ship = (CANNON_ENTITY *)m_api->v40(shipId);
        switch (bort)
        {
        case 1:
            result = NormalizeAngleF(angle + ship->m_154);
            break;
        case 2:
            result = NormalizeAngleF(angle - ship->m_14C);
            break;
        case 3:
            result = NormalizeAngleF(angle - ship->m_154);
            break;
        }
        return result;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("Cannon CalculateAngleForCannon");
        throw;
    }
    catch (...)
    {
        g_log->v01("Cannon CalculateAngleForCannon");
        throw;
    }
}

float CANNON::CalculateAngle(int bort, float angle)
{
    try
    {
        float result = -1.0f;
        dword shipId = (dword)m_ship->m_1BC;
        CANNON_ENTITY *ship = (CANNON_ENTITY *)m_api->v40(shipId);
        switch (bort)
        {
        case 1:
            result = NormalizeAngleF(angle - ship->m_154);
            break;
        case 2:
            result = NormalizeAngleF(angle + ship->m_14C);
            break;
        case 3:
            result = NormalizeAngleF(angle + ship->m_154);
            break;
        }
        return result;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("Cannon CalculateAngle");
        throw;
    }
    catch (...)
    {
        g_log->v01("Cannon CalculateAngle");
        throw;
    }
}

BOOL CANNON::CheckAngleX(long bort, float angle)
{
    try
    {
        float v = CalculateAngle((int)bort, angle);
        return (v >= 0.0f && v <= 0.35f) ||
               (v >= 5.8f && v <= 6.283185307179586);
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::CheckAngleX(long bort,float angle_x)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::CheckAngleX(long bort,float angle_x)");
        throw;
    }
}

int CANNON::GetFirstCannonIdxFromBort(long bort)
{
    try
    {
        int result = 0;
        while (result < m_cannonCount)
        {
            if (m_guns[result].m_bort == bort)
                return result;
            ++result;
        }
        return m_cannonCount - 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::GetFirstCannonIdxFromBort(long bort)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::GetFirstCannonIdxFromBort(long bort)");
        throw;
    }
}

int CANNON::AcceptStateChanges()
{
    try
    {
        m_ship = (CANNON_SHIP *)m_50;
        CalculateAllSkills();
        m_teamFlags = m_ship->m_90;
        if (m_ship && m_ship->m_1C4 == 1)
        {
            m_api->v46(0x7EB, m_navigatorId, 0, g_l_c, m_id);
            m_api->v46(0x7F2, m_navigatorId, m_id, g_f_b,
                       GetMaximumDistance());
        }
        CalculateAllSkills();
        if (!m_ship)
            return m_api->v45(12, 0, m_id, 0);
        int result;
        for (result = 1; result < 4; ++result)
            m_ship->m_borts[result].count = m_borts[result].m_1C;
        m_33E70 = 1;
        return result;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::AcceptStateChanges()");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::AcceptStateChanges()");
        throw;
    }
}

void CANNON::LoadWeaponTypes()
{
    try
    {
        CANNON_IDF idf;
        idf.Open(g_aResourceWorlds_0);
        for (int i = 0; i < idf.m_recordCount; ++i)
        {
            m_weaponTypes[i].reloadTime =
                (float)strtod(idf.GetField(i, g_aReloadtime), 0) *
                1000.0f;
            m_weaponTypes[i].fireRange =
                (float)atof(idf.GetField(i, g_aFirerange));
            int d = (int)strtol(idf.GetField(i, g_aDamage), 0, 0);
            m_weaponTypes[i].damage = (float)d;
        }
        idf.Close();
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::LoadWeaponTypes()");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::LoadWeaponTypes()");
        throw;
    }
}

dword CANNON::AddCannon(CANNON_VEC3 v1, CANNON_VEC3 v2, long direction,
                        long wtype, float dispers, float rtime)
{
    try
    {
        if (m_cannonCount >= 128)
            return 0;
        if (direction < 0 || direction >= 5)
            direction = 0;
        m_guns[m_cannonCount].v1 = v1;
        m_guns[m_cannonCount].v2 = v2;
        m_guns[m_cannonCount].m_18 = 0;
        m_guns[m_cannonCount].m_active = 0;
        m_guns[m_cannonCount].m_timer = 0;
        m_guns[m_cannonCount].m_firing = 0;
        float angle = NormalizeAngleF(v2.y);
        switch ((int)(angle * 0.6366197723675814 + 0.1f))
        {
        case 1:
            direction = 3;
            break;
        case 2:
            direction = 2;
            break;
        case 3:
            direction = 1;
            break;
        }
        if (m_50)
            wtype = ((CANNON_SHIP *)m_50)->m_554;
        m_borts[direction].m_28 = (int)m_weaponTypes[wtype].reloadTime;
        m_borts[direction].m_2C = m_weaponTypes[wtype].fireRange;
        m_borts[direction].m_30 = m_weaponTypes[wtype].damage;
        m_borts[direction].m_34 = 0.3f;
        m_guns[m_cannonCount].m_bort = (int)direction;
        ++m_cannonCount;
        ++m_borts[direction].m_1C;
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::AddCannon(CVECTOR v1,CVECTOR v2,long direction, long wtype, float dispers, float rtime)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::AddCannon(CVECTOR v1,CVECTOR v2,long direction, long wtype, float dispers, float rtime)");
        throw;
    }
}

int CANNON::Add_Object(long id)
{
    try
    {
        if (id == (long)m_id)
            return 0;
        CANNON_ENTITY *e = (CANNON_ENTITY *)m_api->v40((dword)id);
        if (!e)
            return 0;
        if (m_targetCount >= 256)
            return 0;
        for (int i = 0; i < m_targetCount; ++i)
        {
            if ((long)m_targets[i].id == id)
                return 1;
        }
        CANNON_SHIP *ship;
        ship = e->m_50;
        m_targets[m_targetCount].id = (dword)id;
        m_targets[m_targetCount].ship = ship;
        if (ship && ship->m_1C4 == 1)
            m_flagship = ship;
        ++m_targetCount;
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::Add_Object(long id)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::Add_Object(long id)");
        throw;
    }
}

int CANNON::Del_Object(long id)
{
    try
    {
        if (m_targetCount <= 0)
            return 0;
        int last;
        int index = 0;
        while (index < m_targetCount)
        {
            if (id == (long)m_targets[index].id)
            {
                last = m_targetCount - 1;
                m_targets[index] = m_targets[last];
                if (index == last)
                    m_targets[index].id = (dword)-1;
                --m_targetCount;
                return 1;
            }
            ++index;
        }
        return 0;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::Del_Object(long id)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::Del_Object(long id)");
        throw;
    }
}

void CANNON::UnloadCannons()
{
    try
    {
        if (m_ship)
        {
            CalculateAllSkills();
            int item = m_ship->FindItemIndex(m_lastShipName);
            int i;
            if (m_33E68)
            {
                for (i = 0; i < 5; ++i)
                {
                    if (m_354AC)
                    {
                        m_borts[i].m_18 = (int)((1.0f -
                            m_ship->m_borts[i].progress) *
                            ((float)m_borts[i].m_28 - m_35530));
                        if (m_borts[i].m_18 <= 0)
                        {
                            int j;
                            for (j = 0; j < m_cannonCount; ++j)
                            {
                                if (m_guns[j].m_bort == i)
                                    m_guns[j].m_active = 1;
                            }
                        }
                    }
                    else
                    {
                        m_borts[i].m_18 = 10;
                    }
                }
            }
            m_33E68 = 0;
            if (item >= 0)
            {
                for (i = 0; i < m_cannonCount; ++i)
                {
                    if (m_guns[i].m_active > 0)
                        m_ship->AddItem(item, 1);
                    m_guns[i].m_active = 0;
                }
                for (i = 0; i < 5; ++i)
                    m_borts[i].m_18 =
                        (int)((float)m_borts[i].m_28 - m_35530);
            }
        }
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::UnloadCannons()");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::UnloadCannons()");
        throw;
    }
}

int CANNON::LoadCannon(long idx)
{
    try
    {
        if (!m_ship)
            return 0;
        if (m_guns[idx].m_active > 0)
            return 1;
        m_ship->FindItemIndex(m_ship->m_name);
        m_guns[idx].m_active = m_ship->ConsumeItem(m_ship->m_name, 1);
        m_354F8 = !_strcmpi(m_ship->m_name, g_String2);
        return m_guns[idx].m_active;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::LoadCannon(long idx)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::LoadCannon(long idx)");
        throw;
    }
}

int CANNON::isFriend(long id)
{
    try
    {
        if (id < 0)
            return 0;
        if (!m_flagship)
            return 0;
        CANNON_ENTITY *e = (CANNON_ENTITY *)m_api->v40((dword)id);
        if (!e)
            return 0;
        CANNON_SHIP *ship = e->m_50;
        if (!ship)
            return 0;
        if (ship == m_flagship)
            return 1;
        for (int i = 1; i < 8; ++i)
        {
            CANNON_SHIP *f = m_flagship->m_friends[i];
            if (ship == f)
                return 1;
            if (!f)
                return 0;
        }
        return 0;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::isFriend(long id)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::isFriend(long id)");
        throw;
    }
}

int CANNON::isEnemy(long id)
{
    try
    {
        if (id >= 0 && m_ship)
        {
            CANNON_ENTITY *e = (CANNON_ENTITY *)m_api->v40((dword)id);
            if (e)
            {
                CANNON_SHIP *target = e->m_50;
                if (target && target->m_7C0 != 7 &&
                    m_ship->m_7C0 != 7)
                {
                    int targetNation = target->m_1C8;
                    BOOL targetIs1 = (targetNation == 1);
                    int shipNation = m_ship->m_1C8;
                    BOOL shipIs1 = (shipNation == 1);
                    BOOL eitherIs1 = (targetNation == 1 ||
                                      shipNation == 1);
                    if (targetIs1 && shipIs1)
                    {
                        int shipFlagId = m_ship->m_1BC;
                        int shipFriend = isFriend(shipFlagId);
                        int targetFlagId = target->m_1BC;
                        int targetFriend = isFriend(targetFlagId);
                        if (shipFriend != targetFriend)
                            return 1;
                    }
                    int targetNation2 = target->m_1C8;
                    int shipNation2 = m_ship->m_1C8;
                    if (targetNation2 != shipNation2 &&
                        (target->m_AC & 2))
                    {
                        if (eitherIs1)
                            return 1;
                        if (!m_teamFlags)
                            return 1;
                        CANNON_SHIP *flagship = m_flagship;
                        if (!flagship)
                            return 1;
                        int flagshipNation = flagship->m_1C8;
                        if (shipNation2 == flagshipNation ||
                            flagship == m_ship)
                            return m_teamFlags[targetNation2] == 2;
                        if (targetNation2 != flagshipNation)
                            return 1;
                        return m_teamFlags[shipNation2] == 2;
                    }
                }
            }
        }
        return 0;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::isEnemy(long id)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::isEnemy(long id)");
        throw;
    }
}

int CANNON::GetBortFromAngle(float angle)
{
    try
    {
        if (angle >= 0.9817477042468103 && angle <= 2.1598449493429825)
            return 3;
        if (angle >= 2.552544031041707 && angle <= 3.730641276137879)
            return 2;
        if (angle < 4.123340357836604 || angle > 5.301437602932776)
            return -1;
        return 1;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::GetBortFromAngle(float angle)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::GetBortFromAngle(float angle)");
        throw;
    }
}

int CANNON::GetBortFromAngleForShip(float angle)
{
    try
    {
        if (angle >= 0.9817477042468103 && angle <= 2.1598449493429825)
            return 1;
        if (angle >= 2.552544031041707 && angle <= 3.730641276137879)
            return 2;
        if (angle < 4.123340357836604 || angle > 5.301437602932776)
            return -1;
        return 3;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::GetBortFromAngleForShip(float angle)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::GetBortFromAngleForShip(float angle)");
        throw;
    }
}

double CANNON::GetMaximumDistance()
{
    try
    {
        float angle = 5.8f;
        float range = m_fireRangeMod * m_borts[1].m_2C;
        float cs = (float)cos(-angle);
        float sn = (float)sin(-angle);
        CANNON_VEC3 v = m_guns[GetFirstCannonIdxFromBort(1)].v1;
        float grav = -4.9f;
        float h = v.x * m_matrix[1] + v.y * m_matrix[5] +
                  v.z * m_matrix[9] + m_matrix[13];
        float t = (sqrt(h * cs * cs * (-4.0f * grav) /
                        (range * range) +
                        sn * cs * (sn * cs)) + sn * cs) /
                  (-2.0f * grav / (range * range));
        return t * t;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::GetMaximumDistance()");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::GetMaximumDistance()");
        throw;
    }
}

double CANNON::GetMaximumDistance(long bort)
{
    try
    {
        float a = CalculateAngle((int)bort, 5.8f);
        float range = m_borts[bort].m_2C * m_fireRangeMod;
        float cs = (float)cos(-a);
        float sn = (float)sin(-a);
        CANNON_VEC3 v = m_guns[GetFirstCannonIdxFromBort(bort)].v1;
        float grav = -4.9f;
        float h = v.x * m_matrix[1] + v.y * m_matrix[5] +
                  v.z * m_matrix[9] + m_matrix[13];
        float t = (sqrt(h * cs * cs * (-4.0f * grav) /
                        (range * range) +
                        sn * cs * (sn * cs)) + sn * cs) /
                  (-2.0f * grav / (range * range));
        return t * t;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::GetMaximumDistance(long bort)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::GetMaximumDistance(long bort)");
        throw;
    }
}

BOOL CANNON::isCanFire(long bort, CANNON_VEC3 *v_src, CANNON_VEC3 *v_dst)
{
    try
    {
        CANNON_VEC3 src = *v_src;
        CANNON_VEC3 dst = *v_dst;
        CANNON_ENTITY *ship = (CANNON_ENTITY *)m_api->v40((dword)m_ship->m_1BC);
        if (!ship)
            return 0;
        float bearing = BearingRaw(dst.x, dst.z, ship->m_140, ship->m_148);
        bearing = (float)(bearing - 3.141592653589793);
        float relative = NormalizeAngleF(ship->m_150 - bearing);
        if ((int)bort != GetBortFromAngleForShip(relative))
            return 0;
        float range = m_borts[bort].m_2C * m_fireRangeMod;
        float dist = (float)sqrt((src.z - dst.z) * (src.z - dst.z) +
                                 (src.x - dst.x) * (src.x - dst.x));
        if (dist == 0.0f)
            return 0;
        int gi = GetFirstCannonIdxFromBort(bort);
        CANNON_VEC3 v = m_guns[gi].v1;
        float gy = v.z * m_matrix[9] + v.y * m_matrix[5] +
                   v.x * m_matrix[1] + m_matrix[13];
        float targetY = dst.y;
        float slope = (targetY - gy) / dist;
        float t = dist * 4.9050002f / (range * range);
        float d = 1.0f - (t + slope) * t * 4.0f;
        if (d < 0.0f)
            return 0;
        float ang = (float)atan2((1.0f - (float)sqrt(d)) / (t + t), 1.0);
        return CheckAngleX(bort, ang);
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::isCanFire(long bort, CVECTOR *v_src, CVECTOR *v_dst)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::isCanFire(long bort, CVECTOR *v_src, CVECTOR *v_dst)");
        throw;
    }
}

void CANNON::CalculateAllSkills()
{
    try
    {
        m_3552C = 1.0f;
        m_35530 = 0.0f;
        m_35528 = 3000;
        if (!m_ship)
            return;
        int accuracy = m_ship->GetSkill(3);
        m_3552C = (float)accuracy;
        int reload = m_ship->GetSkill(4);
        m_35530 = (float)reload;
        int coordination = m_ship->GetSkill(5);
        m_35528 = coordination;
        if (m_3552C > 9.0f)
            m_3552C = 9.0f;
        if (m_35530 > 9.0f)
            m_35530 = 9.0f;
        if (coordination > 9)
            m_35528 = 9;
        if (m_3552C < 0.0f)
            m_3552C = 0.0f;
        if (m_35530 < 0.0f)
            m_35530 = 0.0f;
        if (m_35528 < 0)
            m_35528 = 0;
        m_3552C = (float)m_35538 * m_3552C * 0.0099999998f;
        if (m_3552C > 1.0f)
            m_3552C = 1.0f;
        m_35530 = (float)m_3553C *
                  m_weaponTypes[m_ship->m_554].reloadTime *
                  m_35530 * 0.0099999998f;
        float minReload = (float)m_35540;
        if (m_35530 < minReload)
            m_35530 = minReload;
        int penalty = m_35534 * m_35528;
        m_35528 = (int)((1.0f - (float)penalty * 0.0099999998f) *
                        m_35548);
        if (m_35528 < m_35544)
            m_35528 = m_35544;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::CalculateAllSkills()");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::CalculateAllSkills()");
        throw;
    }
}

dword CANNON::f5(dword iMsg, dword wParam, dword lParam)
{
    (void)lParam;
    try
    {
        int i;
        if (m_ship && m_ship->m_1C4 == 1 && iMsg == 0x100)
        {
            switch (g_keyTable->Find(0, wParam))
            {
            case 4:
                i = 0;
                while (i < 5)
                {
                    m_borts[i].m_24 = 100000.0f;
                    ++i;
                }
                Fire();
                break;
            case 9:
                m_354A0 ^= 1;
                break;
            }
        }
        return 0;
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }
}

void CANNON::AddLight(float x, float y, float z,
                      float vx, float vy, float vz, float angle)
{
    try
    {
        int best = 0x7fffffff;
        int selected = -1;
        int j = 0;
        while (j < 4)
        {
            int timer = m_lights[j].m_timer;
            if (timer < 0)
            {
                selected = j;
                int i = 0;
                while (i < 4)
                {
                    if ((m_lights[i].m_04 - x) * (m_lights[i].m_04 - x) +
                        (m_lights[i].m_08 - y) * (m_lights[i].m_08 - y) +
                        (m_lights[i].m_0C - z) * (m_lights[i].m_0C - z) <
                        ((m_lights[i].m_angle == angle) ? 0.3f : 0.1f))
                        return;
                    ++i;
                }
                break;
            }
            if (timer < best)
            {
                int i = 0;
                while (i < 4)
                {
                    if ((m_lights[i].m_04 - x) * (m_lights[i].m_04 - x) +
                        (m_lights[i].m_08 - y) * (m_lights[i].m_08 - y) +
                        (m_lights[i].m_0C - z) * (m_lights[i].m_0C - z) <
                        ((m_lights[i].m_angle == angle) ? 0.3f : 0.1f))
                        break;
                    ++i;
                }
                if (i == 4)
                {
                    best = (int)m_flagship;
                    selected = j;
                }
                j = i + 1;
            }
            else
            {
                ++j;
            }
        }
        if (selected >= 0)
        {
            m_lights[selected].Launch(x, y, z, vx, vy, vz);
            m_lights[selected].m_angle = angle;
        }
    }
    catch (int e)
    {
        g_log->v01(&e);
        g_log->v01("CANNON::AddLight(float x, float y, float z, float vx, float vy, float vz, float angle)");
        throw;
    }
    catch (...)
    {
        g_log->v01("CANNON::AddLight(float x, float y, float z, float vx, float vy, float vz, float angle)");
        throw;
    }
}


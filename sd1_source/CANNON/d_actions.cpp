#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "CANNON.h"
#include "CANNON_data.h"

static inline float NormalizeAngleF(float angle)
{
    if (angle >= 6.283185307179586)
    {
        int k = (int)(angle * 0.15915494309189535);
        angle = (float)(angle - (double)(2 * k) * 3.141592653589793);
    }
    if (angle < 0.0f)
    {
        int k = (int)-(angle * 0.15915494309189535);
        angle = (float)((double)(2 * k) * 3.141592653589793 + angle +
                        6.283185307179586);
    }
    return angle;
}

float CANNON::CalculateAngleForCannon(int bort, float angle)
{
    try
    {
        float result = -1.0f;
        CANNON_ENTITY *ship = m_api->a40((dword)m_ship->m_1BC);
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
        CANNON_ENTITY *ship = m_api->a40((dword)m_ship->m_1BC);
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
        for (int i = 0; i < m_cannonCount; ++i)
        {
            if (m_guns[i].m_bort == bort)
                return i;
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
            m_api->a46(0x7EB, m_navigatorId, 0, g_l_c, m_id);
            m_api->a46(0x7F2, m_navigatorId, m_id, g_f_b,
                       GetMaximumDistance());
        }
        CalculateAllSkills();
        if (!m_ship)
            return m_api->a45(12, 0, m_id, 0);
        for (int i = 1; i < 4; ++i)
            m_ship->m_borts[i].count = m_borts[i].m_1C;
        m_33E70 = 1;
        return 1;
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
            const char *v = idf.GetField(i, g_aReloadtime);
            m_weaponTypes[i].reloadTime =
                (float)(strtod(v, 0) * 1000.0f);
            v = idf.GetField(i, g_aFirerange);
            m_weaponTypes[i].fireRange = (float)atof(v);
            v = idf.GetField(i, g_aDamage);
            int d = (int)strtol(v, 0, 0);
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
        int sector = (int)(angle * 0.6366197723675814 + 0.1f);
        if (sector == 1)
            direction = 3;
        else if (sector == 2)
            direction = 2;
        else if (sector == 3)
            direction = 1;
        int weapon = m_50 ? ((CANNON_SHIP *)m_50)->m_554 : (int)wtype;
        CANNON_BORT *slot = &m_borts[direction];
        slot->m_28 = (int)m_weaponTypes[weapon].reloadTime;
        slot->m_2C = m_weaponTypes[weapon].fireRange;
        slot->m_30 = m_weaponTypes[weapon].damage;
        slot->m_34 = 0.3f;
        m_guns[m_cannonCount].m_bort = (int)direction;
        ++m_cannonCount;
        ++slot->m_1C;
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
        CANNON_ENTITY *e = m_api->a40((dword)id);
        if (!e)
            return 0;
        if (m_targetCount >= 256)
            return 0;
        for (int i = 0; i < m_targetCount; ++i)
        {
            if ((long)m_targets[i].id == id)
                return 1;
        }
        CANNON_SHIP *ship = e->m_50;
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
        int count = m_targetCount;
        if (count > 0)
        {
            int index = 0;
            while (index < count)
            {
                CANNON_TARGET_RECORD *rec = &m_targets[index];
                if ((long)rec->id == id)
                {
                    int last = count - 1;
                    *rec = m_targets[last];
                    if (index == last)
                        rec->id = (dword)-1;
                    --m_targetCount;
                    return 1;
                }
                ++index;
            }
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
        if (!m_ship)
            return;
        CalculateAllSkills();
        int item = m_ship->FindItemIndex(m_lastShipName);
        if (m_33E68)
        {
            for (int i = 0; i < 5; ++i)
            {
                if (m_354AC)
                {
                    int timer = (int)((1.0f - m_ship->m_borts[i].progress) *
                                      ((float)m_borts[i].m_28 - m_35530));
                    m_borts[i].m_18 = timer;
                    if (timer <= 0)
                    {
                        for (int j = 0; j < m_cannonCount; ++j)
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
            for (int i2 = 0; i2 < m_cannonCount; ++i2)
            {
                if (m_guns[i2].m_active > 0)
                    m_ship->AddItem(item, 1);
                m_guns[i2].m_active = 0;
            }
            for (int i3 = 0; i3 < 5; ++i3)
                m_borts[i3].m_18 =
                    (int)((float)m_borts[i3].m_28 - m_35530);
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
        CANNON_GUN *gun = &m_guns[idx];
        if (gun->m_active > 0)
            return 1;
        m_ship->FindItemIndex(m_ship->m_name);
        gun->m_active = m_ship->ConsumeItem(m_ship->m_name, 1);
        m_354F8 = !_strcmpi(m_ship->m_name, g_String2);
        return gun->m_active;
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
        CANNON_ENTITY *e = m_api->a40((dword)id);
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
        if (id < 0)
            return 0;
        if (!m_ship)
            return 0;
        CANNON_ENTITY *e = m_api->a40((dword)id);
        if (!e)
            return 0;
        CANNON_SHIP *target = e->m_50;
        if (!target)
            return 0;
        if (target->m_7C0 == 7)
            return 0;
        if (m_ship->m_7C0 == 7)
            return 0;
        int tn = target->m_1C8;
        int sn = m_ship->m_1C8;
        BOOL t1 = (tn == 1);
        BOOL s1 = (sn == 1);
        BOOL either = (tn == 1 || sn == 1);
        if (t1 && s1)
        {
            int sf = isFriend(m_ship->m_1BC);
            int tf = isFriend(target->m_1BC);
            if (sf != tf)
                return 1;
        }
        int tn2 = target->m_1C8;
        int sn2 = m_ship->m_1C8;
        if (tn2 == sn2 || !(target->m_AC & 2))
            return 0;
        if (either)
            return 1;
        if (!m_teamFlags)
            return 1;
        if (!m_flagship)
            return 1;
        int fn = m_flagship->m_1C8;
        if (sn2 == fn || m_flagship == m_ship)
            return m_teamFlags[tn2] == 2;
        if (tn2 != fn)
            return 1;
        return m_teamFlags[sn2] == 2;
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
        float range = m_fireRangeMod * m_borts[1].m_2C;
        float cs = (float)cos(-5.8f);
        float sn = (float)sin(-5.8f);
        CANNON_VEC3 v = m_guns[GetFirstCannonIdxFromBort(1)].v1;
        float h = v.z * m_matrix[9] + v.y * m_matrix[5] +
                  v.x * m_matrix[1] + m_matrix[13];
        float t = (sqrt(h * cs * cs * 19.6f / (range * range) +
                        sn * cs * (sn * cs)) + sn * cs) /
                  (9.8f / (range * range));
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
        float h = v.z * m_matrix[9] + v.y * m_matrix[5] +
                  v.x * m_matrix[1] + m_matrix[13];
        float t = (sqrt(h * cs * cs * 19.6f / (range * range) +
                        sn * cs * (sn * cs)) + sn * cs) /
                  (9.8f / (range * range));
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
        float sx = v_src->x;
        float sy = v_src->y;
        float sz = v_src->z;
        float dx = v_dst->x;
        float dy = v_dst->y;
        float dz = v_dst->z;
        CANNON_ENTITY *ship = m_api->a40((dword)m_ship->m_1BC);
        if (!ship)
            return 0;
        float ox = ship->m_140 - dx;
        float oz = ship->m_148 - dz;
        float bearing;
        if (ox == 0.0f)
        {
            bearing = 0.0f;
        }
        else
        {
            float slope = oz / ox;
            double a = atan2(slope, 1.0);
            double b;
            if (ship->m_140 <= (double)dx)
                b = 4.71238898038469 - a;
            else
                b = 1.5707963267948966 - a;
            bearing = (float)b;
        }
        bearing = (float)(bearing - 3.141592653589793);
        float relative = NormalizeAngleF(ship->m_150 - bearing);
        if ((int)bort != GetBortFromAngleForShip(relative))
            return 0;
        float range = m_borts[bort].m_2C * m_fireRangeMod;
        float dist = (float)sqrt((sz - dz) * (sz - dz) +
                                 (sx - dx) * (sx - dx));
        if (dist == 0.0f)
            return 0;
        int gi = GetFirstCannonIdxFromBort(bort);
        CANNON_VEC3 v = m_guns[gi].v1;
        float gy = v.z * m_matrix[9] + v.y * m_matrix[5] +
                   v.x * m_matrix[1] + m_matrix[13];
        float slope = (dy - gy) / dist;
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
        m_3552C = (float)m_ship->GetSkill(3);
        m_35530 = (float)m_ship->GetSkill(4);
        m_35528 = m_ship->GetSkill(5);
        if (m_3552C > 9.0f)
            m_3552C = 9.0f;
        if (m_35530 > 9.0f)
            m_35530 = 9.0f;
        if (m_35528 > 9)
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
        if (m_35530 < (float)m_35540)
            m_35530 = (float)m_35540;
        int t = m_35534 * m_35528;
        m_35528 = (int)((1.0f - (float)t * 0.0099999998f) * m_35548);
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
        if (m_ship && m_ship->m_1C4 == 1 && iMsg == 0x100)
        {
            int r = (int)g_keyTable->Find(0, wParam);
            if (r == 4)
            {
                for (int i = 0; i < 5; ++i)
                    m_borts[i].m_24 = 100000.0f;
                Fire();
            }
            else if (r == 9)
            {
                m_354A0 ^= 1;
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
                    float threshold = (m_lights[i].m_angle == angle) ? 0.3f : 0.1f;
                    float dx = m_lights[i].m_04 - x;
                    float dy = m_lights[i].m_08 - y;
                    float dz = m_lights[i].m_0C - z;
                    if (dx * dx + dy * dy + dz * dz < threshold)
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
                    float threshold = (m_lights[i].m_angle == angle) ? 0.3f : 0.1f;
                    float dx = m_lights[i].m_04 - x;
                    float dy = m_lights[i].m_08 - y;
                    float dz = m_lights[i].m_0C - z;
                    if (dx * dx + dy * dy + dz * dz < threshold)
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


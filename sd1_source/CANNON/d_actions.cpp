#include <windows.h>
#include "vec3.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "CANNON.h"
#include "CANNON_data.h"

static inline float NormalizeAngleF(float angle)
{
    int fullCycles;
    if (angle >= 6.283185307179586)
    {
        fullCycles = (int)(angle * 0.15915494309189535);
        angle = (float)(angle - (double)(2 * fullCycles) * 3.141592653589793);
    }
    if (angle < 0.0f)
    {
        fullCycles = (int)-(angle * 0.15915494309189535);
        angle = (float)((double)(2 * fullCycles) * 3.141592653589793 + angle + 6.283185307179586);
    }
    return angle;
}

static inline float BearingRaw(float fromX, float fromZ, float toX, float toZ)
{
    float xShift = toX - fromX;
    if (xShift == 0.0f)
        return 0.0f;
    float zShift = toZ - fromZ;
    float slope = zShift / xShift;
    double lineDirection = atan2(slope, 1.0);
    if (toX <= fromX)
        return (float)(4.71238898038469 - lineDirection);
    return (float)(1.570796326794897 - lineDirection);
}

float CANNON::CalculateAngleForCannon(int bort, float angle)
{
    try
    {
        float result = -1.0f;
        dword shipId = (dword)m_ship->m_entityId;
        CANNON_ENTITY *ship = (CANNON_ENTITY *)m_api->GetEntity(shipId);
        switch (bort)
        {
            case 1:
                result = NormalizeAngleF(angle + ship->m_roll);
                break;
            case 2:
                result = NormalizeAngleF(angle - ship->m_pitch);
                break;
            case 3:
                result = NormalizeAngleF(angle - ship->m_roll);
                break;
        }
        return result;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("Cannon CalculateAngleForCannon");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("Cannon CalculateAngleForCannon");
        throw;
    }
}

float CANNON::CalculateAngle(int bort, float angle)
{
    try
    {
        float result = -1.0f;
        dword shipId = (dword)m_ship->m_entityId;
        CANNON_ENTITY *ship = (CANNON_ENTITY *)m_api->GetEntity(shipId);
        switch (bort)
        {
            case 1:
                result = NormalizeAngleF(angle - ship->m_roll);
                break;
            case 2:
                result = NormalizeAngleF(angle + ship->m_pitch);
                break;
            case 3:
                result = NormalizeAngleF(angle + ship->m_roll);
                break;
        }
        return result;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("Cannon CalculateAngle");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("Cannon CalculateAngle");
        throw;
    }
}

BOOL CANNON::CheckAngleX(long bort, float angle_x)
{
    try
    {
        float adjustedAngle = CalculateAngle((int)bort, angle_x);
        return (adjustedAngle >= 0.0f && adjustedAngle <= 0.35f)
               || (adjustedAngle >= 5.8f && adjustedAngle <= 6.283185307179586);
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::CheckAngleX(long bort,float angle_x)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::CheckAngleX(long bort,float angle_x)");
        throw;
    }
}

int CANNON::GetFirstCannonIdxFromBort(long bort)
{
    try
    {
        int resultIndex = 0;
        while (resultIndex < m_cannonCount)
        {
            if (m_guns[resultIndex].m_bort == bort)
                return resultIndex;
            ++resultIndex;
        }
        return m_cannonCount - 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::GetFirstCannonIdxFromBort(long bort)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::GetFirstCannonIdxFromBort(long bort)");
        throw;
    }
}

int CANNON::AcceptStateChanges()
{
    int portIndex;
    try
    {
        m_ship = (CANNON_SHIP *)m_shipData;
        CalculateAllSkills();
        m_teamFlags = m_ship->m_teamFlags;
        if (m_ship && m_ship->m_isPlayer == 1)
        {
            m_api->Send_Message(0x7EB, m_navigatorId, 0, g_strFormatL_3, m_id);
            m_api->Send_Message(0x7F2, m_navigatorId, m_id, g_strFormatF_2, GetMaximumDistance());
        }
        CalculateAllSkills();
        if (!m_ship)
            return m_api->Send_Command(12, 0, m_id, 0);
        for (portIndex = 1; portIndex < 4; ++portIndex)
            m_ship->m_borts[portIndex].count = m_borts[portIndex].m_gunCount;
        m_ready = 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::AcceptStateChanges()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::AcceptStateChanges()");
        throw;
    }
    return portIndex;
}

void CANNON::LoadWeaponTypes()
{
    try
    {
        CANNON_IDF idf;
        idf.Open(g_strResourceWorldsCannonsIdf);
        for (int i = 0; i < idf.m_recordCount; ++i)
        {
            m_weaponTypes[i].reloadTime = (float)strtod(idf.GetField(i, g_strReloadtime), 0) * 1000.0f;
            m_weaponTypes[i].fireRange = (float)atof(idf.GetField(i, g_strFirerange));
            int damageTotal = (int)strtol(idf.GetField(i, g_strDamage), 0, 0);
            m_weaponTypes[i].damage = (float)damageTotal;
        }
        idf.Close();
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::LoadWeaponTypes()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::LoadWeaponTypes()");
        throw;
    }
}

dword CANNON::AddCannon(VEC3 v1, VEC3 v2, long direction, long wtype, float dispers, float rtime)
{
    try
    {
        if (m_cannonCount >= 128)
            return 0;
        if (direction < 0 || direction >= 5)
            direction = 0;
        m_guns[m_cannonCount].m_localPosition = v1;
        m_guns[m_cannonCount].m_localRotation = v2;
        m_guns[m_cannonCount].unk_18 = 0;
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
        if (m_shipData)
            wtype = ((CANNON_SHIP *)m_shipData)->m_weaponIndex;
        m_borts[direction].m_reloadTime = (int)m_weaponTypes[wtype].reloadTime;
        m_borts[direction].m_fireRange = m_weaponTypes[wtype].fireRange;
        m_borts[direction].m_damage = m_weaponTypes[wtype].damage;
        m_borts[direction].m_dispersion = 0.3f;
        m_guns[m_cannonCount].m_bort = (int)direction;
        ++m_cannonCount;
        ++m_borts[direction].m_gunCount;
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace(
            "CANNON::AddCannon(CVECTOR v1,CVECTOR v2,long direction, long wtype, float dispers, float rtime)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace(
            "CANNON::AddCannon(CVECTOR v1,CVECTOR v2,long direction, long wtype, float dispers, float rtime)");
        throw;
    }
}

int CANNON::Add_Object(long id)
{
    try
    {
        if (id == (long)m_id)
            return 0;
        CANNON_ENTITY *cannonEntity = (CANNON_ENTITY *)m_api->GetEntity((dword)id);
        if (!cannonEntity)
            return 0;
        if (m_targetCount >= 256)
            return 0;
        for (int i = 0; i < m_targetCount; ++i)
        {
            if ((long)m_targets[i].id == id)
                return 1;
        }
        CANNON_SHIP *ship;
        ship = cannonEntity->m_ship;
        m_targets[m_targetCount].id = (dword)id;
        m_targets[m_targetCount].ship = ship;
        if (ship && ship->m_isPlayer == 1)
            m_flagship = ship;
        ++m_targetCount;
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::Add_Object(long id)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::Add_Object(long id)");
        throw;
    }
}

int CANNON::Del_Object(long id)
{
    try
    {
        if (m_targetCount <= 0)
            return 0;
        int endPosition;
        int index = 0;
        while (index < m_targetCount)
        {
            if (id == (long)m_targets[index].id)
            {
                endPosition = m_targetCount - 1;
                m_targets[index] = m_targets[endPosition];
                if (index == endPosition)
                    m_targets[index].id = (dword)-1;
                --m_targetCount;
                return 1;
            }
            ++index;
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::Del_Object(long id)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::Del_Object(long id)");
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
            int item = m_ship->FindItemIndex(m_lastAmmoName);
            int i;
            if (m_bortsLoaded)
            {
                for (i = 0; i < 5; ++i)
                {
                    if (m_preserveReload)
                    {
                        m_borts[i].m_reloadTimer = (int)((1.0f - m_ship->m_borts[i].progress)
                                                         * ((float)m_borts[i].m_reloadTime - m_reloadReduction));
                        if (m_borts[i].m_reloadTimer <= 0)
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
                        m_borts[i].m_reloadTimer = 10;
                    }
                }
            }
            m_bortsLoaded = 0;
            if (item >= 0)
            {
                for (i = 0; i < m_cannonCount; ++i)
                {
                    if (m_guns[i].m_active > 0)
                        m_ship->AddItem(item, 1);
                    m_guns[i].m_active = 0;
                }
                for (i = 0; i < 5; ++i)
                    m_borts[i].m_reloadTimer = (int)((float)m_borts[i].m_reloadTime - m_reloadReduction);
            }
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::UnloadCannons()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::UnloadCannons()");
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
        int ammoIndex = m_ship->FindItemIndex(m_ship->m_ammoName);
        m_guns[idx].m_active = m_ship->ConsumeItem(m_ship->m_ammoName, 1);
        m_usingKnippels = !_strcmpi(m_ship->m_ammoName, g_strKnippels);
        return m_guns[idx].m_active;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::LoadCannon(long idx)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::LoadCannon(long idx)");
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
        CANNON_ENTITY *cannonEntity = (CANNON_ENTITY *)m_api->GetEntity((dword)id);
        if (!cannonEntity)
            return 0;
        CANNON_SHIP *ship = cannonEntity->m_ship;
        if (!ship)
            return 0;
        if (ship == m_flagship)
            return 1;
        for (int i = 1; i < 8; ++i)
        {
            CANNON_SHIP *friendVessel = m_flagship->m_friends[i];
            if (ship == friendVessel)
                return 1;
            if (!friendVessel)
                return 0;
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::isFriend(long id)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::isFriend(long id)");
        throw;
    }
}

int CANNON::isEnemy(long id)
{
    try
    {
        if (id >= 0 && m_ship)
        {
            CANNON_ENTITY *cannonEntity = (CANNON_ENTITY *)m_api->GetEntity((dword)id);
            if (cannonEntity)
            {
                CANNON_SHIP *target = cannonEntity->m_ship;
                if (target && target->m_shipClass != 7 && m_ship->m_shipClass != 7)
                {
                    int targetNation = target->m_nation;
                    BOOL targetIs1 = (targetNation == 1);
                    int shipNation = m_ship->m_nation;
                    BOOL shipIs1 = (shipNation == 1);
                    BOOL eitherIs1 = (targetNation == 1 || shipNation == 1);
                    if (targetIs1 && shipIs1)
                    {
                        int shipFlagId = m_ship->m_entityId;
                        int shipFriend = isFriend(shipFlagId);
                        int targetFlagId = target->m_entityId;
                        int targetFriend = isFriend(targetFlagId);
                        if (shipFriend != targetFriend)
                            return 1;
                    }
                    int targetNationData = target->m_nation;
                    int shipNationCopy = m_ship->m_nation;
                    if (targetNationData != shipNationCopy && (target->m_flags & 2))
                    {
                        if (eitherIs1)
                            return 1;
                        if (!m_teamFlags)
                            return 1;
                        CANNON_SHIP *flagship = m_flagship;
                        if (!flagship)
                            return 1;
                        int flagshipNation = flagship->m_nation;
                        if (shipNationCopy == flagshipNation || flagship == m_ship)
                            return m_teamFlags[targetNationData] == 2;
                        if (targetNationData != flagshipNation)
                            return 1;
                        return m_teamFlags[shipNationCopy] == 2;
                    }
                }
            }
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::isEnemy(long id)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::isEnemy(long id)");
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
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::GetBortFromAngle(float angle)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::GetBortFromAngle(float angle)");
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
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::GetBortFromAngleForShip(float angle)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::GetBortFromAngleForShip(float angle)");
        throw;
    }
}

double CANNON::GetMaximumDistance()
{
    try
    {
        float angle = 5.8f;
        float shotRange = m_fireRangeMod * m_borts[1].m_fireRange;
        float cosineX = (float)cos(-angle);
        float sineValue = (float)sin(-angle);
        VEC3 muzzleLocation = m_guns[GetFirstCannonIdxFromBort(1)].m_localPosition;
        float gravityAccel = -4.9f;
        float gunHeight = muzzleLocation.x * m_matrix[1] + muzzleLocation.y * m_matrix[5]
                          + muzzleLocation.z * m_matrix[9] + m_matrix[13];
        float trajectoryTerm = (sqrt(gunHeight * cosineX * cosineX * (-4.0f * gravityAccel) / (shotRange * shotRange)
                                     + sineValue * cosineX * (sineValue * cosineX))
                                + sineValue * cosineX)
                               / (-2.0f * gravityAccel / (shotRange * shotRange));
        return trajectoryTerm * trajectoryTerm;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::GetMaximumDistance()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::GetMaximumDistance()");
        throw;
    }
}

double CANNON::GetMaximumDistance(long bort)
{
    try
    {
        float elevationAngle = CalculateAngle((int)bort, 5.8f);
        float shotRange = m_borts[bort].m_fireRange * m_fireRangeMod;
        float cosineX = (float)cos(-elevationAngle);
        float sineValue = (float)sin(-elevationAngle);
        VEC3 muzzleLocation = m_guns[GetFirstCannonIdxFromBort(bort)].m_localPosition;
        float gravityAccel = -4.9f;
        float gunHeight = muzzleLocation.x * m_matrix[1] + muzzleLocation.y * m_matrix[5]
                          + muzzleLocation.z * m_matrix[9] + m_matrix[13];
        float trajectoryTerm = (sqrt(gunHeight * cosineX * cosineX * (-4.0f * gravityAccel) / (shotRange * shotRange)
                                     + sineValue * cosineX * (sineValue * cosineX))
                                + sineValue * cosineX)
                               / (-2.0f * gravityAccel / (shotRange * shotRange));
        return trajectoryTerm * trajectoryTerm;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::GetMaximumDistance(long bort)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::GetMaximumDistance(long bort)");
        throw;
    }
}

BOOL CANNON::isCanFire(long bort, VEC3 *v_src, VEC3 *v_dst)
{
    try
    {
        VEC3 sourceAnchor = *v_src;
        VEC3 endPoint = *v_dst;
        CANNON_ENTITY *ship = (CANNON_ENTITY *)m_api->GetEntity((dword)m_ship->m_entityId);
        if (!ship)
            return 0;
        float bearing = BearingRaw(endPoint.x, endPoint.z, ship->m_posX, ship->m_posZ);
        bearing = (float)(bearing - 3.141592653589793);
        float relative = NormalizeAngleF(ship->m_yaw - bearing);
        if ((int)bort != GetBortFromAngleForShip(relative))
            return 0;
        float shotRange = m_borts[bort].m_fireRange * m_fireRangeMod;
        float distanceSpan = (float)sqrt((sourceAnchor.z - endPoint.z) * (sourceAnchor.z - endPoint.z)
                                         + (sourceAnchor.x - endPoint.x) * (sourceAnchor.x - endPoint.x));
        if (distanceSpan == 0.0f)
            return 0;
        int barrelIndex = GetFirstCannonIdxFromBort(bort);
        VEC3 muzzleLocation = m_guns[barrelIndex].m_localPosition;
        float gunLevel = muzzleLocation.z * m_matrix[9] + muzzleLocation.y * m_matrix[5]
                         + muzzleLocation.x * m_matrix[1] + m_matrix[13];
        float targetY = endPoint.y;
        float slope = (targetY - gunLevel) / distanceSpan;
        float trajectoryTerm = distanceSpan * 4.9050002f / (shotRange * shotRange);
        float underRoot = 1.0f - (trajectoryTerm + slope) * trajectoryTerm * 4.0f;
        if (underRoot < 0.0f)
            return 0;
        float shotArc = (float)atan2((1.0f - (float)sqrt(underRoot)) / (trajectoryTerm + trajectoryTerm), 1.0);
        return CheckAngleX(bort, shotArc);
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::isCanFire(long bort, CVECTOR *v_src, CVECTOR *v_dst)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::isCanFire(long bort, CVECTOR *v_src, CVECTOR *v_dst)");
        throw;
    }
}

void CANNON::CalculateAllSkills()
{
    try
    {
        m_accuracyFactor = 1.0f;
        m_reloadReduction = 0.0f;
        m_fireDelayMax = 3000;
        if (!m_ship)
            return;
        int accuracy = m_ship->GetSkill(3);
        m_accuracyFactor = (float)accuracy;
        int reload = m_ship->GetSkill(4);
        m_reloadReduction = (float)reload;
        int coordination = m_ship->GetSkill(5);
        m_fireDelayMax = coordination;
        if (m_accuracyFactor > 9.0f)
            m_accuracyFactor = 9.0f;
        if (m_reloadReduction > 9.0f)
            m_reloadReduction = 9.0f;
        if (coordination > 9)
            m_fireDelayMax = 9;
        if (m_accuracyFactor < 0.0f)
            m_accuracyFactor = 0.0f;
        if (m_reloadReduction < 0.0f)
            m_reloadReduction = 0.0f;
        if (m_fireDelayMax < 0)
            m_fireDelayMax = 0;
        m_accuracyFactor = (float)m_accuracyUpgrade * m_accuracyFactor * 0.0099999998f;
        if (m_accuracyFactor > 1.0f)
            m_accuracyFactor = 1.0f;
        m_reloadReduction = (float)m_reloadUpgrade * m_weaponTypes[m_ship->m_weaponIndex].reloadTime * m_reloadReduction
                            * 0.0099999998f;
        float minReload = (float)m_reloadMin;
        if (m_reloadReduction < minReload)
            m_reloadReduction = minReload;
        int penalty = m_coordinationUpgrade * m_fireDelayMax;
        m_fireDelayMax = (int)((1.0f - (float)penalty * 0.0099999998f) * m_coordinationMax);
        if (m_fireDelayMax < m_coordinationMin)
            m_fireDelayMax = m_coordinationMin;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::CalculateAllSkills()");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::CalculateAllSkills()");
        throw;
    }
}

dword CANNON::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        int i;
        if (m_ship && m_ship->m_isPlayer == 1 && iMsg == 0x100)
        {
            switch (g_keyTable->Find(0, wParam))
            {
                case 4:
                    i = 0;
                    while (i < 5)
                    {
                        m_borts[i].m_targetDistance = 100000.0f;
                        ++i;
                    }
                    Fire();
                    break;
                case 9:
                    m_manualAim ^= 1;
                    break;
            }
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }
}

void CANNON::AddLight(float x, float y, float z, float vx, float vy, float vz, float angle)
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
                    if ((m_lights[i].m_posX - x) * (m_lights[i].m_posX - x)
                            + (m_lights[i].m_posY - y) * (m_lights[i].m_posY - y)
                            + (m_lights[i].m_posZ - z) * (m_lights[i].m_posZ - z)
                        < ((m_lights[i].m_angle == angle) ? 0.3f : 0.1f))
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
                    if ((m_lights[i].m_posX - x) * (m_lights[i].m_posX - x)
                            + (m_lights[i].m_posY - y) * (m_lights[i].m_posY - y)
                            + (m_lights[i].m_posZ - z) * (m_lights[i].m_posZ - z)
                        < ((m_lights[i].m_angle == angle) ? 0.3f : 0.1f))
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
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace("CANNON::AddLight(float x, float y, float z, float vx, float vy, float vz, float angle)");
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace("CANNON::AddLight(float x, float y, float z, float vx, float vy, float vz, float angle)");
        throw;
    }
}

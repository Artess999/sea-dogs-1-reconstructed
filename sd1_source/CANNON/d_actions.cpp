#include <windows.h>
#include "CANNON_math.h"
#include "cvector.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "CANNON.h"
#include "CANNON_data.h"

static const char g_traceCannonCalculateAngleForCannon[] = "Cannon CalculateAngleForCannon";
static const char g_traceCannonCalculateAngle[] = "Cannon CalculateAngle";
static const char g_traceCannonCheckAngleX[] = "CANNON::CheckAngleX(long bort,float angle_x)";
static const char g_traceCannonGetFirstCannonIdxFromBort[] = "CANNON::GetFirstCannonIdxFromBort(long bort)";
static const char g_traceCannonAcceptStateChanges[] = "CANNON::AcceptStateChanges()";
static const char g_traceCannonLoadWeaponTypes[] = "CANNON::LoadWeaponTypes()";
static const char g_traceCannonAddCannon[] =
    "CANNON::AddCannon(CVECTOR v1,CVECTOR v2,long direction, long wtype, float dispers, float rtime)";
static const char g_traceCannonAddObject[] = "CANNON::Add_Object(long id)";
static const char g_traceCannonDelObject[] = "CANNON::Del_Object(long id)";
static const char g_traceCannonUnloadCannons[] = "CANNON::UnloadCannons()";
static const char g_traceCannonLoadCannon[] = "CANNON::LoadCannon(long idx)";
static const char g_traceCannonIsFriend[] = "CANNON::isFriend(long id)";
static const char g_traceCannonIsEnemy[] = "CANNON::isEnemy(long id)";
static const char g_traceCannonGetBortFromAngle[] = "CANNON::GetBortFromAngle(float angle)";
static const char g_traceCannonGetBortFromAngleForShip[] = "CANNON::GetBortFromAngleForShip(float angle)";
static const char g_traceCannonGetMaximumDistance[] = "CANNON::GetMaximumDistance()";
static const char g_traceCannonGetMaximumDistanceBort[] = "CANNON::GetMaximumDistance(long bort)";
static const char g_traceCannonIsCanFire[] = "CANNON::isCanFire(long bort, CVECTOR *v_src, CVECTOR *v_dst)";
static const char g_traceCannonCalculateAllSkills[] = "CANNON::CalculateAllSkills()";
static const char g_traceCannonProcessMessageArgs[] = "CANNON::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
static const char g_traceCannonAddLight[] =
    "CANNON::AddLight(float x, float y, float z, float vx, float vy, float vz, float angle)";

static inline int GetShipNation(PLAYER *ship)
{
    return ship->m_profile.m_nation;
}

static inline int GetShipFlagId(PLAYER *ship)
{
    return ship->m_profile.m_nodeHandle;
}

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

float CANNON::CalculateAngleForCannon(int bort, float angle)
{
    try
    {
        float normalizedAngle = -1.0f;
        GAME_ENTITY *ship = GetShipEntity();
        if (!ship)
        {
            return normalizedAngle;
        }
        switch (bort)
        {
            case 3:
                normalizedAngle = NormalizeAngleF(angle - ship->m_dir.z);
                break;
            case 1:
                normalizedAngle = NormalizeAngleF(angle + ship->m_dir.z);
                break;
            case 2:
                normalizedAngle = NormalizeAngleF(angle - ship->m_dir.x);
                break;
        }
        return normalizedAngle;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonCalculateAngleForCannon);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonCalculateAngleForCannon);
        throw;
    }
}

float CANNON::CalculateAngle(int bort, float angle)
{
    try
    {
        float normalizedAngle = -1.0f;
        GAME_ENTITY *ship = GetShipEntity();
        if (!ship)
        {
            return normalizedAngle;
        }
        switch (bort)
        {
            case 3:
                normalizedAngle = NormalizeAngleF(angle + ship->m_dir.z);
                break;
            case 1:
                normalizedAngle = NormalizeAngleF(angle - ship->m_dir.z);
                break;
            case 2:
                normalizedAngle = NormalizeAngleF(angle + ship->m_dir.x);
                break;
        }
        return normalizedAngle;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonCalculateAngle);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonCalculateAngle);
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
        g_log->AppendTrace((void *)g_traceCannonCheckAngleX);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonCheckAngleX);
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
        return -1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonGetFirstCannonIdxFromBort);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonGetFirstCannonIdxFromBort);
        throw;
    }
}

int CANNON::AcceptStateChanges()
{
    int portIndex;
    try
    {
        m_ship = m_owner;
        CalculateAllSkills();
        if (!m_ship)
        {
            return m_api->Send_Command(MSG_ENGINE_DELETE_ENTITY, 0, m_id, 0);
        }
        m_teamFlags = m_ship->m_pointers.m_pMarqueStates;
        if (m_ship->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
        {
            m_api->Send_Message(MSG_NAVIGATOR_SET_CANNON, m_navigatorId, 0, "l", m_id);
            m_api->Send_Message(MSG_NAVIGATOR_SET_MAP_SCALE, m_navigatorId, m_id, "f", GetMaximumDistance());
        }
        CalculateAllSkills();
        for (portIndex = 1; portIndex < 4; ++portIndex)
            m_ship->m_borts[portIndex].m_count = m_borts[portIndex].m_gunCount;
        m_ready = 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonAcceptStateChanges);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonAcceptStateChanges);
        throw;
    }
    return portIndex;
}

void CANNON::LoadWeaponTypes()
{
    try
    {
        memset(m_weaponTypes, 0, sizeof(m_weaponTypes));
        IDF idf;
        if (!idf.Open("resource\\worlds\\cannons.idf"))
        {
            return;
        }
        int recordCount = idf.m_recordCount;
        if (recordCount > (int)(CANNON_WEAPON_TYPE_COUNT))
        {
            recordCount = (int)(CANNON_WEAPON_TYPE_COUNT);
        }
        for (int i = 0; i < recordCount; ++i)
        {
            const char *reloadField = idf.FindField(i, "reloadtime");
            const char *rangeField = idf.FindField(i, "firerange");
            const char *damageField = idf.FindField(i, "damage");
            m_weaponTypes[i].reloadTime = reloadField ? (float)strtod(reloadField, 0) * 1000.0f : 0.0f;
            m_weaponTypes[i].fireRange = rangeField ? (float)atof(rangeField) : 0.0f;
            m_weaponTypes[i].damage = damageField ? (float)strtol(damageField, 0, 0) : 0.0f;
        }
        idf.Close();
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonLoadWeaponTypes);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonLoadWeaponTypes);
        throw;
    }
}

dword CANNON::AddCannon(CVECTOR v1, CVECTOR v2, long direction, long wtype, float dispers, float rtime)
{
    try
    {
        if (m_cannonCount >= CANNON_GUN_COUNT)
            return 0;
        if (direction < 0 || direction >= CANNON_BORT_COUNT)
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
        if (m_owner)
            wtype = m_owner->m_ship.m_weaponIndex;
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
        g_log->AppendTrace((void *)g_traceCannonAddCannon);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonAddCannon);
        throw;
    }
}

int CANNON::Add_Object(long id)
{
    PLAYER *ship;
    try
    {
        if (id == (long)m_id)
            return 0;
        GAME_ENTITY *cannonEntity = (GAME_ENTITY *)m_api->GetEntity((dword)id);
        if (!cannonEntity)
            return 0;
        if (m_targetCount >= CANNON_TARGET_CAPACITY)
            return 0;
        for (int i = 0; i < m_targetCount; ++i)
        {
            if (m_targets[i].id == id)
                return 1;
        }
        ship = cannonEntity->m_owner;
        m_targets[m_targetCount].id = id;
        m_targets[m_targetCount].ship = ship;
        if (ship && ship->m_profile.m_isPlayer == PLAYER_KIND_HUMAN)
            m_flagship = ship;
        ++m_targetCount;
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonAddObject);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonAddObject);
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
            if (id == m_targets[index].id)
            {
                endPosition = m_targetCount - 1;
                m_targets[index] = m_targets[endPosition];
                if (index == endPosition)
                    m_targets[index].id = -1;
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
        g_log->AppendTrace((void *)g_traceCannonDelObject);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonDelObject);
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
        int item = m_ship->FindItemIndex(m_lastAmmoName);
        int slotIndex;
        if (m_bortsLoaded)
        {
            for (slotIndex = 0; slotIndex < (int)(CANNON_BORT_COUNT); ++slotIndex)
            {
                if (m_preserveReload)
                {
                    m_borts[slotIndex].m_reloadTimer =
                        (int)((1.0f - m_ship->m_borts[slotIndex].m_progress)
                              * ((float)m_borts[slotIndex].m_reloadTime - m_reloadReduction));
                    if (m_borts[slotIndex].m_reloadTimer <= 0)
                    {
                        int j;
                        for (j = 0; j < m_cannonCount; ++j)
                        {
                            if (m_guns[j].m_bort == slotIndex)
                                m_guns[j].m_active = 1;
                        }
                    }
                }
                else
                {
                    m_borts[slotIndex].m_reloadTimer = 10;
                }
            }
        }
        m_bortsLoaded = 0;
        if (item < 0)
            return;
        for (slotIndex = 0; slotIndex < m_cannonCount; ++slotIndex)
        {
            if (m_guns[slotIndex].m_active > 0)
                m_ship->AddItem(item, 1);
            m_guns[slotIndex].m_active = 0;
        }
        for (slotIndex = 0; slotIndex < (int)(CANNON_BORT_COUNT); ++slotIndex)
            m_borts[slotIndex].m_reloadTimer = (int)((float)m_borts[slotIndex].m_reloadTime - m_reloadReduction);
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonUnloadCannons);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonUnloadCannons);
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
        m_guns[idx].m_active = m_ship->ConsumeItem(m_ship->m_ship.m_ammoName, 1);
        m_usingKnippels = !_strcmpi(m_ship->m_ship.m_ammoName, "knippels");
        return m_guns[idx].m_active;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonLoadCannon);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonLoadCannon);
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
        GAME_ENTITY *cannonEntity = (GAME_ENTITY *)m_api->GetEntity((dword)id);
        if (!cannonEntity)
            return 0;
        PLAYER *vessel = cannonEntity->m_owner;
        if (!vessel)
            return 0;
        if (vessel == m_flagship)
            return 1;
        for (int i = 1; i < (int)(PLAYER_CHILD_CAPACITY); ++i)
        {
            if (vessel == m_flagship->m_children[i])
                return 1;
            if (!m_flagship->m_children[i])
                return 0;
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonIsFriend);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonIsFriend);
        throw;
    }
}

int CANNON::isEnemy(long id)
{
    try
    {
        int ourNationValue;
        int targetNationForFlag;
        int opponentFriend;
        int ownShipFriend;
        BOOL targetIsOne;
        BOOL eitherIs1;
        BOOL shipIs1;
        GAME_ENTITY *cannonObject;
        PLAYER *otherShip;
        if (id >= 0 && m_ship)
        {
            cannonObject = (GAME_ENTITY *)m_api->GetEntity((dword)id);
            if (cannonObject)
            {
                otherShip = cannonObject->m_owner;
                if (otherShip && otherShip->m_ship.m_shipClass != SHIP_CLASS_BOAT
                    && m_ship->m_ship.m_shipClass != SHIP_CLASS_BOAT)
                {
                    targetIsOne = (GetShipNation(otherShip) == NATION_PIRATE);
                    shipIs1 = (GetShipNation(m_ship) == NATION_PIRATE);
                    eitherIs1 = (GetShipNation(otherShip) == NATION_PIRATE || GetShipNation(m_ship) == NATION_PIRATE);
                    if (targetIsOne && shipIs1)
                    {
                        ownShipFriend = isFriend(GetShipFlagId(m_ship));
                        opponentFriend = isFriend(GetShipFlagId(otherShip));
                        if (ownShipFriend != opponentFriend)
                            return 1;
                    }
                    if (GetShipNation(otherShip) != GetShipNation(m_ship) && ((byte)otherShip->m_state & 2))
                    {
                        if (!eitherIs1 && m_teamFlags && m_flagship)
                        {
                            if (GetShipNation(m_ship) == GetShipNation(m_flagship) || m_flagship == m_ship)
                            {
                                targetNationForFlag = GetShipNation(otherShip);
                                if (m_teamFlags[targetNationForFlag] != MARQUE_HOSTILE)
                                    return 0;
                            }
                            else if (GetShipNation(otherShip) == GetShipNation(m_flagship))
                            {
                                ourNationValue = GetShipNation(m_ship);
                                if (m_teamFlags[ourNationValue] != MARQUE_HOSTILE)
                                    return 0;
                            }
                        }
                        return 1;
                    }
                }
            }
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonIsEnemy);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonIsEnemy);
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
        g_log->AppendTrace((void *)g_traceCannonGetBortFromAngle);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonGetBortFromAngle);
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
        g_log->AppendTrace((void *)g_traceCannonGetBortFromAngleForShip);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonGetBortFromAngleForShip);
        throw;
    }
}

double CANNON::GetMaximumDistance()
{
    try
    {
        float firingAngle = 5.8f;
        float maxRange = m_fireRangeMod * m_borts[1].m_fireRange;
        float cosAngle = (float)cos(-firingAngle);
        float sinAngle = (float)sin(-firingAngle);
        int gunIndex = GetFirstCannonIdxFromBort(1);
        if (gunIndex < 0)
        {
            return 0.0;
        }
        CVECTOR muzzlePoint = m_guns[gunIndex].m_localPosition;
        float gravityConst = -4.9f;
        float startHeight = muzzlePoint.x * m_matrix.m[1] + muzzlePoint.y * m_matrix.m[5]
                            + muzzlePoint.z * m_matrix.m[9] + m_matrix.m[13];
        float trajectory =
            ((float)sqrt(startHeight * cosAngle * cosAngle * (-4.0f * gravityConst) / (maxRange * maxRange)
                         + (sinAngle * cosAngle) * (sinAngle * cosAngle))
             + sinAngle * cosAngle)
            / (-2.0f * gravityConst / (maxRange * maxRange));
        return trajectory * trajectory;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonGetMaximumDistance);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonGetMaximumDistance);
        throw;
    }
}

float CANNON::GetMaximumDistance(long bort)
{
    try
    {
        float firingAngle = CalculateAngle((int)bort, 5.8f);
        float maxRange = m_borts[bort].m_fireRange * m_fireRangeMod;
        float cosAngle = (float)cos(-firingAngle);
        float sinAngle = (float)sin(-firingAngle);
        int gunIndex = GetFirstCannonIdxFromBort(bort);
        if (gunIndex < 0)
        {
            return 0.0f;
        }
        CVECTOR muzzlePoint = m_guns[gunIndex].m_localPosition;
        float gravityConst = -4.9f;
        float startHeight = muzzlePoint.x * m_matrix.m[1] + muzzlePoint.y * m_matrix.m[5]
                            + muzzlePoint.z * m_matrix.m[9] + m_matrix.m[13];
        float trajectory =
            ((float)sqrt(startHeight * cosAngle * cosAngle * (-4.0f * gravityConst) / (maxRange * maxRange)
                         + (sinAngle * cosAngle) * (sinAngle * cosAngle))
             + sinAngle * cosAngle)
            / (-2.0f * gravityConst / (maxRange * maxRange));
        return trajectory * trajectory;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonGetMaximumDistanceBort);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonGetMaximumDistanceBort);
        throw;
    }
}

BOOL CANNON::isCanFire(long bort, CVECTOR *v_src, CVECTOR *v_dst)
{
    try
    {
        float rangeDistance;
        GAME_ENTITY *shipEntity;
        float rawFromX;
        float targetHeight;
        float gunLevel;
        float shotRange;
        float slope;
        float radicand;
        float shipBearing;
        CVECTOR anchorPoint = *v_src;
        CVECTOR targetPoint = *v_dst;
        float fromPointZ;
        float trajectoryCoef;
        CVECTOR gunPos;
        shipEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_ship->m_profile.m_nodeHandle);
        if (!shipEntity)
            return 0;
        fromPointZ = targetPoint.z;
        rawFromX = targetPoint.x;
        shipBearing = NormalizeAngleF(
            shipEntity->m_dir.y - CannonBearingRaw(shipEntity->m_pos.x, shipEntity->m_pos.z, rawFromX, fromPointZ));
        if ((int)bort != GetBortFromAngleForShip(shipBearing))
            return 0;
        shotRange = m_borts[bort].m_fireRange * m_fireRangeMod;
        rangeDistance = (float)sqrt((anchorPoint.x - targetPoint.x) * (anchorPoint.x - targetPoint.x)
                                    + (anchorPoint.z - targetPoint.z) * (anchorPoint.z - targetPoint.z));
        if (rangeDistance == 0.0f)
            return 0;
        int gunIndex = GetFirstCannonIdxFromBort(bort);
        if (gunIndex < 0)
        {
            return 0;
        }
        gunPos = m_guns[gunIndex].m_localPosition;
        gunLevel = gunPos.x * m_matrix.m[1] + gunPos.y * m_matrix.m[5] + gunPos.z * m_matrix.m[9] + m_matrix.m[13];
        targetHeight = targetPoint.y;
        slope = (targetHeight - gunLevel) / rangeDistance;
        trajectoryCoef = rangeDistance * 4.9050002f / (shotRange * shotRange);
        radicand = 1.0f - (trajectoryCoef + slope) * trajectoryCoef * 4.0f;
        if (radicand < 0.0f)
            return 0;
        radicand = (float)atan((1.0f - (float)sqrt(radicand)) / (trajectoryCoef + trajectoryCoef));
        if (!CheckAngleX(bort, radicand))
            return 0;
        return 1;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonIsCanFire);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonIsCanFire);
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
        m_reloadReduction = (float)m_reloadUpgrade * m_weaponTypes[m_ship->m_ship.m_weaponIndex].reloadTime
                            * m_reloadReduction * 0.0099999998f;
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
        g_log->AppendTrace((void *)g_traceCannonCalculateAllSkills);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonCalculateAllSkills);
        throw;
    }
}

long CANNON::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{
    try
    {
        if (!m_ship)
            return 0;
        if (m_ship->m_profile.m_isPlayer != PLAYER_KIND_HUMAN)
            return 0;
        if (iMsg != WM_KEYDOWN)
            return 0;
        switch (g_keyTable->Find(0, wParam))
        {
            case 4:
            {
                int i;
                for (i = 0; i < (int)(CANNON_BORT_COUNT); i++)
                {
                    m_borts[i].m_targetDistance = 100000.0f;
                }
                Fire();
                break;
            }
            case 9:
                m_manualAim ^= 1;
                break;
        }
        return 0;
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonProcessMessageArgs);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonProcessMessageArgs);
        throw;
    }
}

static inline float LightDist(const CANNON_LIGHT &light, float x, float y, float z)
{
    return (light.m_posX - x) * (light.m_posX - x) + (light.m_posY - y) * (light.m_posY - y)
           + (light.m_posZ - z) * (light.m_posZ - z);
}

static inline int LightTimer(const CANNON_LIGHT &light)
{
    return light.m_timer;
}

void CANNON::AddLight(float x, float y, float z, float vx, float vy, float vz, float angle)
{
    try
    {
        int j = 0;
        int best = 0x7fffffff;
        int index = -1;
        while (j < (int)(CANNON_LIGHT_COUNT))
        {
            int timer = LightTimer(m_lights[j]);
            if (timer < 0)
            {
                bool nearby = false;
                for (int k = 0; k < (int)(CANNON_LIGHT_COUNT); ++k)
                {
                    float threshold = (m_lights[k].m_angle != angle) ? 0.1f : 0.3f;
                    if (LightDist(m_lights[k], x, y, z) < threshold)
                    {
                        nearby = true;
                        break;
                    }
                }
                index = nearby ? -1 : j;
                break;
            }
            else if (timer < best)
            {
                bool nearby = false;
                for (int k = 0; k < (int)(CANNON_LIGHT_COUNT); ++k)
                {
                    float threshold = (m_lights[k].m_angle != angle) ? 0.1f : 0.3f;
                    if (LightDist(m_lights[k], x, y, z) < threshold)
                    {
                        nearby = true;
                        break;
                    }
                }
                if (!nearby)
                {
                    best = timer;
                    index = j;
                }
            }
            ++j;
        }
        if (index >= 0)
        {
            m_lights[index].Launch(x, y, z, vx, vy, vz);
            m_lights[index].m_angle = angle;
        }
    }
    catch (int exceptionCode)
    {
        g_log->AppendTrace((void *)exceptionCode);
        g_log->AppendTrace((void *)g_traceCannonAddLight);
        throw 0;
    }
    catch (...)
    {
        g_log->AppendTrace((void *)g_traceCannonAddLight);
        throw;
    }
}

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

        m_meshService = (SERVICE *)m_api->v59(m_api->v50(), 2);
        if (!m_meshService)
            return 0;

        m_soundService = (SERVICE *)m_api->v59(m_api->v50(), 3);
        if (!m_soundService)
            return 0;

        m_flags = 0x19;
        unk_40 = 8;
        m_damageHandle = -1;
        m_smokeHandle = (long)m_api->v35(g_smoke, 0x21, 0);
        FORT_HANDLE_OBJECT *handlePointer = (FORT_HANDLE_OBJECT *)m_api->v40((dword)m_smokeHandle);
        if (handlePointer)
            handlePointer->m_owner = m_id;

        for (int itemIndex = 0; itemIndex < 16; ++itemIndex)
            m_records[itemIndex].id = -1;

        return 1;
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
        ((LOG *)g_log)->AppendTrace((void *)g_funcInitName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcInitName);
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
        float hitDamage = ((float)rand() * 1.5259255e-5f + 0.5f) * 0.002f;

        if (m_damageHandle == -1)
        {
            m_damageHandle = (long)m_api->v35(g_damage, m_level + 1, 0);
            FORT_HANDLE_OBJECT *handlePointer = (FORT_HANDLE_OBJECT *)m_api->v40((dword)m_damageHandle);
            if (handlePointer)
            {
                handlePointer->m_owner = m_id;
                m_api->v46(0x0E, (dword)m_damageHandle, m_id, 0);
            }
        }

        if (!message)
            return 0;

        MESSAGE_HEAD head = message->head;

        switch (head.type)
        {
            case 0x0E:
            {
                char hasRemainingTarget = 0;
                if (!m_systemData)
                    return 0;

                for (int currentSlot = 0; currentSlot < 16; ++currentSlot)
                {
                    dword slotTargetValue = m_systemData->targets[currentSlot];
                    if (!slotTargetValue)
                        continue;

                    if (UpdateTarget(slotTargetValue, currentSlot))
                        hasRemainingTarget = 1;
                    else
                        m_systemData->targets[currentSlot] = 0;
                }

                if (!hasRemainingTarget)
                    m_api->v45(0x3001, m_api->v42(g_fortCannon1, 0), 0, 0);
                else
                    m_api->v45(0x3000, m_api->v42(g_fortCannon2, 0), 0, 0);

                FORT_SYSTEMDATA *systemPtr = m_systemData;
                strcpy(systemPtr->name, g_fort);
                systemPtr->unk_7C0 = 0;
                systemPtr->hullMax = 20000;
                systemPtr->hullCur = 20000;
                systemPtr->hullRatio = 1.0f;
                return 0;
            }
            case 0x19:
            {
                dword firstHitValue = FortMessage19(message)->hitParam0;
                float pos[3];
                pos[0] = FortMessage19(message)->hitX;
                pos[1] = FortMessage19(message)->hitY;
                pos[2] = FortMessage19(message)->hitZ;
                dword secondHitData = FortMessage19(message)->hitParam4;
                dword directionComponentX = FortMessage19(message)->dirX;
                dword yDirComponent = FortMessage19(message)->dirY;
                dword directionZValue = FortMessage19(message)->dirZ;
                dword damageCategory = FortMessage19(message)->hitKind;
                dword ownerHandle = FortMessage19(message)->ownerEntityId;
                float damageScale = FortMessage19(message)->damageScale;

                hitDamage = damageScale * hitDamage;
                switch (damageCategory)
                {
                    case 0:
                        break;
                    case 1:
                        hitDamage *= 0.3f;
                        break;
                    case 2:
                        hitDamage *= 0.7f;
                        break;
                    case 3:
                        hitDamage *= 2.5f;
                        break;
                    default:
                        break;
                }

                m_api->v46(0x200, m_ownerId, m_id, g_fsll, hitDamage, 12, pos, ownerHandle, m_id);

                dword dirVec3[3];
                float hitPos[3];
                dirVec3[0] = directionComponentX;
                dirVec3[1] = yDirComponent;
                dirVec3[2] = directionZValue;
                hitPos[0] = pos[0];
                hitPos[1] = pos[1];
                hitPos[2] = pos[2];

                dword explosionFxId = m_api->v47(0x0E, 0, 0, g_ss, 12, hitPos, 12, dirVec3);
                m_api->v35(g_explosion, 40, explosionFxId);

                if (m_damageHandle != -1)
                {
                    m_api->v46(0x19, (dword)m_damageHandle, m_id, g_llFff, firstHitValue, secondHitData, pos[0], pos[1],
                               pos[2]);
                }

                m_soundService->v01(g_fhit, pos, 0);
                return 0;
            }
            case 0xF0AA:
            {
                float shellPosX = FortMessageAA(message)->x;
                float shellPosY = FortMessageAA(message)->y;
                float shellPosZ = FortMessageAA(message)->z;
                float dirYawSin = FortMessageAA(message)->sinYaw;
                float dirYawCosine = FortMessageAA(message)->cosYaw;
                FindTarget(shellPosX, shellPosY, shellPosZ, dirYawSin, dirYawCosine);
                break;
            }
        }

        return 0;
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcessName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcProcessName);
        throw;
    }
}

dword FORT::f4(dword delta, dword viewIndex)
{

    for (int itemIndex = 0; itemIndex < 16; ++itemIndex)
    {
        if (m_records[itemIndex].id >= 0)
            ReleaseTargets(itemIndex);
    }

    m_meshService->v26(m_id);
    return 0;
}

dword FORT::Realize(dword delta)
{

    try
    {
        if (!m_systemData)
            throw g_fortExecuteSys;

        for (int itemIndex = 0; itemIndex < 16; ++itemIndex)
        {
            if (m_records[itemIndex].id >= 0)
                ReleaseTargets(itemIndex);
        }
    }
    catch (int errorValue)
    {
        ((LOG *)g_log)->AppendTrace((void *)errorValue);
        ((LOG *)g_log)->AppendTrace((void *)g_funcExecuteName);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_funcExecuteName);
        throw;
    }

    return 0;
}

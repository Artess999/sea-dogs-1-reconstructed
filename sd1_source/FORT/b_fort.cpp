#include <windows.h>
#include "log.h"
#include <stdlib.h>
#include <string.h>
#include "FORT.h"
#include "message_cursor.h"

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
    g_log = (void *)((VAPI *)_API)->GetLog();

    try
    {
        m_api = (VAPI *)_API;
        if (!m_api)
            return 0;

        m_meshService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (!m_meshService)
            return 0;

        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        if (!m_soundService)
            return 0;

        m_flags = 0x19;
        unk_40 = 8;
        m_damageHandle = -1;
        m_smokeHandle = (long)m_api->CreateEntityDefault(g_smoke, 0x21, 0);
        FORT_HANDLE_OBJECT *handlePointer = (FORT_HANDLE_OBJECT *)m_api->GetEntity((dword)m_smokeHandle);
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

static FORT_MESSAGE_19 *FortMessage19(LPBYTE pData)
{
    return (FORT_MESSAGE_19 *)pData;
}

static FORT_MESSAGE_AA *FortMessageAA(LPBYTE pData)
{
    return (FORT_MESSAGE_AA *)pData;
}

dword FORT::ProcessMessage(LPBYTE pData)
{
    try
    {
        float hitDamage = ((float)rand() * 1.5259255e-5f + 0.5f) * 0.002f;

        if (m_damageHandle == -1)
        {
            m_damageHandle = (long)m_api->CreateEntityDefault(g_damage, m_level + 1, 0);
            FORT_HANDLE_OBJECT *handlePointer = (FORT_HANDLE_OBJECT *)m_api->GetEntity((dword)m_damageHandle);
            if (handlePointer)
            {
                handlePointer->m_owner = m_id;
                m_api->Send_Message(0x0E, (dword)m_damageHandle, m_id, 0);
            }
        }

        if (!pData)
            return 0;

        MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;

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
                    m_api->Send_Command(0x3001, m_api->FindEntityByName(g_fortCannon1, 0), 0, 0);
                else
                    m_api->Send_Command(0x3000, m_api->FindEntityByName(g_fortCannon2, 0), 0, 0);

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
                dword firstHitValue = FortMessage19(pData)->hitParam0;
                float pos[3];
                pos[0] = FortMessage19(pData)->hitX;
                pos[1] = FortMessage19(pData)->hitY;
                pos[2] = FortMessage19(pData)->hitZ;
                dword secondHitData = FortMessage19(pData)->hitParam4;
                dword directionComponentX = FortMessage19(pData)->dirX;
                dword yDirComponent = FortMessage19(pData)->dirY;
                dword directionZValue = FortMessage19(pData)->dirZ;
                dword damageCategory = FortMessage19(pData)->hitKind;
                dword ownerHandle = FortMessage19(pData)->ownerEntityId;
                float damageScale = FortMessage19(pData)->damageScale;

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

                m_api->Send_Message(0x200, m_ownerId, m_id, g_fsll, hitDamage, 12, pos, ownerHandle, m_id);

                dword dirVec3[3];
                float hitPos[3];
                dirVec3[0] = directionComponentX;
                dirVec3[1] = yDirComponent;
                dirVec3[2] = directionZValue;
                hitPos[0] = pos[0];
                hitPos[1] = pos[1];
                hitPos[2] = pos[2];

                dword explosionFxId = (dword)m_api->Send_Event_For_Reply(0x0E, 0, 0, g_ss, 12, hitPos, 12, dirVec3);
                m_api->CreateEntityDefault(g_explosion, 40, explosionFxId);

                if (m_damageHandle != -1)
                {
                    m_api->Send_Message(0x19, (dword)m_damageHandle, m_id, g_llFff, firstHitValue, secondHitData,
                                        pos[0], pos[1], pos[2]);
                }

                m_soundService->PlaySoundByName(g_fhit, (dword)pos, 0);
                return 0;
            }
            case 0xF0AA:
            {
                float shellPosX = FortMessageAA(pData)->x;
                float shellPosY = FortMessageAA(pData)->y;
                float shellPosZ = FortMessageAA(pData)->z;
                float dirYawSin = FortMessageAA(pData)->sinYaw;
                float dirYawCosine = FortMessageAA(pData)->cosYaw;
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

dword FORT::Realize(dword delta, dword viewIndex)
{

    for (int itemIndex = 0; itemIndex < 16; ++itemIndex)
    {
        if (m_records[itemIndex].id >= 0)
            ReleaseTargets(itemIndex);
    }

    m_meshService->RenderCoreItem(m_id);
    return 0;
}

dword FORT::Execute(dword Time)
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

#include <windows.h>
#include "log.h"
#include <stdlib.h>
#include <string.h>
#include "FORT.h"
#include "message_cursor.h"
#include "game_codes.h"
#include "cvector.h"

static const char g_funcInitName[] = "FORT::Init(void * _API)";
static const char g_funcProcessName[] = "FORT::ProcessMessage(LPBYTE pData)";
static const char g_funcExecuteName[] = "FORT::Execute(DWORD Time)";
static void *g_log = 0;

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new FORT;
}

FORT::FORT()
{
    m_api = 0;
    m_meshService = 0;
    m_soundService = 0;
    m_damageHandle = -1;
    m_smokeHandle = -1;
    for (int recordIndex = 0; recordIndex < (int)(FORT_RECORD_CAPACITY); ++recordIndex)
    {
        m_records[recordIndex].id = -1;
    }
}

BOOL FORT::Init(void *_API)
{
    m_api = (VAPI *)_API;
    if (!m_api)
    {
        return 0;
    }
    g_log = (void *)m_api->GetLog();

    try
    {
        m_meshService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (!m_meshService)
            return 0;

        m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
        if (!m_soundService)
            return 0;

        m_flags = 0x19;
        m_categoryFlags = 8;
        m_damageHandle = -1;
        m_smokeHandle = (long)m_api->CreateEntityDefault("smoke", 0x21, 0);
        GAME_ENTITY *handlePointer = (GAME_ENTITY *)m_api->GetEntity((dword)m_smokeHandle);
        if (handlePointer)
            handlePointer->m_refId = m_id;

        for (int itemIndex = 0; itemIndex < (int)(FORT_RECORD_CAPACITY); ++itemIndex)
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

struct FORT_RAW_VEC3
{
    dword x;
    dword y;
    dword z;

    FORT_RAW_VEC3()
    {
    }

    FORT_RAW_VEC3(dword xValue, dword yValue, dword zValue) : x(xValue), y(yValue), z(zValue)
    {
    }
};

__inline dword FORT::SendFortEvent(CVECTOR hitPosition, FORT_RAW_VEC3 direction)
{
    dword eventId = (dword)m_api->Send_Event_For_Reply(MSG_ENGINE_SET_DATA, 0, 0, "ss", sizeof(hitPosition),
                                                       &hitPosition, sizeof(direction), &direction);
    return eventId;
}

long FORT::ProcessMessage(LPBYTE pData)
{
    try
    {
        float posZ;
        float posY;
        float shellCoordX;
        float cos;
        float sinValue;
        long soundResult;
        int slot;
        GAME_ENTITY *damageObject;
        FORT_RAW_VEC3 dirVector;
        MESSAGE_PAYLOAD_CURSOR cursor;
        MESSAGE_HEAD msgHdr;
        dword firstPayload;
        float dmg;
        dword sourceHandle;
        CVECTOR position;
        char hasRemainingTarget;
        dword hitArg4;
        dword hitKind;
        float damageScale;

        dmg = ((float)rand() * 1.5259255e-5f + 0.5f) * 0.002f;

        if (m_damageHandle == -1)
        {
            m_damageHandle = (long)m_api->CreateEntityDefault("damage", m_level + 1, 0);
            damageObject = (GAME_ENTITY *)m_api->GetEntity((dword)m_damageHandle);
            if (damageObject)
            {
                damageObject->m_refId = m_id;
                m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_damageHandle, m_id, 0);
            }
        }

        if (!pData)
            return 0;

        cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->head.id);
        msgHdr = ((MESSAGE_CURSOR *)pData)->head;
        cursor.SkipWords(4);

        switch (msgHdr.type)
        {
            case MSG_ENGINE_SET_DATA:
            {
                hasRemainingTarget = 0;
                if (!m_owner)
                    return 0;

                for (slot = 0; slot < (int)(PLAYER_RIG_DAMAGE_COUNT); ++slot)
                {
                    if (!m_owner->m_rig.m_rigDamage[slot])
                        continue;

                    if (!UpdateTarget(m_owner->m_rig.m_rigDamage[slot], slot))
                        m_owner->m_rig.m_rigDamage[slot] = 0;
                    else
                        hasRemainingTarget = 1;
                }

                if (!hasRemainingTarget)
                    m_api->Send_Command(MSG_FORT_CANNON_RESET_SHOTS, m_api->FindEntityByName("fort_cannon", 0), 0, 0);
                else
                    m_api->Send_Command(MSG_FORT_CANNON_DISTRIBUTE_SHOTS, m_api->FindEntityByName("fort_cannon", 0), 0,
                                        0);

                strcpy(m_owner->m_ship.m_model, "fort");
                m_owner->m_ship.m_shipClass = 0;
                m_owner->m_ship.m_hullMax = 20000;
                m_owner->m_ship.m_hullCur = 20000;
                m_owner->m_ship.m_hullRatio = 1.0f;
                return 0;
            }
            case MSG_ENGINE_DAMAGE:
            {
                firstPayload = cursor.PeekWord();
                cursor.SkipWords(1);
                position.x = cursor.PeekFloat();
                cursor.SkipWords(1);
                position.y = cursor.PeekFloat();
                cursor.SkipWords(1);
                position.z = cursor.PeekFloat();
                cursor.SkipWords(1);
                hitArg4 = cursor.PeekWord();
                cursor.SkipWords(1);
                damageScale = cursor.PeekFloat();
                cursor.SkipWords(1);
                damageScale = cursor.PeekFloat();
                cursor.SkipWords(1);
                dirVector.x = cursor.PeekWord();
                cursor.SkipWords(1);
                dirVector.y = cursor.PeekWord();
                cursor.SkipWords(1);
                dirVector.z = cursor.PeekWord();
                cursor.SkipWords(1);
                hitKind = cursor.PeekWord();
                cursor.SkipWords(1);
                sourceHandle = cursor.PeekWord();
                cursor.SkipWords(1);
                damageScale = cursor.PeekFloat();
                cursor.SkipWords(1);

                dmg = damageScale * dmg;
                switch (hitKind)
                {
                    case PROJECTILE_KIND_CANNONBALL:
                        dmg *= 1.0f;
                        break;
                    case PROJECTILE_KIND_GRAPESHOT:
                        dmg *= 0.3f;
                        break;
                    case PROJECTILE_KIND_KNIPPELS:
                        dmg *= 0.7f;
                        break;
                    case PROJECTILE_KIND_BOMB:
                        dmg *= 2.5f;
                        break;
                    default:
                        break;
                }

                m_api->Send_Message(MSG_FORT_CANNON_DAMAGE, m_linkId, m_id, "fsll", dmg, sizeof(position), &position,
                                    sourceHandle, m_id);

                m_api->CreateEntityDefault("explosion", 40, SendFortEvent(position, dirVector));

                if (m_damageHandle != -1)
                {
                    m_api->Send_Message(MSG_ENGINE_DAMAGE, (dword)m_damageHandle, m_id, "ll_fff", firstPayload, hitArg4,
                                        position.x, position.y, position.z);
                }

                soundResult = m_soundService->PlaySoundByName("fhit", (dword)&position, 0);
                return 0;
            }
            case MSG_FORT_FIND_TARGET:
            {
                shellCoordX = cursor.PeekFloat();
                cursor.SkipWords(1);
                posY = cursor.PeekFloat();
                cursor.SkipWords(1);
                posZ = cursor.PeekFloat();
                cursor.SkipWords(1);
                sinValue = cursor.PeekFloat();
                cursor.SkipWords(1);
                cos = cursor.PeekFloat();
                cursor.SkipWords(1);
                FindTarget(shellCoordX, posY, posZ, sinValue, cos);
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

long FORT::Realize(dword delta, long viewIndex)
{

    for (int itemIndex = 0; itemIndex < (int)(FORT_RECORD_CAPACITY); ++itemIndex)
    {
        if (m_records[itemIndex].id >= 0)
            ReleaseTargets(itemIndex);
    }

    m_meshService->RenderCoreItem(m_id);
    return 0;
}

long FORT::Execute(dword Time)
{

    try
    {
        if (!m_owner)
            throw "FORT::Execute(SystemData[LOGIC_POINTER] == 0)";

        for (int itemIndex = 0; itemIndex < (int)(FORT_RECORD_CAPACITY); ++itemIndex)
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

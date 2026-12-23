#include <windows.h>
#include "log.h"
#include <stdlib.h>
#include <string.h>
#include "FORT.h"
#include "message_cursor.h"
#include "cvector.h"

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

__inline dword FORT::SendFortEvent(CVECTOR *hitPosition, FORT_RAW_VEC3 *direction)
{
    dword eventId = (dword)m_api->Send_Event_For_Reply(0x0E, 0, 0, g_ss, 12, hitPosition, 12, direction);
    return eventId;
}

dword FORT::ProcessMessage(LPBYTE pData)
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
        FORT_HANDLE_OBJECT *damageObject;
        FORT_RAW_VEC3 dirVector;
        FORT_MESSAGE_CURSOR cursor;
        MESSAGE_HEAD msgHdr;
        dword param0;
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
            m_damageHandle = (long)m_api->CreateEntityDefault(g_damage, m_level + 1, 0);
            damageObject = (FORT_HANDLE_OBJECT *)m_api->GetEntity((dword)m_damageHandle);
            if (damageObject)
            {
                damageObject->m_owner = m_id;
                m_api->Send_Message(0x0E, (dword)m_damageHandle, m_id, 0);
            }
        }

        if (!pData)
            return 0;

        cursor.words = &((MESSAGE_CURSOR *)pData)->head.id;
        msgHdr = ((MESSAGE_CURSOR *)pData)->head;
        cursor.words += 4;

        switch (msgHdr.type)
        {
            case 0x0E:
            {
                hasRemainingTarget = 0;
                if (!m_systemData)
                    return 0;

                for (slot = 0; slot < 16; ++slot)
                {
                    if (!m_systemData->targets[slot])
                        continue;

                    if (!UpdateTarget(m_systemData->targets[slot], slot))
                        m_systemData->targets[slot] = 0;
                    else
                        hasRemainingTarget = 1;
                }

                if (!hasRemainingTarget)
                    m_api->Send_Command(0x3001, m_api->FindEntityByName(g_fortCannon1, 0), 0, 0);
                else
                    m_api->Send_Command(0x3000, m_api->FindEntityByName(g_fortCannon2, 0), 0, 0);

                strcpy(m_systemData->name, g_fort);
                m_systemData->unk_7C0 = 0;
                m_systemData->hullMax = 20000;
                m_systemData->hullCur = 20000;
                m_systemData->hullRatio = 1.0f;
                return 0;
            }
            case 0x19:
            {
                param0 = *cursor.words++;
                position.x = *cursor.floats++;
                position.y = *cursor.floats++;
                position.z = *cursor.floats++;
                hitArg4 = *cursor.words++;
                damageScale = *cursor.floats++;
                damageScale = *cursor.floats++;
                dirVector.x = *cursor.words++;
                dirVector.y = *cursor.words++;
                dirVector.z = *cursor.words++;
                hitKind = *cursor.words++;
                sourceHandle = *cursor.words++;
                damageScale = *cursor.floats++;

                dmg = damageScale * dmg;
                switch (hitKind)
                {
                    case 0:
                        dmg *= 1.0f;
                        break;
                    case 1:
                        dmg *= 0.3f;
                        break;
                    case 2:
                        dmg *= 0.7f;
                        break;
                    case 3:
                        dmg *= 2.5f;
                        break;
                    default:
                        break;
                }

                m_api->Send_Message(0x200, m_ownerId, m_id, g_fsll, dmg, 12, &position, sourceHandle, m_id);

                m_api->CreateEntityDefault(g_explosion, 40,
                                           SendFortEvent(&CVECTOR(position), &FORT_RAW_VEC3(dirVector)));

                if (m_damageHandle != -1)
                {
                    m_api->Send_Message(0x19, (dword)m_damageHandle, m_id, g_llFff, param0, hitArg4, position.x,
                                        position.y, position.z);
                }

                soundResult = m_soundService->PlaySoundByName(g_fhit, (dword)&position, 0);
                return 0;
            }
            case 0xF0AA:
            {
                shellCoordX = *cursor.floats++;
                posY = *cursor.floats++;
                posZ = *cursor.floats++;
                sinValue = *cursor.floats++;
                cos = *cursor.floats++;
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

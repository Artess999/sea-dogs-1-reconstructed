#include "engine_config.h"
#include <windows.h>
#include "message.h"
#include "game_data.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "ISLAND.h"
#include "message_cursor.h"

extern char g_defaultStrings[ISLAND_DEFAULT_STRING_CAPACITY];

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new ISLAND;
}

BOOL ISLAND::Init(void *apiArg)
{
    m_api = (VAPI *)apiArg;
    if (!apiArg)
        return 0;

    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_renderService)
        return 0;

    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    m_flags = 26;
    memset(&m_boundsB, 0, sizeof(m_boundsB));
    m_notifyOnLoad = 0;
    m_models = 0;
    m_modelCount = 0;
    unk_380 = 1000;

    srand((unsigned int)((dword)this ^ timeGetTime()));

    m_worldFort =
        reinterpret_cast<PLAYER *>(((VAPI *)m_api->GetCoreInterface(-1))->Send_Message(MSG_CORE_GET_PLAYER, 0, -1, 0));
    m_fortIndex = -1;

    ENGINE_CONFIG *gameInfo = (ENGINE_CONFIG *)m_api->GetGameConfig();
    if (!gameInfo)
        return 0;

    m_path = new LOCALIZED_PATH(&g_defaultStrings[20], &g_defaultStrings[16], gameInfo->language);
    return m_path != 0;
}

long ISLAND::Execute(dword delta)
{

    PLAYER *worldFort = m_worldFort;
    if (!worldFort)
        return 0;
    PLAYER *activeFort = m_owner;
    if (!activeFort)
        return 0;

    if ((activeFort->m_profile.m_nation == worldFort->m_profile.m_nation
         || worldFort->m_pointers.m_pMarqueStates[activeFort->m_profile.m_nation] != MARQUE_HOSTILE)
        && !(worldFort->m_pointers.m_stateFlags & 0x10))
    {
        worldFort->m_pointers.m_stateFlags |= 2;
    }
    else
    {
        worldFort->m_pointers.m_stateFlags &= ~2u;
    }
    return 0;
}

long ISLAND::ProcessMessage(dword, dword, dword)
{
    return 0;
}

long ISLAND::ProcessMessage(LPBYTE pData)
{
    MESSAGE_HEAD head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    int msgType;
    int intValue;
    dword payloadA[3];
    dword payloadB[3];
    dword payloadBlock[3];
    dword extraValues[2];
    int msgCommand;
    ISLAND_MESSAGE_FLOAT floatValue;

    if (!pData)
        return 0;

    head = ((MESSAGE_CURSOR *)pData)->head;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
    msgType = (int)head.type;
    msgCommand = (int)head.command;

    switch (msgType)
    {
        case MSG_ENGINE_DAMAGE:
        {
            cursor.SkipWords(1);
            payloadA[0] = cursor.PeekWord();
            cursor.SkipWords(1);
            payloadA[1] = cursor.PeekWord();
            cursor.SkipWords(1);
            payloadA[2] = cursor.PeekWord();
            cursor.SkipWords(4);
            payloadB[0] = cursor.PeekWord();
            cursor.SkipWords(1);
            payloadB[1] = cursor.PeekWord(0);
            payloadB[2] = cursor.PeekWord(1);
            dword eventHandle = (dword)m_api->Send_Event_For_Reply(MSG_ENGINE_SET_DATA, 0, 0, "ss", sizeof(payloadA),
                                                                   payloadA, sizeof(payloadB), payloadB);
            m_api->CreateEntityDefault("explosion", 40, eventHandle);
            m_soundService->PlaySoundByName("islandhit", (dword)payloadA, 0);
            return 0;
        }
        case MSG_ENGINE_SET_DATA:
        {
            memset(m_modelsID, 0, sizeof(m_modelsID));
            dword length = cursor.PeekWord();
            cursor.SkipWords(1);
            dword copyLength = length;
            if (copyLength > sizeof(m_modelsID) - 1)
            {
                copyLength = sizeof(m_modelsID) - 1;
            }
            if (head.id >= sizeof(MESSAGE_HEAD) + sizeof(dword))
            {
                dword available = head.id - sizeof(MESSAGE_HEAD) - sizeof(dword);
                if (copyLength > available)
                {
                    copyLength = available;
                }
            }
            memcpy(m_modelsID, cursor.PeekText(), copyLength);
            m_modelsID[copyLength] = 0;
            memset(&m_notifyDataA, 0, sizeof(m_notifyDataA) + sizeof(m_notifyDataB) + sizeof(m_notifyDataC));
            m_islandId = msgCommand;
            LoadContext(cursor.PeekText());

            if (LoadModels())
            {
                if (m_notifyOnLoad)
                    m_api->Send_Message(MSG_ISLAND_LOADED, (dword)m_islandId, m_id, "s",
                                        sizeof(m_notifyDataA) + sizeof(m_notifyDataB) + sizeof(m_notifyDataC),
                                        &m_notifyDataA);
                return (dword)m_models[0].id;
            }
            if (m_notifyOnLoad)
                m_api->Send_Message(MSG_ISLAND_LOADED, (dword)m_islandId, m_id, "s",
                                    sizeof(m_notifyDataA) + sizeof(m_notifyDataB) + sizeof(m_notifyDataC),
                                    &m_notifyDataA);
            return -1;
        }
        case MSG_FORT_CANNON_DAMAGE:
        {
            floatValue.bits = cursor.PeekWord();
            cursor.SkipWords(1);
            intValue = (int)cursor.PeekWord();
            cursor.SkipWords(1);
            dword *blockPtr = cursor.PeekWords();
            cursor.SkipWords(3);
            payloadBlock[0] = blockPtr[0];
            payloadBlock[1] = blockPtr[1];
            extraValues[0] = cursor.PeekWord(0);
            extraValues[1] = cursor.PeekWord(1);
            payloadBlock[2] = blockPtr[2];
            m_api->Send_Message(MSG_FORT_CANNON_DAMAGE, (dword)m_mainModelId, m_id, "fsll", floatValue.value, intValue,
                                payloadBlock, extraValues[0], extraValues[1]);
            return -1;
        }
        case MSG_ISLAND_FORT_DESTROYED:
            if (rand() & 0x3F)
                FortAssault();
            else
                FortYouCanEnter();
            return -1;
        case MSG_ISLAND_GET_MODELS:
            return (dword)m_modelsID;
        default:
            return -1;
    }
}

void ISLAND::LoadContext(char *name)
{
    if (!m_worldFort)
    {
        m_owner = 0;
        return;
    }

    VAPI *worldApi = (VAPI *)m_api->GetCoreInterface(-1);
    m_worldFort->m_pointers.m_stateFlags = (m_worldFort->m_pointers.m_stateFlags & ~0x10u) | 2u;

    dword queryParams[18];
    memcpy(queryParams, &m_worldFort->m_profile.m_location, sizeof(queryParams));
    queryParams[16] = 8;

    PLAYER *fortContext = (PLAYER *)worldApi->Send_Message(MSG_CORE_FIND_PLAYER_BY_LOCATION, 0, -1, "s",
                                                           sizeof(queryParams), queryParams);
    if (!fortContext)
    {
        m_owner = 0;
        ISLAND_SCRIPT_LIST *scriptList = (ISLAND_SCRIPT_LIST *)m_worldFort->m_pointers.m_pWorldTable;
        if (scriptList)
        {
            int scriptIndex = 0;
            while (scriptIndex < scriptList->count)
            {
                if (_strcmpi(scriptList->records[scriptIndex].name, name) == 0)
                {
                    m_fortIndex = scriptList->records[scriptIndex].m_fortIndex;
                    return;
                }
                ++scriptIndex;
            }
        }
        return;
    }

    m_owner = fortContext;
    m_worldFort->m_pointers.m_stateFlags &= ~2u;

    if (UIntToDouble(m_worldFort->m_date.m_time.m_day) * 0.03333333333333333
            + UIntToDouble(m_worldFort->m_date.m_time.m_year) * 12.0 + UIntToDouble(m_worldFort->m_date.m_time.m_month)
            - (UIntToDouble(fortContext->m_date.m_time.m_day) * 0.03333333333333333
               + UIntToDouble(fortContext->m_date.m_time.m_year) * 12.0
               + UIntToDouble(fortContext->m_date.m_time.m_month))
        > 0.3)
    {
        worldApi->Send_Message(MSG_CORE_LOAD_ACTION, 0, 0, "s", strlen(fortContext->m_profile.m_name) + 1,
                               fortContext->m_profile.m_name);
        fortContext->m_ship.m_crewCur = fortContext->m_ship.m_crewMax;
        if (fortContext->m_ship.m_crewCur < 10)
            fortContext->m_ship.m_crewCur = 10;
        fortContext->m_rig.m_rigFlags &= ~PLAYER_RIG_FLAG_DAMAGE_INITIALIZED;
    }

    if (fortContext->m_ship.m_crewCur < 5)
    {
        fortContext->m_ship.m_crewCur = 0;
        m_worldFort->m_pointers.m_stateFlags |= 0x10;
    }
    else
    {
        m_fortIndex = fortContext->m_profile.m_nation;
        if (!(fortContext->m_rig.m_rigFlags & PLAYER_RIG_FLAG_DAMAGE_INITIALIZED))
        {
            memset(fortContext->m_rig.m_rigDamage, 0, sizeof(fortContext->m_rig.m_rigDamage));
            memset(fortContext->m_ship.m_hullDamage, 0, sizeof(fortContext->m_ship.m_hullDamage));
            memset(fortContext->m_unk_14C, 0, sizeof(fortContext->m_unk_14C));
            fortContext->m_rig.m_rigFlags |= PLAYER_RIG_FLAG_DAMAGE_INITIALIZED;
        }
    }
}

int ISLAND::LoadModels()
{
    int i;
    dword posA[3];
    dword posB[3];
    _snprintf(m_modelsDir, sizeof(m_modelsDir), "RESOURCE\\DESC\\%s.def", m_modelsID);
    m_modelsDir[sizeof(m_modelsDir) - 1] = 0;

    HANDLE hFile =
        CreateFileA(m_modelsDir, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    DWORD bytesRead;
    m_modelCount = 0;
    if (!ReadFile(hFile, &m_modelCount, sizeof(m_modelCount), &bytesRead, NULL) || bytesRead != sizeof(m_modelCount)
        || m_modelCount <= 0)
    {
        m_modelCount = 0;
        CloseHandle(hFile);
        return 0;
    }

    if (m_models)
        free(m_models);
    m_models = 0;
    m_models = (ISLAND_MODEL *)malloc(sizeof(ISLAND_MODEL) * m_modelCount);
    if (!m_models)
    {
        m_modelCount = 0;
        CloseHandle(hFile);
        return 0;
    }
    memset(m_models, 0, sizeof(ISLAND_MODEL) * m_modelCount);

    ISLAND_DEF_RECORD *records = (ISLAND_DEF_RECORD *)malloc(sizeof(ISLAND_DEF_RECORD) * m_modelCount);
    if (!records)
    {
        free(m_models);
        m_models = 0;
        m_modelCount = 0;
        CloseHandle(hFile);
        return 0;
    }

    if (!ReadFile(hFile, records, sizeof(ISLAND_DEF_RECORD) * m_modelCount, &bytesRead, NULL)
        || bytesRead != (DWORD)(sizeof(ISLAND_DEF_RECORD) * m_modelCount))
    {
        free(records);
        free(m_models);
        m_models = 0;
        m_modelCount = 0;
        CloseHandle(hFile);
        return 0;
    }
    CloseHandle(hFile);

    for (i = 0; i < m_modelCount; ++i)
    {
        m_models[i].parentIndex = (int)records[i].parent;
        int parent = (int)records[i].parent;
        m_models[i].depth = (parent < 0 || parent >= m_modelCount) ? 0 : -1;
    }

    int resolved = 0;
    for (i = 0; i < m_modelCount; ++i)
    {
        if (m_models[i].depth >= 0)
        {
            ++resolved;
        }
    }
    while (resolved < m_modelCount)
    {
        int progress = 0;
        for (i = 0; i < m_modelCount; ++i)
        {
            if (m_models[i].depth == -1)
            {
                int parent = (int)records[i].parent;
                if (parent >= 0 && parent < m_modelCount && m_models[parent].depth >= 0)
                {
                    m_models[i].depth = m_models[parent].depth + 1;
                    ++resolved;
                    ++progress;
                }
            }
        }
        if (!progress)
        {
            for (i = 0; i < m_modelCount; ++i)
            {
                if (m_models[i].depth == -1)
                {
                    m_models[i].depth = 0;
                    ++resolved;
                }
            }
        }
    }

    m_mainModelId = -1;
    int resultFlag = 1;
    m_notifyOnLoad = 0;

    for (i = 0; i < m_modelCount; ++i)
    {
        ISLAND_DEF_RECORD *rec = &records[i];
        const char *typeName = 0;
        switch (records[i].type)
        {
            case ISLAND_DEF_TYPE_MODEL:
                typeName = "model";
                break;
            case ISLAND_DEF_TYPE_MODEL_ALT:
                typeName = "model";
                break;
            case ISLAND_DEF_TYPE_SAIL:
                typeName = "sail";
                break;
            case ISLAND_DEF_TYPE_FORT_CANNON:
                typeName = "fort_cannon";
                break;
            case ISLAND_DEF_TYPE_FLAG:
                typeName = "flag";
                break;
            case ISLAND_DEF_TYPE_MODEL_PATCH:
                typeName = "model";
                break;
            case ISLAND_DEF_TYPE_NOTIFY:
                typeName = "model";
                break;
            default:
                typeName = 0;
                break;
        }
        if (!typeName)
        {
            m_models[i].id = -1;
            continue;
        }

        posA[0] = rec->posAX;
        posA[1] = rec->posAY;
        posA[2] = rec->posAZ;
        posB[0] = rec->posBX;
        posB[1] = rec->posBY;
        posB[2] = rec->posBZ;
        m_models[i].type = rec->type;
        m_models[i].subtype = rec->subtype;

        switch (rec->type)
        {
            case ISLAND_DEF_TYPE_FORT_CANNON:
            {
                if (m_mainModelId < 0)
                {
                    dword id = m_api->CreateEntityDefault((char *)typeName, m_models[i].depth + m_level + 1, 0);
                    m_mainModelId = id;
                    m_models[i].id = (int)id;
                    GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity(id);
                    if (entity)
                    {
                        entity->m_linkId = m_id;
                        if (m_owner && m_owner->m_ship.m_crewCur >= 5)
                            entity->m_owner = m_owner;
                        else
                            entity->m_owner = 0;
                    }
                }
                else
                {
                    m_models[i].id = -1;
                }
                m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_mainModelId, m_id, "lss", rec->subtype, sizeof(posA),
                                    posA, sizeof(posB), posB);
                memset(posA, 0, sizeof(posA));
                memset(posB, 0, sizeof(posB));
                break;
            }
            case ISLAND_DEF_TYPE_NOTIFY:
                m_models[i].id = -1;
                m_notifyOnLoad = 1;
                memcpy(&m_notifyDataA, posA, sizeof(posA));
                break;
            default:
                if (i == 0)
                {
                    m_models[0].id = (int)m_id;
                }
                else
                {
                    if (rec->subtype == ISLAND_DEF_SUBTYPE_FORT)
                    {
                        dword id = m_api->CreateEntityDefault("fort", m_models[i].depth + m_level + 1, 0);
                        m_models[i].id = (int)id;
                        GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity(id);
                        if (entity)
                        {
                            if (m_owner)
                            {
                                entity->m_owner = m_owner;
                            }
                            else
                            {
                                if (!m_fortData)
                                {
                                    PLAYER *newFort = new PLAYER;
                                    m_fortData = newFort;
                                }
                                entity->m_owner = m_fortData;
                                strcpy(m_fortData->m_ship.m_model, "fort");
                                m_fortData->m_ship.m_hullRatio = 1.0f;
                                m_fortData->m_state = 3;
                                m_fortData->m_profile.m_nation = m_fortIndex;
                            }
                        }
                    }
                    else
                    {
                        dword id = m_api->CreateEntityDefault((char *)typeName, m_models[i].depth + m_level + 1, 0);
                        m_models[i].id = (int)id;
                    }
                }
                break;
        }

        int id = m_models[i].id;
        if (id >= 0)
        {
            GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)id);
            if (entity)
            {
                entity->m_bits[0] = posA[0];
                entity->m_bits[1] = posA[1];
                entity->m_bits[2] = posA[2];
                entity->m_bits[3] = posB[0];
                entity->m_bits[4] = posB[1];
                entity->m_bits[5] = posB[2];
            }

            switch (rec->type)
            {
                case ISLAND_DEF_TYPE_MODEL:
                {
                    GAME_ENTITY *setupEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
                    if (setupEntity)
                    {
                        dword tex = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, rec->name);
                        setupEntity->m_handle = tex;
                        if (i < 2 && (int)tex < 0 && rec->name[0])
                            resultFlag = 0;
                        setupEntity->m_flags |= 0x402;
                        setupEntity->m_radius =
                            m_renderService->GetBounds(tex, setupEntity->m_boundsB.v, setupEntity->m_boundsA.v);
                        memset(&setupEntity->unk_128, 0, sizeof(setupEntity->unk_128));
                        if (rec->subtype == ISLAND_DEF_SUBTYPE_FORT)
                            m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)m_models[i].id, 0, 0);
                    }
                    break;
                }
                case ISLAND_DEF_TYPE_FORT_CANNON:
                {
                    GAME_ENTITY *setupEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
                    if (setupEntity)
                    {
                        setupEntity->m_flags |= 1;
                        setupEntity->m_handle = -1;
                        setupEntity->m_radius =
                            m_renderService->GetBounds(-1, setupEntity->m_boundsB.v, setupEntity->m_boundsA.v);
                        memset(&setupEntity->unk_128, 0, sizeof(setupEntity->unk_128));
                    }
                    break;
                }
                case ISLAND_DEF_TYPE_FLAG:
                {
                    GAME_ENTITY *setupEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
                    if (setupEntity)
                    {
                        dword tex;
                        {
                            IDF file;
                            const char *texName = 0;
                            if (m_fortIndex >= 0)
                            {
                                file.Open("resource\\worlds\\nations.idf");
                                texName = file.FindField(m_fortIndex, "flag");
                                file.Close();
                            }
                            if (!texName)
                                texName = "whiteflag.tf";
                            tex = m_renderService->LoadTextureResource((dword)texName);
                        }
                        m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, setupEntity->m_id, m_id, "bw", 75, tex & 0xFFFF);
                        m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, setupEntity->m_id, m_id, "b", 79);
                        m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, setupEntity->m_id, 0, "bf", 76, 4.5);
                    }
                    break;
                }
                default:
                    break;
            }
        }
    }

    for (i = 1; i < m_modelCount; ++i)
    {
        GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
        if (!entity)
            continue;
        entity->m_linkId = m_id;
        int parent = m_models[i].parentIndex;
        if (parent < 0 || parent >= m_modelCount)
        {
            m_api->LinkEntity(entity->m_id, m_id);
        }
        else
            m_api->LinkEntity(entity->m_id, (dword)m_models[parent].id);
    }

    free(records);
    return resultFlag;
}

void ISLAND::FortYouCanEnter()
{
    int terminalId = (int)m_api->FindEntityByName("message_terminal", 0);
    if (terminalId >= 0)
    {
        char *messageText = m_path->GetKey("fort_youcanenter");
        m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)terminalId, 0, "s", strlen(messageText) + 1, messageText);
    }

    dword whiteflagTexture = m_renderService->LoadTextureResource((dword) "whiteflag.tf");
    for (int i = 0; i < m_modelCount; ++i)
    {
        if (m_models[i].type == ISLAND_DEF_TYPE_FLAG)
        {
            m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, (dword)m_models[i].id, m_id, "bw", 75,
                                whiteflagTexture & 0xFFFF);
        }
    }

    VAPI *world = (VAPI *)m_api->GetCoreInterface(-1);
    PLAYER *globalFort = (PLAYER *)world->Send_Message(MSG_CORE_GET_PLAYER, 0, -1, 0);
    if (globalFort)
    {
        globalFort->m_pointers.m_stateFlags |= 0x10;
        if (m_owner)
        {
            m_owner->m_ship.m_crewCur = 0;
            memcpy(m_owner->m_date.m_divisors, globalFort->m_date.m_divisors, sizeof(m_owner->m_date.m_divisors));
            memcpy(m_owner->m_date.m_resets, globalFort->m_date.m_resets, sizeof(m_owner->m_date.m_resets));
            memcpy(&m_owner->m_date.m_time.m_milliseconds, &globalFort->m_date.m_time.m_milliseconds,
                   sizeof(m_owner->m_date.m_time));
            m_owner->m_date.m_rate = globalFort->m_date.m_rate;
            m_owner->m_date.m_watchUnit = globalFort->m_date.m_watchUnit;
            m_owner->m_date.m_rolloverFlag = globalFort->m_date.m_rolloverFlag;
            m_owner->m_date.m_waitForSavedDate = globalFort->m_date.m_waitForSavedDate;
            m_owner->m_date.m_timeTail.m_savedDateReached = globalFort->m_date.m_timeTail.m_savedDateReached;
            memcpy(m_owner->m_date.m_timeTail.m_savedParts, globalFort->m_date.m_timeTail.m_savedParts,
                   sizeof(m_owner->m_date.m_timeTail.m_savedParts));
        }
    }
}

void ISLAND::FortAssault()
{
    int terminalId = (int)m_api->FindEntityByName("message_terminal", 0);
    if (terminalId >= 0)
    {
        char *messageText = m_path->GetKey("fort_assault");
        m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)terminalId, 0, "s", strlen(messageText) + 1, messageText);
    }

    for (int i = 0; i < m_modelCount; ++i)
    {
        if (m_models[i].type == ISLAND_DEF_TYPE_FLAG)
        {
            GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
            if (entity)
                entity->m_active = 0;
        }
    }

    VAPI *world = (VAPI *)m_api->GetCoreInterface(-1);
    PLAYER *globalFort = (PLAYER *)world->Send_Message(MSG_CORE_GET_PLAYER, 0, -1, 0);
    if (globalFort)
    {
        globalFort->m_pointers.m_stateFlags |= 0x10;
        if (m_owner)
        {
            memcpy(m_owner->m_date.m_divisors, globalFort->m_date.m_divisors, sizeof(m_owner->m_date.m_divisors));
            memcpy(m_owner->m_date.m_resets, globalFort->m_date.m_resets, sizeof(m_owner->m_date.m_resets));
            memcpy(&m_owner->m_date.m_time.m_milliseconds, &globalFort->m_date.m_time.m_milliseconds,
                   sizeof(m_owner->m_date.m_time));
            m_owner->m_date.m_rate = globalFort->m_date.m_rate;
            m_owner->m_date.m_watchUnit = globalFort->m_date.m_watchUnit;
            m_owner->m_date.m_rolloverFlag = globalFort->m_date.m_rolloverFlag;
            m_owner->m_date.m_waitForSavedDate = globalFort->m_date.m_waitForSavedDate;
            m_owner->m_date.m_timeTail.m_savedDateReached = globalFort->m_date.m_timeTail.m_savedDateReached;
            memcpy(m_owner->m_date.m_timeTail.m_savedParts, globalFort->m_date.m_timeTail.m_savedParts,
                   sizeof(m_owner->m_date.m_timeTail.m_savedParts));

            float skillFactor = (float)m_owner->GetSkill(7) * 0.06666667f;
            if (skillFactor > 0.6f)
                skillFactor = 0.6f;
            float minScale = skillFactor + 0.2f;
            float strengthScale = (float)rand() * (1.0f - minScale) * 0.000030518509f + minScale;
            if (strengthScale > 1.0f)
                strengthScale = 1.0f;
            int newStrength = (int)((float)m_owner->m_ship.m_crewCur * strengthScale);
            if (newStrength < 100)
                newStrength = 100;
            m_owner->m_ship.m_crewCur = newStrength;
        }
    }
}

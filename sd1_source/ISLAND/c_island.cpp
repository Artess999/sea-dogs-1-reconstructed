#include "engine_config.h"
#include <windows.h>
#include "message.h"
#include "game_data.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "ISLAND.h"
#include "message_cursor.h"

extern char g_defaultStrings[28];

static char g_strFormatS[2] = "s";
static char g_strFormatS_2[2] = "s";
static char g_strFormatFsll[5] = "fsll";
static char g_strFormatSs[3] = "ss";
static char g_strExplosion[10] = "explosion";
static char g_strIslandHit[10] = "islandhit";
static char g_strModel[6] = "model";
static char g_strModel_2[6] = "model";
static char g_strSail[5] = "sail";
static char g_strFortCannon[12] = "fort_cannon";
static char g_strFlag[5] = "flag";
static char g_strModel_3[6] = "model";
static char g_strModel_4[6] = "model";
static char g_strResourceDesc[15] = "RESOURCE\\DESC\\";
static char g_strFormatLss[4] = "lss";
static char g_strFort[5] = "fort";
static char g_strFort_2[5] = "fort";
static char g_strFormatBw[3] = "bw";
static char g_strFormatB[2] = "b";
static char g_strFormatBf[3] = "bf";
static char g_strNationsIdf[28] = "resource\\worlds\\nations.idf";
static char g_strFlagField[5] = "flag";
static char g_strWhiteflag[13] = "whiteflag.tf";
static char g_strFormatS_3[2] = "s";
static char g_strFormatS_4[2] = "s";
static char g_strMessageTerminal[17] = "message_terminal";
static char g_strFortYouCanEnter[17] = "fort_youcanenter";
static char g_strFormatS_5[2] = "s";
static char g_strWhiteflag_2[13] = "whiteflag.tf";
static char g_strFormatBw_2[3] = "bw";
static char g_strMessageTerminal_2[17] = "message_terminal";
static char g_strFortAssault[13] = "fort_assault";
static char g_strFormatS_6[2] = "s";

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
    memset(&m_boundsB, 0, 12);
    m_notifyOnLoad = 0;
    m_models = 0;
    m_modelCount = 0;
    unk_380 = 1000;

    srand((unsigned int)((dword)this ^ timeGetTime()));

    m_worldFort = (PLAYER *)((VAPI *)m_api->GetCoreInterface(-1))->Send_Message(3013, 0, -1, 0);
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
         || worldFort->m_pointers.m_teamFlags[activeFort->m_profile.m_nation] != 2)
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
    MESSAGE_CURSOR_PTR cursor;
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
    cursor.words = &((MESSAGE_CURSOR *)pData)->payload.word.word0;
    msgType = (int)head.type;
    msgCommand = (int)head.command;

    switch (msgType)
    {
        case 25:
        {
            payloadA[0] = *++cursor.words;
            payloadA[1] = *++cursor.words;
            payloadA[2] = *++cursor.words;
            cursor.words += 4;
            payloadB[0] = *cursor.words++;
            payloadB[1] = cursor.words[0];
            payloadB[2] = cursor.words[1];
            dword eventHandle = (dword)m_api->Send_Event_For_Reply(14, 0, 0, g_strFormatSs, 12, payloadA, 12, payloadB);
            m_api->CreateEntityDefault(g_strExplosion, 40, eventHandle);
            m_soundService->PlaySoundByName(g_strIslandHit, (dword)payloadA, 0);
            return 0;
        }
        case 14:
        {
            memset(m_modelsID, 0, 0x104);
            dword length = *cursor.words++;
            memcpy(m_modelsID, (char *)cursor.words, length);
            memset(&m_notifyDataA, 0, 12);
            m_islandId = msgCommand;
            LoadContext((char *)cursor.words);

            if (LoadModels())
            {
                if (m_notifyOnLoad)
                    m_api->Send_Message(514, (dword)m_islandId, m_id, g_strFormatS, 12, &m_notifyDataA);
                return (dword)m_models[0].id;
            }
            if (m_notifyOnLoad)
                m_api->Send_Message(514, (dword)m_islandId, m_id, g_strFormatS_2, 12, &m_notifyDataA);
            return -1;
        }
        case 512:
        {
            floatValue.bits = *cursor.words++;
            intValue = (int)*cursor.words++;
            dword *blockPtr = cursor.words;
            cursor.words += 3;
            payloadBlock[0] = blockPtr[0];
            payloadBlock[1] = blockPtr[1];
            extraValues[0] = cursor.words[0];
            extraValues[1] = cursor.words[1];
            payloadBlock[2] = blockPtr[2];
            m_api->Send_Message(512, (dword)m_mainModelId, m_id, g_strFormatFsll, floatValue.value, intValue,
                                payloadBlock, extraValues[0], extraValues[1]);
            return -1;
        }
        case 513:
            if (rand() & 0x3F)
                FortAssault();
            else
                FortYouCanEnter();
            return -1;
        case 0x2000:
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

    PLAYER *fortContext = (PLAYER *)worldApi->Send_Message(3023, 0, -1, g_strFormatS_3, 72, queryParams);
    if (!fortContext)
    {
        m_owner = 0;
        ISLAND_SCRIPT_LIST *scriptList = (ISLAND_SCRIPT_LIST *)m_worldFort->m_pointers.m_scriptList;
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

    if (UIntToDouble(m_worldFort->m_date.m_day) * 0.03333333333333333 + UIntToDouble(m_worldFort->m_date.m_year) * 12.0
            + UIntToDouble(m_worldFort->m_date.m_month)
            - (UIntToDouble(fortContext->m_date.m_day) * 0.03333333333333333
               + UIntToDouble(fortContext->m_date.m_year) * 12.0 + UIntToDouble(fortContext->m_date.m_month))
        > 0.3)
    {
        worldApi->Send_Message(803, 0, 0, g_strFormatS_4, strlen(fortContext->m_profile.m_name) + 1,
                               fortContext->m_profile.m_name);
        fortContext->m_ship.m_crewCur = fortContext->m_ship.m_crewMax;
        if (fortContext->m_ship.m_crewCur < 10)
            fortContext->m_ship.m_crewCur = 10;
        fortContext->m_rig.m_unk_7EC &= ~1u;
    }

    if (fortContext->m_ship.m_crewCur < 5)
    {
        fortContext->m_ship.m_crewCur = 0;
        m_worldFort->m_pointers.m_stateFlags |= 0x10;
    }
    else
    {
        m_fortIndex = fortContext->m_profile.m_nation;
        if (!fortContext->m_rig.m_unk_7EC & 1)
        {
            memset(fortContext->m_rig.m_targets, 0, 0x40);
            memset(fortContext->m_ship.m_hullDamage, 0, 0x40);
            memset(fortContext->m_unk_14C, 0, 0x20);
            fortContext->m_rig.m_unk_7EC |= 1;
        }
    }
}

int ISLAND::LoadModels()
{
    int i;
    dword posA[3];
    dword posB[3];
    strcpy(m_modelsDir, g_strResourceDesc);
    strcat(m_modelsDir, m_modelsID);
    strcat(m_modelsDir, ".def");

    HANDLE hFile =
        CreateFileA(m_modelsDir, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    DWORD bytesRead;
    ReadFile(hFile, &m_modelCount, 4, &bytesRead, NULL);

    if (m_models)
        free(m_models);
    m_models = 0;
    m_models = (ISLAND_MODEL *)malloc(20 * m_modelCount);
    if (!m_models)
        return 0;

    ISLAND_DEF_RECORD *records = (ISLAND_DEF_RECORD *)malloc(296 * m_modelCount);
    if (!records)
        return 0;

    ReadFile(hFile, records, 296 * m_modelCount, &bytesRead, NULL);
    if (bytesRead != (DWORD)(296 * m_modelCount))
        return 0;
    CloseHandle(hFile);

    for (i = 0; i < m_modelCount; ++i)
    {
        m_models[i].parentIndex = (int)records[i].parent;
        m_models[i].depth = (records[i].parent < 0) ? 0 : -1;
    }

    int resolved = 1;
    while (resolved < m_modelCount)
    {
        for (i = 0; i < m_modelCount; ++i)
        {
            if (m_models[i].depth == -1)
            {
                int parent = (int)records[i].parent;
                int parentDepth = m_models[parent].depth;
                if (parentDepth >= 0)
                {
                    m_models[i].depth = parentDepth + 1;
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
            case 200:
                typeName = g_strModel;
                break;
            case 201:
                typeName = g_strModel_2;
                break;
            case 202:
                typeName = g_strSail;
                break;
            case 203:
                typeName = g_strFortCannon;
                break;
            case 204:
                typeName = g_strFlag;
                break;
            case 206:
                typeName = g_strModel_3;
                break;
            case 210:
                typeName = g_strModel_4;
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
            case 203:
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
                m_api->Send_Message(14, (dword)m_mainModelId, m_id, g_strFormatLss, rec->subtype, 12, posA, 12, posB);
                memset(posA, 0, sizeof(posA));
                memset(posB, 0, sizeof(posB));
                break;
            }
            case 210:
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
                    if (rec->subtype == 223)
                    {
                        dword id = m_api->CreateEntityDefault(g_strFort, m_models[i].depth + m_level + 1, 0);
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
                                strcpy(m_fortData->m_ship.m_model, g_strFort_2);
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
                case 200:
                {
                    GAME_ENTITY *setupEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
                    if (setupEntity)
                    {
                        dword tex = m_api->LoadResourceByName(1, rec->name);
                        setupEntity->m_handle = tex;
                        if (i < 2 && (int)tex < 0 && rec->name[0])
                            resultFlag = 0;
                        setupEntity->m_flags |= 0x402;
                        setupEntity->m_radius =
                            m_renderService->GetBounds(tex, setupEntity->m_boundsB.v, setupEntity->m_boundsA.v);
                        memset(&setupEntity->unk_128, 0, 12);
                        if (rec->subtype == 223)
                            m_api->Send_Message(14, (dword)m_models[i].id, 0, 0);
                    }
                    break;
                }
                case 203:
                {
                    GAME_ENTITY *setupEntity = (GAME_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
                    if (setupEntity)
                    {
                        setupEntity->m_flags |= 1;
                        setupEntity->m_handle = -1;
                        setupEntity->m_radius =
                            m_renderService->GetBounds(-1, setupEntity->m_boundsB.v, setupEntity->m_boundsA.v);
                        memset(&setupEntity->unk_128, 0, 12);
                    }
                    break;
                }
                case 204:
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
                                file.Open(g_strNationsIdf);
                                texName = file.FindField(m_fortIndex, g_strFlagField);
                                file.Close();
                            }
                            if (!texName)
                                texName = g_strWhiteflag;
                            tex = m_renderService->LoadTextureResource((dword)texName);
                        }
                        m_api->Send_Message(13, setupEntity->m_id, m_id, g_strFormatBw, 75, tex & 0xFFFF);
                        m_api->Send_Message(13, setupEntity->m_id, m_id, g_strFormatB, 79);
                        m_api->Send_Message(13, setupEntity->m_id, 0, g_strFormatBf, 76, 4.5);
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
        if (parent == -1)
            m_api->LinkEntity(entity->m_id, m_id);
        else
            m_api->LinkEntity(entity->m_id, (dword)m_models[parent].id);
    }

    free(records);
    return resultFlag;
}

void ISLAND::FortYouCanEnter()
{
    int terminalId = (int)m_api->FindEntityByName(g_strMessageTerminal, 0);
    if (terminalId >= 0)
    {
        char *messageText = m_path->GetKey(g_strFortYouCanEnter);
        m_api->Send_Message(14, (dword)terminalId, 0, g_strFormatS_5, strlen(messageText) + 1, messageText);
    }

    dword whiteflagTexture = m_renderService->LoadTextureResource((dword)g_strWhiteflag_2);
    for (int i = 0; i < m_modelCount; ++i)
    {
        if (m_models[i].type == 204)
        {
            m_api->Send_Message(13, (dword)m_models[i].id, m_id, g_strFormatBw_2, 75, whiteflagTexture & 0xFFFF);
        }
    }

    VAPI *world = (VAPI *)m_api->GetCoreInterface(-1);
    PLAYER *globalFort = (PLAYER *)world->Send_Message(3013, 0, -1, 0);
    if (globalFort)
    {
        globalFort->m_pointers.m_stateFlags |= 0x10;
        if (m_owner)
        {
            m_owner->m_ship.m_crewCur = 0;
            memcpy(m_owner->m_date.m_divisors, globalFort->m_date.m_divisors, 24);
            memcpy(m_owner->m_date.m_resets, globalFort->m_date.m_resets, 24);
            memcpy(&m_owner->m_date.m_milliseconds, &globalFort->m_date.m_milliseconds, 24);
            m_owner->m_date.m_rate = globalFort->m_date.m_rate;
            m_owner->m_date.m_watchUnit = globalFort->m_date.m_watchUnit;
            m_owner->m_date.m_rolloverFlag = globalFort->m_date.m_rolloverFlag;
            m_owner->m_date.m_waitForSavedDate = globalFort->m_date.m_waitForSavedDate;
            m_owner->m_timeTail.m_savedDateReached = globalFort->m_timeTail.m_savedDateReached;
            memcpy(m_owner->m_timeTail.m_savedParts, globalFort->m_timeTail.m_savedParts, 24);
        }
    }
}

void ISLAND::FortAssault()
{
    int terminalId = (int)m_api->FindEntityByName(g_strMessageTerminal_2, 0);
    if (terminalId >= 0)
    {
        char *messageText = m_path->GetKey(g_strFortAssault);
        m_api->Send_Message(14, (dword)terminalId, 0, g_strFormatS_6, strlen(messageText) + 1, messageText);
    }

    for (int i = 0; i < m_modelCount; ++i)
    {
        if (m_models[i].type == 204)
        {
            GAME_ENTITY *entity = (GAME_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
            if (entity)
                entity->m_active = 0;
        }
    }

    VAPI *world = (VAPI *)m_api->GetCoreInterface(-1);
    PLAYER *globalFort = (PLAYER *)world->Send_Message(3013, 0, -1, 0);
    if (globalFort)
    {
        globalFort->m_pointers.m_stateFlags |= 0x10;
        if (m_owner)
        {
            memcpy(m_owner->m_date.m_divisors, globalFort->m_date.m_divisors, 24);
            memcpy(m_owner->m_date.m_resets, globalFort->m_date.m_resets, 24);
            memcpy(&m_owner->m_date.m_milliseconds, &globalFort->m_date.m_milliseconds, 24);
            m_owner->m_date.m_rate = globalFort->m_date.m_rate;
            m_owner->m_date.m_watchUnit = globalFort->m_date.m_watchUnit;
            m_owner->m_date.m_rolloverFlag = globalFort->m_date.m_rolloverFlag;
            m_owner->m_date.m_waitForSavedDate = globalFort->m_date.m_waitForSavedDate;
            m_owner->m_timeTail.m_savedDateReached = globalFort->m_timeTail.m_savedDateReached;
            memcpy(m_owner->m_timeTail.m_savedParts, globalFort->m_timeTail.m_savedParts, 24);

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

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
static char g_strDefExt[5] = ".def";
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

dword ISLAND::Init(void *api)
{
    dword result;
    void *gameInfo;

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    result = (dword)m_api->GetService(m_api->GetLayerId(), 2);
    m_renderService = (SERVICE *)result;
    if (!result)
        return result;

    result = (dword)m_api->GetService(m_api->GetLayerId(), 3);
    m_soundService = (SOUND_API *)result;
    if (!result)
        return result;

    m_flags = 26;
    unk_11C = 0;
    unk_120 = 0;
    unk_124 = 0;
    m_notifyOnLoad = 0;
    m_models = 0;
    m_modelCount = 0;
    unk_380 = 1000;

    srand((unsigned int)((dword)this ^ timeGetTime()));

    result = (dword)((VAPI *)m_api->GetCoreInterface(-1))->Send_Message(3013, 0, (dword)-1, 0);
    m_worldFort = (ISLAND_FORT_DATA *)result;
    m_fortIndex = -1;

    gameInfo = m_api->GetGameConfig();
    if (!gameInfo)
        return 0;

    m_path = new ISLAND_PATH(&g_defaultStrings[20], &g_defaultStrings[16], ((GAME_INFO *)gameInfo)->m_language);
    return m_path != 0;
}

dword ISLAND::Execute(dword delta)
{

    ISLAND_FORT_DATA *worldFort = m_worldFort;
    if (!worldFort)
        return 0;
    ISLAND_FORT_DATA *activeFort = m_fort;
    if (!activeFort)
        return 0;

    if ((activeFort->m_region.m_fortIndex == worldFort->m_region.m_fortIndex
         || worldFort->m_ptrs.m_teamFlags[activeFort->m_region.m_fortIndex] != 2)
        && !(worldFort->m_ptrs.m_statusFlags & 0x10))
    {
        worldFort->m_ptrs.m_statusFlags |= 2;
    }
    else
    {
        worldFort->m_ptrs.m_statusFlags &= ~2u;
    }
    return 0;
}

dword ISLAND::ProcessMessage(dword, dword, dword)
{
    return 0;
}

dword ISLAND::ProcessMessage(LPBYTE pData)
{
    int msgType;
    int intValue;
    int extraValueA;
    int extraValueB;
    dword payloadA[3];
    dword payloadB[3];
    dword payloadBlock[3];
    int msgCommand;
    float floatValue;

    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    payloadBlock[0] = (dword)head.id;
    msgType = (int)head.type;
    msgCommand = (int)head.command;

    switch (msgType)
    {
        case 25:
        {
            ISLAND_MESSAGE_19 *msg = (ISLAND_MESSAGE_19 *)pData;
            payloadA[0] = msg->m_blockA0;
            payloadA[1] = msg->m_blockA1;
            payloadA[2] = msg->m_blockA2;
            payloadB[0] = msg->m_blockB0;
            payloadB[2] = msg->m_blockB2;
            payloadB[1] = msg->m_blockB1;
            dword eventHandle = (dword)m_api->Send_Event_For_Reply(14, 0, 0, g_strFormatSs, 12, payloadA, 12, payloadB);
            m_api->CreateEntityDefault(g_strExplosion, 40, eventHandle);
            m_soundService->PlaySoundByName(g_strIslandHit, (dword)payloadA, 0);
            return 0;
        }
        case 14:
        {
            MESSAGE_EDIT *msg = (MESSAGE_EDIT *)pData;
            memset(m_modelsID, 0, 0x104);
            memcpy(m_modelsID, msg->text, msg->length);
            m_notifyDataA = 0;
            m_notifyDataB = 0;
            m_notifyDataC = 0;
            m_islandId = msgCommand;
            LoadContext(msg->text);

            int loadOk = LoadModels();
            int notifyOnLoad = m_notifyOnLoad;
            if (!loadOk)
            {
                if (notifyOnLoad)
                    m_api->Send_Message(514, (dword)m_islandId, m_id, g_strFormatS_2, 12, &m_notifyDataA);
                return (dword)-1;
            }
            if (notifyOnLoad)
                m_api->Send_Message(514, (dword)m_islandId, m_id, g_strFormatS, 12, &m_notifyDataA);
            return (dword)m_models[0].id;
        }
        case 512:
        {
            ISLAND_MESSAGE_200 *msg = (ISLAND_MESSAGE_200 *)pData;
            int shortValue = (int)msg->m_intValue;
            floatValue = msg->m_floatValue;
            dword *blockPtr = &msg->m_block[0];
            dword *valuePtr = &msg->m_valueA;
            payloadBlock[0] = blockPtr[0];
            payloadBlock[1] = blockPtr[1];
            extraValueB = (int)valuePtr[1];
            extraValueA = (int)valuePtr[0];
            int mainModelId = m_mainModelId;
            intValue = shortValue;
            int islandId = (int)m_id;
            payloadBlock[2] = blockPtr[2];
            m_api->Send_Message(512, (dword)mainModelId, (dword)islandId, g_strFormatFsll, floatValue, intValue,
                                payloadBlock, extraValueA, extraValueB);
            return (dword)-1;
        }
        case 513:
            if (rand() & 0x3F)
                FortAssault();
            else
                FortYouCanEnter();
            return (dword)-1;
        case 0x2000:
            return (dword)m_modelsID;
        default:
            return (dword)-1;
    }
}

void ISLAND::LoadContext(char *name)
{
    ISLAND_FORT_DATA *eventFort = m_worldFort;
    if (!eventFort)
    {
        m_fort = 0;
        return;
    }

    VAPI *worldApi = (VAPI *)m_api->GetCoreInterface(-1);
    eventFort->m_ptrs.m_statusFlags = (eventFort->m_ptrs.m_statusFlags & ~0x10u) | 2u;

    dword queryParams[18];
    memcpy(queryParams, eventFort->m_region.m_params, sizeof(queryParams));
    queryParams[16] = 8;

    ISLAND_FORT_DATA *fortContext =
        (ISLAND_FORT_DATA *)worldApi->Send_Message(3023, 0, (dword)-1, g_strFormatS_3, 72, queryParams);
    if (!fortContext)
    {
        m_fort = 0;
        ISLAND_FORT_DATA *sourceFort = m_worldFort;
        ISLAND_SCRIPT_LIST *scriptList = (ISLAND_SCRIPT_LIST *)sourceFort->m_ptrs.m_scriptList;
        if (scriptList)
        {
            int scriptCount = scriptList->count;
            int scriptIndex = 0;
            if (scriptCount > 0)
            {
                ISLAND_SCRIPT_RECORD *rec = &scriptList->records[0];
                for (; _strcmpi(rec->name, name) != 0; ++rec)
                {
                    scriptCount = scriptList->count;
                    if (++scriptIndex >= scriptList->count)
                        return;
                }
                m_fortIndex = scriptList->records[scriptIndex].m_fortIndex;
                return;
            }
        }
        return;
    }

    ISLAND_FORT_DATA *worldFort = m_worldFort;
    m_fort = fortContext;
    worldFort->m_ptrs.m_statusFlags &= ~2u;

    if (UIntToDouble(worldFort->m_time.unk_34[3]) * 0.03333333333333333
            + UIntToDouble(worldFort->m_time.unk_34[5]) * 12.0 + UIntToDouble(worldFort->m_time.unk_34[4])
            - (UIntToDouble(fortContext->m_time.unk_34[3]) * 0.03333333333333333
               + UIntToDouble(fortContext->m_time.unk_34[5]) * 12.0 + UIntToDouble(fortContext->m_time.unk_34[4]))
        > 0.3)
    {
        worldApi->Send_Message(803, 0, 0, g_strFormatS_4, strlen(fortContext->m_region.name) + 1,
                               fortContext->m_region.name);
        fortContext->m_state.m_strength = fortContext->m_state.m_maxStrength;
        if (fortContext->m_state.m_strength < 10)
            fortContext->m_state.m_strength = 10;
        fortContext->m_extraState.m_flags &= ~1u;
    }

    if (fortContext->m_state.m_strength >= 5)
    {
        m_fortIndex = fortContext->m_region.m_fortIndex;
        if ((fortContext->m_extraState.m_flags & 1) == 0)
        {
            memset(fortContext->m_extraState.unk_7FC, 0, 0x40);
            memset(fortContext->m_state.unk_780, 0, 0x40);
            memset(fortContext->unk_14C, 0, 0x20);
            fortContext->m_extraState.m_flags |= 1;
        }
    }
    else
    {
        fortContext->m_state.m_strength = 0;
        worldFort->m_ptrs.m_statusFlags |= 0x10;
    }
}

int ISLAND::LoadModels()
{
    int i;
    strcpy(m_modelsDir, g_strResourceDesc);
    strcat(m_modelsDir, m_modelsID);
    strcat(m_modelsDir, g_strDefExt);

    HANDLE hFile =
        CreateFileA(m_modelsDir, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    DWORD bytesRead;
    ReadFile(hFile, &m_modelCount, 4, &bytesRead, NULL);

    if (m_models)
        free(m_models);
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
    m_notifyOnLoad = 0;
    int resultFlag = 1;

    for (i = 0; i < m_modelCount; ++i)
    {
        ISLAND_DEF_RECORD *rec = &records[i];
        const char *typeName = 0;
        switch (rec->type)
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

        dword posA[3];
        dword posB[3];
        posA[0] = rec->posAX;
        posA[1] = rec->posAY;
        posA[2] = rec->posAZ;
        posB[0] = rec->posBX;
        posB[1] = rec->posBY;
        posB[2] = rec->posBZ;

        m_models[i].type = rec->type;
        m_models[i].subtype = rec->subtype;

        if (rec->type == 203)
        {
            if (m_mainModelId < 0)
            {
                dword id = m_api->CreateEntityDefault((char *)typeName, m_models[i].depth + unk_28 + 1, 0);
                m_mainModelId = (int)id;
                m_models[i].id = (int)id;
                ISLAND_ENTITY *entity = (ISLAND_ENTITY *)m_api->GetEntity(id);
                if (entity)
                {
                    entity->m_ownerId = m_id;
                    if (m_fort && m_fort->m_state.m_strength >= 5)
                        entity->m_fort = m_fort;
                    else
                        entity->m_fort = 0;
                }
            }
            else
            {
                m_models[i].id = -1;
            }
            m_api->Send_Message(14, (dword)m_mainModelId, m_id, g_strFormatLss, rec->subtype, 12, posA, 12, posB);
            posA[0] = 0;
            posA[1] = 0;
            posA[2] = 0;
            posB[0] = 0;
            posB[1] = 0;
            posB[2] = 0;
        }
        else if (rec->type == 210)
        {
            m_models[i].id = -1;
            m_notifyOnLoad = 1;
            m_notifyDataA = posA[0];
            m_notifyDataB = posA[1];
            m_notifyDataC = posA[2];
        }
        else if (i == 0)
        {
            m_models[0].id = (int)m_id;
        }
        else
        {
            if (rec->subtype == 223)
            {
                dword id = m_api->CreateEntityDefault(g_strFort, m_models[i].depth + unk_28 + 1, 0);
                m_models[i].id = (int)id;
                ISLAND_ENTITY *entity = (ISLAND_ENTITY *)m_api->GetEntity(id);
                if (entity)
                {
                    if (m_fort)
                    {
                        entity->m_fort = m_fort;
                    }
                    else
                    {
                        if (!m_fortData)
                        {
                            ISLAND_FORT_DATA *newFort = new ISLAND_FORT_DATA;
                            m_fortData = newFort;
                        }
                        entity->m_fort = m_fortData;
                        strcpy(m_fortData->m_state.name, g_strFort_2);
                        m_fortData->m_state.unk_520 = 1.0f;
                        m_fortData->unk_AC = 3;
                        m_fortData->m_region.m_fortIndex = m_fortIndex;
                    }
                }
            }
            else
            {
                dword id = m_api->CreateEntityDefault((char *)typeName, m_models[i].depth + unk_28 + 1, 0);
                m_models[i].id = (int)id;
            }
        }

        int id = m_models[i].id;
        if (id >= 0)
        {
            ISLAND_ENTITY *entity = (ISLAND_ENTITY *)m_api->GetEntity((dword)id);
            if (entity)
            {
                entity->m_placement[0] = posA[0];
                entity->m_placement[1] = posA[1];
                entity->m_placement[2] = posA[2];
                entity->m_placement[3] = posB[0];
                entity->m_placement[4] = posB[1];
                entity->m_placement[5] = posB[2];
            }

            switch (rec->type)
            {
                case 200:
                {
                    ISLAND_ENTITY *setupEntity = (ISLAND_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
                    if (setupEntity)
                    {
                        dword tex = m_api->LoadResourceByName(1, rec->name);
                        setupEntity->m_texHandle = tex;
                        if (i < 2 && (int)tex < 0 && rec->name[0])
                            resultFlag = 0;
                        setupEntity->m_flags |= 0x402;
                        setupEntity->m_radius = m_renderService->GetBounds(reinterpret_cast<const float &>(tex),
                                                                           PointerBitsToFloat(setupEntity->m_boundsB),
                                                                           PointerBitsToFloat(setupEntity->m_boundsA));
                        setupEntity->unk_128 = 0;
                        setupEntity->unk_12C = 0;
                        setupEntity->unk_130 = 0;
                        if (rec->subtype == 223)
                            m_api->Send_Message(14, (dword)m_models[i].id, 0, 0);
                    }
                    break;
                }
                case 203:
                {
                    ISLAND_ENTITY *setupEntity = (ISLAND_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
                    if (setupEntity)
                    {
                        setupEntity->m_flags |= 1;
                        setupEntity->m_texHandle = (dword)-1;
                        setupEntity->m_radius = m_renderService->GetBounds(DwordBitsToFloat((dword)-1),
                                                                           PointerBitsToFloat(setupEntity->m_boundsB),
                                                                           PointerBitsToFloat(setupEntity->m_boundsA));
                        setupEntity->unk_128 = 0;
                        setupEntity->unk_12C = 0;
                        setupEntity->unk_130 = 0;
                    }
                    break;
                }
                case 204:
                {
                    ISLAND_ENTITY *setupEntity = (ISLAND_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
                    if (setupEntity)
                    {
                        dword tex;
                        {
                            ISLAND_IDF file;
                            const char *texName = g_strWhiteflag;
                            if (m_fortIndex >= 0)
                            {
                                file.Open(g_strNationsIdf);
                                texName = file.FindField(m_fortIndex, g_strFlagField);
                                file.Close();
                                if (!texName)
                                    texName = g_strWhiteflag;
                            }
                            tex = m_renderService->LoadTextureResource((dword)texName);
                        }
                        m_api->Send_Message(13, setupEntity->m_id, m_id, g_strFormatBw, 75, tex & 0xFFFF);
                        m_api->Send_Message(13, setupEntity->m_id, m_id, g_strFormatB, 79);
                        m_api->Send_Message(13, setupEntity->m_id, 0, g_strFormatBf, 76, 0, 4.5);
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
        ISLAND_ENTITY *entity = (ISLAND_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
        if (!entity)
            continue;
        entity->m_ownerId = m_id;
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
    ISLAND_FORT_DATA *globalFort = (ISLAND_FORT_DATA *)world->Send_Message(3013, 0, (dword)-1, 0);
    if (globalFort)
    {
        globalFort->m_ptrs.m_statusFlags |= 0x10;
        if (m_fort)
        {
            m_fort->m_state.m_strength = 0;
            memcpy(m_fort->m_time.unk_04, globalFort->m_time.unk_04, 24);
            memcpy(m_fort->m_time.unk_1C, globalFort->m_time.unk_1C, 24);
            memcpy(m_fort->m_time.unk_34, globalFort->m_time.unk_34, 24);
            m_fort->m_time.unk_4C = globalFort->m_time.unk_4C;
            m_fort->m_time.unk_50 = globalFort->m_time.unk_50;
            m_fort->m_time.unk_54 = globalFort->m_time.unk_54;
            m_fort->m_time.unk_58 = globalFort->m_time.unk_58;
            m_fort->unk_10C = globalFort->unk_10C;
            memcpy(m_fort->unk_110, globalFort->unk_110, 24);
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
            ISLAND_ENTITY *entity = (ISLAND_ENTITY *)m_api->GetEntity((dword)m_models[i].id);
            if (entity)
                entity->unk_18 = 0;
        }
    }

    VAPI *world = (VAPI *)m_api->GetCoreInterface(-1);
    ISLAND_FORT_DATA *globalFort = (ISLAND_FORT_DATA *)world->Send_Message(3013, 0, (dword)-1, 0);
    if (globalFort)
    {
        globalFort->m_ptrs.m_statusFlags |= 0x10;
        if (m_fort)
        {
            memcpy(m_fort->m_time.unk_04, globalFort->m_time.unk_04, 24);
            memcpy(m_fort->m_time.unk_1C, globalFort->m_time.unk_1C, 24);
            memcpy(m_fort->m_time.unk_34, globalFort->m_time.unk_34, 24);
            m_fort->m_time.unk_4C = globalFort->m_time.unk_4C;
            m_fort->m_time.unk_50 = globalFort->m_time.unk_50;
            m_fort->m_time.unk_54 = globalFort->m_time.unk_54;
            m_fort->m_time.unk_58 = globalFort->m_time.unk_58;
            m_fort->unk_10C = globalFort->unk_10C;
            memcpy(m_fort->unk_110, globalFort->unk_110, 24);

            float skillFactor = (float)m_fort->GetSkill(7) * 0.06666667f;
            if (skillFactor > 0.6f)
                skillFactor = 0.6f;
            float minScale = skillFactor + 0.2f;
            float strengthScale = (float)rand() * (1.0f - minScale) * 0.000030518509f + minScale;
            if (strengthScale > 1.0f)
                strengthScale = 1.0f;
            int newStrength = (int)((float)m_fort->m_state.m_strength * strengthScale);
            if (newStrength < 100)
                newStrength = 100;
            m_fort->m_state.m_strength = newStrength;
        }
    }
}

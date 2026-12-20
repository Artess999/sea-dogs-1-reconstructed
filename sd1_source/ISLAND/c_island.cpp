#include <windows.h>
#include "message.h"
#include "game_data.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "ISLAND.h"

extern char g_default[28];

static char g_s1[2] = "s";
static char g_s2[2] = "s";
static char g_fsll[5] = "fsll";
static char g_ss[3] = "ss";
static char g_explosion[10] = "explosion";
static char g_islandhit[10] = "islandhit";
static char g_model[6] = "model";
static char g_model2[6] = "model";
static char g_sail[5] = "sail";
static char g_fortCannon[12] = "fort_cannon";
static char g_flag[5] = "flag";
static char g_model3[6] = "model";
static char g_model4[6] = "model";
static char g_resourceDesc[15] = "RESOURCE\\DESC\\";
static char g_defExt[5] = ".def";
static char g_lss[4] = "lss";
static char g_fort[5] = "fort";
static char g_fort2[5] = "fort";
static char g_bw[3] = "bw";
static char g_b[2] = "b";
static char g_bf[3] = "bf";
static char g_nationsIdf[28] = "resource\\worlds\\nations.idf";
static char g_flagField[5] = "flag";
static char g_whiteflag[13] = "whiteflag.tf";
static char g_s3[2] = "s";
static char g_s4[2] = "s";
static char g_messageTerminal[17] = "message_terminal";
static char g_fortYouCanEnter[17] = "fort_youcanenter";
static char g_s5[2] = "s";
static char g_whiteflag2[13] = "whiteflag.tf";
static char g_bw2[3] = "bw";
static char g_messageTerminal2[17] = "message_terminal";
static char g_fortAssault[13] = "fort_assault";
static char g_s6[2] = "s";

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    (void)name;
    return new ISLAND;
}

dword ISLAND::Init(void *api)
{
    dword result;
    void *info;

    m_api = (VAPI *)api;
    if (!api)
        return 0;

    result = (dword)m_api->v59(m_api->v50(), 2);
    m_service2 = (SERVICE *)result;
    if (!result)
        return result;

    result = (dword)m_api->v59(m_api->v50(), 3);
    m_service3 = (SERVICE *)result;
    if (!result)
        return result;

    m_flags = 26;
    m_11C = 0;
    m_120 = 0;
    m_124 = 0;
    m_390 = 0;
    m_models = 0;
    m_modelCount = 0;
    m_380 = 1000;

    srand((unsigned int)((dword)this ^ timeGetTime()));

    result = (dword)((VAPI *)m_api->v60(-1))->v46(3013, 0, (dword)-1, 0);
    m_394 = (ISLAND_FORT_DATA *)result;
    m_fortIndex = -1;

    info = m_api->v31();
    if (!info)
        return 0;

    m_path = new ISLAND_PATH(&g_default[20], &g_default[16], ((GAME_INFO *)info)->name);
    return m_path != 0;
}

dword ISLAND::Realize(dword delta)
{
    (void)delta;

    ISLAND_FORT_DATA *a = m_394;
    if (!a)
        return 0;
    ISLAND_FORT_DATA *b = m_50;
    if (!b)
        return 0;

    if ((b->m_r1.m_1C8 == a->m_r1.m_1C8 || a->m_ptrs.m_90[b->m_r1.m_1C8] != 2) && !(a->m_ptrs.m_94 & 0x10))
    {
        a->m_ptrs.m_94 |= 2;
    }
    else
    {
        a->m_ptrs.m_94 &= ~2u;
    }
    return 0;
}

dword ISLAND::f5(dword a, dword b, dword c)
{
    (void)a;
    (void)b;
    (void)c;
    return 0;
}

dword ISLAND::ProcessMessage(MESSAGE *message)
{
    float *v4;
    int v5;
    int v16;
    int v17;
    int v18;
    dword v19[3];
    dword v20[3];
    dword v21[3];
    int v23;
    float v24;

    if (!message)
        return 0;

    v4 = (float *)&message->reserved;
    MESSAGE_HEAD head = message->head;
    v21[0] = (dword)head.id;
    v5 = (int)head.type;
    v23 = (int)head.command;

    switch (v5)
    {
        case 25:
        {
            ISLAND_MESSAGE_19 *msg = (ISLAND_MESSAGE_19 *)message;
            v19[0] = msg->m_14;
            v19[1] = msg->m_18;
            v19[2] = msg->m_1C;
            v20[0] = msg->m_2C;
            v20[2] = msg->m_34;
            v20[1] = msg->m_30;
            dword v8 = m_api->v47(14, 0, 0, g_ss, 12, v19, 12, v20);
            m_api->v35(g_explosion, 40, v8);
            m_service3->v01(g_islandhit, (float *)v19, 0);
            return 0;
        }
        case 14:
        {
            MESSAGE_EDIT *msg = (MESSAGE_EDIT *)message;
            memset(m_modelsID, 0, 0x104);
            memcpy(m_modelsID, msg->text, msg->length);
            m_384 = 0;
            m_388 = 0;
            m_38C = 0;
            m_168 = v23;
            LoadContext(msg->text);

            int ok = LoadModels();
            int flag = m_390;
            if (!ok)
            {
                if (flag)
                    m_api->v46(514, (dword)m_168, m_id, g_s2, 12, &m_384);
                return (dword)-1;
            }
            if (flag)
                m_api->v46(514, (dword)m_168, m_id, g_s1, 12, &m_384);
            return (dword)m_models[0].id;
        }
        case 512:
        {
            ISLAND_MESSAGE_200 *msg = (ISLAND_MESSAGE_200 *)message;
            int v11 = (int)msg->m_14;
            v24 = msg->m_10;
            dword *v12 = &msg->m_18[0];
            dword *v13 = &msg->m_24;
            v21[0] = v12[0];
            v21[1] = v12[1];
            v18 = (int)v13[1];
            v17 = (int)v13[0];
            int v14 = m_mainModelId;
            v16 = v11;
            int v15 = (int)m_id;
            v21[2] = v12[2];
            m_api->v46(512, (dword)v14, (dword)v15, g_fsll, v24, v16, v21, v17, v18);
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
    ISLAND_FORT_DATA *v5 = m_394;
    if (!v5)
    {
        m_50 = 0;
        return;
    }

    VAPI *v4 = (VAPI *)m_api->v60(-1);
    v5->m_ptrs.m_94 = (v5->m_ptrs.m_94 & ~0x10u) | 2u;

    dword v16[18];
    memcpy(v16, v5->m_r1.m_468, sizeof(v16));
    v16[16] = 8;

    ISLAND_FORT_DATA *v6 = (ISLAND_FORT_DATA *)v4->v46(3023, 0, (dword)-1, g_s3, 72, v16);
    if (!v6)
    {
        m_50 = 0;
        ISLAND_FORT_DATA *v7 = m_394;
        ISLAND_SCRIPT_LIST *v8 = (ISLAND_SCRIPT_LIST *)v7->m_ptrs.m_9C;
        if (v8)
        {
            int result = v8->count;
            int v9 = 0;
            if (result > 0)
            {
                ISLAND_SCRIPT_RECORD *rec = &v8->records[0];
                for (; _strcmpi(rec->name, name) != 0; ++rec)
                {
                    result = v8->count;
                    if (++v9 >= v8->count)
                        return;
                }
                m_fortIndex = v8->records[v9].m_40;
                return;
            }
        }
        return;
    }

    ISLAND_FORT_DATA *v11 = m_394;
    m_50 = v6;
    v11->m_ptrs.m_94 &= ~2u;

    if ((double)(unsigned int)v11->m_time.m_34[3] * 0.03333333333333333
            + (double)(unsigned int)v11->m_time.m_34[5] * 12.0 + (double)(unsigned int)v11->m_time.m_34[4]
            - ((double)(unsigned int)v6->m_time.m_34[3] * 0.03333333333333333
               + (double)(unsigned int)v6->m_time.m_34[5] * 12.0 + (double)(unsigned int)v6->m_time.m_34[4])
        > 0.3)
    {
        v4->v46(803, 0, 0, g_s4, strlen(v6->m_r1.m_198) + 1, v6->m_r1.m_198);
        v6->m_state.m_52C = v6->m_state.m_524;
        if (v6->m_state.m_52C < 10)
            v6->m_state.m_52C = 10;
        v6->m_state2.m_7EC &= ~1u;
    }

    if (v6->m_state.m_52C >= 5)
    {
        m_fortIndex = v6->m_r1.m_1C8;
        if ((v6->m_state2.m_7EC & 1) == 0)
        {
            memset(v6->m_state2.m_7FC, 0, 0x40);
            memset(v6->m_state.m_780, 0, 0x40);
            memset(v6->m_14C, 0, 0x20);
            v6->m_state2.m_7EC |= 1;
        }
    }
    else
    {
        v6->m_state.m_52C = 0;
        v11->m_ptrs.m_94 |= 0x10;
    }
}

int ISLAND::LoadModels()
{
    int i;
    strcpy(m_modelsDir, g_resourceDesc);
    strcat(m_modelsDir, m_modelsID);
    strcat(m_modelsDir, g_defExt);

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
                int pd = m_models[parent].depth;
                if (pd >= 0)
                {
                    m_models[i].depth = pd + 1;
                    ++resolved;
                }
            }
        }
    }

    m_mainModelId = -1;
    m_390 = 0;
    int resultFlag = 1;

    for (i = 0; i < m_modelCount; ++i)
    {
        ISLAND_DEF_RECORD *rec = &records[i];
        const char *typeName = 0;
        switch (rec->type)
        {
            case 200:
                typeName = g_model;
                break;
            case 201:
                typeName = g_model2;
                break;
            case 202:
                typeName = g_sail;
                break;
            case 203:
                typeName = g_fortCannon;
                break;
            case 204:
                typeName = g_flag;
                break;
            case 206:
                typeName = g_model3;
                break;
            case 210:
                typeName = g_model4;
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
        posA[0] = rec->m_10C;
        posA[1] = rec->m_110;
        posA[2] = rec->m_114;
        posB[0] = rec->m_118;
        posB[1] = rec->m_11C;
        posB[2] = rec->m_120;

        m_models[i].type = rec->type;
        m_models[i].subtype = rec->subtype;

        if (rec->type == 203)
        {
            if (m_mainModelId < 0)
            {
                dword id = m_api->v35((char *)typeName, m_models[i].depth + m_28 + 1, 0);
                m_mainModelId = (int)id;
                m_models[i].id = (int)id;
                ISLAND_ENTITY *e = (ISLAND_ENTITY *)m_api->v40(id);
                if (e)
                {
                    e->m_34 = m_id;
                    if (m_50 && m_50->m_state.m_52C >= 5)
                        e->m_50 = m_50;
                    else
                        e->m_50 = 0;
                }
            }
            else
            {
                m_models[i].id = -1;
            }
            m_api->v46(14, (dword)m_mainModelId, m_id, g_lss, rec->subtype, 12, posA, 12, posB);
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
            m_390 = 1;
            m_384 = posA[0];
            m_388 = posA[1];
            m_38C = posA[2];
        }
        else if (i == 0)
        {
            m_models[0].id = (int)m_id;
        }
        else
        {
            if (rec->subtype == 223)
            {
                dword id = m_api->v35(g_fort, m_models[i].depth + m_28 + 1, 0);
                m_models[i].id = (int)id;
                ISLAND_ENTITY *e = (ISLAND_ENTITY *)m_api->v40(id);
                if (e)
                {
                    if (m_50)
                    {
                        e->m_50 = m_50;
                    }
                    else
                    {
                        if (!m_fortData)
                        {
                            ISLAND_FORT_DATA *fd = new ISLAND_FORT_DATA;
                            m_fortData = fd;
                        }
                        e->m_50 = m_fortData;
                        strcpy(m_fortData->m_state.name, g_fort2);
                        m_fortData->m_state.m_520 = 1.0f;
                        m_fortData->m_AC = 3;
                        m_fortData->m_r1.m_1C8 = m_fortIndex;
                    }
                }
            }
            else
            {
                dword id = m_api->v35((char *)typeName, m_models[i].depth + m_28 + 1, 0);
                m_models[i].id = (int)id;
            }
        }

        int id = m_models[i].id;
        if (id >= 0)
        {
            ISLAND_ENTITY *e = (ISLAND_ENTITY *)m_api->v40((dword)id);
            if (e)
            {
                e->m_140[0] = posA[0];
                e->m_140[1] = posA[1];
                e->m_140[2] = posA[2];
                e->m_140[3] = posB[0];
                e->m_140[4] = posB[1];
                e->m_140[5] = posB[2];
            }

            switch (rec->type)
            {
                case 200:
                {
                    ISLAND_ENTITY *e2 = (ISLAND_ENTITY *)m_api->v40((dword)m_models[i].id);
                    if (e2)
                    {
                        dword tex = m_api->v06(1, rec->name);
                        e2->m_10 = tex;
                        if (i < 2 && (int)tex < 0 && rec->name[0])
                            resultFlag = 0;
                        e2->m_flags |= 0x402;
                        e2->m_134 = (float)m_service2->v19(tex, e2->m_11C, e2->m_110);
                        e2->m_128 = 0;
                        e2->m_12C = 0;
                        e2->m_130 = 0;
                        if (rec->subtype == 223)
                            m_api->v46(14, (dword)m_models[i].id, 0, 0);
                    }
                    break;
                }
                case 203:
                {
                    ISLAND_ENTITY *e2 = (ISLAND_ENTITY *)m_api->v40((dword)m_models[i].id);
                    if (e2)
                    {
                        e2->m_flags |= 1;
                        e2->m_10 = (dword)-1;
                        e2->m_134 = (float)m_service2->v19((dword)-1, e2->m_11C, e2->m_110);
                        e2->m_128 = 0;
                        e2->m_12C = 0;
                        e2->m_130 = 0;
                    }
                    break;
                }
                case 204:
                {
                    ISLAND_ENTITY *e2 = (ISLAND_ENTITY *)m_api->v40((dword)m_models[i].id);
                    if (e2)
                    {
                        dword tex;
                        {
                            ISLAND_IDF file;
                            const char *texName = g_whiteflag;
                            if (m_fortIndex >= 0)
                            {
                                file.Open(g_nationsIdf);
                                texName = file.FindField(m_fortIndex, g_flagField);
                                file.Close();
                                if (!texName)
                                    texName = g_whiteflag;
                            }
                            tex = m_service2->v06((char *)texName);
                        }
                        m_api->v46(13, e2->m_id, m_id, g_bw, 75, tex & 0xFFFF);
                        m_api->v46(13, e2->m_id, m_id, g_b, 79);
                        m_api->v46(13, e2->m_id, 0, g_bf, 76, 0, 4.5);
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
        ISLAND_ENTITY *e = (ISLAND_ENTITY *)m_api->v40((dword)m_models[i].id);
        if (!e)
            continue;
        e->m_34 = m_id;
        int parent = m_models[i].parentIndex;
        if (parent == -1)
            m_api->v81(e->m_id, m_id);
        else
            m_api->v81(e->m_id, (dword)m_models[parent].id);
    }

    free(records);
    return resultFlag;
}

void ISLAND::FortYouCanEnter()
{
    int v2 = (int)m_api->v42(g_messageTerminal, 0);
    if (v2 >= 0)
    {
        char *str = m_path->GetKey(g_fortYouCanEnter);
        m_api->v46(14, (dword)v2, 0, g_s5, strlen(str) + 1, str);
    }

    dword tex = m_service2->v06(g_whiteflag2);
    for (int i = 0; i < m_modelCount; ++i)
    {
        if (m_models[i].type == 204)
        {
            m_api->v46(13, (dword)m_models[i].id, m_id, g_bw2, 75, tex & 0xFFFF);
        }
    }

    VAPI *world = (VAPI *)m_api->v60(-1);
    ISLAND_FORT_DATA *res = (ISLAND_FORT_DATA *)world->v46(3013, 0, (dword)-1, 0);
    if (res)
    {
        res->m_ptrs.m_94 |= 0x10;
        if (m_50)
        {
            m_50->m_state.m_52C = 0;
            memcpy(m_50->m_time.m_04, res->m_time.m_04, 24);
            memcpy(m_50->m_time.m_1C, res->m_time.m_1C, 24);
            memcpy(m_50->m_time.m_34, res->m_time.m_34, 24);
            m_50->m_time.m_4C = res->m_time.m_4C;
            m_50->m_time.m_50 = res->m_time.m_50;
            m_50->m_time.m_54 = res->m_time.m_54;
            m_50->m_time.m_58 = res->m_time.m_58;
            m_50->m_10C = res->m_10C;
            memcpy(m_50->m_110, res->m_110, 24);
        }
    }
}

void ISLAND::FortAssault()
{
    int v2 = (int)m_api->v42(g_messageTerminal2, 0);
    if (v2 >= 0)
    {
        char *str = m_path->GetKey(g_fortAssault);
        m_api->v46(14, (dword)v2, 0, g_s6, strlen(str) + 1, str);
    }

    for (int i = 0; i < m_modelCount; ++i)
    {
        if (m_models[i].type == 204)
        {
            ISLAND_ENTITY *e = (ISLAND_ENTITY *)m_api->v40((dword)m_models[i].id);
            if (e)
                e->m_18 = 0;
        }
    }

    VAPI *world = (VAPI *)m_api->v60(-1);
    ISLAND_FORT_DATA *res = (ISLAND_FORT_DATA *)world->v46(3013, 0, (dword)-1, 0);
    if (res)
    {
        res->m_ptrs.m_94 |= 0x10;
        if (m_50)
        {
            memcpy(m_50->m_time.m_04, res->m_time.m_04, 24);
            memcpy(m_50->m_time.m_1C, res->m_time.m_1C, 24);
            memcpy(m_50->m_time.m_34, res->m_time.m_34, 24);
            m_50->m_time.m_4C = res->m_time.m_4C;
            m_50->m_time.m_50 = res->m_time.m_50;
            m_50->m_time.m_54 = res->m_time.m_54;
            m_50->m_time.m_58 = res->m_time.m_58;
            m_50->m_10C = res->m_10C;
            memcpy(m_50->m_110, res->m_110, 24);

            float v9 = (float)m_50->GetValue(7) * 0.06666667f;
            if (v9 > 0.6f)
                v9 = 0.6f;
            float v14 = v9 + 0.2f;
            float v10 = (float)rand() * (1.0f - v14) * 0.000030518509f + v14;
            if (v10 > 1.0f)
                v10 = 1.0f;
            int val = (int)((float)m_50->m_state.m_52C * v10);
            if (val < 100)
                val = 100;
            m_50->m_state.m_52C = val;
        }
    }
}

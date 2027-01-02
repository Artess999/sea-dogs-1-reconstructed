#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Boarding.h"

static const char g_traceBoardingLoadDecoration[] =
    "CBoarding::LoadDecoration(PLAYER * RealPlayer, PLAYER * RivalPlayer, BRD_PREDEF_MANS_POSITION * pdef)";
static const char g_traceBoardingLoadMan[] = "CBoarding::LoadMan(PLAYER * player, char * name)";
static const char g_traceBoardingLoadActions[] = "CBoarding::LoadActions(char * name, CActorController * ac)";

byte CActorController::LoadActionFile(const char *name)
{
    char filename[MAX_PATH];
    int cap = 0;
    strcpy(filename, "resource\\worlds\\characters\\");
    strcat(filename, name);
    strcat(filename, "_b.idf");

    IDF idf;
    FILE *log = 0;
    BOOL opened = idf.Open(filename);
    if (!opened)
        opened = idf.Open("resource\\worlds\\characters\\brd_anim.idf");
    if (!opened)
        return 0;

    if (g_actionDefs[0].name)
    {
        for (int i = 0; g_actionDefs[i].name; ++i)
        {
            int rec = idf.FindName(g_actionDefs[i].name);
            if (rec == IDF_INVALID_RECORD)
            {
                if (!log)
                    log = fopen("board.log", "at");
                if (log)
                    fprintf(log, "not found action %s, file %s\n", g_actionDefs[i].name, filename);
            }

            const char *start = idf.FindField(rec, "start_action");
            const char *end = idf.FindField(rec, "end_action");
            const char *speed = idf.FindField(rec, "speed");
            const char *power = idf.FindField(rec, "power");
            if (start && end)
            {
                if (m_actionCount >= cap)
                {
                    int newCap = cap + 16;
                    BRD_ACTION_ENTRY *grownActions =
                        (BRD_ACTION_ENTRY *)realloc(m_actions, newCap * sizeof(BRD_ACTION_ENTRY));
                    if (!grownActions)
                    {
                        if (log)
                        {
                            fclose(log);
                        }
                        return 0;
                    }
                    m_actions = grownActions;
                    cap = newCap;
                }
                m_actions[m_actionCount].id = g_actionDefs[i].id;
                m_actions[m_actionCount].start_action = (float)atol(start);
                m_actions[m_actionCount].end_action = (float)atol(end);
                if (m_actions[m_actionCount].end_action != m_actions[m_actionCount].start_action)
                {
                    m_actions[m_actionCount].speed = 0.0f;
                    m_actions[m_actionCount].power = 0.0f;
                    if (speed)
                        m_actions[m_actionCount].speed = (float)atol(speed);
                    if (power)
                        m_actions[m_actionCount].power = g_actionDefs[i].power * 0.0130000003f;
                    if (m_actions[m_actionCount].speed == 0.0f)
                        m_actions[m_actionCount].speed = 16.0f;

                    if (m_actions[m_actionCount].id >= BRD_ACTION_HIT_2
                        && m_actions[m_actionCount].id <= BRD_ACTION_TURN_RIGHT_ATTACK_4)
                    {
                        if (m_minAttackPower > 0.0f)
                        {
                            if (m_minAttackPower > m_actions[m_actionCount].power)
                                m_minAttackPower = m_actions[m_actionCount].power;
                        }
                        else
                            m_minAttackPower = m_actions[m_actionCount].power;
                        if (m_maxAttackPower > 0.0f)
                        {
                            if (m_maxAttackPower < m_actions[m_actionCount].power)
                                m_maxAttackPower = m_actions[m_actionCount].power;
                        }
                        else
                            m_maxAttackPower = m_actions[m_actionCount].power;
                    }
                    if (m_actions[m_actionCount].id >= BRD_ACTION_BLOCK_2
                        && m_actions[m_actionCount].id <= BRD_ACTION_BLOCK_4)
                    {
                        if (m_minBlockPower > 0.0f)
                        {
                            if (m_minBlockPower > m_actions[m_actionCount].power)
                                m_minBlockPower = m_actions[m_actionCount].power;
                        }
                        else
                            m_minBlockPower = m_actions[m_actionCount].power;
                        if (m_maxBlockPower > 0.0f)
                        {
                            if (m_maxBlockPower < m_actions[m_actionCount].power)
                                m_maxBlockPower = m_actions[m_actionCount].power;
                        }
                        else
                            m_maxBlockPower = m_actions[m_actionCount].power;
                    }
                    m_actions[m_actionCount].power =
                        m_actions[m_actionCount].power
                        / (float)fabs(m_actions[m_actionCount].start_action - m_actions[m_actionCount].end_action);
                    ++m_actionCount;
                }
            }
            else
            {
                if (!log)
                    log = fopen("board.log", "at");
                if (log)
                    fprintf(log, "error action %s, file %s\n", g_actionDefs[i].name, filename);
            }
        }
    }
    if (m_actionCount > 0)
    {
        BRD_ACTION_ENTRY *shrunkActions =
            (BRD_ACTION_ENTRY *)realloc(m_actions, m_actionCount * sizeof(BRD_ACTION_ENTRY));
        if (shrunkActions)
        {
            m_actions = shrunkActions;
        }
    }
    else if (m_actions)
    {
        free(m_actions);
        m_actions = 0;
    }
    if (log)
        fclose(log);
    return 1;
}

void CBoarding::LoadActions(char *name, CActorController *ac)
{
    try
    {
        char baseName[MAX_PATH];
        strcpy(baseName, name);
        int index = (int)strlen(baseName) - 1;
        for (; index > 0; --index)
        {
            if (baseName[index] == '.')
                baseName[index] = 0;
            if (baseName[index] == '\\')
            {
                ++index;
                break;
            }
        }
        ac->LoadActionFile(&baseName[index]);
        return;
    }
    catch (int exceptionCode)
    {
        g_logObject->AppendTrace((void *)exceptionCode);
        g_logObject->AppendTrace((void *)g_traceBoardingLoadActions);
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)g_traceBoardingLoadActions);
        throw;
    }
}

byte CBoarding::LoadDecoration(PLAYER *RealPlayer, PLAYER *RivalPlayer, BRD_PREDEF_MANS_POSITION *pdef)
{
    try
    {
        IDF idf;
        char *nationName = 0;
        char *bName = 0;
        char *endName = 0;
        if (RealPlayer->m_profile.m_location.m_type == PLAYER_LOCATION_TYPE_FORT)
        {
            switch (RivalPlayer->m_profile.m_nation)
            {
                case NATION_ENGLAND:
                    nationName = "england";
                    bName = "b_fengl";
                    endName = "e_fengl";
                    break;
                case NATION_PIRATE:
                    nationName = "pirate";
                    bName = "b_fpirat";
                    endName = "e_fpirat";
                    break;
                case NATION_FRANCE:
                    nationName = "france";
                    bName = "b_ffrance";
                    endName = "e_ffrance";
                    break;
                case NATION_SPAIN:
                    nationName = "spain";
                    bName = "b_fspain";
                    endName = "e_fspain";
                    break;
                default:
                    nationName = "error";
                    break;
            }
            if (idf.Open("resource\\worlds\\fortbrd.idf"))
            {
                int rec = idf.FindName(RealPlayer->m_profile.m_location.m_name);
                if (rec < 0)
                    rec = idf.FindName("to_all");
                nationName = (char *)idf.FindField(rec, nationName);
                if (nationName && *reinterpret_cast<const dword *>(nationName) == 0x656e6f6eUL)
                    nationName = 0;
                idf.Close();
            }
        }
        else
        {
            switch (RivalPlayer->m_profile.m_nation)
            {
                case NATION_ENGLAND:
                    bName = "b_engl";
                    endName = "e_engl";
                    break;
                case NATION_PIRATE:
                    bName = "b_pirat";
                    endName = "e_pirat";
                    break;
                case NATION_FRANCE:
                    bName = "b_france";
                    endName = "e_france";
                    break;
                case NATION_SPAIN:
                    bName = "b_spain";
                    endName = "e_spain";
                    break;
                default:
                    break;
            }
        }

        m_fort = (nationName != 0);
        if (!m_fort)
            nationName = "kayuta.cff";

        m_modelId = m_api->CreateEntityDefault("model", 0, 0);
        if (m_modelId < 0)
        {
            return 0;
        }

        GAME_ENTITY *entityPtr = (GAME_ENTITY *)m_api->GetEntity(m_modelId);
        if (entityPtr)
            entityPtr->m_pos.y = entityPtr->m_pos.y - 0.00100000005f;

        if ((int)(VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_MODEL_LOAD, m_modelId, m_id, "ls", 0, strlen(nationName) + 1,
                                               nationName)
            < 0)
        {
            m_api->DeleteEntity(m_modelId);
            return 0;
        }

        pdef->m_leftPos.x = 0.0f;
        pdef->m_leftPos.y = 0.0f;
        pdef->m_leftPos.z = 0.349999994f;
        pdef->m_leftRot.x = 0.0f;
        pdef->m_leftRot.y = 3.141592f;
        pdef->m_leftRot.z = 0.0f;
        pdef->m_rightPos.x = 0.0f;
        pdef->m_rightPos.y = 0.0f;
        pdef->m_rightPos.z = -0.349999994f;
        pdef->m_rightRot.x = 0.0f;
        pdef->m_rightRot.y = 0.0f;
        pdef->m_rightRot.z = 0.0f;

        m_api->MoveEntityToEdge(m_id, 1);

        if (idf.Open("resource\\worlds\\brd_moves.idf"))
        {
            int rec = idf.FindName(bName);
            const char *field = idf.FindField(rec, "class");
            if (field && *reinterpret_cast<const dword *>(field) != 0x656e6f6eUL)
                strcpy(m_movieAction, field);
            rec = idf.FindName(endName);
            field = idf.FindField(rec, "class");
            if (field && *reinterpret_cast<const dword *>(field) != 0x656e6f6eUL)
                strcpy(m_endAction, field);
        }
        return 1;
    }
    catch (int exceptionCode)
    {
        g_logObject->AppendTrace((void *)exceptionCode);
        g_logObject->AppendTrace((void *)g_traceBoardingLoadDecoration);
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)g_traceBoardingLoadDecoration);
        throw;
    }
}

int CBoarding::LoadMan(PLAYER *player, char *name)
{
    int model = -1;
    try
    {
        model = (int)m_api->CreateEntityDefault("model", 0, 0);
        if (model < 0)
            return -1;

        IDF manFile;
        if (!manFile.Open("resource\\worlds\\characters\\brd_mans.idf"))
        {
            m_api->DeleteEntity(model);
            return -1;
        }

        const char *field;
        int index;
        int nameLen;

        bool profileModelMatched = false;
        if (player->m_profile.m_model[0])
        {
            strcpy(name, player->m_profile.m_model);
            nameLen = (int)strlen(name);
            if (nameLen > 5)
            {
                name[nameLen - 4] = 0;
                if (name[nameLen - 5] >= '1' && name[nameLen - 5] <= '9')
                    name[nameLen - 5] = 0;

                index = manFile.FindName("engl");
                field = manFile.FindField(index, "model");
                if (field && !_strcmpi(field, name))
                {
                    strcpy(name, player->m_profile.m_model);
                    profileModelMatched = true;
                }

                if (!profileModelMatched)
                {
                    index = manFile.FindName("frnc");
                    field = manFile.FindField(index, "model");
                    if (field && !_strcmpi(field, name))
                    {
                        strcpy(name, player->m_profile.m_model);
                        profileModelMatched = true;
                    }
                }

                if (!profileModelMatched)
                {
                    index = manFile.FindName("span");
                    field = manFile.FindField(index, "model");
                    if (field && !_strcmpi(field, name))
                    {
                        strcpy(name, player->m_profile.m_model);
                        profileModelMatched = true;
                    }
                }

                if (!profileModelMatched)
                {
                    index = manFile.FindName("pira");
                    field = manFile.FindField(index, "model");
                    if (field && !_strcmpi(field, name))
                    {
                        strcpy(name, player->m_profile.m_model);
                        profileModelMatched = true;
                    }
                }

                if (!profileModelMatched)
                {
                    index = manFile.FindName("othe");
                    for (field = manFile.FindField(index, "model"); field; field = manFile.NextField(index, "model"))
                    {
                        if (!_strcmpi(field, name))
                        {
                            strcpy(name, player->m_profile.m_model);
                            profileModelMatched = true;
                            break;
                        }
                    }
                }
            }
        }

        if (!profileModelMatched)
        {
            switch (player->m_profile.m_nation)
            {
                case NATION_ENGLAND:
                    index = manFile.FindName("engl");
                    break;
                case NATION_PIRATE:
                    index = manFile.FindName("pira");
                    break;
                case NATION_FRANCE:
                    index = manFile.FindName("frnc");
                    break;
                case NATION_SPAIN:
                    index = manFile.FindName("span");
                    break;
                default:
                    m_api->DeleteEntity(model);
                    return -1;
            }

            field = manFile.FindField(index, "model");
            if (!field)
            {
                m_api->DeleteEntity(model);
                return -1;
            }
            strcpy(name, field);
            field = manFile.FindField(index, "models");
            index = 0;
            if (field)
            {
                index = (int)atol(field);
                if (index < 0)
                    index = 0;
                else if (index != 0)
                {
                    index = rand() % index;
                    if (index != 0)
                        sprintf(name + strlen(name), "%i", index);
                }
            }
            strcat(name, ".cff");
        }

        if ((int)(VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_MODEL_LOAD, model, m_id, "ls", 0, strlen(name) + 1, name) < 0)
        {
            m_api->DeleteEntity(model);
            return -1;
        }
        return model;
    }
    catch (int exceptionCode)
    {
        if (model >= 0)
        {
            m_api->DeleteEntity(model);
        }
        g_logObject->AppendTrace((void *)exceptionCode);
        g_logObject->AppendTrace((void *)g_traceBoardingLoadMan);
        throw 0;
    }
    catch (...)
    {
        if (model >= 0)
        {
            m_api->DeleteEntity(model);
        }
        g_logObject->AppendTrace((void *)g_traceBoardingLoadMan);
        throw;
    }
}

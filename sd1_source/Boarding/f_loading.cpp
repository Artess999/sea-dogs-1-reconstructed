#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Boarding.h"

byte CBOARDING_ACTOR::LoadActionFile(const char *name)
{
    char filename[MAX_PATH];
    int cap = 0;
    strcpy(filename, "resource\\worlds\\characters\\");
    strcat(filename, name);
    strcat(filename, "_b.idf");

    CBOARDING_IDF idf;
    FILE *log = 0;
    BOOL opened = idf.Open(filename);
    if (!opened)
        opened = idf.Open(g_strResourceWorldsCharactersBrdAnimIdf);
    if (!opened)
        return 0;

    if (g_actionDefs[0].name)
    {
        int bytes = 0;
        for (int i = 0; g_actionDefs[i].name; ++i)
        {
            int rec = idf.FindName(g_actionDefs[i].name);
            if (rec == -1)
            {
                if (!log)
                    log = fopen(g_strBoardLog, g_strAt);
                if (log)
                    fprintf(log, g_strNotFoundActionFormat, g_actionDefs[i].name, filename);
            }

            const char *start = idf.FindField(rec, g_strStartAction);
            const char *end = idf.FindField(rec, g_strEndAction);
            const char *speed = idf.FindField(rec, g_strSpeed);
            const char *power = idf.FindField(rec, g_strPower);
            if (start && end)
            {
                if (m_actionCount >= cap)
                {
                    cap += 16;
                    bytes += 320;
                    m_actions = (BRD_ACTION_ENTRY *)realloc(m_actions, bytes);
                }
                m_actions[m_actionCount].id = g_actionDefs[i].id;
                m_actions[m_actionCount].start = (float)atol(start);
                m_actions[m_actionCount].end = (float)atol(end);
                if (m_actions[m_actionCount].end != m_actions[m_actionCount].start)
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
                        / (float)fabs(m_actions[m_actionCount].start - m_actions[m_actionCount].end);
                    ++m_actionCount;
                }
            }
            else
            {
                if (!log)
                    log = fopen(g_strBoardLog_2, g_strAt_2);
                if (log)
                    fprintf(log, g_strErrorActionFormat, g_actionDefs[i].name, filename);
            }
        }
    }
    m_actions = (BRD_ACTION_ENTRY *)realloc(m_actions, 20 * m_actionCount);
    if (log)
        fclose(log);
    return 0;
}

void CBoarding::LoadActions(char *name, CBOARDING_ACTOR *ac)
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
    catch (int e)
    {
        g_logObject->AppendTrace((void *)e);
        g_logObject->AppendTrace((void *)"CBoarding::LoadActions(char * name, CActorController * ac)");
        throw 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::LoadActions(char * name, CActorController * ac)");
        throw;
    }
}

byte CBoarding::LoadDecoration(PLAYER *RealPlayer, PLAYER *RivalPlayer, BRD_PREDEF_MANS_POSITION *pdef)
{
    try
    {
        CBOARDING_IDF idf;
        char *nationName = 0;
        char *bName = 0;
        char *endName = 0;
        if (RealPlayer->m_profile.m_location.m_type == 8)
        {
            switch (RivalPlayer->m_profile.m_nation)
            {
                case 0:
                    nationName = g_strEngland;
                    bName = g_strFortBeginEnglishActionRecordKey;
                    endName = g_strFortEndEnglishActionRecordKey;
                    break;
                case 1:
                    nationName = g_strPirate;
                    bName = g_strFortBeginPirateActionRecordKey;
                    endName = g_strFortEndPirateActionRecordKey;
                    break;
                case 2:
                    nationName = g_strFrance;
                    bName = g_strFortBeginFrenchActionRecordKey;
                    endName = g_strFortEndFrenchActionRecordKey;
                    break;
                case 3:
                    nationName = g_strSpain;
                    bName = g_strFortBeginSpanishActionRecordKey;
                    endName = g_strFortEndSpanishActionRecordKey;
                    break;
                default:
                    nationName = g_strError;
                    break;
            }
            if (idf.Open(g_strResourceWorldsFortBrdIdf))
            {
                int rec = idf.FindName(RealPlayer->m_profile.m_location.m_name);
                if (rec < 0)
                    rec = idf.FindName(g_strToAll);
                nationName = (char *)idf.FindField(rec, nationName);
                if (nationName && *(const dword *)nationName == 0x656e6f6eUL)
                    nationName = 0;
                idf.Close();
            }
        }
        else
        {
            switch (RivalPlayer->m_profile.m_nation)
            {
                case 0:
                    bName = g_strBeginEnglishActionRecordKey;
                    endName = g_strEndEnglishActionRecordKey;
                    break;
                case 1:
                    bName = g_strBeginPirateActionRecordKey;
                    endName = g_strEndPirateActionRecordKey;
                    break;
                case 2:
                    bName = g_strBeginFrenchActionRecordKey;
                    endName = g_strEndFrenchActionRecordKey;
                    break;
                case 3:
                    bName = g_strBeginSpanishActionRecordKey;
                    endName = g_strEndSpanishActionRecordKey;
                    break;
                default:
                    break;
            }
        }

        m_fort = (nationName != 0);
        if (!m_fort)
            nationName = g_strKayutaCff;

        m_modelId = (int)m_api->CreateEntityDefault(g_strModel, 0, 0);
        if (m_modelId < 0)
        {
            return 0;
        }

        BRD_ENTITY *entityPtr = (BRD_ENTITY *)m_api->GetEntity(m_modelId);
        if (entityPtr)
            entityPtr->m_posY = entityPtr->m_posY - 0.00100000005f;

        if ((int)(VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x1A, m_modelId, m_id, g_strLs, 0, strlen(nationName) + 1,
                                               nationName)
            < 0)
        {
            m_api->DeleteEntity(m_modelId);
            return 0;
        }

        pdef->m_leftPos[0] = 0.0f;
        pdef->m_leftPos[1] = 0.0f;
        pdef->m_leftPos[2] = 0.349999994f;
        pdef->m_leftRot[0] = 0.0f;
        pdef->m_leftRot[1] = 3.141592f;
        pdef->m_leftRot[2] = 0.0f;
        pdef->m_rightPos[0] = 0.0f;
        pdef->m_rightPos[1] = 0.0f;
        pdef->m_rightPos[2] = -0.349999994f;
        pdef->m_rightRot[0] = 0.0f;
        pdef->m_rightRot[1] = 0.0f;
        pdef->m_rightRot[2] = 0.0f;

        m_api->MoveEntityToEdge(m_id, 1);

        if (idf.Open(g_strResourceWorldsBrdMovesIdf))
        {
            int rec = idf.FindName(bName);
            const char *field = idf.FindField(rec, g_strClass);
            if (field && *(const dword *)field != 0x656e6f6eUL)
                strcpy(m_movieAction, field);
            rec = idf.FindName(endName);
            field = idf.FindField(rec, g_strClass_2);
            if (field && *(const dword *)field != 0x656e6f6eUL)
                strcpy(m_endAction, field);
        }
        return 1;
    }
    catch (int e)
    {
        g_logObject->AppendTrace((void *)e);
        g_logObject->AppendTrace((
            void
                *)"CBoarding::LoadDecoration(PLAYER * RealPlayer, PLAYER * RivalPlayer, BRD_PREDEF_MANS_POSITION * pdef)");
        throw 0;
        return 0;
    }
    catch (...)
    {
        g_logObject->AppendTrace((
            void
                *)"CBoarding::LoadDecoration(PLAYER * RealPlayer, PLAYER * RivalPlayer, BRD_PREDEF_MANS_POSITION * pdef)");
        throw;
        return 0;
    }
}

int CBoarding::LoadMan(PLAYER *player, char *name)
{
    try
    {
        int model = (int)m_api->CreateEntityDefault(g_strModelMan, 0, 0);
        if (model < 0)
            return -1;

        CBOARDING_IDF manFile;
        if (!manFile.Open(g_strResourceWorldsCharactersBrdMansIdf))
            return -1;

        const char *field;
        int index;
        int nameLen;

        if (player->m_profile.m_model[0])
        {
            strcpy(name, player->m_profile.m_model);
            nameLen = (int)strlen(name);
            if (nameLen > 5)
            {
                name[nameLen - 4] = 0;
                if (name[nameLen - 5] >= '1' && name[nameLen - 5] <= '9')
                    name[nameLen - 5] = 0;

                index = manFile.FindName(g_strEnglishRecordKey);
                field = manFile.FindField(index, g_strEnglishModelField);
                if (field && !_strcmpi(field, name))
                {
                    strcpy(name, player->m_profile.m_model);
                    goto send;
                }

                index = manFile.FindName(g_strFrenchRecordKey);
                field = manFile.FindField(index, g_strFrenchModelField);
                if (field && !_strcmpi(field, name))
                {
                    strcpy(name, player->m_profile.m_model);
                    goto send;
                }

                index = manFile.FindName(g_strSpanishRecordKey);
                field = manFile.FindField(index, g_strSpanishModelField);
                if (field && !_strcmpi(field, name))
                {
                    strcpy(name, player->m_profile.m_model);
                    goto send;
                }

                index = manFile.FindName(g_strPirateRecordKey);
                field = manFile.FindField(index, g_strPirateModelField);
                if (field && !_strcmpi(field, name))
                {
                    strcpy(name, player->m_profile.m_model);
                    goto send;
                }

                index = manFile.FindName(g_strOtherRecordKey);
                for (field = manFile.FindField(index, g_strOtherModelField); field;
                     field = manFile.NextField(index, g_strOtherModelNextField))
                {
                    if (!_strcmpi(field, name))
                    {
                        strcpy(name, player->m_profile.m_model);
                        goto send;
                    }
                }
            }
        }

        switch (player->m_profile.m_nation)
        {
            case 0:
                index = manFile.FindName(g_strEnglishFallbackRecordKey);
                break;
            case 1:
                index = manFile.FindName(g_strPirateFallbackRecordKey);
                break;
            case 2:
                index = manFile.FindName(g_strFrenchFallbackRecordKey);
                break;
            case 3:
                index = manFile.FindName(g_strSpanishFallbackRecordKey);
                break;
            default:
                return -1;
        }

        field = manFile.FindField(index, g_strModelTemplate);
        if (!field)
            return -1;
        strcpy(name, field);
        field = manFile.FindField(index, g_strModels);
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

send:
        if ((int)(VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x1A, model, m_id, g_strLsModel, 0, strlen(name) + 1, name) < 0)
        {
            m_api->DeleteEntity(model);
            return -1;
        }
        return model;
    }
    catch (int e)
    {
        g_logObject->AppendTrace((void *)e);
        g_logObject->AppendTrace((void *)"CBoarding::LoadMan(PLAYER * player, char * name)");
        throw 0;
        return -1;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::LoadMan(PLAYER * player, char * name)");
        throw;
    }
}

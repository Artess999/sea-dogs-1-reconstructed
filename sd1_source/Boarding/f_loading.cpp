#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Boarding.h"

void CBOARDING_ACTOR::LoadActionFile(const char *name)
{
    char filename[MAX_PATH];
    strcpy(filename, "resource\\worlds\\characters\\");
    strcat(filename, name);
    strcat(filename, "_b.idf");

    CBOARDING_IDF idf;
    FILE *log = 0;
    if (idf.Open(filename) || idf.Open(g_strResourceWorldsCharactersBrdAnimIdf))
    {
        if (g_actionDefs[0].name)
        {
            int cap = 0;
            int bytes = 0;
            for (int i = 0; g_actionDefs[i].name; ++i)
            {
                BRD_ACTION_DEF *def = &g_actionDefs[i];
                int rec = idf.FindName(def->name);
                if (rec == -1)
                {
                    if (!log)
                        log = fopen(g_strBoardLog, g_strAt);
                    if (log)
                        fprintf(log, g_strNotFoundActionFormat, def->name, filename);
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
                    BRD_ACTION_ENTRY *entry = &m_actions[m_actionCount];
                    entry->id = def->id;
                    entry->start = (float)atol(start);
                    entry->end = (float)atol(end);
                    if (entry->end != entry->start)
                    {
                        entry->speed = 0.0f;
                        entry->power = 0.0f;
                        if (speed)
                            entry->speed = (float)atol(speed);
                        if (power)
                            entry->power = def->power * 0.0130000003f;
                        if (entry->speed == 0.0f)
                            entry->speed = 16.0f;

                        if (entry->id >= 101 && entry->id <= 108)
                        {
                            if (m_minAttackPower <= 0.0f)
                                m_minAttackPower = entry->power;
                            else if (m_minAttackPower > entry->power)
                                m_minAttackPower = entry->power;
                            if (m_maxAttackPower <= 0.0f)
                                m_maxAttackPower = entry->power;
                            else if (m_maxAttackPower < entry->power)
                                m_maxAttackPower = entry->power;
                        }
                        if (entry->id >= 109 && entry->id <= 112)
                        {
                            if (m_minBlockPower <= 0.0f)
                                m_minBlockPower = entry->power;
                            else if (m_minBlockPower > entry->power)
                                m_minBlockPower = entry->power;
                            if (m_maxBlockPower <= 0.0f)
                                m_maxBlockPower = entry->power;
                            else if (m_maxBlockPower < entry->power)
                                m_maxBlockPower = entry->power;
                        }
                        entry->power = entry->power / (float)fabs(entry->start - entry->end);
                        ++m_actionCount;
                    }
                }
                else
                {
                    if (!log)
                        log = fopen(g_strBoardLog_2, g_strAt_2);
                    if (log)
                        fprintf(log, g_strErrorActionFormat, def->name, filename);
                }
            }
        }
        m_actions = (BRD_ACTION_ENTRY *)realloc(m_actions, 20 * m_actionCount);
        if (log)
            fclose(log);
    }
}

void CBoarding::LoadActions(char *name, CBOARDING_ACTOR *actor)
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
        actor->LoadActionFile(&baseName[index]);
    }
    catch (int e)
    {
        g_logObject->AppendTrace(&e);
        g_logObject->AppendTrace((void *)"CBoarding::LoadActions(char * name, CActorController * ac)");
        throw;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::LoadActions(char * name, CActorController * ac)");
        throw;
    }
}

byte CBoarding::LoadDecoration(PLAYER *real, PLAYER *rival, BRD_PREDEF_MANS_POSITION *out)
{
    try
    {
        CBOARDING_IDF idf;
        char *nationName = 0;
        char *bName = 0;
        char *eName = 0;
        if (real->m_profile.m_location.m_type == 8)
        {
            switch (rival->m_profile.m_nation)
            {
                case 0:
                    nationName = g_strEngland;
                    bName = g_strFortBeginEnglishActionRecordKey;
                    eName = g_strFortEndEnglishActionRecordKey;
                    break;
                case 1:
                    nationName = g_strPirate;
                    bName = g_strFortBeginPirateActionRecordKey;
                    eName = g_strFortEndPirateActionRecordKey;
                    break;
                case 2:
                    nationName = g_strFrance;
                    bName = g_strFortBeginFrenchActionRecordKey;
                    eName = g_strFortEndFrenchActionRecordKey;
                    break;
                case 3:
                    nationName = g_strSpain;
                    bName = g_strFortBeginSpanishActionRecordKey;
                    eName = g_strFortEndSpanishActionRecordKey;
                    break;
                default:
                    nationName = g_strError;
                    break;
            }
            if (idf.Open(g_strResourceWorldsFortBrdIdf))
            {
                int rec = idf.FindName(real->m_profile.m_location.m_name);
                if (rec < 0)
                    rec = idf.FindName(g_strToAll);
                const char *fieldValue = idf.FindField(rec, nationName);
                nationName = (char *)fieldValue;
                if (fieldValue && memcmp(fieldValue, "none", 4) == 0)
                    nationName = 0;
            }
            idf.Close();
        }
        else
        {
            switch (rival->m_profile.m_nation)
            {
                case 0:
                    bName = g_strBeginEnglishActionRecordKey;
                    eName = g_strEndEnglishActionRecordKey;
                    break;
                case 1:
                    bName = g_strBeginPirateActionRecordKey;
                    eName = g_strEndPirateActionRecordKey;
                    break;
                case 2:
                    bName = g_strBeginFrenchActionRecordKey;
                    eName = g_strEndFrenchActionRecordKey;
                    break;
                case 3:
                    bName = g_strBeginSpanishActionRecordKey;
                    eName = g_strEndSpanishActionRecordKey;
                    break;
                default:
                    break;
            }
        }

        m_fort = (nationName != 0);
        if (!nationName)
            nationName = g_strKayutaCff;

        m_modelId = (int)m_api->CreateEntityDefault(g_strModel, 0, 0);
        if (m_modelId < 0)
        {
            return 0;
        }

        BRD_ENTITY *ent = (BRD_ENTITY *)m_api->GetEntity(m_modelId);
        if (ent)
            ent->m_posY = ent->m_posY - 0.00100000005f;

        int result = (int)(VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x1A, m_modelId, m_id, g_strLs, 0,
                                                        strlen(nationName) + 1, nationName);
        if (result < 0)
        {
            m_api->DeleteEntity(m_modelId);
            return 0;
        }

        out->m_leftPos[0] = 0.0f;
        out->m_leftPos[1] = 0.0f;
        out->m_leftPos[2] = 0.349999994f;
        out->m_leftRot[0] = 0.0f;
        out->m_leftRot[1] = 3.1415925f;
        out->m_leftRot[2] = 0.0f;
        out->m_rightPos[0] = 0.0f;
        out->m_rightPos[1] = 0.0f;
        out->m_rightPos[2] = -0.349999994f;
        out->m_rightRot[0] = 0.0f;
        out->m_rightRot[1] = 0.0f;
        out->m_rightRot[2] = 0.0f;

        m_api->MoveEntityToEdge(m_id, 1);

        if (idf.Open(g_strResourceWorldsBrdMovesIdf))
        {
            int rec = idf.FindName(bName);
            const char *fieldValue = idf.FindField(rec, g_strClass);
            if (fieldValue && memcmp(fieldValue, "none", 4) != 0)
                strcpy(m_movieAction, fieldValue);
            rec = idf.FindName(eName);
            fieldValue = idf.FindField(rec, g_strClass_2);
            if (fieldValue && memcmp(fieldValue, "none", 4) != 0)
                strcpy(m_endAction, fieldValue);
        }
        return 1;
    }
    catch (int e)
    {
        g_logObject->AppendTrace(&e);
        g_logObject->AppendTrace((
            void
                *)"CBoarding::LoadDecoration(PLAYER * RealPlayer, PLAYER * RivalPlayer, BRD_PREDEF_MANS_POSITION * pdef)");
        throw;
    }
    catch (...)
    {
        g_logObject->AppendTrace((
            void
                *)"CBoarding::LoadDecoration(PLAYER * RealPlayer, PLAYER * RivalPlayer, BRD_PREDEF_MANS_POSITION * pdef)");
        throw;
    }
}

int CBoarding::LoadMan(PLAYER *player, char *outName)
{
    try
    {
        int modelId = (int)m_api->CreateEntityDefault(g_strModelMan, 0, 0);
        if (modelId < 0)
            return -1;

        CBOARDING_IDF idf;
        if (!idf.Open(g_strResourceWorldsCharactersBrdMansIdf))
            return -1;

        bool useOriginal = false;
        if (player->m_profile.m_model[0])
        {
            strcpy(outName, player->m_profile.m_model);
            int nameLength = (int)strlen(outName);
            if (nameLength > 5)
            {
                outName[nameLength - 4] = 0;
                char *digitChar = &outName[nameLength - 5];
                if (*digitChar >= '1' && *digitChar <= '9')
                    *digitChar = 0;

                int record = idf.FindName(g_strEnglishRecordKey);
                const char *modelName = idf.FindField(record, g_strEnglishModelField);
                if (modelName && !_strcmpi(modelName, outName))
                    useOriginal = true;
                if (!useOriginal)
                {
                    record = idf.FindName(g_strFrenchRecordKey);
                    modelName = idf.FindField(record, g_strFrenchModelField);
                    if (modelName && !_strcmpi(modelName, outName))
                        useOriginal = true;
                }
                if (!useOriginal)
                {
                    record = idf.FindName(g_strSpanishRecordKey);
                    modelName = idf.FindField(record, g_strSpanishModelField);
                    if (modelName && !_strcmpi(modelName, outName))
                        useOriginal = true;
                }
                if (!useOriginal)
                {
                    record = idf.FindName(g_strPirateRecordKey);
                    modelName = idf.FindField(record, g_strPirateModelField);
                    if (modelName && !_strcmpi(modelName, outName))
                        useOriginal = true;
                }
                if (!useOriginal)
                {
                    record = idf.FindName(g_strOtherRecordKey);
                    for (modelName = idf.FindField(record, g_strOtherModelField); modelName;
                         modelName = idf.NextField(record, g_strOtherModelNextField))
                    {
                        if (!_strcmpi(modelName, outName))
                        {
                            useOriginal = true;
                            break;
                        }
                    }
                }
            }
        }

        if (useOriginal)
        {
            strcpy(outName, player->m_profile.m_model);
        }
        else
        {
            int record;
            switch (player->m_profile.m_nation)
            {
                case 0:
                    record = idf.FindName(g_strEnglishFallbackRecordKey);
                    break;
                case 1:
                    record = idf.FindName(g_strPirateFallbackRecordKey);
                    break;
                case 2:
                    record = idf.FindName(g_strFrenchFallbackRecordKey);
                    break;
                case 3:
                    record = idf.FindName(g_strSpanishFallbackRecordKey);
                    break;
                default:
                    return -1;
            }

            const char *modelTemplate = idf.FindField(record, g_strModelTemplate);
            if (!modelTemplate)
                return -1;
            strcpy(outName, modelTemplate);
            const char *modelCountField = idf.FindField(record, g_strModels);
            if (modelCountField)
            {
                int modelCount = atol(modelCountField);
                if (modelCount >= 0 && modelCount != 0)
                {
                    int modelVariant = rand() % modelCount;
                    if (modelVariant != 0)
                        sprintf(outName + strlen(outName), "%i", modelVariant);
                }
            }
            strcat(outName, ".cff");
        }

        if ((int)(VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x1A, modelId, m_id, g_strLsModel, 0, strlen(outName) + 1,
                                               outName)
            < 0)
        {
            m_api->DeleteEntity(modelId);
            return -1;
        }
        return modelId;
    }
    catch (int e)
    {
        g_logObject->AppendTrace(&e);
        g_logObject->AppendTrace((void *)"CBoarding::LoadMan(PLAYER * player, char * name)");
        throw;
    }
    catch (...)
    {
        g_logObject->AppendTrace((void *)"CBoarding::LoadMan(PLAYER * player, char * name)");
        throw;
    }
}

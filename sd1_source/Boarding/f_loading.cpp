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
    if (idf.Open(filename) || idf.Open(aResourceWorlds_3))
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
                        log = fopen(aBoardLog, aAt);
                    if (log)
                        fprintf(log, aNotFoundAction, def->name, filename);
                }

                const char *start = idf.FindField(rec, aStartAction);
                const char *end = idf.FindField(rec, aEndAction);
                const char *speed = idf.FindField(rec, aSpeed);
                const char *power = idf.FindField(rec, aPower);
                if (start && end)
                {
                    if (m_18 >= cap)
                    {
                        cap += 16;
                        bytes += 320;
                        m_14 = (BRD_ACTION_ENTRY *)realloc(m_14, bytes);
                    }
                    BRD_ACTION_ENTRY *entry = &m_14[m_18];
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
                            if (m_60 <= 0.0f)
                                m_60 = entry->power;
                            else if (m_60 > entry->power)
                                m_60 = entry->power;
                            if (m_64 <= 0.0f)
                                m_64 = entry->power;
                            else if (m_64 < entry->power)
                                m_64 = entry->power;
                        }
                        if (entry->id >= 109 && entry->id <= 112)
                        {
                            if (m_68 <= 0.0f)
                                m_68 = entry->power;
                            else if (m_68 > entry->power)
                                m_68 = entry->power;
                            if (m_6C <= 0.0f)
                                m_6C = entry->power;
                            else if (m_6C < entry->power)
                                m_6C = entry->power;
                        }
                        entry->power = entry->power / (float)fabs(entry->start - entry->end);
                        ++m_18;
                    }
                }
                else
                {
                    if (!log)
                        log = fopen(aBoardLog_0, aAt_0);
                    if (log)
                        fprintf(log, aErrorActionSFi, def->name, filename);
                }
            }
        }
        m_14 = (BRD_ACTION_ENTRY *)realloc(m_14, 20 * m_18);
        if (log)
            fclose(log);
    }
}

void CBoarding::LoadActions(char *name, CBOARDING_ACTOR *actor)
{
    try
    {
        char buf[MAX_PATH];
        strcpy(buf, name);
        int i = (int)strlen(buf) - 1;
        for (; i > 0; --i)
        {
            if (buf[i] == '.')
                buf[i] = 0;
            if (buf[i] == '\\')
            {
                ++i;
                break;
            }
        }
        actor->LoadActionFile(&buf[i]);
    }
    catch (int e)
    {
        g_logObject->v01(&e);
        g_logObject->v01((void *)"CBoarding::LoadActions(char * name, CActorController * ac)");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((void *)"CBoarding::LoadActions(char * name, CActorController * ac)");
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
            switch (rival->m_profile.m_nationIndex)
            {
                case 0:
                    nationName = aEngland;
                    bName = aBFengl;
                    eName = aEFengl;
                    break;
                case 1:
                    nationName = aPirate;
                    bName = aBFpirat;
                    eName = aEFpirat;
                    break;
                case 2:
                    nationName = aFrance;
                    bName = aBFfrance;
                    eName = aEFfrance;
                    break;
                case 3:
                    nationName = aSpain;
                    bName = aBFspain;
                    eName = aEFspain;
                    break;
                default:
                    nationName = aError;
                    break;
            }
            if (idf.Open(aResourceWorlds))
            {
                int rec = idf.FindName(real->m_profile.m_location.m_name);
                if (rec < 0)
                    rec = idf.FindName(aToAll);
                const char *s = idf.FindField(rec, nationName);
                nationName = (char *)s;
                if (s && memcmp(s, "none", 4) == 0)
                    nationName = 0;
            }
            idf.Close();
        }
        else
        {
            switch (rival->m_profile.m_nationIndex)
            {
                case 0:
                    bName = aBEngl;
                    eName = aEEngl;
                    break;
                case 1:
                    bName = aBPirat;
                    eName = aEPirat;
                    break;
                case 2:
                    bName = aBFrance;
                    eName = aEFrance;
                    break;
                case 3:
                    bName = aBSpain;
                    eName = aESpain;
                    break;
                default:
                    break;
            }
        }

        m_fort = (nationName != 0);
        if (!nationName)
            nationName = aKayutaCff;

        m_modelId = (int)m_api->v35(aModel, 0, 0);
        if (m_modelId < 0)
        {
            return 0;
        }

        BRD_ENTITY *ent = (BRD_ENTITY *)m_api->v40(m_modelId);
        if (ent)
            ent->m_144 = ent->m_144 - 0.00100000005f;

        int ev = (int)(VAPI_EVENT_OF(m_api))(m_api, 0x1A, m_modelId, m_id, aLs, 0, strlen(nationName) + 1, nationName);
        if (ev < 0)
        {
            m_api->v37(m_modelId);
            return 0;
        }

        out->m_left1[0] = 0.0f;
        out->m_left1[1] = 0.0f;
        out->m_left1[2] = 0.349999994f;
        out->m_left2[0] = 0.0f;
        out->m_left2[1] = 3.1415925f;
        out->m_left2[2] = 0.0f;
        out->m_right1[0] = 0.0f;
        out->m_right1[1] = 0.0f;
        out->m_right1[2] = -0.349999994f;
        out->m_right2[0] = 0.0f;
        out->m_right2[1] = 0.0f;
        out->m_right2[2] = 0.0f;

        m_api->v44(m_id, 1);

        if (idf.Open(aResourceWorlds_0))
        {
            int rec = idf.FindName(bName);
            const char *s = idf.FindField(rec, aClass);
            if (s && memcmp(s, "none", 4) != 0)
                strcpy(m_movieAction, s);
            rec = idf.FindName(eName);
            s = idf.FindField(rec, aClass_0);
            if (s && memcmp(s, "none", 4) != 0)
                strcpy(m_endAction, s);
        }
        return 1;
    }
    catch (int e)
    {
        g_logObject->v01(&e);
        g_logObject->v01((
            void
                *)"CBoarding::LoadDecoration(PLAYER * RealPlayer, PLAYER * RivalPlayer, BRD_PREDEF_MANS_POSITION * pdef)");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((
            void
                *)"CBoarding::LoadDecoration(PLAYER * RealPlayer, PLAYER * RivalPlayer, BRD_PREDEF_MANS_POSITION * pdef)");
        throw;
    }
}

int CBoarding::LoadMan(PLAYER *player, char *outName)
{
    try
    {
        int modelId = (int)m_api->v35(aModel_0, 0, 0);
        if (modelId < 0)
            return -1;

        CBOARDING_IDF idf;
        if (!idf.Open(aResourceWorlds_1))
            return -1;

        bool useOriginal = false;
        if (player->m_profile.m_model[0])
        {
            strcpy(outName, player->m_profile.m_model);
            int len = (int)strlen(outName);
            if (len > 5)
            {
                outName[len - 4] = 0;
                char *p = &outName[len - 5];
                if (*p >= '1' && *p <= '9')
                    *p = 0;

                int rec = idf.FindName(aEngl);
                const char *m = idf.FindField(rec, aModel_1);
                if (m && !_strcmpi(m, outName))
                    useOriginal = true;
                if (!useOriginal)
                {
                    rec = idf.FindName(aFrnc);
                    m = idf.FindField(rec, aModel_2);
                    if (m && !_strcmpi(m, outName))
                        useOriginal = true;
                }
                if (!useOriginal)
                {
                    rec = idf.FindName(aSpan);
                    m = idf.FindField(rec, aModel_3);
                    if (m && !_strcmpi(m, outName))
                        useOriginal = true;
                }
                if (!useOriginal)
                {
                    rec = idf.FindName(aPira);
                    m = idf.FindField(rec, aModel_4);
                    if (m && !_strcmpi(m, outName))
                        useOriginal = true;
                }
                if (!useOriginal)
                {
                    rec = idf.FindName(aOthe);
                    for (m = idf.FindField(rec, aModel_5); m; m = idf.NextField(rec, aModel_6))
                    {
                        if (!_strcmpi(m, outName))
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
            int rec;
            switch (player->m_profile.m_nationIndex)
            {
                case 0:
                    rec = idf.FindName(aEngl_0);
                    break;
                case 1:
                    rec = idf.FindName(aPira_0);
                    break;
                case 2:
                    rec = idf.FindName(aFrnc_0);
                    break;
                case 3:
                    rec = idf.FindName(aSpan_0);
                    break;
                default:
                    return -1;
            }

            const char *model = idf.FindField(rec, aModel_7);
            if (!model)
                return -1;
            strcpy(outName, model);
            const char *models = idf.FindField(rec, aModels);
            if (models)
            {
                int n = atol(models);
                if (n >= 0 && n != 0)
                {
                    int r = rand() % n;
                    if (r != 0)
                        sprintf(outName + strlen(outName), "%i", r);
                }
            }
            strcat(outName, ".cff");
        }

        if ((int)(VAPI_EVENT_OF(m_api))(m_api, 0x1A, modelId, m_id, aLs_1, 0, strlen(outName) + 1, outName) < 0)
        {
            m_api->v37(modelId);
            return -1;
        }
        return modelId;
    }
    catch (int e)
    {
        g_logObject->v01(&e);
        g_logObject->v01((void *)"CBoarding::LoadMan(PLAYER * player, char * name)");
        throw;
    }
    catch (...)
    {
        g_logObject->v01((void *)"CBoarding::LoadMan(PLAYER * player, char * name)");
        throw;
    }
}

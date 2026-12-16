#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "drunkard.h"

static char g_animTypes[] = "RESOURCE\\WORLDS\\anim_types.idf";
static char g_nameRecord[] = "name";
static char g_characters[] = "RESOURCE\\WORLDS\\CHARACTERS\\";
static char g_animFileField[] = "anim_file";
static char g_nameWhile[] = "name";
static char g_nameMatch[] = "name";
static char g_fmtString[] = "%s";
static char g_nameScan[] = "name";
static char g_fmtInt0[] = "%d";
static char g_startAction[] = "start_action";
static char g_fmtInt1[] = "%d";
static char g_endAction[] = "end_action";
static char g_fmtInt2[] = "%d";
static char g_class[] = "class";
static char g_loadError[] = "error load druncard prior";
static char g_errorLoad[] = "error";

void DRUNKARD::LoadAnimSet(const char * filename)
{
    char names[45][45] =
    {
        "do_some1", "do_some2", "do_some3", "do_some4",
        "do_some5", "do_some6", "do_some7", "do_some8",
        "talk_2_some", "some_2_talk",
        "talk_1", "talk_2", "talk_3", "talk_4", "talk_5", "talk_6",
        "talk_7", "talk_8", "talk_9",
        "talk_10", "talk_11", "talk_12",
        "btl_on", "0"
    };
    char path[256];
    char selected[256];

    strcpy(path, filename);
    int len = strlen(path);
    if (path[len] != '\\')
    {
        do
        {
            --len;
        }
        while (len >= 0 && path[len] != '\\');
    }
    strcpy(selected, &path[len + 1]);
    strcpy(path, selected);

    if (m_file.Open(g_animTypes))
    {
        int record = 0;
        if (m_file.m_recordCount >= 0)
        {
            while (1)
            {
                const char * found = m_file.FindField(record, g_nameRecord);
                if (_strcmpi(found, path) == 0)
                {
                    strcpy(selected, g_characters);
                    strcat(selected, m_file.FindField(record, g_animFileField));
                    break;
                }
                ++record;
                if (record > m_file.m_recordCount)
                    break;
            }
        }

        m_file.Close();
        m_totalWeight = 0;
        strcpy(m_animFile, selected);
        if (m_file.Open(selected))
        {
            memset(m_anims, 0, sizeof(m_anims));
            int rec = 0;
            while (strlen(m_file.FindField(rec, g_nameWhile)) > 1)
            {
                int row = 0;
                const char * name = names[0];
                for (;;)
                {
                    if (strcmp(m_file.FindField(rec, g_nameMatch), name) == 0)
                    {
                        sscanf(m_file.FindField(rec, g_nameScan), g_fmtString,
                               m_anims[row].name);
                        sscanf(m_file.FindField(rec, g_startAction), g_fmtInt0,
                               &m_anims[row].start_action);
                        sscanf(m_file.FindField(rec, g_endAction), g_fmtInt1,
                               &m_anims[row].end_action);
                        sscanf(m_file.FindField(rec, g_class), g_fmtInt2,
                               &m_anims[row].priority);
                        break;
                    }
                    if (strcmp(name, "0") == 0)
                        break;
                    name += 45;
                    ++row;
                }

                ++rec;
            }

            m_file.Close();
            if (rec > 0)
            {
                for (int i = 0; i < rec; ++i)
                    m_totalWeight += m_anims[i].priority;
            }
            if (!m_totalWeight)
                MessageBoxA(NULL, g_errorLoad, g_loadError, 0);
        }
    }
}

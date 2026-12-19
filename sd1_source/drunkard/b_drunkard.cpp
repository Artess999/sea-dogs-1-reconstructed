#include <windows.h>
#include "game_data.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "drunkard.h"

static char g_worldFormat[] = "RESOURCE\\WORLDS\\%s";
static char g_model[] = "model";
static char g_btl1[] = "btl1";
static char g_btl2[] = "btl2";
static char g_mug1[] = "mug1";
static char g_mug2[] = "mug2";
static char g_errorUpdate[] = "error";
static char g_maxPrior[] = "max_prior=0";

extern char g_animTypes[];
extern char g_nameRecord[];
extern char g_characters[];
extern char g_animFileField[];
extern char g_nameWhile[];
extern char g_nameMatch[];
extern char g_zero[];
extern char g_fmtString[];
extern char g_nameScan[];
extern char g_fmtInt0[];
extern char g_startAction[];
extern char g_fmtInt1[];
extern char g_endAction[];
extern char g_fmtInt2[];
extern char g_class[];
extern char g_loadError[];
extern char g_errorLoad[];

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new DRUNKARD;
}

dword DRUNKARD::Init(void * api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (DRUNKARD_SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service)
        return 0;

    m_service2 = (DRUNKARD_SERVICE *)m_api->v59(m_api->v50(), 3);
    if (!m_service2)
        return 0;

    m_flags = 0x1B;
    unk_40 = 4;
    m_api->v29(m_screenSize);
    m_api->v62(1, m_04, 2);

    m_frame = m_anims[0].start_action;
    m_frameEnd = m_anims[0].end_action;

    m_accum = 0;
    m_22448 = 1;
    memset(m_queue, 0, sizeof(m_queue));
    m_slot = 0;
    unk_224E0 = (dword)-1;
    m_active = 0;
    m_mode = 0;

    srand(GetTickCount());
    return 1;
}

dword DRUNKARD::Execute(dword delta)
{
    (void)delta;
    return 1;
}

dword DRUNKARD::f5(dword a, dword b, dword c)
{
    (void)a;
    (void)b;
    (void)c;
    return 0;
}

dword DRUNKARD::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    DRUNKARD_MESSAGE_CURSOR cursor = { &message->reserved };

    switch (head.type)
    {
    case 0x7E9:
        {
            dword len = *cursor.words++;
            memcpy(m_modelName, cursor.bytes, len);
            cursor.bytes += len;

            sprintf(m_modelPath, g_worldFormat, m_modelName);
            LoadAnimSet(m_modelPath);

            m_modelHandle = m_api->v35(g_model, 2, 0);
            GAME_TARGET * target =
                (GAME_TARGET *)m_api->v40(m_modelHandle);
            m_target = target;

            if (target)
            {
                m_api->v08(target->m_010);
                m_animObject = m_api->v06(1, m_modelName);
                target->m_010 = m_animObject;
                target->flags |= 0x802;
                target->m_134 = m_service->v19(m_animObject,
                                               target->m_11C,
                                               target->m_110);
                target->m_128[0] = 0.0f;
                target->m_128[1] = 0.0f;
                target->m_128[2] = 0.0f;
                target->m_140 = 0.0f;
                target->m_144 = 0.0f;
                target->m_148 = 4.0f;
            }

            int count = m_service->v20(m_target->m_010);
            m_btl1Count = 0;
            m_btl2Count = 0;
            m_mug1Count = 0;
            m_mug2Count = 0;

            for (int i = 0; i < count; ++i)
            {
                DRUNKARD_FRAME * frame = (DRUNKARD_FRAME *)m_service->v21(
                    &m_22470, &m_22474, m_target->m_010, i);

                memcpy(m_modelName, frame->name, 4);
                m_currentFrame = frame;
                m_modelName[4] = 0;

                // Four-character frame tags plus the NUL copied into name[4].
                if (memcmp(m_modelName, g_btl1, 5) == 0)
                    m_btl1[m_btl1Count++] = m_currentFrame;
                if (memcmp(m_modelName, g_btl2, 5) == 0)
                    m_btl2[m_btl2Count++] = m_currentFrame;
                if (memcmp(m_modelName, g_mug1, 5) == 0)
                    m_mug1[m_mug1Count++] = m_currentFrame;
                if (memcmp(m_modelName, g_mug2, 5) == 0)
                    m_mug2[m_mug2Count++] = m_currentFrame;
            }

            m_2316C = m_animObject;
            m_service->v23(m_animObject, 0.0f);

            GAME_TARGET * t = m_target;
            dword value5;

            unk_23150 = *cursor.words++;
            m_23170.u = *cursor.words++;
            t->m_140 = m_23170.f;
            m_23170.u = *cursor.words++;
            t->m_144 = m_23170.f;
            m_23170.u = *cursor.words++;
            t->m_148 = m_23170.f;
            m_23170.u = *cursor.words++;
            value5 = *cursor.words;
            unk_2317C = value5;
            unk_7C = value5;
            m_values.f[0] = t->m_140;
            m_values.f[1] = t->m_144;
            m_values.f[2] = t->m_148;
            m_values.f[4] = t->m_150 = m_23170.f;

            m_queue[(m_slot + 1) % 15] = 1;
            m_frameEnd = 0;
            m_frame = 0;
            m_accum = 0;
            m_active = 1;
        }
        break;
    case 0x2380:
    case 0x238C:
        m_mode = 1;
        break;
    case 0x2381:
    case 0x2397:
        m_mode = 0;
        break;
    default:
        break;
    }
    return 1;
}

dword DRUNKARD::Realize(dword delta)
{
    if (!m_active)
        return 1;

    m_accum += delta;
    if (m_accum & 0xFFFFFFE0)
    {
        for (dword iteration = 0; iteration < (m_accum >> 5); ++iteration)
        {
            if (m_mode == 0)
            {
                dword cur = m_queue[m_slot];
                if (cur > 9 || cur == 8)
                {
                    m_queue[(m_slot + 1) % 15] = 9;
                }
                else
                {
                    m_totalWeight = 0;
                    for (int i = 0; i < 8; ++i)
                        m_totalWeight += m_anims[i].priority;

                    if (!m_totalWeight)
                        MessageBoxA(NULL, g_maxPrior, g_errorUpdate, 0);

                    srand(rand() * m_04 + GetTickCount() % m_04);
                    int r = rand() % m_totalWeight;
                    int idx = 0;
                    int acc = 0;
                    while (acc <= r)
                    {
                        acc += m_anims[idx].priority;
                        ++idx;
                    }
                    int chosen = idx - 1;
                    if (chosen == m_prevChoice)
                        chosen = (m_prevChoice + chosen) % 8;
                    if (chosen % 8 >= 0)
                        m_queue[(m_slot + 1) % 15] = chosen % 8;
                }
            }
            else
            {
                dword cur = m_queue[m_slot];
                if (cur < 8 || cur == 9)
                {
                    m_queue[(m_slot + 1) % 15] = 8;
                }
                else
                {
                    m_totalWeight = 0;
                    for (int i = 10; i < 22; ++i)
                        m_totalWeight += m_anims[i].priority;

                    srand(rand() * m_04 + GetTickCount() % m_04);
                    int r = rand() % m_totalWeight;
                    int idx = 10;
                    int acc = 0;
                    while (acc <= r)
                    {
                        acc += m_anims[idx].priority;
                        ++idx;
                    }
                    int chosen = idx - 1;
                    if (chosen == m_prevChoice)
                        chosen = (m_prevChoice + chosen) % 10 + 10;
                    int value = chosen % 10 + 10;
                    if (value >= 0)
                        m_queue[(m_slot + 1) % 15] = value;
                }
            }

            if (m_frame == m_frameEnd)
            {
                m_prevChoice = (int)m_queue[m_slot];
                m_queue[m_slot] = 1;
                m_slot = (m_slot + 1) % 15;
                int next = (int)m_queue[m_slot];
                m_frame = m_anims[next].start_action;
                m_frameEnd = m_anims[next].end_action;
            }

            dword frame = m_frame;
            if (frame < (dword)m_anims[22].end_action &&
                frame > (dword)m_anims[22].start_action)
            {
                int n = m_btl2Count;
                for (int i = 0; i < n; ++i)
                    m_btl2[i]->flags |= 2;
                n = m_btl1Count;
                for (int j = 0; j < n; ++j)
                    m_btl1[j]->flags &= ~2;
            }
            else
            {
                int n = m_btl1Count;
                for (int k = 0; k < n; ++k)
                    m_btl1[k]->flags |= 2;
                n = m_btl2Count;
                for (int l = 0; l < n; ++l)
                    m_btl2[l]->flags &= ~2;
            }

            if (frame < (dword)m_anims[8].start_action)
            {
                int n = m_mug1Count;
                for (int m = 0; m < n; ++m)
                    m_mug1[m]->flags |= 2;
                n = m_mug2Count;
                for (int o = 0; o < n; ++o)
                    m_mug2[o]->flags &= ~2;
            }
            else
            {
                int n = m_mug2Count;
                for (int p = 0; p < n; ++p)
                    m_mug2[p]->flags |= 2;
                n = m_mug1Count;
                for (int q = 0; q < n; ++q)
                    m_mug1[q]->flags &= ~2;
            }

            int anim = (int)m_queue[m_slot];
            float f = (float)frame;
            if (m_anims[anim].start_action < m_anims[anim].end_action)
                ++frame;
            else
                --frame;
            m_frame = frame;
            m_service->v23(m_2316C, f);
            m_target->m_E4 = 100.0f;
        }
    }

    if (m_accum / 30)
        m_accum = 0;

    return 1;
}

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
                    if (memcmp(name, g_zero, 2) == 0)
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

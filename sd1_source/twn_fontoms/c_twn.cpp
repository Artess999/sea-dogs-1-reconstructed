#include <windows.h>
#include "game_data.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "TWN_FONTOMS.h"
#include "message_cursor.h"
#include "math_constants.h"

extern const double g_dist2;
extern const float g_nearDist;
extern const float g_farDist;
extern const float g_oneF;
extern const double g_traceRadius;
extern const double g_halfD;
extern const float g_pi6F;
extern const float g_turnStep;
extern const float g_turnMul;
extern const float g_slowScale;
extern const float g_speedScale;

float __stdcall TwnDist(float startX, float startY, float endX, float endY)
{
    float dx = startX - endX;
    float dy = startY - endY;
    return (float)sqrt(dx * dx + dy * dy);
}

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new TWN_FONTOMS;
}

TWN_FONTOMS::TWN_FONTOMS()
{
    memset(m_actions, 0, sizeof(m_actions));
    m_target = 0;
}

TWN_FONTOMS::~TWN_FONTOMS()
{
}

BOOL TWN_FONTOMS::Init(void *api)
{
    m_api = (VAPI *)api;
    if (m_api)
    {
        m_meshService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
        if (m_meshService)
        {
            m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
            if (m_soundService)
            {
                m_flags = 0x1B;
                LoadActions("RESOURCE\\WORLDS\\CHARACTERS\\Chicken.idf");

                dword modelId = m_api->CreateEntityDefault("model", 2, 0);
                m_target = (GAME_ENTITY *)m_api->GetEntity(modelId);
                if (m_target)
                {
                    m_api->ReleaseGeometryRecord(m_target->m_handle);
                    m_animHandle = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, "CHARACTERS\\chicken.cff");
                    m_target->m_handle = m_animHandle;
                    m_target->m_flags |= 0x802;
                    m_target->m_radius =
                        m_meshService->GetBounds(m_target->m_handle, m_target->m_boundsB.v, m_target->m_boundsA.v);

                    m_timer = 0;
                    memset(m_target->unk_128.v, 0, sizeof(m_target->unk_128.v));
                    m_target->m_pos.x = 0.0f;
                    m_target->m_pos.y = 0.0f;
                    m_target->m_pos.z = 0.0f;

                    srand(GetTickCount());
                    m_timer = 8 * (25 * (rand() % 10));
                    m_frame = 0;
                    m_frameEnd = 0;
                    m_accum = 0;
                    m_active = 0;
                    m_direction = 1;
                    for (int queueIndex = 0; queueIndex < (int)(TWN_FONTOMS_QUEUE_CAPACITY); ++queueIndex)
                        m_queue[queueIndex] = 1;
                    m_slot = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}

long TWN_FONTOMS::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return (dword)pData;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);
    if (head.type == MSG_CHARACTER_CONFIGURE)
    {
        GAME_ENTITY *target = m_target;
        if (!target)
        {
            return 0;
        }
        m_contextId = cursor.PeekWord();
        cursor.SkipWords(1);
        m_flag = 1;
        TWN_WORD_FLOAT wordValue;
        wordValue.word = cursor.PeekWord();
        cursor.SkipWords(1);
        target->m_pos.x = wordValue.value;
        wordValue.word = cursor.PeekWord();
        cursor.SkipWords(1);
        target->m_pos.y = wordValue.value;
        wordValue.word = cursor.PeekWord();
        target->m_pos.z = wordValue.value;
        m_active = 1;
    }
    return 1;
}

long TWN_FONTOMS::ProcessMessage(dword, dword, dword)
{
    return 1;
}

int TWN_FONTOMS::CheckZombi()
{
    int found = 0;
    int right = 0;
    int left = 0;
    int nearby = 0;

    int id = (int)m_api->FindEntityByName("zombi", 0);
    while (id >= 0)
    {
        if (id != (int)m_id)
        {
            GAME_ENTITY *target = (GAME_ENTITY *)m_api->GetEntity((dword)id);
            if (target)
            {
                if (TwnDist(m_pos.x, m_pos.z, target->m_pos.x, target->m_pos.z) < g_farDist)
                {
                    nearby = 1;
                }
                if (TwnDist(m_pos.x, m_pos.z, target->m_pos.x, target->m_pos.z) < g_nearDist)
                {
                    float dx = target->m_pos.x - m_pos.x;
                    float dz = target->m_pos.z - m_pos.z;
                    const float &fwd = (float)(dx * sin(m_dir.y) + dz * cos(m_dir.y));
                    float side = (float)(dx * cos(m_dir.y) - dz * sin(m_dir.y));
                    if (fwd > g_zeroF)
                    {
                        if (fabs(side) < g_dist2)
                        {
                            found = 1;
                            m_targetId = id;
                        }
                        else
                        {
                            if (side < g_zeroF)
                            {
                                left = 1;
                            }
                            if (side > g_zeroF)
                            {
                                right = 1;
                            }
                        }
                    }
                }
            }
        }
        id = (int)m_api->SelectNextEntity();
    }
    return found + 2 * (left + 2 * (right + 2 * nearby));
}

int TWN_FONTOMS::CheckMan()
{
    int found = 0;
    int right = 0;
    int left = 0;
    int nearby = 0;

    int id = (int)m_api->FindEntityByName("man", 0);
    while (id >= 0)
    {
        if (id != (int)m_id)
        {
            GAME_ENTITY *target = (GAME_ENTITY *)m_api->GetEntity((dword)id);
            if (target)
            {
                if (TwnDist(m_pos.x, m_pos.z, target->m_pos.x, target->m_pos.z) < g_farDist)
                {
                    nearby = 1;
                }
                if (TwnDist(m_pos.x, m_pos.z, target->m_pos.x, target->m_pos.z) < g_nearDist)
                {
                    float dx = target->m_pos.x - m_pos.x;
                    float dz = target->m_pos.z - m_pos.z;
                    const float &fwd = (float)(dx * sin(m_dir.y) + dz * cos(m_dir.y));
                    float side = (float)(dx * cos(m_dir.y) - dz * sin(m_dir.y));
                    if (fwd > g_zeroF)
                    {
                        if (fabs(side) < g_dist2)
                        {
                            found = 1;
                            m_targetId = id;
                        }
                        else
                        {
                            if (side < g_zeroF)
                            {
                                left = 1;
                            }
                            if (side > g_zeroF)
                            {
                                right = 1;
                            }
                        }
                    }
                }
            }
        }
        id = (int)m_api->SelectNextEntity();
    }
    return found + 2 * (left + 2 * (right + 2 * nearby));
}

int TWN_FONTOMS::CheckTrace()
{
    dword context[2];
    context[1] = -1;
    context[0] = m_contextId;

    int plusResult = 0;
    int minusResult = 0;
    int forwardResult = 0;
    float outScalar;

    GAME_ENTITY *target = m_target;

    m_tracePoints[0].x = target->m_pos.x;
    m_tracePoints[0].y = 0.5f;
    m_tracePoints[0].z = target->m_pos.z;

    float plusAngle = target->m_dir.y;
    plusAngle += g_pi6F;
    m_tracePoints[3].x = (float)(sin(plusAngle) * g_halfD + target->m_pos.x);
    m_tracePoints[3].y = 0.5f;
    m_tracePoints[3].z = (float)(cos(plusAngle) * g_halfD + target->m_pos.z);

    float minusAngle = target->m_dir.y - g_pi6F;
    m_tracePoints[4].x = (float)(sin(minusAngle) * g_halfD + target->m_pos.x);
    m_tracePoints[4].y = 0.5f;
    m_tracePoints[4].z = (float)(cos(minusAngle) * g_halfD + target->m_pos.z);

    m_tracePoints[5].x = (float)(sin(target->m_dir.y) * g_traceRadius + target->m_pos.x);
    m_tracePoints[5].y = 0.5f;
    m_tracePoints[5].z = (float)(cos(target->m_dir.y) * g_traceRadius + target->m_pos.z);

    if (m_meshService->TraceModel((dword)&m_tracePoints[0], (dword)&m_tracePoints[3], (dword)&outScalar,
                                  (dword)&outScalar, (dword)&outScalar, (dword)m_traceOut, 1, (dword)context)
        <= g_oneF)
        plusResult = 1;

    if (m_meshService->TraceModel((dword)&m_tracePoints[0], (dword)&m_tracePoints[4], (dword)&outScalar,
                                  (dword)&outScalar, (dword)&outScalar, (dword)m_traceOut, 1, (dword)context)
        <= g_oneF)
        minusResult = 1;

    if (m_meshService->TraceModel((dword)&m_tracePoints[0], (dword)&m_tracePoints[5], (dword)&outScalar,
                                  (dword)&outScalar, (dword)&outScalar, (dword)m_traceOut, 1, (dword)context)
        <= g_oneF)
        forwardResult = 1;

    return forwardResult + 2 * (minusResult + 2 * plusResult);
}

void TWN_FONTOMS::UpdateDirection(dword)
{

    int zombiMask = CheckZombi();
    int manMask = CheckMan();
    int traceMask = CheckTrace();
    int mask = zombiMask | manMask | traceMask;
    if (!mask)
        m_direction = -m_direction;

    m_flag = 1;
    if ((mask & 1) > 0)
    {
        m_target->m_dir.y = (float)((float)m_direction * g_turnMul + m_target->m_dir.y);
        m_flag = 0;
        m_speed = 0.0f;
    }
    else
    {
        if (((mask & 2) > 0) && m_speed > g_zeroF)
        {
            float angle = m_target->m_dir.y;
            m_target->m_dir.y = angle + g_turnStep;
        }
        if (((mask & 4) > 0) && m_speed > g_zeroF)
            m_target->m_dir.y -= g_turnStep;
    }
}

long TWN_FONTOMS::Execute(dword delta)
{
    if (!m_active)
        return 1;

    CVECTOR oldPos;
    oldPos.x = m_pos.x;
    oldPos.y = m_pos.y;
    oldPos.z = m_pos.z;

    dword accum = m_accum + delta;
    m_timer += delta;
    m_accum = accum;

    for (dword step = 0; step < m_accum / 33; ++step)
    {
        m_speed = (float)m_actions[m_queue[(signed char)m_slot]].speed * g_speedScale;
        if (m_queue[(signed char)m_slot] == 10)
            m_speed = (float)m_actions[10].speed * g_slowScale;
        if (m_queue[(signed char)m_slot] == 11)
            m_speed = (float)(-m_actions[11].speed) * g_slowScale;
        if (m_queue[(signed char)m_slot] == 0)
            m_speed = 0.0f;

        UpdateDirection(0);

        if (m_flag != 0)
        {
            if (m_queue[(signed char)m_slot] != 1 && m_queue[(signed char)m_slot] > 1
                && m_queue[(signed char)m_slot] <= 3)
                SetQueue(3, -1, -1, -1);
            else
                SetQueue(2, -1, -1, -1);
        }

        if (m_flag == 0)
        {
            if (m_queue[(signed char)m_slot] >= 2 && m_queue[(signed char)m_slot] <= 3)
                SetQueue(4, -1, -1, -1);
            else
            {
                int nextAction = rand() % 3 + 24;
                SetQueue(nextAction, 1, -1, -1);
            }
        }

        if (m_frame == m_frameEnd)
        {
            m_queue[(signed char)m_slot] = 1;
            m_slot = (char)(m_slot + 1) % 15;
            m_frame = m_actions[m_queue[(signed char)m_slot]].start_action;
            m_frameEnd = m_actions[m_queue[(signed char)m_slot]].end_action;
        }

        if (m_speed > g_zeroF && m_timer > 6000)
        {
            int randomValue = rand();
            CVECTOR effectPos(oldPos.x, oldPos.y, oldPos.z);
            m_timer = 8 * (25 * (randomValue % 10));
            m_soundService->PlaySoundByName("chicken", (dword)&effectPos, 0);
        }

        m_activeAnim = m_animHandle;

        if (m_actions[m_queue[(signed char)m_slot]].start_action == m_actions[m_queue[(signed char)m_slot]].end_action)
            m_meshService->ComputeAnimation(m_activeAnim, (float)m_frame);

        if (m_actions[m_queue[(signed char)m_slot]].start_action < m_actions[m_queue[(signed char)m_slot]].end_action)
        {
            m_meshService->ComputeAnimation(m_activeAnim, (float)m_frame++);
        }
        if (m_actions[m_queue[(signed char)m_slot]].start_action > m_actions[m_queue[(signed char)m_slot]].end_action)
        {
            m_meshService->ComputeAnimation(m_activeAnim, (float)m_frame--);
        }

        m_target->m_pos.z = (float)(cos(m_target->m_dir.y) * m_speed) + m_target->m_pos.z;
        m_target->m_pos.x = (float)(sin(m_target->m_dir.y) * m_speed) + m_target->m_pos.x;

        m_pos.x = m_target->m_pos.x;
        m_pos.y = m_target->m_pos.y;
        m_pos.z = m_target->m_pos.z;
        m_dir.y = m_target->m_dir.y;
    }

    if (m_accum / 33)
        m_accum = 0;

    return 1;
}

void TWN_FONTOMS::SetQueue(int action1, int action2, int action3, int action4)
{
    if (action1 >= 0)
        m_queue[((signed char)m_slot + 1) % 15] = action1;
    if (action2 >= 0)
        m_queue[((signed char)m_slot + 2) % 15] = action2;
    if (action3 >= 0)
        m_queue[((signed char)m_slot + 3) % 15] = action3;
    if (action4 >= 0)
        m_queue[((signed char)m_slot + 4) % 15] = action4;
}

dword TWN_FONTOMS::f2(dword delta)
{
    return 1;
}

void TWN_FONTOMS::LoadActions(const char *filename)
{
    char names[TWN_FONTOMS_ACTIONS][35] = {"stand_atack",
                                           "stand_calm",
                                           "start_walk",
                                           "cyrcle_walk",
                                           "finish_walk",
                                           "stap_back_calm",
                                           "turn_right_calm",
                                           "turn_left_calm",
                                           "to_atack_pos",
                                           "to_stand_pos",
                                           "stap_forward_atack",
                                           "stap_back_atack",
                                           "turn_right_atack",
                                           "turn_left_atack",
                                           "hit_1",
                                           "hit_2",
                                           "hit_3",
                                           "hit_4",
                                           "block_1",
                                           "block_2",
                                           "block_3",
                                           "block_4",
                                           "death_1",
                                           "death_2",
                                           "do_some1",
                                           "do_some2",
                                           "do_some3",
                                           "hi_1",
                                           "hi_2",
                                           "talk_1",
                                           "talk_2",
                                           "talk_3",
                                           "talk_4",
                                           "0"};

    int record;
    IDF *file = &m_file;
    memset(m_actions, 0, sizeof(m_actions));
    if (file->Open(filename))
    {
        record = 0;
        while (1)
        {
            const char *nameField = file->FindField(record, "name");
            if (!nameField)
            {
                break;
            }
            if (strlen(nameField) == 1)
            {
                break;
            }

            int row = 0;
            bool matched = false;
            while (1)
            {
                if (strcmp(nameField, names[row]) == 0)
                {
                    matched = true;
                    break;
                }
                if (strcmp(names[row], "0") == 0)
                    break;
                ++row;
            }

            if (!matched)
            {
                ++record;
                continue;
            }
            _snprintf(m_actions[row].name, sizeof(m_actions[row].name), "%s", nameField);
            m_actions[row].name[TWN_ACTION_NAME_CAPACITY - 1] = 0;
            const char *startField = file->FindField(record, "start_action");
            if (startField)
            {
                sscanf(startField, "%d", &m_actions[row].start_action);
            }
            const char *endField = file->FindField(record, "end_action");
            if (endField)
            {
                sscanf(endField, "%d", &m_actions[row].end_action);
            }
            const char *speedField = file->FindField(record, "speed");
            if (speedField)
            {
                sscanf(speedField, "%d", &m_actions[row].speed);
            }
            ++record;
        }
        file->Close();
    }
}

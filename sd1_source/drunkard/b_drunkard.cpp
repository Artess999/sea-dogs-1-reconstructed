#include <windows.h>
#include "game_data.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "drunkard.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new DRUNKARD;
}

BOOL DRUNKARD::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    if (!m_service)
        return 0;

    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    if (!m_soundService)
        return 0;

    m_flags = 0x1B;
    m_categoryFlags = 4;
    m_api->GetScreenSize(m_screenSize);
    m_api->SetWatcher(1, m_id, 2);

    m_frame = m_anims[0].start_action;
    m_frameEnd = m_anims[0].end_action;

    m_accum = 0;
    unk_22448 = 1;
    for (int queueIndex = 0; queueIndex < (int)(DRUNKARD_QUEUE_CAPACITY); ++queueIndex)
        m_queue[queueIndex] = 0;
    m_slot = 0;
    unk_224E0 = -1;
    m_active = 0;
    m_mode = 0;

    srand(GetTickCount());
    return 1;
}

dword DRUNKARD::f2(dword delta)
{
    return 1;
}

long DRUNKARD::ProcessMessage(dword, dword, dword)
{
    return 0;
}

long DRUNKARD::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    MESSAGE_PAYLOAD_CURSOR cursor;
    cursor.SetPosition(&((MESSAGE_CURSOR *)pData)->payload.word.firstWord);

    switch ((int)head.type)
    {
        case MSG_CHARACTER_CONFIGURE:
        {
            dword nameLength = cursor.PeekWord(0);
            cursor.SkipWords(1);
            memcpy(m_modelName, cursor.PeekBytes(), nameLength);
            cursor.SkipBytes(nameLength);

            sprintf(m_modelPath, "RESOURCE\\WORLDS\\%s", m_modelName);
            LoadAnimSet(m_modelPath);

            m_modelHandle = m_api->CreateEntityDefault("model", 2, 0);
            m_target = (GAME_ENTITY *)m_api->GetEntity(m_modelHandle);

            if (m_target)
            {
                m_api->ReleaseGeometryRecord(m_target->m_handle);
                m_animObject = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, m_modelName);
                m_target->m_handle = m_animObject;
                m_target->m_flags |= 0x802;
                m_target->m_radius =
                    m_service->GetBounds(m_target->m_handle, m_target->m_boundsB.v, m_target->m_boundsA.v);
                memset(m_target->unk_128.v, 0, sizeof(m_target->unk_128.v));
                m_target->m_pos.x = 0.0f;
                m_target->m_pos.y = 0.0f;
                m_target->m_pos.z = 4.0f;
            }

            if (!m_target)
            {
                break;
            }
            int frameCount = (int)m_service->GetFrameCount(m_target->m_handle);
            m_btl1Count = 0;
            m_btl2Count = 0;
            m_mug1Count = 0;
            m_mug2Count = 0;

            for (int frameIndex = 0; frameIndex < frameCount; ++frameIndex)
            {
                GeometryGroup *group = (GeometryGroup *)m_service->GetTrack(
                    (dword)&m_vertexData, (dword)&m_triangleData, m_target->m_handle, (dword)frameIndex);

                memcpy(m_modelName, group->m_name, sizeof(group->m_name));
                m_currentGroup = group;
                m_modelName[4] = 0;

                if (strcmp(m_modelName, "btl1") == 0)
                    m_btl1[m_btl1Count++] = m_currentGroup;
                if (strcmp(m_modelName, "btl2") == 0)
                    m_btl2[m_btl2Count++] = m_currentGroup;
                if (strcmp(m_modelName, "mug1") == 0)
                    m_mug1[m_mug1Count++] = m_currentGroup;
                if (strcmp(m_modelName, "mug2") == 0)
                    m_mug2[m_mug2Count++] = m_currentGroup;
            }

            m_animHandle = m_animObject;
            m_service->ComputeAnimation(m_animObject, 0.0f);

            m_collisionTargetId = cursor.PeekWord();
            cursor.SkipWords(1);
            m_wordFloat.dwordValue = cursor.PeekWord();
            cursor.SkipWords(1);
            m_target->m_pos.x = m_wordFloat.floatValue;
            m_wordFloat.dwordValue = cursor.PeekWord();
            cursor.SkipWords(1);
            m_target->m_pos.y = m_wordFloat.floatValue;
            m_wordFloat.dwordValue = cursor.PeekWord();
            cursor.SkipWords(1);
            m_target->m_pos.z = m_wordFloat.floatValue;
            m_wordFloat.dwordValue = cursor.PeekWord();
            m_scriptMode = cursor.PeekWord(1);
            unk_7C = cursor.PeekWord(1);
            m_value[4] = m_target->m_dir.y = m_wordFloat.floatValue;
            m_value[0] = m_target->m_pos.x;
            m_value[1] = m_target->m_pos.y;
            m_value[2] = m_target->m_pos.z;

            m_queue[(m_slot + 1) % 15] = 1;
            m_frameEnd = 0;
            m_frame = 0;
            m_accum = 0;
            m_active = 1;
        }
        break;
        case MSG_DRUNKARD_START_TALK:
            m_mode = 1;
            break;
        case MSG_CHARACTER_START_TALK:
            m_mode = 1;
            break;
        case MSG_DRUNKARD_IDLE:
            m_mode = 0;
            break;
        case MSG_CHARACTER_STOP_TALK:
            m_mode = 0;
            break;
        default:
            break;
    }
    return 1;
}

long DRUNKARD::Execute(dword delta)
{
    if (!m_active)
        return 1;

    m_accum += delta;
    for (dword iteration = 0; iteration < (m_accum >> 5); ++iteration)
    {
        if (m_mode == 0)
        {
            dword currentAction = m_queue[m_slot];
            if (currentAction > 9 || currentAction == 8)
            {
                m_queue[(m_slot + 1) % 15] = 9;
            }
            else
            {
                m_totalWeight = 0;
                for (int weightIndex = 0; weightIndex < 8; ++weightIndex)
                    m_totalWeight += m_anims[weightIndex].priority;

                if (!m_totalWeight)
                    MessageBoxA(NULL, "max_prior=0", "error", 0);

                srand(rand() * m_id + GetTickCount() % m_id);
                int roll = rand() % m_totalWeight;
                int animIndex = 0;
                int weightSum = 0;
                while (weightSum <= roll)
                {
                    weightSum += m_anims[animIndex].priority;
                    ++animIndex;
                }
                int chosenAnim = animIndex - 1;
                if (chosenAnim == m_prevChoice)
                    chosenAnim = (m_prevChoice + chosenAnim) % 8;
                if (chosenAnim % 8 >= 0)
                    m_queue[(m_slot + 1) % 15] = chosenAnim % 8;
            }
        }
        if (m_mode != 0)
        {
            dword currentAction = m_queue[m_slot];
            if (currentAction < 8 || currentAction == 9)
            {
                m_queue[(m_slot + 1) % 15] = 8;
            }
            else
            {
                m_totalWeight = 0;
                for (int weightIndex = 10; weightIndex < 22; ++weightIndex)
                    m_totalWeight += m_anims[weightIndex].priority;

                srand(rand() * m_id + GetTickCount() % m_id);
                int roll = rand() % m_totalWeight;
                int animIndex = 10;
                int weightSum = 0;
                while (weightSum <= roll)
                {
                    weightSum += m_anims[animIndex].priority;
                    ++animIndex;
                }
                int chosenAnim = animIndex - 1;
                if (chosenAnim == m_prevChoice)
                    chosenAnim = (m_prevChoice + chosenAnim) % 10 + 10;
                int selectedAnim = chosenAnim % 10 + 10;
                if (selectedAnim >= 0)
                    m_queue[(m_slot + 1) % 15] = selectedAnim;
            }
        }

        if (m_frame == m_frameEnd)
        {
            m_prevChoice = (int)m_queue[m_slot];
            m_queue[m_slot] = 1;
            ++m_slot;
            m_slot %= 15;
            m_frame = m_anims[m_queue[m_slot]].start_action;
            m_frameEnd = m_anims[m_queue[m_slot]].end_action;
        }

        if (m_frame < (dword)m_anims[22].end_action && m_frame > (dword)m_anims[22].start_action)
        {
            int frameCount = m_btl2Count;
            for (int btl2Index = 0; btl2Index < frameCount; ++btl2Index)
                m_btl2[btl2Index]->m_flags |= 2;
            frameCount = m_btl1Count;
            for (int btl1Index = 0; btl1Index < frameCount; ++btl1Index)
                m_btl1[btl1Index]->m_flags &= ~2;
        }
        else
        {
            int frameCount = m_btl1Count;
            for (int btl1Index = 0; btl1Index < frameCount; ++btl1Index)
                m_btl1[btl1Index]->m_flags |= 2;
            frameCount = m_btl2Count;
            for (int btl2Index = 0; btl2Index < frameCount; ++btl2Index)
                m_btl2[btl2Index]->m_flags &= ~2;
        }

        if (m_frame >= (dword)m_anims[8].start_action)
        {
            int frameCount = m_mug2Count;
            for (int mug2Index = 0; mug2Index < frameCount; ++mug2Index)
                m_mug2[mug2Index]->m_flags |= 2;
            frameCount = m_mug1Count;
            for (int mug1Index = 0; mug1Index < frameCount; ++mug1Index)
                m_mug1[mug1Index]->m_flags &= ~2;
        }
        else
        {
            int frameCount = m_mug1Count;
            for (int mug1Index = 0; mug1Index < frameCount; ++mug1Index)
                m_mug1[mug1Index]->m_flags |= 2;
            frameCount = m_mug2Count;
            for (int mug2Index = 0; mug2Index < frameCount; ++mug2Index)
                m_mug2[mug2Index]->m_flags &= ~2;
        }

        int currentAnim = (int)m_queue[m_slot];
        if (m_anims[currentAnim].start_action < m_anims[currentAnim].end_action)
            m_service->ComputeAnimation(m_animHandle, (float)m_frame++);
        else
            m_service->ComputeAnimation(m_animHandle, (float)m_frame--);
        m_target->unk_E4 = 100.0f;
    }

    if (m_accum / 30)
        m_accum = 0;

    return 1;
}

void DRUNKARD::LoadAnimSet(const char *filename)
{
    char animNames[DRUNKARD_ANIM_NAME_ROW_COUNT][DRUNKARD_ANIM_TABLE_NAME_CAPACITY] = {
        "do_some1",    "do_some2",    "do_some3", "do_some4", "do_some5", "do_some6", "do_some7", "do_some8",
        "talk_2_some", "some_2_talk", "talk_1",   "talk_2",   "talk_3",   "talk_4",   "talk_5",   "talk_6",
        "talk_7",      "talk_8",      "talk_9",   "talk_10",  "talk_11",  "talk_12",  "btl_on",   "0"};
    char path[256];
    char selectedPath[256];

    strcpy(path, filename);
    int length = strlen(path);
    if (path[length] != '\\')
    {
        do
        {
            --length;
        } while (length >= 0 && path[length] != '\\');
    }
    strcpy(selectedPath, &path[length + 1]);
    strcpy(path, selectedPath);

    if (m_file.Open("RESOURCE\\WORLDS\\anim_types.idf"))
    {
        int record = 0;
        while (record <= m_file.m_recordCount)
        {
            if (_strcmpi(m_file.FindField(record, "name"), path) == 0)
            {
                strcpy(selectedPath, "RESOURCE\\WORLDS\\CHARACTERS\\");
                strcat(selectedPath, m_file.FindField(record, "anim_file"));
                break;
            }
            ++record;
        }

        m_file.Close();
        m_totalWeight = 0;
        strcpy(m_animFile, selectedPath);
        if (m_file.Open(selectedPath))
        {
            int animRecord = 0;
            memset(m_anims, 0, sizeof(m_anims));
            while (1)
            {
                if (strlen(m_file.FindField(animRecord, "name")) <= 1)
                    break;

                int animIndex = 0;
                while (1)
                {
                    const char *matchValue = m_file.FindField(animRecord, "name");
                    if (strcmp(matchValue, animNames[animIndex]) == 0)
                    {
                        sscanf(m_file.FindField(animRecord, "name"), "%s", m_anims[animIndex].name);
                        sscanf(m_file.FindField(animRecord, "start_action"), "%d", &m_anims[animIndex].start_action);
                        sscanf(m_file.FindField(animRecord, "end_action"), "%d", &m_anims[animIndex].end_action);
                        sscanf(m_file.FindField(animRecord, "class"), "%d", &m_anims[animIndex].priority);
                        break;
                    }
                    if (strcmp(animNames[animIndex], "0") == 0)
                        break;
                    ++animIndex;
                }

                ++animRecord;
            }

            m_file.Close();
            if (animRecord > 0)
            {
                do
                {
                    --animRecord;
                    m_totalWeight += m_anims[animRecord].priority;
                } while (animRecord > 0);
            }
            if (!m_totalWeight)
                MessageBoxA(NULL, "error", "error load druncard prior", 0);
        }
    }
}

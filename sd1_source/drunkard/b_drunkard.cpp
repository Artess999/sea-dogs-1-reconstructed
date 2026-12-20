#include <windows.h>
#include "game_data.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "drunkard.h"
#include "message_cursor.h"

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

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new DRUNKARD;
}

dword DRUNKARD::Init(void *api)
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
    unk_40 = 4;
    m_api->GetScreenSize(m_screenSize);
    m_api->SetWatcher(1, m_id, 2);

    m_frame = m_anims[0].start_action;
    m_frameEnd = m_anims[0].end_action;

    m_accum = 0;
    unk_22448 = 1;
    memset(m_queue, 0, sizeof(m_queue));
    m_slot = 0;
    unk_224E0 = (dword)-1;
    m_active = 0;
    m_mode = 0;

    srand(GetTickCount());
    return 1;
}

dword DRUNKARD::f2(dword delta)
{
    return 1;
}

dword DRUNKARD::ProcessMessage(dword, dword, dword)
{
    return 0;
}

dword DRUNKARD::ProcessMessage(LPBYTE pData)
{
    if (!pData)
        return 0;

    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    DRUNKARD_MESSAGE_CURSOR cursor = {&((MESSAGE_CURSOR *)pData)->payload.word.word0};

    switch (head.type)
    {
        case 0x7E9:
        {
            dword nameLength = *cursor.words++;
            memcpy(m_modelName, cursor.bytes, nameLength);
            cursor.bytes += nameLength;

            sprintf(m_modelPath, g_worldFormat, m_modelName);
            LoadAnimSet(m_modelPath);

            m_modelHandle = m_api->CreateEntityDefault(g_model, 2, 0);
            GAME_TARGET *target = (GAME_TARGET *)m_api->GetEntity(m_modelHandle);
            m_target = target;

            if (target)
            {
                m_api->ReleaseGeometryRecord(target->m_animHandle);
                m_animObject = m_api->LoadResourceByName(1, m_modelName);
                target->m_animHandle = m_animObject;
                target->flags |= 0x802;
                target->m_boundsRadius =
                    m_service->GetBounds(reinterpret_cast<const float &>(m_animObject),
                                         PointerBitsToFloat(target->m_boundsB), PointerBitsToFloat(target->m_boundsA));
                target->unk_128[0] = 0.0f;
                target->unk_128[1] = 0.0f;
                target->unk_128[2] = 0.0f;
                target->m_x = 0.0f;
                target->m_y = 0.0f;
                target->m_z = 4.0f;
            }

            int frameCount = (int)m_service->GetFrameCount(m_target->m_animHandle);
            m_btl1Count = 0;
            m_btl2Count = 0;
            m_mug1Count = 0;
            m_mug2Count = 0;

            for (int frameIndex = 0; frameIndex < frameCount; ++frameIndex)
            {
                DRUNKARD_FRAME *framePtr = (DRUNKARD_FRAME *)m_service->GetTrack(
                    (dword)&unk_22470, (dword)&unk_22474, m_target->m_animHandle, (dword)frameIndex);

                memcpy(m_modelName, framePtr->name, 4);
                m_currentFrame = framePtr;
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

            m_animHandle = m_animObject;
            m_service->ComputeAnimation(m_animObject, 0.0f);

            GAME_TARGET *targetPtr = m_target;
            dword extraWord;

            unk_23150 = *cursor.words++;
            m_wordFloat.u = *cursor.words++;
            targetPtr->m_x = m_wordFloat.f;
            m_wordFloat.u = *cursor.words++;
            targetPtr->m_y = m_wordFloat.f;
            m_wordFloat.u = *cursor.words++;
            targetPtr->m_z = m_wordFloat.f;
            m_wordFloat.u = *cursor.words++;
            extraWord = *cursor.words;
            unk_2317C = extraWord;
            unk_7C = extraWord;
            m_values.f[0] = targetPtr->m_x;
            m_values.f[1] = targetPtr->m_y;
            m_values.f[2] = targetPtr->m_z;
            m_values.f[4] = targetPtr->m_angle = m_wordFloat.f;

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

dword DRUNKARD::Execute(dword delta)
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
                        MessageBoxA(NULL, g_maxPrior, g_errorUpdate, 0);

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
            else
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
                m_slot = (m_slot + 1) % 15;
                int nextAnim = (int)m_queue[m_slot];
                m_frame = m_anims[nextAnim].start_action;
                m_frameEnd = m_anims[nextAnim].end_action;
            }

            dword currentFrame = m_frame;
            if (currentFrame < (dword)m_anims[22].end_action && currentFrame > (dword)m_anims[22].start_action)
            {
                int frameCount = m_btl2Count;
                for (int btl2Index = 0; btl2Index < frameCount; ++btl2Index)
                    m_btl2[btl2Index]->flags |= 2;
                frameCount = m_btl1Count;
                for (int btl1Index = 0; btl1Index < frameCount; ++btl1Index)
                    m_btl1[btl1Index]->flags &= ~2;
            }
            else
            {
                int frameCount = m_btl1Count;
                for (int btl1Index = 0; btl1Index < frameCount; ++btl1Index)
                    m_btl1[btl1Index]->flags |= 2;
                frameCount = m_btl2Count;
                for (int btl2Index = 0; btl2Index < frameCount; ++btl2Index)
                    m_btl2[btl2Index]->flags &= ~2;
            }

            if (currentFrame < (dword)m_anims[8].start_action)
            {
                int frameCount = m_mug1Count;
                for (int mug1Index = 0; mug1Index < frameCount; ++mug1Index)
                    m_mug1[mug1Index]->flags |= 2;
                frameCount = m_mug2Count;
                for (int mug2Index = 0; mug2Index < frameCount; ++mug2Index)
                    m_mug2[mug2Index]->flags &= ~2;
            }
            else
            {
                int frameCount = m_mug2Count;
                for (int mug2Index = 0; mug2Index < frameCount; ++mug2Index)
                    m_mug2[mug2Index]->flags |= 2;
                frameCount = m_mug1Count;
                for (int mug1Index = 0; mug1Index < frameCount; ++mug1Index)
                    m_mug1[mug1Index]->flags &= ~2;
            }

            int currentAnim = (int)m_queue[m_slot];
            float frameValue = (float)currentFrame;
            if (m_anims[currentAnim].start_action < m_anims[currentAnim].end_action)
                ++currentFrame;
            else
                --currentFrame;
            m_frame = currentFrame;
            m_service->ComputeAnimation(m_animHandle, frameValue);
            m_target->unk_E4 = 100.0f;
        }
    }

    if (m_accum / 30)
        m_accum = 0;

    return 1;
}

void DRUNKARD::LoadAnimSet(const char *filename)
{
    char animNames[45][45] = {"do_some1", "do_some2", "do_some3",    "do_some4",    "do_some5", "do_some6",
                              "do_some7", "do_some8", "talk_2_some", "some_2_talk", "talk_1",   "talk_2",
                              "talk_3",   "talk_4",   "talk_5",      "talk_6",      "talk_7",   "talk_8",
                              "talk_9",   "talk_10",  "talk_11",     "talk_12",     "btl_on",   "0"};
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

    if (m_file.Open(g_animTypes))
    {
        int record = 0;
        if (m_file.m_recordCount >= 0)
        {
            while (1)
            {
                const char *found = m_file.FindField(record, g_nameRecord);
                if (_strcmpi(found, path) == 0)
                {
                    strcpy(selectedPath, g_characters);
                    strcat(selectedPath, m_file.FindField(record, g_animFileField));
                    break;
                }
                ++record;
                if (record > m_file.m_recordCount)
                    break;
            }
        }

        m_file.Close();
        m_totalWeight = 0;
        strcpy(m_animFile, selectedPath);
        if (m_file.Open(selectedPath))
        {
            memset(m_anims, 0, sizeof(m_anims));
            int animRecord = 0;
            while (strlen(m_file.FindField(animRecord, g_nameWhile)) > 1)
            {
                int animIndex = 0;
                const char *candidateName = animNames[0];
                for (;;)
                {
                    if (strcmp(m_file.FindField(animRecord, g_nameMatch), candidateName) == 0)
                    {
                        sscanf(m_file.FindField(animRecord, g_nameScan), g_fmtString, m_anims[animIndex].name);
                        sscanf(m_file.FindField(animRecord, g_startAction), g_fmtInt0,
                               &m_anims[animIndex].start_action);
                        sscanf(m_file.FindField(animRecord, g_endAction), g_fmtInt1, &m_anims[animIndex].end_action);
                        sscanf(m_file.FindField(animRecord, g_class), g_fmtInt2, &m_anims[animIndex].priority);
                        break;
                    }
                    if (memcmp(candidateName, g_zero, 2) == 0)
                        break;
                    candidateName += 45;
                    ++animIndex;
                }

                ++animRecord;
            }

            m_file.Close();
            if (animRecord > 0)
            {
                for (int animIndex = 0; animIndex < animRecord; ++animIndex)
                    m_totalWeight += m_anims[animIndex].priority;
            }
            if (!m_totalWeight)
                MessageBoxA(NULL, g_errorLoad, g_loadError, 0);
        }
    }
}

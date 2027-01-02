#include <windows.h>
#include "cvector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fstream.h>
#include "CINEMA.h"
#include "weather.h"
#include "coordinator.h"
#include "alphablender_item.h"
#include "message_cursor.h"

static int g_previousFrameIndex = -1;
static int g_transitionTimer = 1000;

static dword g_emptyFormatEndCinema;
static dword g_emptyFormatCinemaSun;
static dword g_emptyFormatBloodSpawn;

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new CINEMA;
}

CINEMA::~CINEMA()
{
    for (int frameIndex = 0; frameIndex < m_frameCount; ++frameIndex)
    {
        if (m_frames[frameIndex])
            delete m_frames[frameIndex];
    }

    if (m_keepResources)
        m_soundService->ReleaseSound(SOUND_ID_ALL);

    if (m_data)
        operator delete(m_data);

    VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
    if (m_firstId >= 0)
        view->DestroyCore((dword)m_firstId);

    for (int idIndex = 0; idIndex < m_frameCount; ++idIndex)
    {
        if (m_ids[idIndex] >= 0)
            view->DestroyCore((dword)m_ids[idIndex]);
    }

    view->Send_Message(MSG_CORE_SET_ESCAPE_BLOCKED, 5, 0, "l", 0);
}

BOOL CINEMA::Init(void *api)
{
    m_api = (VAPI *)api;
    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);

    memset(m_frames, 0, sizeof(m_frames));
    m_frameCount = 0;
    m_data = 0;
    m_nextRecordTime = -1;
    unk_124 = -1;
    m_cursor = 0;
    m_eventCount = 0;
    m_recordIndex = 0;
    m_firstId = -1;
    m_viewState = 0;
    m_currentFrame = 0;
    m_elapsedTime = 0;
    m_paused = 0;
    m_state = CINEMA_STATE_IDLE;
    unk_1C8 = 0;
    m_seekTime = 0;
    m_effectState = CINEMA_EFFECT_NONE;
    m_keepResources = 0;

    for (int idIndex = 0; idIndex < (int)(CINEMA_FRAME_COUNT); ++idIndex)
        m_ids[idIndex] = -1;

    while (m_api->GetCameraCount() > 0)
    {
        long cameraSlot = m_api->GetCameraSlotByIndex(0);
        if (cameraSlot < 0 || !m_api->RemoveCamera((dword)cameraSlot))
        {
            break;
        }
    }

    VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
    view->Send_Message(MSG_CORE_SET_ESCAPE_BLOCKED, 5, 0, "l", 1);
    return 1;
}

long CINEMA::Realize(dword DeltaTime, long viewportCode)
{
    return 1;
}

long CINEMA::ProcessMessage(dword message, dword wParam, dword lParam)
{
    if (message != WM_KEYDOWN)
    {
        if (message == WM_LBUTTONDOWN)
            StartEffect(2);
    }
    else if (wParam == VK_ESCAPE)
    {
        StartEffect(2);
    }
    return 1;
}

long CINEMA::ProcessMessage(LPBYTE pData)
{
    if (!pData)
    {
        return 0;
    }
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    if (head.type == MSG_ENGINE_SET_DATA)
    {
        int count = (int)((MESSAGE_CURSOR *)pData)->payload.word.firstWord;
        if (count > 0 && count < CINEMA_MESSAGE_PATH_CAPACITY)
        {
            char buffer[CINEMA_MESSAGE_PATH_CAPACITY];
            memset(buffer, 0, sizeof(buffer));
            memcpy(buffer, &((MESSAGE_CURSOR *)pData)->payload.word.secondWord, (size_t)count);
            buffer[count] = 0;
            Load(buffer);
            m_renderService->SetGamma(0.1f);
        }
    }
    return 1;
}

void CINEMA::Load(const char *name)
{
    VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
    view->SetCoreState(m_api->GetLayerId(), 0, 1, 0);

    char path[CINEMA_PATH_CAPACITY];
    memset(path, 0, sizeof(path));
    strcpy(path, "Resource\\Desc\\");
    strcat(path, name);
    if (!strrchr(path, '.'))
        strcat(path, ".ani");

    ifstream file(path, 0xA0, filebuf::openprot);
    if (!file)
        return;

    CINEMA_HEADER header;
    file.read((char *)&header, sizeof(header));

    if (header.trackCount > 0)
    {
        file.close();
        CreateFrameA(path);
        m_state = CINEMA_STATE_STARTING;
    }
    else
    {
        dword dataSize = header.dataEnd - file.tellg();
        m_data = (CINEMA_RECORD *)operator new(dataSize);
        memset(m_data, 0, dataSize);
        file.read((char *)m_data, dataSize);
        m_cursor = m_data;
        m_nextRecordTime = 0;
        unk_124 = 0;
        m_recordIndex = 0;
        m_eventCount = header.eventCount;
        m_state = CINEMA_STATE_READY;
        file.close();
    }
}

long CINEMA::Execute(dword delta)
{
    if (m_state == CINEMA_STATE_IDLE)
        return 1;
    if (m_state == CINEMA_STATE_READY)
    {
        if (!Seek(m_seekTime))
            return 1;
        m_state++;
        if (g_transitionTimer < 0)
            g_transitionTimer = 1000;

        VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
        for (int frameIndex = m_currentFrame; frameIndex < m_frameCount; ++frameIndex)
        {
            CINEMA_FRAME *frame = m_frames[frameIndex];
            if (frame)
                frame->m_state = CINEMA_FRAME_STATE_START;
            if (frameIndex == 0)
                view->SetCoreState(m_api->GetLayerId(), 0, 0, 0);
            else
                view->SetCoreState((dword)m_ids[frameIndex], 0, 0, 0);
        }
    }

    if (g_transitionTimer > 0 && !m_effectState)
    {
        g_transitionTimer -= delta;
        return 1;
    }

    if (m_effectState == CINEMA_EFFECT_START)
    {
        m_effectState = CINEMA_EFFECT_ACTIVE;
        g_transitionTimer = 900;
    }

    if (m_effectState)
        g_transitionTimer -= delta;

    if (m_state == CINEMA_STATE_STARTING)
    {
        m_state = CINEMA_STATE_PLAYING;
        VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
        for (int frameIndex = m_currentFrame; frameIndex < m_frameCount; ++frameIndex)
        {
            CINEMA_FRAME *frame = m_frames[frameIndex];
            if (frame)
                frame->m_state = CINEMA_FRAME_STATE_START;
            if (frameIndex == 0)
                view->SetCoreState(m_api->GetLayerId(), 0, 0, 0);
            else if (frameIndex == m_currentFrame)
                view->SetCoreState((dword)m_ids[frameIndex], 0, 0, 0);
            else
                view->SetCoreState((dword)m_ids[frameIndex], 1, 1, 0);
        }
    }

    if (!m_paused)
    {
        m_elapsedTime += delta;
        CINEMA_FRAME *frame =
            (m_currentFrame >= 0 && m_currentFrame < CINEMA_FRAME_COUNT) ? m_frames[m_currentFrame] : 0;
        int frameResult = 0;
        if (frame)
            frameResult = frame->Execute(delta);
        int previousFrame = m_currentFrame;
        if (frameResult)
        {
            if (frameResult > 0)
                Dispatch(frameResult, 0);
            if (m_currentFrame != previousFrame && m_currentFrame >= 0 && m_currentFrame < CINEMA_FRAME_COUNT
                && m_frames[m_currentFrame])
            {
                m_frames[m_currentFrame]->Execute(delta);
            }
            if (frameResult < 0)
            {
                m_seekTime = -frameResult;
                Next(-frameResult);
                return 1;
            }
        }
        CINEMA_FRAME *currentFrame =
            (m_currentFrame >= 0 && m_currentFrame < CINEMA_FRAME_COUNT) ? m_frames[m_currentFrame] : 0;
        if ((currentFrame && currentFrame->m_done) || (m_effectState && g_transitionTimer < 0))
        {
            StartEffect(1);
        }
    }
    return 1;
}

void CINEMA::StartEffect(int mode)
{
    VAPI *api;

    if (mode == 1)
        goto finish;

    while (true)
    {
        int frameIndex = m_currentFrame;
        float ratio = 0.0f;
        api = (frameIndex == 0) ? m_api : m_frames[frameIndex]->m_api;

        if (mode == 2)
        {
            if (m_effectState)
                return;
            m_effectState = CINEMA_EFFECT_START;
            CINEMA_FRAME *frame = m_frames[frameIndex];
            if (!frame)
                return;
            if (!frame->GetRatio(&ratio))
                break;
            if (ratio < 0.1f)
                goto finish;
            if (ratio <= 0.9f)
            {
                int timeout = (int)(1000.0f / ratio);
                dword shaderId = api->FindEntityByName("shader", 0);
                api->Send_Message(MSG_ENGINE_SET_PARAMETER, shaderId, 0, "lll", -1, 1, timeout);
                api->Send_Message(MSG_SHADER_SET_FRAME, shaderId, 0, "l", timeout - 1000);
                return;
            }
            mode = 4;
            continue;
        }
        if (mode != 4)
            return;
        break;
    }

    {
        dword shaderId = api->CreateEntityDefault("shader", 0x200, 0);
        api->Send_Message(MSG_ENGINE_SET_PARAMETER, shaderId, 0, "lll", -1, 1, 1000);
        return;
    }

finish:
    VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
    if (m_currentFrame >= 0 && m_currentFrame < CINEMA_FRAME_COUNT && m_frames[m_currentFrame])
    {
        m_api->RemoveCamera((dword)m_frames[m_currentFrame]->m_view);
        m_frames[m_currentFrame]->m_view = -1;
    }
    view->Send_Message(MSG_CORE_SET_ESCAPE_BLOCKED, 5, 0, "l", 0);
    view->Send_Command(MSG_CORE_END_CINEMA, 5, 0, (char *)&g_emptyFormatEndCinema);
    m_api->Send_Command(MSG_ENGINE_DELETE_ENTITY, 0, m_id, 0);
    return;
}

dword CINEMA::Seek(int time)
{
    if (m_nextRecordTime < 0)
        return 1;
    if (!m_cursor)
        return 1;
    CINEMA_RECORD *cursorRecord = m_cursor;
    CINEMA_RECORD record = *cursorRecord;
    if (record.time > time)
    {
        m_nextRecordTime = record.time;
        return 1;
    }
    m_cursor = m_cursor->AfterHeader();
    if ((int)record.size > 0)
    {
        Dispatch(record.type, m_cursor->Bytes());
        m_cursor = m_cursor->Advance(record.size);
    }
    else
    {
        Dispatch(record.type, 0);
    }
    m_recordIndex++;
    if (m_recordIndex >= m_eventCount)
    {
        m_nextRecordTime = -1;
        return 1;
    }
    m_nextRecordTime = m_cursor->time;
    return 0;
}

dword CINEMA::Next(int time)
{
    if (m_nextRecordTime < 0)
        return 0;
    if (time < m_nextRecordTime)
        return 0;
    CINEMA_RECORD record = *m_cursor;
    m_cursor = m_cursor->AfterHeader();
    if ((int)record.size > 0)
    {
        Dispatch(record.type, m_cursor->Bytes());
        m_cursor = m_cursor->Advance(record.size);
    }
    else
    {
        Dispatch(record.type, 0);
    }
    m_recordIndex++;
    if (m_recordIndex >= m_eventCount)
    {
        m_nextRecordTime = -1;
        return 1;
    }
    m_nextRecordTime = m_cursor->time;
    return 1;
}

struct CINEMA_DISPATCH_LOCALS
{
    long screenSize[CINEMA_SCREEN_SIZE_COMPONENT_COUNT];
    ENGINE_CAMERA_RECORD view;
    byte pad_061[3];
    char path[CINEMA_PATH_CAPACITY];
};

void CINEMA::Dispatch(dword eventType, const void *eventData)
{
    CINEMA_DISPATCH_LOCALS local;

    switch (eventType)
    {
        case CINEMA_EVENT_LOAD_MODEL:
            if (!eventData)
                break;
            memset(local.path, 0, sizeof(local.path));
            strcpy(local.path, "Resource\\Desc\\");
            strcat(local.path, (const char *)eventData);
            if (!strrchr(local.path, '.'))
                strcat(local.path, ".ani");
            CreateFrameA(local.path);
            break;

        case CINEMA_EVENT_CREATE_FRAME_B:
            if (!eventData)
                break;
            memset(local.path, 0, sizeof(local.path));
            strcpy(local.path, "Resource\\Desc\\");
            strcat(local.path, (const char *)eventData);
            if (!strrchr(local.path, '.'))
                strcat(local.path, ".ani");
            CreateFrameB(local.path);
            break;

        case CINEMA_EVENT_CREATE_FRAME_C:
            if (!eventData)
                break;
            memset(local.path, 0, sizeof(local.path));
            strcpy(local.path, "Resource\\Desc\\");
            strcat(local.path, (const char *)eventData);
            if (!strrchr(local.path, '.'))
                strcat(local.path, ".ani");
            CreateFrameC(local.path);
            break;

        case CINEMA_EVENT_SET_VIEW_MODE:
        {
            const CINEMA_INT_PAYLOAD *modePayload = (const CINEMA_INT_PAYLOAD *)eventData;
            if (!modePayload)
            {
                return;
            }
            switch (modePayload->value)
            {
                case CINEMA_VIEW_MODE_SWITCH_VIEW:
                {
                    m_viewState = CINEMA_VIEW_STATE_SWITCHED;
                    m_api->GetScreenSize(local.screenSize);
                    VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
                    local.view.m_flags = 1;
                    if (m_currentFrame == 0)
                    {
                        CINEMA_FRAME *frame = m_frames[1];
                        frame->m_rect.left = local.screenSize[0];
                        frame->m_rect.right = local.screenSize[0] * 2;
                        local.view.m_rect = frame->m_rect;
                        m_viewObj->UpdateCamera((dword)frame->m_view, &local.view);
                        view->SetCoreState((dword)m_firstId, 0, 0, 0);
                    }
                    else
                    {
                        CINEMA_FRAME *frame = m_frames[0];
                        frame->m_rect.left = local.screenSize[0];
                        frame->m_rect.right = local.screenSize[0] * 2;
                        local.view.m_rect = frame->m_rect;
                        m_api->UpdateCamera((dword)frame->m_view, &local.view);
                        view->SetCoreState(m_api->GetLayerId(), 0, 0, 0);
                    }
                    break;
                }
                case CINEMA_VIEW_MODE_STATE_ONLY:
                    m_viewState = CINEMA_VIEW_STATE_STATE_ONLY;
                    break;
                default:
                    break;
            }
            break;
        }

        case CINEMA_EVENT_SET_FRAME_1:
        {
            if (!m_frames[1])
            {
                break;
            }
            m_currentFrame = 1;
            VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
            view->SetCoreState(m_api->GetLayerId(), 0, 1, 0);
            view->SetCoreState((dword)m_firstId, 0, 0, 0);
            break;
        }

        case CINEMA_EVENT_SET_FRAME_0:
        {
            m_currentFrame = 0;
            VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
            view->SetCoreState(m_api->GetLayerId(), 0, 0, 0);
            view->SetCoreState((dword)m_firstId, 1, 1, 0);
            break;
        }

        case CINEMA_EVENT_NEXT_FRAME:
        {
            int targetFrame = m_currentFrame + 1;
            if (targetFrame < 0 || targetFrame >= CINEMA_FRAME_COUNT || !m_frames[targetFrame])
            {
                break;
            }
            VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
            if (m_currentFrame == 0)
                view->SetCoreState(m_api->GetLayerId(), 0, 1, 0);
            else if (m_currentFrame > 0 && m_currentFrame < CINEMA_FRAME_COUNT)
            {
                view->SetCoreState((dword)m_ids[m_currentFrame], 1, 1, 0);
            }
            view->SetCoreState((dword)m_ids[targetFrame], 0, 0, 0);
            g_previousFrameIndex = m_currentFrame;
            m_currentFrame = targetFrame;
            break;
        }

        case CINEMA_EVENT_PREV_FRAME:
        {
            int targetFrame = m_currentFrame - 1;
            if (targetFrame < 0 || targetFrame >= CINEMA_FRAME_COUNT)
            {
                break;
            }
            if (!m_frames[targetFrame])
                break;
            VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
            if (m_currentFrame >= 0 && m_currentFrame < CINEMA_FRAME_COUNT)
            {
                view->SetCoreState((dword)m_ids[m_currentFrame], 1, 1, 0);
            }
            if (targetFrame == 0)
                view->SetCoreState(m_api->GetLayerId(), 0, 0, 0);
            else
                view->SetCoreState((dword)m_ids[targetFrame], 0, 0, 0);
            m_currentFrame = targetFrame;
            break;
        }

        case CINEMA_EVENT_ADVANCE_FRAME:
        {
            int targetFrame = m_currentFrame + 2;
            if (targetFrame < 0 || targetFrame >= CINEMA_FRAME_COUNT || !m_frames[targetFrame])
            {
                break;
            }
            VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
            if (m_currentFrame == 0)
                view->SetCoreState(m_api->GetLayerId(), 0, 1, 0);
            else if (m_currentFrame > 0 && m_currentFrame < CINEMA_FRAME_COUNT)
            {
                view->SetCoreState((dword)m_ids[m_currentFrame], 1, 1, 0);
            }
            view->SetCoreState((dword)m_ids[targetFrame], 0, 0, 0);
            m_currentFrame = targetFrame;
            break;
        }

        case CINEMA_EVENT_CLEANUP_FRAMES:
        {
            VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
            for (int frameIndex = 1; frameIndex < m_frameCount; ++frameIndex)
            {
                if (m_frames[frameIndex])
                    delete m_frames[frameIndex];
                m_frames[frameIndex] = 0;
                if (m_ids[frameIndex] >= 0)
                    view->DestroyCore((dword)m_ids[frameIndex]);
                m_ids[frameIndex] = -1;
            }
            view->SetCoreState(m_api->GetLayerId(), 0, 1, 0);
            m_frameCount = 1;
            m_state = CINEMA_STATE_READY;
            m_currentFrame = 0;
            break;
        }

        case CINEMA_EVENT_KEEP_RESOURCES:
            m_keepResources = 1;
            break;

        default:
            break;
    }
}

void CINEMA::CreateFrameA(const char *FileName)
{
    m_frames[0] = new CINEMA_FRAME;
    m_frames[0]->Init(m_api);
    m_frames[0]->OpenFile(FileName);
    m_frames[0]->m_keepFlag = m_keepResources;

    long screenSize[CINEMA_SCREEN_SIZE_COMPONENT_COUNT];
    m_api->GetScreenSize(screenSize);
    int band = 17 * screenSize[1] / 100;
    m_frames[0]->m_rect.left = 0;
    m_frames[0]->m_rect.right = screenSize[0];
    m_frames[0]->m_rect.top = band;
    m_frames[0]->m_rect.bottom = screenSize[1] - band;

    ENGINE_CAMERA_RECORD frameView;
    frameView.m_flags = 5;
    frameView.m_rect.top = screenSize[1] - 3;
    frameView.m_rect.left = frameView.m_rect.top;
    frameView.m_rect.bottom = screenSize[1] - 1;
    frameView.m_rect.right = frameView.m_rect.bottom;
    frameView.m_entityA = m_frames[0]->m_modelId;
    frameView.m_entityB = -1;
    m_frames[0]->m_view = m_api->AddCamera(&frameView);

    VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
    view->SetCoreState(m_api->GetLayerId(), 0, 1, 0);
    m_renderService->ResetLayerLights();
    m_frameCount++;
    dword shaderId = m_api->CreateEntityDefault("shader", 0x200, 0);
    m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, shaderId, 0, "lll", 1, 1, 1000);
}

void CINEMA::CreateFrameB(const char *FileName)
{
    VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
    dword frameId = view->CreateCore(0);
    m_firstId = frameId;
    m_ids[m_frameCount] = frameId;
    if ((long)m_firstId < 0)
        return;
    m_viewObj = (VAPI *)view->GetCoreInterface(m_firstId);

    m_frames[1] = new CINEMA_FRAME;
    m_frames[1]->Init(m_viewObj);
    m_frames[1]->m_soundService = m_soundService;
    m_frames[1]->OpenFile(FileName);
    m_frames[1]->m_keepFlag = m_keepResources;

    long screenSize[CINEMA_SCREEN_SIZE_COMPONENT_COUNT];
    m_api->GetScreenSize(screenSize);
    int band = 17 * screenSize[1] / 100;
    m_frames[1]->m_rect.left = 0;
    m_frames[1]->m_rect.right = screenSize[0];
    m_frames[1]->m_rect.top = band;
    m_frames[1]->m_rect.bottom = screenSize[1] - band;

    ENGINE_CAMERA_RECORD frameView;
    frameView.m_flags = 5;
    frameView.m_rect.top = 10;
    frameView.m_rect.bottom = 12;
    frameView.m_rect.left = 50 * m_frameCount + 10;
    frameView.m_rect.right = frameView.m_rect.left + 2;
    frameView.m_entityA = m_frames[1]->m_modelId;
    frameView.m_entityB = -1;
    m_frames[1]->m_view = m_viewObj->AddCamera(&frameView);
    view->SetCoreState((dword)m_firstId, 1, 1, 0);
    m_frames[1]->m_renderService->ResetLayerLights();
    m_frameCount++;
}

void CINEMA::CreateFrameC(const char *FileName)
{
    if (m_frameCount >= CINEMA_FRAME_COUNT)
        return;

    VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
    dword frameId = view->CreateCore(0);
    m_ids[m_frameCount] = frameId;
    if ((long)m_ids[m_frameCount] < 0)
        return;

    VAPI *viewObj = (VAPI *)view->GetCoreInterface(m_ids[m_frameCount]);
    m_frames[m_frameCount] = new CINEMA_FRAME;
    m_frames[m_frameCount]->Init(viewObj);
    m_frames[m_frameCount]->OpenFile(FileName);
    m_frames[m_frameCount]->m_keepFlag = m_keepResources;

    long screenSize[CINEMA_SCREEN_SIZE_COMPONENT_COUNT];
    m_api->GetScreenSize(screenSize);
    int band = 17 * screenSize[1] / 100;
    m_frames[m_frameCount]->m_rect.left = 0;
    m_frames[m_frameCount]->m_rect.right = screenSize[0];
    m_frames[m_frameCount]->m_rect.top = band;
    m_frames[m_frameCount]->m_rect.bottom = screenSize[1] - band;

    ENGINE_CAMERA_RECORD frameView;
    frameView.m_flags = 5;
    frameView.m_rect.left = 50 * m_frameCount + 10;
    frameView.m_rect.top = screenSize[1] - 3;
    frameView.m_rect.right = frameView.m_rect.left + 2;
    frameView.m_rect.bottom = screenSize[1] - 1;
    frameView.m_entityA = m_frames[m_frameCount]->m_modelId;
    frameView.m_entityB = -1;
    m_frames[m_frameCount]->m_view = viewObj->AddCamera(&frameView);
    view->SetCoreState(m_ids[m_frameCount], 1, 1, 0);
    m_frames[m_frameCount]->m_renderService->ResetLayerLights();
    m_frameCount++;
}

CINEMA_FRAME::~CINEMA_FRAME()
{
    if (!m_keepFlag)
        Cleanup();

    long entityId;
    entityId = m_api->FindEntityByName("sky", 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName("cinemasun", 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName("sea", 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName("coordinator", 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName("binokular", 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName("shader", 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName("alphablender", 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);

    m_api->DeleteEntity(m_modelId);
    if (m_view >= 0)
        m_api->RemoveCamera((dword)m_view);

    if (m_tracks)
        operator delete(m_tracks);
    if (m_records)
        operator delete(m_records);
}

BOOL CINEMA_FRAME::Init(void *api)
{
    m_api = (VAPI *)api;
    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    m_api->SetLayerFlags(m_api->GetLayerId(), 1);

    m_view = -1;
    m_modelId = -1;
    m_modelIdA = -1;
    m_nextTime = -1;
    unk_D4 = -1;
    m_modelTexB = -1;
    m_modelTexA = -1;
    m_trackCount = 0;
    m_tracks = 0;
    m_records = 0;
    m_time = 0;
    m_state = CINEMA_FRAME_STATE_IDLE;
    m_done = 0;
    m_holdLastFrame = 0;
    m_fovDegrees = 0.0f;
    m_offsetY = 0.0f;
    m_timeOfDay = 12.0f;
    m_flicker = 0;
    m_keepFlag = 0;

    m_modelId = m_api->CreateEntityDefault("model", 0x200, 0);
    GAME_ENTITY *model = (GAME_ENTITY *)m_api->GetEntity(m_modelId);
    if (model)
    {
        model->m_boundsB.z = 1.0f;
        model->m_boundsB.y = 1.0f;
        model->m_boundsB.x = 1.0f;
    }

    m_api->CreateEntityDefault("alphablender", 0x200, 0);
    CVECTOR vectorA(5.0f, 5.0f, 5.0f);
    CVECTOR vectorB(0.0f, 0.0f, 0.0f);
    m_soundService->SetSoundParams(vectorA, vectorB);
    return 1;
}

void CINEMA_FRAME::OpenFile(const char *FileName)
{
    ifstream file(FileName, 0xA0, filebuf::openprot);
    if (!file)
        return;

    file.seekg(0, ios::end);
    long fileSize = (long)file.tellg();
    if (fileSize < (long)sizeof(CINEMA_HEADER))
    {
        file.close();
        return;
    }
    file.seekg(0, ios::beg);
    CINEMA_HEADER header;
    file.read((char *)&header, sizeof(header));
    if (!file)
    {
        file.close();
        return;
    }

    if (header.m_dataOffset == 0x10)
    {
        if (header.trackCount < 0 || header.dataEnd < header.m_dataOffset || (long)header.dataEnd > fileSize)
        {
            file.close();
            return;
        }
        long trackBytes = (long)header.trackCount * (long)sizeof(CINEMA_TRACK_FRAME);
        if (trackBytes < 0 || (long)header.dataEnd + trackBytes > fileSize)
        {
            file.close();
            return;
        }
        m_trackCount = header.trackCount;
        if (m_trackCount > 0)
        {
            m_tracks = new CINEMA_TRACK_FRAME[m_trackCount];
            if (!m_tracks)
            {
                m_trackCount = 0;
            }
            else
            {
                memset(m_tracks, 0, (size_t)m_trackCount * sizeof(CINEMA_TRACK_FRAME));
            }
        }
    }
    else
    {
        header.dataEnd = 0;
        header.trackCount = 0;
        if ((long)header.m_dataOffset < 0 || (long)header.m_dataOffset > fileSize)
        {
            file.close();
            return;
        }
        file.seekg((long)header.m_dataOffset);
    }

    long dataStart = (long)file.tellg();
    long signedDataSize = (header.m_dataOffset == 0x10) ? (long)header.dataEnd - dataStart : fileSize - dataStart;
    if (dataStart < 0 || signedDataSize < 0 || signedDataSize > fileSize)
    {
        file.close();
        return;
    }
    dword dataSize = (dword)signedDataSize;
    if (header.eventCount < 0)
    {
        header.eventCount = 0;
    }
    int maxEvents = (int)(dataSize / sizeof(CINEMA_RECORD));
    if (header.eventCount > maxEvents)
    {
        header.eventCount = maxEvents;
    }

    byte *recordData = 0;
    if (dataSize > 0)
    {
        recordData = (byte *)operator new(dataSize);
        if (!recordData)
        {
            file.close();
            return;
        }
        memset(recordData, 0, dataSize);
        file.read((char *)recordData, dataSize);
        if ((dword)file.gcount() != dataSize)
        {
            operator delete(recordData);
            file.close();
            return;
        }
    }
    ParseRecords((CINEMA_RECORD *)recordData, header.eventCount, dataSize);
    if (recordData)
    {
        operator delete(recordData);
    }

    if (m_trackCount > 0 && m_tracks)
    {
        file.seekg(header.dataEnd);
        file.read((char *)m_tracks, m_trackCount * sizeof(CINEMA_TRACK_FRAME));
        if (!file)
        {
            memset(m_tracks, 0, (size_t)m_trackCount * sizeof(CINEMA_TRACK_FRAME));
        }
    }

    GAME_ENTITY *model = (GAME_ENTITY *)m_api->GetEntity(m_modelId);
    if (model && m_tracks && m_trackCount > 0)
    {
        model->m_pos.x = m_tracks[0].x;
        model->m_pos.y = m_tracks[0].y;
        model->m_pos.z = m_tracks[0].z;
        model->m_dir.x = m_tracks[0].rotX;
        model->m_dir.y = m_tracks[0].rotY;
        model->m_dir.z = m_tracks[0].rotZ;
    }
    file.close();
}

void CINEMA_FRAME::ParseRecords(CINEMA_RECORD *recordCursor, int eventCount, dword dataSize)
{
    CINEMA_RECORD *record;
    CINEMA_RECORD *startRecord = recordCursor;
    CINEMA_RECORD *destRecord;
    byte *payload;
    int totalSize = 0;

    if (!recordCursor || dataSize == 0)
    {
        m_eventCount = 0;
        m_records = 0;
        m_recordIndex = 0;
        m_cursor = 0;
        m_nextTime = -1;
        m_startTime = 0;
        return;
    }
    if (eventCount < 0)
    {
        eventCount = 0;
    }
    int maxEvents = (int)(dataSize / sizeof(CINEMA_RECORD));
    if (eventCount > maxEvents)
    {
        eventCount = maxEvents;
    }

    byte *dataStart = (byte *)recordCursor;
    byte *dataEnd = dataStart + dataSize;
    byte *scan = dataStart;
    int validEventCount = 0;
    for (int validationIndex = 0; validationIndex < eventCount; ++validationIndex)
    {
        if ((dword)(dataEnd - scan) < sizeof(CINEMA_RECORD))
        {
            break;
        }
        CINEMA_RECORD *candidate = (CINEMA_RECORD *)scan;
        byte *payloadStart = scan + sizeof(CINEMA_RECORD);
        if (candidate->size > (dword)(dataEnd - payloadStart))
        {
            break;
        }
        scan = payloadStart + candidate->size;
        ++validEventCount;
    }
    eventCount = validEventCount;
    if (eventCount == 0)
    {
        m_eventCount = 0;
        m_records = 0;
        m_recordIndex = 0;
        m_cursor = 0;
        m_nextTime = -1;
        m_startTime = 0;
        return;
    }

    m_eventCount = eventCount;

    for (int i = eventCount; i > 0; --i)
    {
        record = recordCursor;
        recordCursor = record->AfterHeader();
        if (record->size == 0)
        {
            payload = 0;
        }
        else
        {
            payload = recordCursor->Bytes();
            recordCursor = recordCursor->Advance(record->size);
        }
        if (record->time == 0)
        {
            --m_eventCount;
            ApplyEvent(*record, payload);
        }
        totalSize += sizeof(CINEMA_RECORD);
        if (record->type == CINEMA_EVENT_ACTIVATE_MODEL || record->type == CINEMA_EVENT_PLAY_SOUND)
            totalSize += 4;
        else
            totalSize += (int)record->size;
    }

    if (totalSize > 0)
    {
        m_records = (CINEMA_RECORD *)operator new(totalSize);
        memset(m_records, 0, (size_t)totalSize);
    }
    else
    {
        m_records = 0;
    }

    destRecord = m_records;
    recordCursor = startRecord;
    for (int j = eventCount; j > 0; --j)
    {
        record = recordCursor;
        recordCursor = record->AfterHeader();
        if (record->size == 0)
        {
            payload = 0;
        }
        else
        {
            payload = recordCursor->Bytes();
            recordCursor = recordCursor->Advance(record->size);
        }
        if (record->time != 0 && destRecord)
        {
            if (record->type == CINEMA_EVENT_ACTIVATE_MODEL || record->type == CINEMA_EVENT_PLAY_SOUND)
            {
                dword eventId = CreateEvent(*record, payload);
                record->size = 4;
                CINEMA_EVENT_RECORD *eventRecord = (CINEMA_EVENT_RECORD *)destRecord;
                eventRecord->record = *record;
                destRecord = destRecord->AfterHeader();
                ((CINEMA_ID_PAYLOAD *)destRecord)->id = eventId;
                destRecord = destRecord->Advance(sizeof(dword));
            }
            else
            {
                CINEMA_RECORD *recordCopy = destRecord;
                *recordCopy = *record;
                destRecord = destRecord->AfterHeader();
                memcpy(destRecord->Bytes(), payload, record->size);
                destRecord = destRecord->Advance(record->size);
            }
        }
    }

    m_recordIndex = 0;
    m_cursor = m_records;
    if (m_eventCount > 0 && m_records)
    {
        int firstTime = m_records->time;
        m_nextTime = firstTime;
        m_startTime = firstTime;
    }
    else
    {
        m_nextTime = -1;
        m_startTime = 0;
    }
}

dword CINEMA_FRAME::CreateEvent(CINEMA_RECORD record, void *payload)
{
    switch (record.type)
    {
        case CINEMA_EVENT_ACTIVATE_MODEL:
        {
            CINEMA_SPAWN_EFFECT_PAYLOAD *spawnPayload = (CINEMA_SPAWN_EFFECT_PAYLOAD *)payload;
            dword entityId = m_api->CreateEntityDefault("FirePlace2", 10, 0);
            m_api->Send_Message(MSG_ENGINE_SET_DATA, entityId, 0, "ffffff", (double)spawnPayload->m_posX,
                                (double)spawnPayload->m_posY, (double)spawnPayload->m_posZ,
                                (double)spawnPayload->m_dirY, (double)spawnPayload->m_radius,
                                (double)spawnPayload->m_height);
            m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, entityId, 0, "ffl", (double)spawnPayload->m_remainingX,
                                (double)spawnPayload->m_remainingZ, 1000 * (int)spawnPayload->m_fadeFrames);
            GAME_ENTITY *model = (GAME_ENTITY *)m_api->GetEntity(entityId);
            if (model)
                model->m_active = 0;
            return entityId;
        }
        case CINEMA_EVENT_PLAY_SOUND:
        {
            CINEMA_AUDIO_PAYLOAD *audioPayload = (CINEMA_AUDIO_PAYLOAD *)payload;
            return (dword)m_soundService->PlaySoundByName(audioPayload->m_fileName, 0, audioPayload->m_soundFlags | 2);
        }
        default:
            return -1;
    }
}

dword CINEMA_FRAME::Advance(float *time)
{
    dword eventResult = 0;
    int nextRecordTime = m_nextTime;
    if (nextRecordTime < 0)
        return 0;
    if ((int)*time < nextRecordTime)
        return 0;

    CINEMA_RECORD record = *m_cursor;
    m_cursor = m_cursor->AfterHeader();

    if (record.type == CINEMA_EVENT_TIME_STEP)
    {
        *time = *time + 1.0f;
        m_time += 66;
    }
    else if ((int)record.size > 0)
    {
        eventResult = ApplyEvent(record, m_cursor->Bytes());
        m_cursor = m_cursor->Advance(record.size);
    }
    else
    {
        eventResult = ApplyEvent(record, 0);
    }

    m_recordIndex++;
    if (m_recordIndex >= m_eventCount)
        m_nextTime = -1;
    else
        m_nextTime = m_cursor->time;
    return eventResult;
}

dword CINEMA_FRAME::ApplyEvent(CINEMA_RECORD record, void *payload)
{
    switch (record.type)
    {
        case CINEMA_EVENT_TIME_STEP:
            m_time += 66;
            break;
        case CINEMA_EVENT_LOAD_MODEL:
            LoadModel(payload);
            return 0;
        case CINEMA_EVENT_INIT_SKY:
            if ((long)m_api->FindEntityByName("coordinator", 0) < 0)
                m_api->CreateEntityDefault("coordinator", 0, 0);
            if ((long)m_api->FindEntityByName("sky", 0) < 0)
                m_api->CreateEntityDefault("sky", 4, 0);
            if ((long)m_api->FindEntityByName("cinemasun", 0) < 0)
                m_api->CreateEntityDefault("cinemasun", 5, 0);
            return 0;
        case CINEMA_EVENT_INIT_SEA:
        {
            if ((long)m_api->FindEntityByName("coordinator", 0) < 0)
                m_api->CreateEntityDefault("coordinator", 0, 0);
            long cinemaSunId = (long)m_api->FindEntityByName("cinemasun", 0);
            if (cinemaSunId < 0)
            {
                cinemaSunId = (long)m_api->CreateEntityDefault("cinemasun", 5, 0);
            }
            if ((long)m_api->FindEntityByName("sea", 0) < 0)
                m_api->CreateEntityDefault("sea", 30, 0);
            if ((long)m_api->FindEntityByName("sky", 0) < 0)
                m_api->CreateEntityDefault("sky", 4, 0);
            m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)cinemaSunId, 0, (char *)&g_emptyFormatCinemaSun);
            GAME_ENTITY *sunModel = (GAME_ENTITY *)m_api->GetEntity((dword)cinemaSunId);
            if (sunModel)
                sunModel->Realize(50, (dword)m_view);
            return 0;
        }
        case CINEMA_EVENT_SHADER_SPEED:
        {
            if (record.size != 4)
                return 0;
            const CINEMA_INT_PAYLOAD *speedPayload = (const CINEMA_INT_PAYLOAD *)payload;
            int speedValue = speedPayload->value;
            dword shaderId = m_api->CreateEntityDefault("shader", 0x200, 0);
            int direction = (speedValue > 0) ? -1 : 1;
            m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, shaderId, 0, "lll", direction, 1, 1000 * abs(speedValue));
            return 0;
        }
        case CINEMA_EVENT_CREATE_BINOCULAR:
            m_api->CreateEntityDefault("binokular", 0x200, 0);
            return 0;
        case CINEMA_EVENT_SHADER_SPEED_SCALED:
        {
            dword shaderId = m_api->CreateEntityDefault("shader", 0x200, 0);
            const CINEMA_SPEED_PAYLOAD *speedPayload = (const CINEMA_SPEED_PAYLOAD *)payload;
            int speedValue = speedPayload->value;
            int direction = (speedValue > 0) ? -1 : 1;
            m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, shaderId, 0, "lll", direction, speedPayload->m_applyAlpha,
                                1000 * abs(speedValue));
            return 0;
        }
        case CINEMA_EVENT_SHADER_SPEED_UNSCALED:
        {
            dword shaderId = m_api->CreateEntityDefault("shader", 0x200, 0);
            const CINEMA_SPEED_PAYLOAD *speedPayload = (const CINEMA_SPEED_PAYLOAD *)payload;
            int speedValue = speedPayload->value;
            int direction = (speedValue > 0) ? -1 : 1;
            m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, shaderId, 0, "lll", direction, speedPayload->m_applyAlpha,
                                abs(speedValue));
            return 0;
        }
        case CINEMA_EVENT_CREATE_FLAG:
        {
            dword flagId = m_api->CreateEntityDefault("flag", 10, 0);
            GAME_ENTITY *flagEntity = (GAME_ENTITY *)m_api->GetEntity(flagId);
            if (!flagEntity)
                return 0;
            const CINEMA_CREATE_FLAG_PAYLOAD *flagPayload = (const CINEMA_CREATE_FLAG_PAYLOAD *)payload;
            dword texture = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_TEXTURE, flagPayload->name);
            m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, flagId, 0, "bw", 75, texture & 0xFFFF);
            m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, flagId, 0, "b", 79);
            long coordId = (long)m_api->FindEntityByName("coordinator", "coordinator");
            if (coordId >= 0)
            {
                COORDINATOR *coord = (COORDINATOR *)m_api->GetEntity((dword)coordId);
                if (coord)
                    coord->SetFloat(1, flagPayload->m_angleOffset.floatValue);
            }
            m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, flagId, 0, "bf", 76,
                                (double)flagPayload->m_angleOffset.floatValue);
            if (flagPayload->linkTargetId < 0)
            {
                flagEntity->m_pos.x = flagPayload->position.x;
                flagEntity->m_pos.y = flagPayload->position.y;
                flagEntity->m_pos.z = flagPayload->position.z;
                flagEntity->m_radius *= 10.0f;
            }
            else
            {
                flagEntity->m_radius *= 30.0f;
                dword linkerId = m_api->CreateEntityDefault("Linker", 9, 0);
                m_api->Send_Message(MSG_ENGINE_SET_DATA, linkerId, 0, "llfff", m_modelIdA,
                                    (dword)flagPayload->linkTargetId, (double)flagPayload->position.x,
                                    (double)flagPayload->position.y, (double)flagPayload->position.z);
                m_api->LinkEntity(flagId, linkerId);
            }
            return 0;
        }
        case CINEMA_EVENT_ACTIVATE_MODEL:
        {
            dword eventId = ((const CINEMA_ID_PAYLOAD *)payload)->id;
            GAME_ENTITY *model = (GAME_ENTITY *)m_api->GetEntity(eventId);
            if (!model)
                return 0;
            model->m_active = 1;
            return 0;
        }
        case CINEMA_EVENT_CREATE_FIRE_B:
        {
            if (m_timeOfDay <= 19.0f && m_timeOfDay >= 6.0f)
                return 0;
            dword groupId = m_api->CreateEntityDefault("Fakels_Group", 32, 0);
            m_api->Send_Message(MSG_ENGINE_SET_DATA, groupId, 0, "ss_ff_fff_l_f", sizeof("lml") - 1, "lml",
                                strlen("fire1.tga"), "fire1.tga", 3.0f, 0.01f, 0.9f, 0.36f, 0.1f, m_modelTexB, 0.2f);
            dword candleId = m_api->CreateEntityDefault("Fire_Candle2", 32, 0);
            m_api->Send_Message(MSG_ENGINE_SET_DATA, candleId, 0, "fffl", 0.0f, 0.0f, 0.0f, m_modelTexB);
            return 0;
        }
        case CINEMA_EVENT_CREATE_FIRE_A:
        {
            if (m_timeOfDay <= 19.0f && m_timeOfDay >= 6.0f)
                return 0;
            dword groupId = m_api->CreateEntityDefault("Fakels_Group", 32, 0);
            m_api->Send_Message(MSG_ENGINE_SET_DATA, groupId, 0, "ss_ff_fff_l_f", sizeof("fkl") - 1, "fkl",
                                strlen("fire1.tga"), "fire1.tga", 3.0f, 0.01f, 0.9f, 0.36f, 0.1f, m_modelTexA, 0.2f);
            return 0;
        }
        case CINEMA_EVENT_CREATE_FIRE_CUSTOM:
        {
            if (m_timeOfDay <= 19.0f && m_timeOfDay >= 6.0f)
                return 0;
            dword groupId = m_api->CreateEntityDefault("Fakels_Group", 32, 0);
            CINEMA_CREATE_FIRE_CUSTOM_PAYLOAD *eventPayload = (CINEMA_CREATE_FIRE_CUSTOM_PAYLOAD *)payload;
            dword modelTexture = eventPayload->m_modelSelector ? m_modelTexA : m_modelTexB;
            m_api->Send_Message(MSG_ENGINE_SET_DATA, groupId, 0, "ss_ff_fff_l_f", sizeof(eventPayload->m_tag) - 1,
                                eventPayload->m_tag, strlen(eventPayload->m_textureName), eventPayload->m_textureName,
                                (double)eventPayload->m_exponent, (double)eventPayload->m_scale,
                                (double)eventPayload->m_red, (double)eventPayload->m_green,
                                (double)eventPayload->m_blue, modelTexture, (double)eventPayload->m_verticalOffset);
            return 0;
        }
        case CINEMA_EVENT_SET_SUN_PARAMS:
        {
            if ((long)m_api->FindEntityByName("coordinator", 0) < 0)
                m_api->CreateEntityDefault("coordinator", 0, 0);
            long cinemaSunId = (long)m_api->FindEntityByName("cinemasun", 0);
            if (cinemaSunId < 0)
                cinemaSunId = (long)m_api->CreateEntityDefault("cinemasun", 5, 0);
            m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)cinemaSunId, 0, "s", sizeof(CINEMASUN_COMPACT_STATE),
                                (char *)payload);
            m_timeOfDay = 0.0f;
            return 0;
        }
        case CINEMA_EVENT_SET_SUN_PRESET:
        {
            long cinemaSunId = (long)m_api->FindEntityByName("cinemasun", 0);
            m_api->Send_Message(MSG_ENGINE_SET_DATA, (dword)cinemaSunId, 0, "s", sizeof(CINEMASUN_MESSAGE_SEA),
                                (char *)payload);
            return 0;
        }
        case CINEMA_EVENT_SET_TIME_OF_DAY:
        {
            if ((long)m_api->FindEntityByName("coordinator", 0) < 0)
                m_api->CreateEntityDefault("coordinator", 0, 0);
            long cinemaSunId = (long)m_api->FindEntityByName("cinemasun", 0);
            if (cinemaSunId < 0)
                cinemaSunId = (long)m_api->CreateEntityDefault("cinemasun", 5, 0);
            m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, (dword)cinemaSunId, 0, "ffl",
                                (double)((const CINEMA_FLOAT_PAYLOAD *)payload)->value, 0.0f, -1);
            m_timeOfDay = ((const CINEMA_FLOAT_PAYLOAD *)payload)->value;
            return 0;
        }
        case CINEMA_EVENT_SET_TIME_FROM_PLAYER:
        {
            long cinemaSunId = (long)m_api->FindEntityByName("cinemasun", 0);
            VAPI *view = (VAPI *)m_api->GetCoreInterface(-1);
            PLAYER *timeObject = 0;
            if (view)
            {
                timeObject = (PLAYER *)view->Send_Message(MSG_CORE_GET_PLAYER, 5, 0, 0);
            }
            if (timeObject)
            {
                m_timeOfDay =
                    (float)timeObject->m_date.m_time.m_minute * 0.016666668f + timeObject->m_date.m_time.m_hour;
                if (cinemaSunId >= 0)
                {
                    m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, (dword)cinemaSunId, 0, "f", (double)m_timeOfDay);
                    return 0;
                }
            }
            else if (cinemaSunId >= 0)
            {
                m_api->Send_Message(MSG_ENGINE_SET_PARAMETER, (dword)cinemaSunId, 0, "f", 12.0f);
                return 0;
            }
            return 0;
        }
        case CINEMA_EVENT_SET_FOV:
            m_fovDegrees = ((const CINEMA_FLOAT_PAYLOAD *)payload)->value;
            return 0;
        case CINEMA_EVENT_PLAY_SOUND:
            if ((int)record.size == 36)
            {
                const CINEMA_AUDIO_PAYLOAD *audioPayload = (const CINEMA_AUDIO_PAYLOAD *)payload;
                m_soundService->PlaySoundByName(audioPayload->m_fileName, 0, audioPayload->m_soundFlags);
            }
            else if ((int)record.size == 4)
            {
                const CINEMA_INT_PAYLOAD *intPayload = (const CINEMA_INT_PAYLOAD *)payload;
                int value = intPayload->value;
                if (value < 0)
                    return 0;
                m_soundService->PlaySoundByName(0, 0, (dword)(-value));
            }
            return 0;
        case CINEMA_EVENT_PLAY_MUSIC:
        {
            const CINEMA_AUDIO_PAYLOAD *audioPayload = (const CINEMA_AUDIO_PAYLOAD *)payload;
            m_soundService->PlayMusic((char *)audioPayload->m_fileName, audioPayload->m_musicLoop);
        }
            return 0;
        case CINEMA_EVENT_SPAWN_BLOOD:
        {
            dword bloodId = m_api->CreateEntityDefault("blood", 40, 0);
            m_api->Send_Message(MSG_BLOOD_SPAWN, bloodId, m_modelIdA, (char *)&g_emptyFormatBloodSpawn);
            return 0;
        }
        case CINEMA_EVENT_CREATE_CLOUDS:
        {
            const CINEMA_CREATE_CLOUDS_PAYLOAD *eventPayload = (const CINEMA_CREATE_CLOUDS_PAYLOAD *)payload;
            dword cloudId = m_api->CreateEntityDefault("canclouds", 40, 0);
            m_api->Send_Message(MSG_ENGINE_SET_DATA, cloudId, 0, "ffffff", (double)eventPayload->m_offsetX,
                                (double)eventPayload->m_offsetY, (double)eventPayload->m_offsetZ,
                                (double)eventPayload->m_elevation, (double)eventPayload->m_angle,
                                (double)eventPayload->unk_14);
            return 0;
        }
        case CINEMA_EVENT_CREATE_EXPLOSION:
        {
            float posX = ((const CVECTOR *)payload)->x;
            float posY = ((const CVECTOR *)payload)->y;
            float posZ = ((const CVECTOR *)payload)->z;
            CVECTOR sourcePosition;
            sourcePosition.x = posX;
            sourcePosition.y = posY;
            sourcePosition.z = posZ;
            CVECTOR position = sourcePosition;
            dword explosionId = m_api->CreateEntityDefault("explosion_x", 45, 0);
            m_api->Send_Message(MSG_ENGINE_SET_DATA, explosionId, 0, "s", sizeof(position), (char *)&position);
            return 0;
        }
        case CINEMA_EVENT_SET_CAMERA_OFFSET_Y:
            m_offsetY = ((const CINEMA_FLOAT_PAYLOAD *)payload)->value;
            return 0;
        case CINEMA_EVENT_FINISH:
            m_done = 1;
            return 0;
        case CINEMA_EVENT_SET_GAMMA:
            m_renderService->SetGamma(((const CINEMA_FLOAT_PAYLOAD *)payload)->value);
            return 0;
        case CINEMA_EVENT_ENABLE_FLICKER:
            m_flicker = 1;
            return 0;
        case CINEMA_EVENT_DISABLE_FLICKER:
            m_flicker = 0;
            return 0;
        default:
            break;
    }
    return record.type;
}

void CINEMA_FRAME::LoadModel(void *payload)
{
    if (!payload)
        return;

    const CINEMA_MODEL_RECORD *recordPtr = (const CINEMA_MODEL_RECORD *)payload;
    CINEMA_MODEL_RECORD record = *recordPtr;

    char Filename[CINEMA_PATH_CAPACITY];
    char Ext[CINEMA_PATH_CAPACITY];
    int isVariantA = 0;
    memset(Filename, 0, sizeof(Filename));
    memset(Ext, 0, sizeof(Ext));
    _splitpath(record.path, 0, 0, Filename, Ext);

    int nameLength = (int)strlen(Filename);
    if (nameLength >= 2 && Filename[nameLength - 1] == 'a' && Filename[nameLength - 2] == '_')
    {
        isVariantA = 1;
    }

    long modelId = (long)m_api->CreateEntityDefault("model", 3, 0);
    if (modelId < 0)
        return;
    GAME_ENTITY *model = (GAME_ENTITY *)m_api->GetEntity((dword)modelId);
    if (!model)
        return;

    if (isVariantA)
    {
        model->m_flags &= ~0x400;
        model->m_flags |= 0x802;
    }
    else
    {
        model->m_flags |= 0x402;
    }

    dword texture = m_api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, record.path);
    model->m_handle = texture;
    if (isVariantA)
    {
        m_modelTexA = texture;
        m_modelIdA = modelId;
    }
    else
    {
        m_modelTexB = texture;
    }

    SERVICE *service = m_renderService;
    float boundsZ, boundsY, boundsX;
    {
        float sourceZ = model->m_boundsA.z;
        boundsZ = sourceZ;
    }
    {
        float sourceY = model->m_boundsA.y;
        boundsY = sourceY;
    }
    {
        float sourceX = model->m_boundsA.x;
        boundsX = sourceX;
    }
    model->m_radius = (service->GetBounds(texture, &model->m_boundsB.x, &model->m_boundsA.x)
                       + (float)sqrt(boundsX * boundsX + boundsY * boundsY + boundsZ * boundsZ))
                      * 15.0f;
    memset(&model->unk_128, 0, sizeof(model->unk_128));
    model->m_pos.x = record.pos.x;
    model->m_pos.y = record.pos.y;
    model->m_pos.z = record.pos.z;
    model->m_dir.x = record.rot.x;
    model->m_dir.y = record.rot.y;
    model->m_dir.z = record.rot.z;

    if (isVariantA)
    {
        dword vertexData, triangleData;
        m_renderService->GetTrack((dword)&vertexData, (dword)&triangleData, m_modelTexA, 109);
        m_renderService->ComputeAnimation(m_modelTexA, 0.0f);
        long alphaId = (long)m_api->FindEntityByName("alphablender", 0);
        if (alphaId < 0)
            return;
        ALPHABLENDER_ITEM *alpha =
            (ALPHABLENDER_ITEM *)m_api->Send_Message(MSG_ALPHABLENDER_CREATE_ITEM, (dword)alphaId, 0, "l", 0);
        if (!alpha)
        {
            return;
        }
        alpha->Load(model->m_handle);
        alpha->SetMatrix(&model->m_matrix);
    }
    else
    {
        long alphaId = (long)m_api->FindEntityByName("alphablender", 0);
        if (alphaId < 0)
            return;
        ALPHABLENDER_ITEM *alpha =
            (ALPHABLENDER_ITEM *)m_api->Send_Message(MSG_ALPHABLENDER_CREATE_ITEM, (dword)alphaId, 0, "l", 0);
        if (!alpha)
        {
            return;
        }
        alpha->Load(model->m_handle);
        alpha->SetMatrix(&model->m_matrix);
    }
}

void CINEMA_FRAME::UpdateModel()
{
    if (!m_tracks)
        return;

    int trackIndex = m_time / 66;
    if (trackIndex >= m_trackCount - 1)
        return;

    int frameRemainder = m_time % 66;
    float blend = (float)frameRemainder * 0.015151516f;
    float positionX, positionY, positionZ, rotationX, rotationY;

    positionX = Lerp(blend, m_tracks[trackIndex].x, m_tracks[trackIndex + 1].x);
    positionY = Lerp(blend, m_tracks[trackIndex].y, m_tracks[trackIndex + 1].y);
    positionZ = Lerp(blend, m_tracks[trackIndex].z, m_tracks[trackIndex + 1].z);
    rotationX = LerpAngle(blend, m_tracks[trackIndex].rotX, m_tracks[trackIndex + 1].rotX);
    rotationY = LerpAngle(blend, m_tracks[trackIndex].rotY, m_tracks[trackIndex + 1].rotY);

    GAME_ENTITY *model = (GAME_ENTITY *)m_api->GetEntity(m_modelId);
    if (!model)
        return;

    model->m_pos.x = positionX;
    model->m_pos.y = positionY + m_offsetY;
    model->m_pos.z = positionZ;
    model->m_dir.x = rotationX;
    model->m_dir.y = rotationY;
}

int CINEMA_FRAME::GetRatio(float *out)
{
    *out = 0.0f;
    int currentFrame = m_time / 66;
    CINEMA_RECORD *record = m_records;
    if (!record)
        return 0;
    if (m_eventCount <= 0)
        return 0;

    for (int recordIndex = 0; recordIndex < m_eventCount; ++recordIndex)
    {
        if (record->time > currentFrame)
            return 0;
        if (record->type == CINEMA_EVENT_SHADER_SPEED)
        {
            int speed = ((const CINEMA_SPEED_PAYLOAD *)record->Payload())->value;
            int duration = 15 * abs(speed);
            if (record->time + duration > currentFrame)
            {
                *out = (float)(currentFrame - record->time) / (float)duration;
                if (speed > 0)
                    *out = 1.0f - *out;
                return 1;
            }
        }
        else if (record->type == CINEMA_EVENT_SHADER_SPEED_SCALED)
        {
            int speed = ((const CINEMA_SPEED_PAYLOAD *)record->Payload())->value;
            int duration = 15 * abs(speed);
            if (record->time + duration > currentFrame)
            {
                *out = (float)(currentFrame - record->time) / (float)duration;
                if (speed > 0)
                    *out = 1.0f - *out;
                return 1;
            }
        }
        if ((int)record->size > 0)
            record = record->Next();
        else
            record = record->AfterHeader();
    }
    return 0;
}

void CINEMA_FRAME::Cleanup()
{
    if (!m_records)
        return;
    if (m_eventCount <= 0)
        return;

    CINEMA_RECORD *recordCursor = m_records;
    for (int recordIndex = 0; recordIndex < m_eventCount; ++recordIndex)
    {
        CINEMA_RECORD *record = recordCursor;
        if (record->type == CINEMA_EVENT_PLAY_SOUND)
            m_soundService->ReleaseSound(((CINEMA_EVENT_RECORD *)record)->eventId);
        if ((int)record->size > 0)
            recordCursor = record->Next();
        else
            recordCursor = record->AfterHeader();
    }
}

float CINEMA_FRAME::Lerp(float blend, float start, float end)
{
    return (end - start) * blend + start;
}

float CINEMA_FRAME::LerpAngle(float blend, float startAngle, float endAngle)
{
    float delta = endAngle - startAngle;
    if (delta < -3.1415f)
        delta = delta + 6.283f;
    if (delta > 3.1415f)
        delta = delta - 6.283f;
    return delta * blend + startAngle;
}

long CINEMA_FRAME::Execute(dword delta)
{
    if (!m_state || m_done)
        return 0;

    if (m_state == CINEMA_FRAME_STATE_START)
    {
        m_state = CINEMA_FRAME_STATE_ACTIVE;
        ENGINE_CAMERA_RECORD view;
        view.m_flags = 9;
        view.m_rect = m_rect;
        view.m_fov = m_fovDegrees;
        view.m_fov *= 0.017452778f;
        m_api->UpdateCamera((dword)m_view, &view);
    }

    m_time += (int)delta;
    float frameTime = (float)m_time * 0.015151516f;
    dword eventResult = Advance(&frameTime);
    UpdateModel();

    if ((float)m_trackCount > frameTime)
    {
        m_renderService->ComputeAnimation(m_modelTexA, frameTime);
    }
    else if (m_nextTime < 0 && !m_holdLastFrame)
    {
        m_done = 1;
    }

    if (m_flicker)
    {
        GAME_ENTITY *model = (GAME_ENTITY *)m_api->GetEntity(m_modelIdA);
        if (model)
        {
            model->unk_E4 = 100.0f;
        }
    }
    return eventResult;
}

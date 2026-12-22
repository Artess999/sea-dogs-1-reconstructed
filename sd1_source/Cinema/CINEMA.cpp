#include <windows.h>
#include "vec3.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fstream.h>
#include "CINEMA.h"
#include "message_cursor.h"

static int g_previousFrameIndex = -1;
static int g_transitionTimer = 1000;
static char g_strL[] = "l";
static char g_strL_2[] = "l";
static char g_strL_3[] = "l";
static char g_strShader[] = "shader";
static char g_strLll[] = "lll";
static char g_strL_4[] = "l";
static char g_strShader_2[] = "shader";
static char g_strLll_2[] = "lll";
static char g_strResourceDesc[] = "Resource\\Desc\\";
static char g_strAniExt[] = ".ani";
static char g_strResourceDesc_2[] = "Resource\\Desc\\";
static char g_strAniExt_2[] = ".ani";
static char g_strResourceDesc_3[] = "Resource\\Desc\\";
static char g_strAniExt_3[] = ".ani";
static char g_strResourceDesc_4[] = "Resource\\Desc\\";
static char g_strAniExt_4[] = ".ani";
static char g_strShader_3[] = "shader";
static char g_strLll_3[] = "lll";
static char g_strModel[] = "model";
static char g_strAlphaBlender[] = "alphablender";
static char g_strSky[] = "sky";
static char g_strCinemaSun[] = "cinemasun";
static char g_strSea[] = "sea";
static char g_strCoordinator[] = "coordinator";
static char g_strBinokular[] = "binokular";
static char g_strShader_4[] = "shader";
static char g_strAlphaBlender_2[] = "alphablender";
static char g_strFirePlace2[] = "FirePlace2";
static char g_strColorWhite[] = "ffffff";
static char g_strFfl[] = "ffl";
static char g_strCoordinator_2[] = "coordinator";
static char g_strCoordinator_3[] = "coordinator";
static char g_strSky_2[] = "sky";
static char g_strSky_3[] = "sky";
static char g_strCinemaSun_2[] = "cinemasun";
static char g_strCinemaSun_3[] = "cinemasun";
static char g_strCoordinator_4[] = "coordinator";
static char g_strCoordinator_5[] = "coordinator";
static char g_strCinemaSun_4[] = "cinemasun";
static char g_strCinemaSun_5[] = "cinemasun";
static char g_strSea_2[] = "sea";
static char g_strSea_3[] = "sea";
static char g_strSky_4[] = "sky";
static char g_strSky_5[] = "sky";
static char g_strShader_5[] = "shader";
static char g_strLll_4[] = "lll";
static char g_strBinokular_2[] = "binokular";
static char g_strShader_6[] = "shader";
static char g_strLll_5[] = "lll";
static char g_strShader_7[] = "shader";
static char g_strLll_6[] = "lll";
static char g_strFlag[] = "flag";
static char g_strBw[] = "bw";
static char g_strB[] = "b";
static char g_strCoordinator_6[] = "coordinator";
static char g_strCoordinator_7[] = "coordinator";
static char g_strBf[] = "bf";
static char g_strLinker[] = "Linker";
static char g_strLlfff[] = "llfff";
static char g_strFakelsGroup[] = "Fakels_Group";
static char g_strFireTexture[] = "fire1.tga";
static char g_strFireTexture_2[] = "fire1.tga";
static char g_strLml[] = "lml";
static char g_strEffectFormat[] = "ss_ff_fff_l_f";
static char g_strFireCandle2[] = "Fire_Candle2";
static char g_strFffl[] = "fffl";
static char g_strFakelsGroup_2[] = "Fakels_Group";
static char g_strFireTexture_3[] = "fire1.tga";
static char g_strFireTexture_4[] = "fire1.tga";
static char g_strFkl[] = "fkl";
static char g_strEffectFormat_2[] = "ss_ff_fff_l_f";
static char g_strFakelsGroup_3[] = "Fakels_Group";
static char g_strEffectFormat_3[] = "ss_ff_fff_l_f";
static char g_strCoordinator_8[] = "coordinator";
static char g_strCoordinator_9[] = "coordinator";
static char g_strCinemaSun_6[] = "cinemasun";
static char g_strCinemaSun_7[] = "cinemasun";
static char g_strS[] = "s";
static char g_strCinemaSun_8[] = "cinemasun";
static char g_strS_2[] = "s";
static char g_strCoordinator_10[] = "coordinator";
static char g_strCoordinator_11[] = "coordinator";
static char g_strCinemaSun_9[] = "cinemasun";
static char g_strCinemaSun_10[] = "cinemasun";
static char g_strFfl_2[] = "ffl";
static char g_strCinemaSun_11[] = "cinemasun";
static char g_strF[] = "f";
static char g_strF_2[] = "f";
static char g_strBlood[] = "blood";
static char g_strCanClouds[] = "canclouds";
static char g_strColorWhite_2[] = "ffffff";
static char g_strExplosionX[] = "explosion_x";
static char g_strS_3[] = "s";
static char g_strModel_2[] = "model";
static char g_strAlphaBlender_3[] = "alphablender";
static char g_strL_5[] = "l";
static char g_strAlphaBlender_4[] = "alphablender";
static char g_strL_6[] = "l";

static dword g_unk_DFFC;
static dword g_emptyFormat;
static dword g_emptyFormat_2;

// ---------------------------------------------------------------------------
// CINEMA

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
        m_soundService->ReleaseSound((dword)-1);

    if (m_data)
        operator delete(m_data);

    VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
    if (m_firstId >= 0)
        view->DestroyCore((dword)m_firstId);

    for (int idIndex = 0; idIndex < m_frameCount; ++idIndex)
    {
        if (m_ids[idIndex] >= 0)
            view->DestroyCore((dword)m_ids[idIndex]);
    }

    view->Send_Message(3021, 5, 0, g_strL_2, 0);
}

dword CINEMA::Init(void *api)
{
    m_api = (VAPI *)api;
    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);

    memset(m_frames, 0, 0x80);
    m_frameCount = 0;
    m_data = 0;
    m_nextRecordTime = -1;
    unk_124 = -1;
    m_cursor = 0;
    m_recordCount = 0;
    m_recordIndex = 0;
    m_firstId = -1;
    unk_1B8 = 0;
    m_currentFrame = 0;
    m_elapsedTime = 0;
    unk_1C0 = 0;
    m_state = 0;
    unk_1C8 = 0;
    m_seekTime = 0;
    m_effectState = 0;
    m_keepResources = 0;

    for (int idIndex = 0; idIndex < 32; ++idIndex)
        m_ids[idIndex] = -1;

    int entityCount = (int)m_api->GetCameraCount();
    if (entityCount > 0)
    {
        for (int entityIndex = 0; entityIndex < entityCount; ++entityIndex)
            m_api->RemoveCamera(entityIndex);
    }

    VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
    view->Send_Message(3021, 5, 0, g_strL, 1);
    return 1;
}

long CINEMA::Realize(dword wParam, long lParam)
{
    return 1;
}

dword CINEMA::ProcessMessage(dword message, dword wParam, dword lParam)
{
    if (message != 0x100)
    {
        if (message == 0x201)
            StartEffect(2);
    }
    else if (wParam == 0x1B)
    {
        StartEffect(2);
    }
    return 1;
}

dword CINEMA::ProcessMessage(LPBYTE pData)
{
    MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pData)->head;
    if (head.type == 0x0E)
    {
        int count = (int)((MESSAGE_CURSOR *)pData)->payload.word.word0;
        if (count > 0 && count < 0x80)
        {
            char buffer[0x80];
            memcpy(buffer, &((MESSAGE_CURSOR *)pData)->payload.word.word1, count);
            Load(buffer);
            m_renderService->SetGamma(0.1f);
        }
    }
    return 1;
}

// 0x10001910
void CINEMA::Load(const char *name)
{
    VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
    view->SetCoreState(m_api->GetLayerId(), 0, 1, 0);

    char path[256];
    memset(path, 0, sizeof(path));
    strcpy(path, g_strResourceDesc);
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
        m_state = 2;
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
        m_recordCount = header.recordCount;
        m_state = 1;
        file.close();
    }
}

// 0x100012e0
dword CINEMA::Execute(dword delta)
{
    if (m_state == 0)
        return 1;
    if (m_state == 1)
    {
        if (!Seek(m_seekTime))
            return 1;
        m_state++;
        if (g_transitionTimer < 0)
            g_transitionTimer = 1000;

        VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
        for (int frameIndex = m_currentFrame; frameIndex < m_frameCount; ++frameIndex)
        {
            CINEMA_FRAME *frame = m_frames[frameIndex];
            if (frame)
                frame->m_state = 1;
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

    if (m_effectState == 1)
    {
        m_effectState = 2;
        g_transitionTimer = 900;
    }

    if (m_effectState)
        g_transitionTimer -= delta;

    if (m_state == 2)
    {
        m_state = 3;
        VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
        for (int frameIndex = m_currentFrame; frameIndex < m_frameCount; ++frameIndex)
        {
            CINEMA_FRAME *frame = m_frames[frameIndex];
            if (frame)
                frame->m_state = 1;
            if (frameIndex == 0)
                view->SetCoreState(m_api->GetLayerId(), 0, 0, 0);
            else if (frameIndex == m_currentFrame)
                view->SetCoreState((dword)m_ids[frameIndex], 0, 0, 0);
            else
                view->SetCoreState((dword)m_ids[frameIndex], 1, 1, 0);
        }
    }

    if (!unk_1C0)
    {
        m_elapsedTime += delta;
        CINEMA_FRAME *frame = m_frames[m_currentFrame];
        int frameResult = 0;
        if (frame)
            frameResult = frame->Execute(delta);
        int previousFrame = m_currentFrame;
        if (frameResult)
        {
            if (frameResult > 0)
                Dispatch(frameResult, 0);
            if (m_currentFrame != previousFrame)
                m_frames[m_currentFrame]->Execute(delta);
            if (frameResult < 0)
            {
                m_seekTime = -frameResult;
                Next(-frameResult);
                return 1;
            }
        }
        if (m_frames[m_currentFrame]->m_done || (m_effectState && g_transitionTimer < 0))
        {
            StartEffect(1);
        }
    }
    return 1;
}

// 0x10001670
void CINEMA::StartEffect(int mode)
{
    VAPI *api;

    // Forward cleanup exit: both state-1 and low-ratio paths restore the view.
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
            m_effectState = 1;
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
                dword shaderId = api->FindEntityByName(g_strShader, 0);
                api->Send_Message(0x0D, shaderId, 0, g_strLll, -1, 1, timeout);
                api->Send_Message(16454, shaderId, 0, g_strL_4, timeout - 1000);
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
        dword shaderId = api->CreateEntityDefault(g_strShader_2, 0x200, 0);
        api->Send_Message(0x0D, shaderId, 0, g_strLll_2, -1, 1, 1000);
        return;
    }

finish:
    VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
    m_api->RemoveCamera((dword)m_frames[m_currentFrame]->m_view);
    m_frames[m_currentFrame]->m_view = -1;
    view->Send_Message(3021, 5, 0, g_strL_3, 0);
    view->Send_Command(3025, 5, 0, (char *)&g_unk_DFFC);
    m_api->Send_Command(0x0C, 0, unk_04, 0);
}

// 0x10001af0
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
    if (m_recordIndex >= m_recordCount)
    {
        m_nextRecordTime = -1;
        return 1;
    }
    m_nextRecordTime = m_cursor->time;
    return 0;
}

// 0x10001860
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
    if (m_recordIndex >= m_recordCount)
    {
        m_nextRecordTime = -1;
        return 1;
    }
    m_nextRecordTime = m_cursor->time;
    return 1;
}

// 0x10001bb0
struct CINEMA_DISPATCH_LOCALS
{
    long screenSize[2];
    CINEMA_VIEW view;
    char path[256];
};

void CINEMA::Dispatch(dword eventType, const void *data)
{
    CINEMA_DISPATCH_LOCALS local;

    switch (eventType)
    {
        case 0:
            if (!data)
                break;
            memset(local.path, 0, sizeof(local.path));
            strcpy(local.path, g_strResourceDesc_2);
            strcat(local.path, (const char *)data);
            if (!strrchr(local.path, '.'))
                strcat(local.path, ".ani");
            CreateFrameA(local.path);
            break;

        case 8:
            if (!data)
                break;
            memset(local.path, 0, sizeof(local.path));
            strcpy(local.path, g_strResourceDesc_3);
            strcat(local.path, (const char *)data);
            if (!strrchr(local.path, '.'))
                strcat(local.path, ".ani");
            CreateFrameB(local.path);
            break;

        case 19:
            if (!data)
                break;
            memset(local.path, 0, sizeof(local.path));
            strcpy(local.path, g_strResourceDesc_4);
            strcat(local.path, (const char *)data);
            if (!strrchr(local.path, '.'))
                strcat(local.path, ".ani");
            CreateFrameC(local.path);
            break;

        case 9:
        {
            const CINEMA_INT_PAYLOAD *modePayload = (const CINEMA_INT_PAYLOAD *)data;
            switch (modePayload->value)
            {
                case 0:
                {
                    unk_1B8 = 10;
                    m_api->GetScreenSize(local.screenSize);
                    VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
                    local.view.mode = 1;
                    if (m_currentFrame == 0)
                    {
                        CINEMA_FRAME *frame = m_frames[1];
                        frame->m_rect.left = local.screenSize[0];
                        frame->m_rect.right = local.screenSize[0] * 2;
                        local.view.rect = frame->m_rect;
                        m_viewObj->UpdateCamera((dword)frame->m_view, &local.view);
                        view->SetCoreState((dword)m_firstId, 0, 0, 0);
                    }
                    else
                    {
                        CINEMA_FRAME *frame = m_frames[0];
                        frame->m_rect.left = local.screenSize[0];
                        frame->m_rect.right = local.screenSize[0] * 2;
                        local.view.rect = frame->m_rect;
                        m_api->UpdateCamera((dword)frame->m_view, &local.view);
                        view->SetCoreState(m_api->GetLayerId(), 0, 0, 0);
                    }
                    break;
                }
                case 1:
                    unk_1B8 = 11;
                    break;
                default:
                    break;
            }
            break;
        }

        case 15:
        {
            m_currentFrame = 1;
            VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
            view->SetCoreState(m_api->GetLayerId(), 0, 1, 0);
            view->SetCoreState((dword)m_firstId, 0, 0, 0);
            break;
        }

        case 16:
        {
            m_currentFrame = 0;
            VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
            view->SetCoreState(m_api->GetLayerId(), 0, 0, 0);
            view->SetCoreState((dword)m_firstId, 1, 1, 0);
            break;
        }

        case 17:
        {
            int targetFrame = m_currentFrame + 1;
            if (!m_frames[targetFrame])
                break;
            VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
            if (m_currentFrame == 0)
                view->SetCoreState(m_api->GetLayerId(), 0, 1, 0);
            else
                view->SetCoreState((dword)m_ids[m_currentFrame], 1, 1, 0);
            view->SetCoreState((dword)m_ids[targetFrame], 0, 0, 0);
            g_previousFrameIndex = m_currentFrame;
            m_currentFrame = targetFrame;
            break;
        }

        case 18:
        {
            int targetFrame = m_currentFrame - 1;
            if (targetFrame < 0)
                break;
            if (!m_frames[targetFrame])
                break;
            VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
            view->SetCoreState((dword)m_ids[m_currentFrame], 1, 1, 0);
            if (targetFrame == 0)
                view->SetCoreState(m_api->GetLayerId(), 0, 0, 0);
            else
                view->SetCoreState((dword)m_ids[targetFrame], 0, 0, 0);
            m_currentFrame = targetFrame;
            break;
        }

        case 22:
        {
            int targetFrame = m_currentFrame + 2;
            if (!m_frames[targetFrame])
                break;
            VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
            if (m_currentFrame == 0)
                view->SetCoreState(m_api->GetLayerId(), 0, 1, 0);
            else
                view->SetCoreState((dword)m_ids[m_currentFrame], 1, 1, 0);
            view->SetCoreState((dword)m_ids[targetFrame], 0, 0, 0);
            m_currentFrame = targetFrame;
            break;
        }

        case 23:
        {
            VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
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
            m_state = 1;
            m_currentFrame = 1;
            break;
        }

        case 39:
            m_keepResources = 1;
            break;

        default:
            break;
    }
}

// 0x10002310
void CINEMA::CreateFrameA(const char *FileName)
{
    m_frames[0] = new CINEMA_FRAME;
    m_frames[0]->Init(m_api);
    m_frames[0]->OpenFile(FileName);
    m_frames[0]->m_keepFlag = m_keepResources;

    long screenSize[2];
    m_api->GetScreenSize(screenSize);
    int band = 17 * screenSize[1] / 100;
    m_frames[0]->m_rect.left = 0;
    m_frames[0]->m_rect.right = screenSize[0];
    m_frames[0]->m_rect.top = band;
    m_frames[0]->m_rect.bottom = screenSize[1] - band;

    CINEMA_VIEW frameView;
    frameView.mode = 5;
    frameView.rect.top = screenSize[1] - 3;
    frameView.rect.left = frameView.rect.top;
    frameView.rect.bottom = screenSize[1] - 1;
    frameView.rect.right = frameView.rect.bottom;
    frameView.handle = m_frames[0]->m_modelId;
    frameView.flag = -1;
    m_frames[0]->m_view = m_api->AddCamera(&frameView);

    VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
    view->SetCoreState(m_api->GetLayerId(), 0, 1, 0);
    m_renderService->ResetLayerLights();
    m_frameCount++;
    dword shaderId = m_api->CreateEntityDefault(g_strShader_3, 0x200, 0);
    m_api->Send_Message(0x0D, shaderId, 0, g_strLll_3, 1, 1, 1000);
}

// 0x100024d0
void CINEMA::CreateFrameB(const char *FileName)
{
    VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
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

    long screenSize[2];
    m_api->GetScreenSize(screenSize);
    int band = 17 * screenSize[1] / 100;
    m_frames[1]->m_rect.left = 0;
    m_frames[1]->m_rect.right = screenSize[0];
    m_frames[1]->m_rect.top = band;
    m_frames[1]->m_rect.bottom = screenSize[1] - band;

    CINEMA_VIEW frameView;
    frameView.mode = 5;
    frameView.rect.top = 10;
    frameView.rect.bottom = 12;
    frameView.rect.left = 50 * m_frameCount + 10;
    frameView.rect.right = frameView.rect.left + 2;
    frameView.handle = m_frames[1]->m_modelId;
    frameView.flag = -1;
    m_frames[1]->m_view = m_viewObj->AddCamera(&frameView);
    view->SetCoreState((dword)m_firstId, 1, 1, 0);
    m_frames[1]->m_renderService->ResetLayerLights();
    m_frameCount++;
}

// 0x10002680
void CINEMA::CreateFrameC(const char *FileName)
{
    if (m_frameCount >= 32)
        return;

    VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
    dword frameId = view->CreateCore(0);
    m_ids[m_frameCount] = frameId;
    if ((long)m_ids[m_frameCount] < 0)
        return;

    VAPI *viewObj = (VAPI *)view->GetCoreInterface(m_ids[m_frameCount]);
    m_frames[m_frameCount] = new CINEMA_FRAME;
    m_frames[m_frameCount]->Init(viewObj);
    m_frames[m_frameCount]->OpenFile(FileName);
    m_frames[m_frameCount]->m_keepFlag = m_keepResources;

    long screenSize[2];
    m_api->GetScreenSize(screenSize);
    int band = 17 * screenSize[1] / 100;
    m_frames[m_frameCount]->m_rect.left = 0;
    m_frames[m_frameCount]->m_rect.right = screenSize[0];
    m_frames[m_frameCount]->m_rect.top = band;
    m_frames[m_frameCount]->m_rect.bottom = screenSize[1] - band;

    CINEMA_VIEW frameView;
    frameView.mode = 5;
    frameView.rect.left = 50 * m_frameCount + 10;
    frameView.rect.top = screenSize[1] - 3;
    frameView.rect.right = frameView.rect.left + 2;
    frameView.rect.bottom = screenSize[1] - 1;
    frameView.handle = m_frames[m_frameCount]->m_modelId;
    frameView.flag = -1;
    m_frames[m_frameCount]->m_view = viewObj->AddCamera(&frameView);
    view->SetCoreState(m_ids[m_frameCount], 1, 1, 0);
    m_frames[m_frameCount]->m_renderService->ResetLayerLights();
    m_frameCount++;
}

// ---------------------------------------------------------------------------
// CINEMA_FRAME

CINEMA_FRAME::~CINEMA_FRAME()
{
    if (!m_keepFlag)
        Cleanup();

    long entityId;
    entityId = m_api->FindEntityByName(g_strSky, 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName(g_strCinemaSun, 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName(g_strSea, 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName(g_strCoordinator, 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName(g_strBinokular, 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName(g_strShader_4, 0);
    if (entityId >= 0)
        m_api->DeleteEntity(entityId);
    entityId = m_api->FindEntityByName(g_strAlphaBlender_2, 0);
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

dword CINEMA_FRAME::Init(void *api)
{
    m_api = (VAPI *)api;
    m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);
    m_soundService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);
    m_api->UnknownStub54(m_api->GetLayerId(), 1);

    m_view = -1;
    m_modelId = (dword)-1;
    m_nextTime = -1;
    unk_D4 = -1;
    m_modelTexB = -1;
    m_modelTexA = -1;
    m_trackCount = 0;
    m_tracks = 0;
    m_records = 0;
    m_time = 0;
    m_state = 0;
    m_done = 0;
    unk_B0 = 0;
    m_fovDegrees = 0.0f;
    m_offsetY = 0.0f;
    m_timeOfDay = 12.0f;
    m_flicker = 0;
    m_keepFlag = 0;

    m_modelId = m_api->CreateEntityDefault(g_strModel, 0x200, 0);
    CINEMA_MODEL_OBJ *model = (CINEMA_MODEL_OBJ *)m_api->GetEntity(m_modelId);
    if (model)
    {
        model->m_boundsB.z = 1.0f;
        model->m_boundsB.y = 1.0f;
        model->m_boundsB.x = 1.0f;
    }

    m_api->CreateEntityDefault(g_strAlphaBlender, 0x200, 0);
    VEC3 vectorA = {5.0f, 5.0f, 5.0f};
    VEC3 vectorB = {0.0f, 0.0f, 0.0f};
    m_soundService->SetSoundParams(FloatBitsToDword(vectorA.x), FloatBitsToDword(vectorA.y),
                                   FloatBitsToDword(vectorA.z), FloatBitsToDword(vectorB.x),
                                   FloatBitsToDword(vectorB.y), FloatBitsToDword(vectorB.z));
    return 1;
}

// 0x10002bb0
void CINEMA_FRAME::OpenFile(const char *FileName)
{
    ifstream file(FileName, 0xA0, filebuf::openprot);
    if (!file)
        return;

    CINEMA_HEADER header;
    file.read((char *)&header, 16);

    if (header.unk_00 == 0x10)
    {
        m_trackCount = header.trackCount;
        m_tracks = new CINEMA_TRACK_FRAME[m_trackCount];
        memset(m_tracks, 0, m_trackCount * sizeof(CINEMA_TRACK_FRAME));
        if (!m_tracks)
            m_trackCount = 0;
    }
    else
    {
        header.dataEnd = 0;
        header.trackCount = 0;
        file.seekg(header.unk_00);
    }

    long dataStart = file.tellg();
    dword dataSize = header.dataEnd - dataStart;
    byte *recordData = (byte *)operator new(dataSize);
    memset(recordData, 0, dataSize);
    file.read((char *)recordData, dataSize);
    ParseRecords(recordData, header.recordCount);
    operator delete(recordData);

    if (m_trackCount > 0)
    {
        file.seekg(header.dataEnd);
        file.read((char *)m_tracks, m_trackCount * sizeof(CINEMA_TRACK_FRAME));
    }

    CINEMA_MODEL_OBJ *model = (CINEMA_MODEL_OBJ *)m_api->GetEntity(m_modelId);
    if (model)
    {
        model->x = m_tracks[0].x;
        model->y = m_tracks[0].y;
        model->z = m_tracks[0].z;
        model->m_rotX = m_tracks[0].rotX;
        model->m_rotY = m_tracks[0].rotY;
        model->m_rotZ = m_tracks[0].rotZ;
    }
    file.close();
}

// 0x10002d90
void CINEMA_FRAME::ParseRecords(void *data, int count)
{
    CINEMA_RECORD *record;
    CINEMA_RECORD *sourceRecord;
    CINEMA_RECORD *destRecord;
    byte *payload;
    int totalSize = 0;

    m_recordCount = count;
    sourceRecord = (CINEMA_RECORD *)data;

    for (int i = count; i > 0; --i)
    {
        record = sourceRecord;
        sourceRecord = record->AfterHeader();
        if (record->size == 0)
        {
            payload = 0;
        }
        else
        {
            payload = sourceRecord->Bytes();
            sourceRecord = sourceRecord->Advance(record->size);
        }
        if (record->time == 0)
        {
            --m_recordCount;
            ApplyEvent(*record, payload);
        }
        totalSize += sizeof(CINEMA_RECORD);
        if (record->type == 10 || record->type == 13)
            totalSize += 4;
        else
            totalSize += record->size;
    }

    m_records = (CINEMA_RECORD *)operator new(totalSize);
    memset(m_records, 0, totalSize);

    destRecord = m_records;
    sourceRecord = (CINEMA_RECORD *)data;
    for (int j = count; j > 0; --j)
    {
        record = sourceRecord;
        sourceRecord = record->AfterHeader();
        if (record->size == 0)
        {
            payload = 0;
        }
        else
        {
            payload = sourceRecord->Bytes();
            sourceRecord = sourceRecord->Advance(record->size);
        }
        if (record->time != 0)
        {
            if (record->type == 10 || record->type == 13)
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
    int firstTime = m_records->time;
    m_nextTime = firstTime;
    m_startTime = firstTime;
}

// 0x10002f50
dword CINEMA_FRAME::CreateEvent(CINEMA_RECORD record, void *payload)
{
    CINEMA_PAYLOAD_36 *payload36 = (CINEMA_PAYLOAD_36 *)payload;

    switch (record.type)
    {
        case 10:
        {
            dword entityId = m_api->CreateEntityDefault(g_strFirePlace2, 10, 0);
            m_api->Send_Message(0x0E, entityId, 0, g_strColorWhite, (double)payload36->unk_00,
                                (double)payload36->unk_04, (double)payload36->unk_08, (double)payload36->unk_0C,
                                (double)payload36->unk_10, (double)payload36->unk_14);
            m_api->Send_Message(0x0D, entityId, 0, g_strFfl, (double)payload36->unk_18, (double)payload36->unk_1C,
                                1000 * (int)payload36->unk_20);
            CINEMA_MODEL_OBJ *model = (CINEMA_MODEL_OBJ *)m_api->GetEntity(entityId);
            if (model)
                model->unk_18 = 0;
            return entityId;
        }
        case 13:
            return (dword)m_soundService->PlaySoundByName((const char *)payload, 0, payload36->unk_20 | 2);
        default:
            return (dword)-1;
    }
}

// 0x10003060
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

    if (record.type == 5)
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
    if (m_recordIndex >= m_recordCount)
        m_nextTime = -1;
    else
        m_nextTime = m_cursor->time;
    return eventResult;
}

// 0x10003150
dword CINEMA_FRAME::ApplyEvent(CINEMA_RECORD record, void *payload)
{
    // Case 25 copies the payload position through a typed snapshot before
    // passing its address to the engine event dispatcher.
    VEC3 sourcePosition;
    VEC3 position;
    switch (record.type)
    {
        case 5:
            m_time += 66;
            break;
        case 0:
            LoadModel(payload);
            return 0;
        case 2:
            if ((long)m_api->FindEntityByName(g_strCoordinator_2, 0) < 0)
                m_api->CreateEntityDefault(g_strCoordinator_3, 0, 0);
            if ((long)m_api->FindEntityByName(g_strSky_2, 0) < 0)
                m_api->CreateEntityDefault(g_strSky_3, 4, 0);
            if ((long)m_api->FindEntityByName(g_strCinemaSun_2, 0) < 0)
                m_api->CreateEntityDefault(g_strCinemaSun_3, 5, 0);
            return 0;
        case 3:
        {
            if ((long)m_api->FindEntityByName(g_strCoordinator_4, 0) < 0)
                m_api->CreateEntityDefault(g_strCoordinator_5, 0, 0);
            long cinemaSunId = ((long)m_api->FindEntityByName(g_strCinemaSun_4, 0) < 0);
            if (cinemaSunId)
                cinemaSunId = (long)m_api->CreateEntityDefault(g_strCinemaSun_5, 5, 0);
            if ((long)m_api->FindEntityByName(g_strSea_2, 0) < 0)
                m_api->CreateEntityDefault(g_strSea_3, 30, 0);
            if ((long)m_api->FindEntityByName(g_strSky_4, 0) < 0)
                m_api->CreateEntityDefault(g_strSky_5, 4, 0);
            m_api->Send_Message(0x0E, (dword)cinemaSunId, 0, (char *)&g_emptyFormat);
            CINEMA_MODEL_OBJ *sunModel = (CINEMA_MODEL_OBJ *)m_api->GetEntity((dword)cinemaSunId);
            if (sunModel)
                sunModel->Realize(50, (dword)m_view);
            return 0;
        }
        case 4:
        {
            if (record.size != 4)
                return 0;
            const CINEMA_INT_PAYLOAD *speedPayload = (const CINEMA_INT_PAYLOAD *)payload;
            int speedValue = speedPayload->value;
            dword shaderId = m_api->CreateEntityDefault(g_strShader_5, 0x200, 0);
            int direction = (speedValue > 0) ? -1 : 1;
            m_api->Send_Message(0x0D, shaderId, 0, g_strLll_4, direction, 1, 1000 * abs(speedValue));
            return 0;
        }
        case 30:
            m_api->CreateEntityDefault(g_strBinokular_2, 0x200, 0);
            return 0;
        case 29:
        {
            dword shaderId = m_api->CreateEntityDefault(g_strShader_6, 0x200, 0);
            const CINEMA_SPEED_PAYLOAD *speedPayload = (const CINEMA_SPEED_PAYLOAD *)payload;
            int speedValue = speedPayload->value;
            int direction = (speedValue > 0) ? -1 : 1;
            m_api->Send_Message(0x0D, shaderId, 0, g_strLll_5, direction, speedPayload->unk_04, 1000 * abs(speedValue));
            return 0;
        }
        case 31:
        {
            dword shaderId = m_api->CreateEntityDefault(g_strShader_7, 0x200, 0);
            const CINEMA_SPEED_PAYLOAD *speedPayload = (const CINEMA_SPEED_PAYLOAD *)payload;
            int speedValue = speedPayload->value;
            int direction = (speedValue > 0) ? -1 : 1;
            m_api->Send_Message(0x0D, shaderId, 0, g_strLll_6, direction, speedPayload->unk_04, abs(speedValue));
            return 0;
        }
        case 6:
        {
            CINEMA_EVENT6_PAYLOAD *flagPayload = (CINEMA_EVENT6_PAYLOAD *)payload;
            dword flagId = m_api->CreateEntityDefault(g_strFlag, 10, 0);
            CINEMA_MODEL_OBJ *flag = (CINEMA_MODEL_OBJ *)m_api->GetEntity(flagId);
            if (!flag)
                return 0;
            dword texture = m_api->LoadResourceByName(2, flagPayload->name);
            m_api->Send_Message(0x0D, flagId, 0, g_strBw, 75, texture & 0xFFFF);
            m_api->Send_Message(0x0D, flagId, 0, g_strB, 79);
            long coordId = (long)m_api->FindEntityByName(g_strCoordinator_7, g_strCoordinator_6);
            if (coordId >= 0)
            {
                COORDINATOR_API *coord = (COORDINATOR_API *)m_api->GetEntity((dword)coordId);
                if (coord)
                    coord->SetFloat(1, DwordBitsToFloat(flagPayload->unk_10.dwordValue));
            }
            m_api->Send_Message(0x0D, flagId, 0, g_strBf, 76, (double)flagPayload->unk_10.floatValue);
            if (flagPayload->linkTargetId < 0)
            {
                flag->x = flagPayload->position.x;
                flag->y = flagPayload->position.y;
                flag->z = flagPayload->position.z;
                flag->m_radius *= 10.0f;
            }
            else
            {
                flag->m_radius *= 30.0f;
                dword linkerId = m_api->CreateEntityDefault(g_strLinker, 9, 0);
                m_api->Send_Message(0x0E, linkerId, 0, g_strLlfff, m_modelIdA, (dword)flagPayload->linkTargetId,
                                    (double)flagPayload->position.x, (double)flagPayload->position.y,
                                    (double)flagPayload->position.z);
                m_api->LinkEntity(flagId, linkerId);
            }
            return 0;
        }
        case 10:
        {
            const CINEMA_ID_PAYLOAD *idPayload = (const CINEMA_ID_PAYLOAD *)payload;
            CINEMA_MODEL_OBJ *model = (CINEMA_MODEL_OBJ *)m_api->GetEntity(idPayload->id);
            if (!model)
                return 0;
            model->unk_18 = 1;
            return 0;
        }
        case 12:
        {
            if (m_timeOfDay <= 19.0f && m_timeOfDay >= 6.0f)
                return 0;
            dword groupId = m_api->CreateEntityDefault(g_strFakelsGroup, 32, 0);
            m_api->Send_Message(0x0E, groupId, 0, g_strEffectFormat, 3, g_strLml, strlen(g_strFireTexture_2),
                                g_strFireTexture, 3.0f, 0.01f, 0.9f, 0.36f, 0.1f, m_modelTexB, 0.2f);
            dword candleId = m_api->CreateEntityDefault(g_strFireCandle2, 32, 0);
            m_api->Send_Message(0x0E, candleId, 0, g_strFffl, 0.0f, 0.0f, 0.0f, m_modelTexB);
            return 0;
        }
        case 11:
        {
            if (m_timeOfDay <= 19.0f && m_timeOfDay >= 6.0f)
                return 0;
            dword groupId = m_api->CreateEntityDefault(g_strFakelsGroup_2, 32, 0);
            m_api->Send_Message(0x0E, groupId, 0, g_strEffectFormat_2, 3, g_strFkl, strlen(g_strFireTexture_4),
                                g_strFireTexture_3, 3.0f, 0.01f, 0.9f, 0.36f, 0.1f, m_modelTexA, 0.2f);
            return 0;
        }
        case 27:
        {
            if (m_timeOfDay <= 19.0f && m_timeOfDay >= 6.0f)
                return 0;
            dword groupId = m_api->CreateEntityDefault(g_strFakelsGroup_3, 32, 0);
            CINEMA_EVENT27_PAYLOAD *eventPayload = (CINEMA_EVENT27_PAYLOAD *)payload;
            dword modelTexture = eventPayload->unk_4C ? m_modelTexA : m_modelTexB;
            m_api->Send_Message(0x0E, groupId, 0, g_strEffectFormat_3, 3, eventPayload->unk_00,
                                strlen(eventPayload->unk_04), eventPayload->unk_04, (double)eventPayload->unk_34,
                                (double)eventPayload->unk_38, (double)eventPayload->unk_3C,
                                (double)eventPayload->unk_40, (double)eventPayload->unk_44, modelTexture,
                                (double)eventPayload->unk_48);
            return 0;
        }
        case 26:
        {
            if ((long)m_api->FindEntityByName(g_strCoordinator_8, 0) < 0)
                m_api->CreateEntityDefault(g_strCoordinator_9, 0, 0);
            long cinemaSunId = (long)m_api->FindEntityByName(g_strCinemaSun_6, 0);
            if (cinemaSunId < 0)
                cinemaSunId = (long)m_api->CreateEntityDefault(g_strCinemaSun_7, 5, 0);
            m_api->Send_Message(0x0E, (dword)cinemaSunId, 0, g_strS, 0x128, (char *)payload);
            m_timeOfDay = 0.0f;
            return 0;
        }
        case 33:
        {
            long cinemaSunId = (long)m_api->FindEntityByName(g_strCinemaSun_8, 0);
            m_api->Send_Message(0x0E, (dword)cinemaSunId, 0, g_strS_2, 0x44, (char *)payload);
            return 0;
        }
        case 7:
        {
            if ((long)m_api->FindEntityByName(g_strCoordinator_10, 0) < 0)
                m_api->CreateEntityDefault(g_strCoordinator_11, 0, 0);
            long cinemaSunId = (long)m_api->FindEntityByName(g_strCinemaSun_9, 0);
            if (cinemaSunId < 0)
                cinemaSunId = (long)m_api->CreateEntityDefault(g_strCinemaSun_10, 5, 0);
            const CINEMA_FLOAT_PAYLOAD *floatPayload = (const CINEMA_FLOAT_PAYLOAD *)payload;
            float timeOfDay = floatPayload->value;
            m_api->Send_Message(0x0D, (dword)cinemaSunId, 0, g_strFfl_2, (double)timeOfDay, 0.0f, -1);
            m_timeOfDay = timeOfDay;
            return 0;
        }
        case 32:
        {
            long cinemaSunId = (long)m_api->FindEntityByName(g_strCinemaSun_11, 0);
            VAPI *view = (VAPI *)m_api->GetCoreInterface((dword)-1);
            if (view)
            {
                PLAYER *timeObject = (PLAYER *)view->Send_Message(0xBC5, 5, 0, 0);
                if (timeObject)
                {
                    unsigned int minute = timeObject->m_date.m_minute;
                    int hour = timeObject->m_date.m_hour;
                    float timeOfDay = (float)minute * 0.016666668f + hour;
                    m_timeOfDay = timeOfDay;
                    if (cinemaSunId < 0)
                        return 0;
                    m_api->Send_Message(0x0D, (dword)cinemaSunId, 0, g_strF, (double)timeOfDay);
                    return 0;
                }
            }
            if (cinemaSunId < 0)
                return 0;
            m_api->Send_Message(0x0D, (dword)cinemaSunId, 0, g_strF_2, 12.0f);
            return 0;
        }
        case 1:
            m_fovDegrees = ((const CINEMA_FLOAT_PAYLOAD *)payload)->value;
            return 0;
        case 13:
            if ((int)record.size == 36)
            {
                const CINEMA_PAYLOAD_36 *payload36 = (const CINEMA_PAYLOAD_36 *)payload;
                m_soundService->PlaySoundByName((const char *)payload, 0, payload36->unk_20);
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
        case 14:
        {
            const CINEMA_PAYLOAD_36 *payload36 = (const CINEMA_PAYLOAD_36 *)payload;
            m_soundService->PlayMusic((char *)payload, payload36->unk_20);
        }
            return 0;
        case 34:
        {
            dword bloodId = m_api->CreateEntityDefault(g_strBlood, 40, 0);
            m_api->Send_Message(0x1000, bloodId, m_modelIdA, (char *)&g_emptyFormat_2);
            return 0;
        }
        case 20:
        {
            const CINEMA_EVENT20_PAYLOAD *eventPayload = (const CINEMA_EVENT20_PAYLOAD *)payload;
            dword cloudId = m_api->CreateEntityDefault(g_strCanClouds, 40, 0);
            m_api->Send_Message(0x0E, cloudId, 0, g_strColorWhite_2, (double)eventPayload->unk_00,
                                (double)eventPayload->unk_04, (double)eventPayload->unk_08,
                                (double)eventPayload->unk_0C, (double)eventPayload->unk_10,
                                (double)eventPayload->unk_14);
            return 0;
        }
        case 25:
        {
            const VEC3 *sourceVec = (const VEC3 *)payload;
            sourcePosition.x = sourceVec->x;
            sourcePosition.y = sourceVec->y;
            sourcePosition.z = sourceVec->z;
            position = sourcePosition;
            dword explosionId = m_api->CreateEntityDefault(g_strExplosionX, 45, 0);
            m_api->Send_Message(0x0E, explosionId, 0, g_strS_3, 12, (char *)&position);
            return 0;
        }
        case 28:
            m_offsetY = ((const CINEMA_FLOAT_PAYLOAD *)payload)->value;
            return 0;
        case 35:
            m_done = 1;
            return 0;
        case 36:
            m_renderService->SetGamma(((const CINEMA_FLOAT_PAYLOAD *)payload)->value);
            return 0;
        case 37:
            m_flicker = 1;
            return 0;
        case 38:
            m_flicker = 0;
            return 0;
        default:
            break;
    }
    return record.type;
}

// 0x10003e90
void CINEMA_FRAME::LoadModel(void *payload)
{
    if (!payload)
        return;

    const CINEMA_MODEL_RECORD *recordPtr = (const CINEMA_MODEL_RECORD *)payload;
    CINEMA_MODEL_RECORD record = *recordPtr;

    char Filename[256];
    char Ext[256];
    int isVariantA = 0;
    memset(Filename, 0, sizeof(Filename));
    memset(Ext, 0, sizeof(Ext));
    _splitpath(record.path, 0, 0, Filename, Ext);

    int nameLength = (int)strlen(Filename);
    if (Filename[nameLength - 1] == 'a' && Filename[nameLength - 2] == '_')
        isVariantA = 1;

    long modelId = (long)m_api->CreateEntityDefault(g_strModel_2, 3, 0);
    if (modelId < 0)
        return;
    CINEMA_MODEL_OBJ *model = (CINEMA_MODEL_OBJ *)m_api->GetEntity((dword)modelId);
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

    dword texture = m_api->LoadResourceByName(1, record.path);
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
    float meshRadius = service->GetBounds(texture, &model->m_boundsB.x, &model->m_boundsA.x);
    model->m_radius = (meshRadius + (float)sqrt(boundsX * boundsX + boundsY * boundsY + boundsZ * boundsZ)) * 15.0f;
    memset(&model->unk_128, 0, sizeof(model->unk_128));
    model->x = record.x;
    model->y = record.y;
    model->z = record.z;
    model->m_rotX = record.rotX;
    model->m_rotY = record.rotY;
    model->m_rotZ = record.rotZ;

    if (isVariantA)
    {
        dword trackKeyBase, trackKeyBase2;
        m_renderService->GetTrack((dword)&trackKeyBase, (dword)&trackKeyBase2, m_modelTexA, 109);
        m_renderService->ComputeAnimation(m_modelTexA, 0.0f);
        long alphaId = (long)m_api->FindEntityByName(g_strAlphaBlender_3, 0);
        if (alphaId < 0)
            return;
        ALPHABLENDER_ITEM_API *alpha =
            (ALPHABLENDER_ITEM_API *)m_api->Send_Message(0x10001, (dword)alphaId, 0, g_strL_5, 0);
        alpha->Load(model->m_handle);
        alpha->SetMatrix((ALPHABLENDER_MATRIX *)model->m_matrix);
    }
    else
    {
        long alphaId = (long)m_api->FindEntityByName(g_strAlphaBlender_4, 0);
        if (alphaId < 0)
            return;
        ALPHABLENDER_ITEM_API *alpha =
            (ALPHABLENDER_ITEM_API *)m_api->Send_Message(0x10001, (dword)alphaId, 0, g_strL_6, 0);
        alpha->Load(model->m_handle);
        alpha->SetMatrix((ALPHABLENDER_MATRIX *)model->m_matrix);
    }
}

// 0x10004260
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

    CINEMA_MODEL_OBJ *model = (CINEMA_MODEL_OBJ *)m_api->GetEntity(m_modelId);
    if (!model)
        return;

    model->x = positionX;
    model->y = positionY + m_offsetY;
    model->z = positionZ;
    model->m_rotX = rotationX;
    model->m_rotY = rotationY;
}

// 0x100043c0
int CINEMA_FRAME::GetRatio(float *out)
{
    *out = 0.0f;
    int currentFrame = m_time / 66;
    CINEMA_RECORD *record = m_records;
    if (!record)
        return 0;
    if (m_recordCount <= 0)
        return 0;

    for (int recordIndex = 0; recordIndex < m_recordCount; ++recordIndex)
    {
        if (record->time > currentFrame)
            return 0;
        if (record->type == 4)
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
        else if (record->type == 29)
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

// 0x100044d0
void CINEMA_FRAME::Cleanup()
{
    if (!m_records)
        return;
    if (m_recordCount <= 0)
        return;

    CINEMA_RECORD *recordCursor = m_records;
    for (int recordIndex = 0; recordIndex < m_recordCount; ++recordIndex)
    {
        CINEMA_RECORD *record = recordCursor;
        if (record->type == 13)
            m_soundService->ReleaseSound(((CINEMA_EVENT_RECORD *)record)->eventId);
        if ((int)record->size > 0)
            recordCursor = record->Next();
        else
            recordCursor = record->AfterHeader();
    }
}

// 0x10004530
float CINEMA_FRAME::Lerp(float blend, float start, float end)
{
    return (end - start) * blend + start;
}

// 0x10004550
float CINEMA_FRAME::LerpAngle(float blend, float startAngle, float endAngle)
{
    float delta = endAngle - startAngle;
    if (delta < -3.1415f)
        delta = delta + 6.283f;
    if (delta > 3.1415f)
        delta = delta - 6.283f;
    return delta * blend + startAngle;
}

// 0x10004110
dword CINEMA_FRAME::Execute(dword delta)
{
    if (!m_state || m_done)
        return 0;

    if (m_state == 1)
    {
        m_state = 2;
        CINEMA_VIEW view;
        view.mode = 9;
        view.rect = m_rect;
        view.fov = m_fovDegrees;
        view.fov *= 0.017452778f;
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
    else if (m_nextTime < 0 && !unk_B0)
    {
        m_done = 1;
    }

    if (m_flicker)
    {
        CINEMA_MODEL_OBJ *model = (CINEMA_MODEL_OBJ *)m_api->GetEntity(m_modelIdA);
        model->unk_E4 = 100.0f;
    }
    return eventResult;
}

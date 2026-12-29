#define SD1_INLINE_BASE_DESTRUCTORS
#include "g01_types.h"
#include "log.h"
#include "g_view.h"

// ---------------------------------------------------------------------------
// CSOUND (global 0x713488).
// ---------------------------------------------------------------------------
void *__fastcall SoundVoiceConstruct(void *voice)  // 0x422c70
{
    return voice;
}

CSOUND::CSOUND()  // 0x422bf0
{
    for (int i = 0; i < 0x300; ++i)
    {
        VectorConstruct(&m_sounds[i].m_subs[0], 0x18, 0x10, SoundVoiceConstruct);
    }

    m_dsound = 0;
    m_mediaControl = 0;
    m_mediaSeeking = 0;
    m_basicAudio = 0;
    m_graph = 0;
    m_musicLoop = 0;
    m_musicActive = 0;
    m_listenerPos.x = 0.0f;
    m_listenerPos.y = 0.0f;
    m_listenerPos.z = 0.0f;
    m_musicFadeRemaining = 0;
    m_timeAccum = 0;
    m_musicFading = 0;
    LoadConfig();
}

CSOUND::~CSOUND()  // 0x422c80
{
    StopAllVoices();
    ReleaseStreams();
}

// ---------------------------------------------------------------------------
// LOG object helpers (global 0x9a2c68).
// ---------------------------------------------------------------------------
LOG_OBJECT::LOG_OBJECT()  // 0x41e3b0
{
}

LOG_OBJECT::~LOG_OBJECT()  // 0x41e3e0
{
}

// 0x41e710/0x41e740: complete destructor body and scalar deleting destructor
// of the PlayMovie interface object.
SERVER_API_4::~SERVER_API_4()
{
}

// ---------------------------------------------------------------------------
// ENGINE (global 0x906390).
// ---------------------------------------------------------------------------
ENGINE::ENGINE()  // 0x41e240
{
}

ENGINE::~ENGINE()  // 0x41e280
{
}

// 0x4180a0: queue a rectangle/entity command through the render subsystem.
dword ENGINE::SendEntityCommand(dword vertices, int vertexCount, dword textureId)
{
    m_renderCounter += (dword)(vertexCount / 3);
    ViewAs<ENGINE>(this)->BindTexture((int)textureId, 0);

    RENDER_DEVICE *dev = m_renderDevice;
    return dev->m_vtable->m_drawPrimitive(dev, 4, 0x1C4, vertices, (dword)vertexCount, 0x1C);
}

// ---------------------------------------------------------------------------
// SERVER (global 0x77dd28).
// ---------------------------------------------------------------------------
SERVER::SERVER()  // 0x41e530
{
    for (int i = 0; i < 0x400; ++i)
    {
        m_layerPtrs[i] = 0;
        m_layerFlags[i] = -1;
    }

    m_layerCount = 0;
    m_traceSize = 0;
    memset(m_zero_22AE4, 0, sizeof(m_zero_22AE4));
    m_moduleCount = 0;
    m_dataCount = 0;
    m_movieApi.m_monitorPage = 0;
    m_objectCount = 0;

    m_cursorTexture = INVALID_TEXTURE;
    m_timeScale = 1.0f;
    m_overrideDelta = 0;
    m_frameActive = 1;
    g_lightCache = 0;
    m_cursorCenter.x = 0;
    m_cursorCenter.y = 0;
    SetupCursor(2, NULL);

    m_auxHandle = 0;
    m_unk_498BC = 0;
    m_unk_36B78 = 0;
    memset(&m_cursorSaved, 0, sizeof(m_cursorSaved));

    m_api.m_endSceneCountdown = 0;
    m_restartRequested = 0;
    memset(m_layersB, 0, sizeof(m_layersB));

    m_config.musicOff = 1;
    m_config.systemMonitor = 0;
    m_config.sleepTime = 0;
    strcpy(m_config.language, "ENGLISH");
    g_logPointer = &g_log;
    m_config.unk_94 = 0;
    m_unk_49A64 = 0;
    m_unk_49A60 = 0;
    m_currentLayerIndex = 0;
    m_loadedModules = 0;
    m_logLoading = 0;
    m_exclusiveLayerActive = 0;
}

SERVER::~SERVER()  // 0x41e760
{
}

// 0x41e7a0: play an AVI through the MCI player.
MCIERROR SERVER::PlayMovie(const char *fileName)
{
    if (GetAsyncKeyState(VK_SHIFT) < 0)
        return 0;

    g_server.m_config.changeFlags |= 3;
    g_sound.StopAllVoices();
    g_sound.ReleaseStreams();
    MCIERROR err = g_mciVideo.Play(fileName);
    m_frameActive = 0;
    ViewAs<EngineRenderDevice>(lpContext)->FlipToGDISurface();
    g_moviePlaying = 1;
    return err;
}

// 0x41e820: process one system message directly (keyboard / mouse / MCI
// notification).
dword SERVER::ProcessSystemMessages_Direct(DWORD Msg, DWORD wParam, DWORD lParam)
{
    switch (Msg)
    {
        case WM_KEYDOWN:
            switch (wParam)
            {
                case VK_ESCAPE:
                    if (g_moviePlaying)
                    {
                        g_mciVideo.Stop();
                        g_moviePlaying = 0;
                        if (!g_intermediateMoviePlayed)
                        {
                            g_intermediateMoviePlayed = 1;
                            if (GetAsyncKeyState(VK_SHIFT) < 0)
                                return 1;
                            g_server.m_config.changeFlags |= 3;
                            g_sound.StopAllVoices();
                            g_sound.ReleaseStreams();
                            g_mciVideo.Play("resource\\worlds\\logo2.avi");
                            m_frameActive = 0;
                            ViewAs<EngineRenderDevice>(lpContext)->FlipToGDISurface();
                            g_moviePlaying = 1;
                            return 1;
                        }
                        m_frameActive = 1;
                        if (m_api.m_soundEnabled)
                        {
                            g_server.m_config.changeFlags |= 3;
                            if (!g_sound.InitDirectSound(m_hwnd))
                            {
                                m_config.musicOff = 1;
                                m_config.soundOff = 1;
                            }
                        }
                        break;
                    }
                    break;

                case VK_RETURN:
                    if (m_quitFlag)
                    {
                        dword savedFlags = m_savedState;
                        m_frameFlags = savedFlags;
                        if (savedFlags)
                            m_frameActive = 1;
                        m_quitFlag = 0;
                        m_messageCount = 0;
                        break;
                    }
                    break;

                case VK_F8:
                    TakeScreenshot();
                    break;

                case VK_SHIFT:
                    g_typedBuffer[0] = 0;
                    g_typedCharCount = 0;
                    break;

                default:
                {
                    int idx = (int)g_typedCharCount;
                    if (idx < 0 || idx >= 0x3F)
                        idx = 0;
                    g_typedBuffer[idx] = (char)wParam;
                    g_typedBuffer[idx + 1] = 0;
                    g_typedCharCount = idx + 1;
                    if (_strcmpi(g_typedBuffer, "beyond the limit") == 0)
                    {
                        g_cheatFlag = 1;
                        g_typedCharCount = 0;
                    }
                    break;
                }
            }
            break;

        case WM_MOUSEMOVE:
            m_cursorPos.x = lParam & 0xFFFF;
            m_cursorPos.y = lParam >> 16;
            break;

        case 0x3B9:
            if (wParam == 1)
            {
                g_mciVideo.Stop();
                g_moviePlaying = 0;
                if (!g_intermediateMoviePlayed)
                {
                    g_intermediateMoviePlayed = 1;
                    if (GetAsyncKeyState(VK_SHIFT) < 0)
                        return 1;
                    g_server.m_config.changeFlags |= 3;
                    g_sound.StopAllVoices();
                    g_sound.ReleaseStreams();
                    g_mciVideo.Play("resource\\worlds\\logo2.avi");
                    m_frameActive = 0;
                    ViewAs<EngineRenderDevice>(lpContext)->FlipToGDISurface();
                    g_moviePlaying = 1;
                    return 1;
                }
                m_frameActive = 1;
                if (m_api.m_soundEnabled)
                {
                    g_server.m_config.changeFlags |= 3;
                    if (!g_sound.InitDirectSound(m_hwnd))
                    {
                        m_config.musicOff = 1;
                        m_config.soundOff = 1;
                    }
                }
                break;
            }
            break;
    }

    GetAsyncKeyState(VK_CONTROL);
    return 1;
}

// 0x422240: one server frame.
int SERVER::Execute()
{
    try
    {
        if ((int)m_config.sleepTime > 0)
            Sleep(m_config.sleepTime);

        if (m_restartRequested)
        {
            ViewAs<SERVER>(this)->HardwareRestart();
            return 0;
        }

        if (m_exitCode == 0x0B)
            return -1;

        if (m_quitFlag)
        {
            for (int i = 0; i < (int)m_messageCount; ++i)
                ProcessSystemMessages_Direct(m_messages[i].message, m_messages[i].wParam, m_messages[i].lParam);
            m_messageCount = 0;
            ViewAs<SERVER>(this)->Realize_Core();
            return 0;
        }

        if (!m_frameActive)
        {
            for (int i = 0; i < (int)m_messageCount; ++i)
                ProcessSystemMessages_Direct(m_messages[i].message, m_messages[i].wParam, m_messages[i].lParam);
            m_messageCount = 0;
            return 0;
        }

        if (g_moviePlaying)
        {
            for (int i = 0; i < (int)m_messageCount; ++i)
                ProcessSystemMessages_Direct(m_messages[i].message, m_messages[i].wParam, m_messages[i].lParam);
            m_messageCount = 0;
            return 0;
        }

        if (g_traceBuffer)
            free(g_traceBuffer);
        g_traceBuffer = 0;
        g_traceLength = 0;

        m_deltaTime = m_frameTimer.Update();
        if (m_overrideDelta)
            m_deltaTime = m_overrideDeltaValue;

        dword scaledDelta = TruncToDword(m_deltaTime * m_timeScale);
        m_deltaTime = scaledDelta;

        try
        {
            if (m_exclusiveEntity)
                m_exclusiveEntity->Execute(scaledDelta);
        }
        catch (char *text)
        {
            g_logPointer->AppendTrace(text);
            g_logPointer->AppendTrace(g_strTraceExclusiveEntityExecute);
            throw 0;
        }
        catch (...)
        {
            g_logPointer->AppendTrace(g_strTraceExclusiveEntityExecute);
            throw;
        }

        try
        {
            for (int i = 0; i < (int)m_layerCount; ++i)
            {
                m_currentLayerIndex = i;
                LAYER *layer = m_layerPtrs[i];
                if (layer)
                {
                    if (g_server.m_layerPtrs[i]->m_shareMode != 1 && g_server.m_layerPtrs[i]->m_shareMode != 3)
                        layer->Execute(m_deltaTime);
                }
            }
        }
        catch (char *text)
        {
            g_logPointer->AppendTrace(text);
            g_logPointer->AppendTrace(g_strTraceServerExecuteLayers);
            throw 0;
        }
        catch (...)
        {
            g_logPointer->AppendTrace(g_strTraceServerExecuteLayers);
            throw;
        }

        if (m_cursorMode == 2)
        {
            SetCursorPos(m_cursorCenter.x, m_cursorCenter.y);
            m_cursorPos = m_cursorCenter;
        }

        try
        {
            g_sound.Execute(m_deltaTime);
        }
        catch (char *text)
        {
            g_logPointer->AppendTrace(text);
            g_logPointer->AppendTrace(g_strTraceSoundExecute);
            throw 0;
        }
        catch (...)
        {
            g_logPointer->AppendTrace(g_strTraceSoundExecute);
            throw;
        }

        SERVER *owner = reinterpret_cast<SERVER *>(this);
        owner->Realize();
        owner->ProcessSystemMessages();
        owner->ProcessMessages();
        return 0;
    }
    catch (char *text)
    {
        AppendTrace(text);
        WriteTraceLog(g_traceBuffer);
        if (m_config.systemMonitor)
        {
            m_savedState = m_frameFlags;
            m_movieApi.m_monitorPage = 0;
            m_frameFlags = 1;
            m_frameActive = 1;
            m_quitFlag = 1;
        }
        return 0;
    }
    catch (...)
    {
        AppendTrace(g_strTraceServerExecute);
        WriteTraceLog(g_traceBuffer);
        if (m_config.systemMonitor)
        {
            m_savedState = m_frameFlags;
            m_movieApi.m_monitorPage = 0;
            m_frameFlags = 1;
            m_frameActive = 1;
            m_quitFlag = 1;
        }
        return 0;
    }
}

// 0x422910: set the frame flags; a non-zero value also arms message
// processing.
dword SERVER::SetFrameFlags(dword flags)
{
    m_frameFlags = flags;
    if (flags)
        m_frameActive = 1;
    return flags;
}

// 0x422930.
dword SERVER::SetCursorValue(dword value)
{
    m_cursorTexture = value;
    return 1;
}

// 0x422950: change the cursor mode / store its reference positions.
void SERVER::SetupCursor(dword mode, POINT *pos)
{
    if (mode == 4)
    {
        if (pos)
        {
            POINT pt = *pos;
            m_cursorPos = pt;
            m_cursorSaved = pt;
            SetCursorPos(m_cursorPos.x, m_cursorPos.y);
            m_messageCount = 0;
            return;
        }
    }
    else if (pos)
    {
        m_cursorCenter = *pos;
    }

    m_cursorMode = mode;
    m_savedCursorMode = mode;
    if (mode == 2)
        m_cursorSaved = m_cursorPos;
    else
    {
        m_cursorPos = m_cursorSaved;
        SetCursorPos(m_cursorPos.x, m_cursorPos.y);
    }
}

// 0x422a10.
dword SERVER::GetCursorValue()
{
    return m_cursorTexture;
}

// 0x422a20.
POINT *SERVER::GetCursorPosPtr()
{
    return &m_cursorPos;
}

// Trace buffer append helper (Block / g_traceLength).
static void AppendTracePart(const char *text)
{
    if (!text)
        return;

    if (!g_traceBuffer)
    {
        g_traceLength = (int)strlen(text) + 1;
        g_traceBuffer = (char *)malloc(g_traceLength);
        if (g_traceBuffer)
            strcpy(g_traceBuffer, text);
    }
    else
    {
        g_traceLength += (int)strlen(text);
        g_traceBuffer = (char *)realloc(g_traceBuffer, g_traceLength);
        if (g_traceBuffer)
            strcat(g_traceBuffer, text);
    }
}

// 0x422a30: append one line to the global trace buffer.
void SERVER::AppendTrace(const char *text)
{
    if (!text)
        return;
    AppendTracePart(text);
    AppendTracePart(g_strTraceNewline);
}

// 0x422b90.
void SERVER::NotifyExclusiveLayer()
{
    if (!m_exclusiveLayerActive)
        return;
    if (!m_exclusiveEntity)
        return;
    g_apiBaseCon.Send_Message(0x2A, 3, -1, 0);
}

// 0x422bc0.
void SERVER::SetSoundEnabled(dword enabled)
{
    if (!enabled)
        g_sound.SetMasterVolume(0.0f);
    else
        g_sound.SetMasterVolume(1.0f);
}

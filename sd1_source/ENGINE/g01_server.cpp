#include "g01_types.h"
#include "log.h"
#include "g_view.h"

// ---------------------------------------------------------------------------
// CSOUND (global 0x713488).
// ---------------------------------------------------------------------------
void * __fastcall SoundVoiceConstruct(void * voice)   // 0x422c70
{
    return voice;
}

CSOUND::CSOUND()                                      // 0x422bf0
{
    for (int i = 0; i < 0x300; ++i)
    {
        VectorConstruct(&m_sounds[i].m_subs[0], 0x18, 0x10,
                              SoundVoiceConstruct);
    }

    m_dsound = 0;
    m_mediaControl = 0;
    m_mediaSeeking = 0;
    m_basicAudio = 0;
    m_graph = 0;
    m_musicPaused = 0;
    m_musicActive = 0;
    m_listenerPos[0] = 0.0f;
    m_listenerPos[1] = 0.0f;
    m_listenerPos[2] = 0.0f;
    m_musicFadeRemaining = 0;
    m_timeAccum = 0;
    m_musicFading = 0;
    LoadConfig();
}

CSOUND::~CSOUND()                                     // 0x422c80
{
    StopAllVoices();
    ReleaseStreams();
}

// ---------------------------------------------------------------------------
// LOG object helpers (global 0x9a2c68).
// ---------------------------------------------------------------------------
LOG_OBJECT::LOG_OBJECT()                              // 0x41e3b0
{
}

LOG_OBJECT::~LOG_OBJECT()                             // 0x41e3e0
{
}

// Log sink slot 1 (reference 0x4267c0): forward to the server trace buffer.
void LOG_OBJECT::v01(const char * text)
{
    g_server.AppendTrace(text);
}

// ---------------------------------------------------------------------------
// API_BASE_CON constructor (global 0x713478).
// ---------------------------------------------------------------------------
API_BASE_CON::API_BASE_CON()                          // 0x41e470
{
}

// 0x41e710/0x41e740: complete destructor body and scalar deleting destructor
// of the PlayMovie interface object.
SERVER_API_4::~SERVER_API_4()
{
}

// ---------------------------------------------------------------------------
// ENGINE_CONTEXT (global 0x906390).
// ---------------------------------------------------------------------------
ENGINE_CONTEXT::ENGINE_CONTEXT()                      // 0x41e240
{
}

ENGINE_CONTEXT::~ENGINE_CONTEXT()                     // 0x41e280
{
}

// Virtual slot 1 of ENGINE_CONTEXT (reference 0x4088d0).
const char * ENGINE_CONTEXT::SetDisplayMode(int mode, int width, int height,
                                            int depth, int flags, HWND hwnd)
{
    EngineRenderDevice * dev = reinterpret_cast<EngineRenderDevice *>(this);
    return dev->InitializeDirect3D(mode, width, height, depth,
                                   (dword)flags, hwnd);
}

// 0x4180a0: queue a rectangle/entity command through the render subsystem.
dword ENGINE_CONTEXT::SendEntityCommand(dword a2, int a3, dword a4)
{
    m_renderCounter += (dword)(a3 / 3);
    ViewAs<ENGINE_CONTEXT>(this)->BindTexture((int)a4, 0);

    RENDER_DEVICE * dev = m_renderDevice;
    return dev->m_vtable->m_slot70(dev, 4, 0x1C4, a2, (dword)a3, 0x1C);
}

// ---------------------------------------------------------------------------
// SERVER (global 0x77dd28).
// ---------------------------------------------------------------------------
SERVER::SERVER()                                      // 0x41e530
{
    for (int i = 0; i < 0x400; ++i)
    {
        m_layerPtrs[i] = 0;
        m_layerFlags[i] = 0xFFFFFFFF;
    }

    memset(m_zero_22AE4, 0, sizeof(m_zero_22AE4));

    m_layerCount = 0;
    m_traceSize = 0;
    m_unk_36AEC = 0;
    m_unk_36AF0 = 0;
    m_api4.m_unk_08 = 0;
    m_unk_477C0 = 0;

    m_cursorTexture = 0xFFFFFFFF;
    m_timeScale = 1.0f;
    m_unk_49A58 = 0;
    m_unk_49A74 = 1;
    g_77DD20 = 0;
    m_cursorCenter.x = 0;
    m_cursorCenter.y = 0;
    SetupCursor(2, NULL);

    m_unk_498B8 = 0;
    m_unk_498BC = 0;
    m_unk_36B78 = 0;
    m_cursorSaved.x = 0;
    m_cursorSaved.y = 0;

    memset(m_unk_0410, 0, sizeof(m_unk_0410));
    m_unk_49A4C = 0;
    m_unk_49A54 = 0;

    strcpy(m_language, aEnglish_0);
    m_unk_477F0 = 1;
    m_unk_4786C = 0;
    m_unk_4787C = 0;
    g_logPointer = &g_log;
    m_unk_47864 = 0;
    m_unk_49A64 = 0;
    m_unk_49A60 = 0;
    m_unk_49A68 = 0;
    m_unk_49A6C = 0;
    m_unk_49A70 = 0;
    m_unk_49A78 = 0;
}

SERVER::~SERVER()                                     // 0x41e760
{
}

// 0x41e7a0: play an AVI through the MCI player.
MCIERROR SERVER::PlayMovie(const char * fileName)
{
    if (GetAsyncKeyState(VK_SHIFT) < 0)
        return 0;

    g_7C5564 |= 3;
    g_sound.StopAllVoices();
    g_sound.ReleaseStreams();
    MCIERROR err = g_mciVideo.Play(fileName);
    m_unk_49A74 = 0;
    ViewAs<EngineRenderDevice>(lpContext)->FlipToGDISurface();
    g_9A3DDC = 1;
    return err;
}

// 0x41e820: process one system message directly (keyboard / mouse / MCI
// notification).
dword SERVER::ProcessSystemMessageDirect(dword msg, dword wParam,
                                         dword lParam)
{
    if (msg == WM_KEYDOWN)
    {
        switch (wParam)
        {
        case VK_RETURN:
            if (m_unk_36B7C)
            {
                dword v = m_unk_477BC;
                m_frameFlags = v;
                if (v)
                    m_unk_49A74 = 1;
                m_unk_36B7C = 0;
                m_messageCount = 0;
                GetAsyncKeyState(VK_CONTROL);
                return 1;
            }
            break;

        case VK_SHIFT:
            g_typedBuffer[0] = 0;
            g_9A3DD0 = 0;
            break;

        case VK_ESCAPE:
            if (g_9A3DDC)
            {
                g_mciVideo.Stop();
                g_9A3DDC = 0;
                if (g_9A3DD8)
                {
                    m_unk_49A74 = 1;
                    if (m_unk_49A50)
                    {
                        g_7C5564 |= 3;
                        if (!g_sound.InitDirectSound(m_hwnd))
                        {
                            m_unk_477F0 = 1;
                            m_unk_477EC = 1;
                        }
                    }
                    GetAsyncKeyState(VK_CONTROL);
                    return 1;
                }
                g_9A3DD8 = 1;
                if (GetAsyncKeyState(VK_SHIFT) < 0)
                    return 1;
                g_7C5564 |= 3;
                g_sound.StopAllVoices();
                g_sound.ReleaseStreams();
                g_mciVideo.Play(aResourceWorlds_1);
                m_unk_49A74 = 0;
                ViewAs<EngineRenderDevice>(lpContext)->FlipToGDISurface();
                g_9A3DDC = 1;
                return 1;
            }
            break;

        case VK_F8:
            TakeScreenshot();
            GetAsyncKeyState(VK_CONTROL);
            return 1;

        default:
        {
            int idx = (int)g_9A3DD0;
            if (idx < 0 || idx >= 0x3F)
                idx = 0;
            g_typedBuffer[idx] = (char)wParam;
            g_typedBuffer[idx + 1] = 0;
            g_9A3DD0 = idx + 1;
            if (_strcmpi(g_typedBuffer, aBeyondTheLimit) == 0)
            {
                g_9A3DD4 = 1;
                g_9A3DD0 = 0;
            }
            break;
        }
        }
        GetAsyncKeyState(VK_CONTROL);
        return 1;
    }

    if (msg == WM_MOUSEMOVE)
    {
        m_cursorPos.x = (short)(lParam & 0xFFFF);
        m_cursorPos.y = (short)(lParam >> 16);
        GetAsyncKeyState(VK_CONTROL);
        return 1;
    }

    if (msg == 0x3B9 && wParam == 1)
    {
        g_mciVideo.Stop();
        g_9A3DDC = 0;
        if (g_9A3DD8)
        {
            m_unk_49A74 = 1;
            if (m_unk_49A50)
            {
                g_7C5564 |= 3;
                if (!g_sound.InitDirectSound(m_hwnd))
                {
                    m_unk_477F0 = 1;
                    m_unk_477EC = 1;
                }
            }
            GetAsyncKeyState(VK_CONTROL);
            return 1;
        }
        g_9A3DD8 = 1;
        if (GetAsyncKeyState(VK_SHIFT) < 0)
            return 1;
        g_7C5564 |= 3;
        g_sound.StopAllVoices();
        g_sound.ReleaseStreams();
        g_mciVideo.Play(aResourceWorlds_0);
        m_unk_49A74 = 0;
        ViewAs<EngineRenderDevice>(lpContext)->FlipToGDISurface();
        g_9A3DDC = 1;
        return 1;
    }

    GetAsyncKeyState(VK_CONTROL);
    return 1;
}

// 0x422240: one server frame.
int SERVER::Execute()
{
    try
    {
        if ((int)m_unk_4787C > 0)
            Sleep(m_unk_4787C);

        if (m_unk_49A54)
        {
            ViewAs<ENGINE_SERVER>(this)->HardwareRestart();
            return 0;
        }

        if (m_unk_36AE8 == 0x0B)
            return -1;

        if (m_unk_36B7C)
        {
            for (int i = 0; i < (int)m_messageCount; ++i)
                ProcessSystemMessageDirect(m_messages[i].message,
                                           m_messages[i].wParam,
                                           m_messages[i].lParam);
            m_messageCount = 0;
            ViewAs<ENGINE_SERVER>(this)->Realize_Core();
            return 0;
        }

        if (!m_unk_49A74)
        {
            for (int i = 0; i < (int)m_messageCount; ++i)
                ProcessSystemMessageDirect(m_messages[i].message,
                                           m_messages[i].wParam,
                                           m_messages[i].lParam);
            m_messageCount = 0;
            return 0;
        }

        if (g_9A3DDC)
        {
            for (int i = 0; i < (int)m_messageCount; ++i)
                ProcessSystemMessageDirect(m_messages[i].message,
                                           m_messages[i].wParam,
                                           m_messages[i].lParam);
            m_messageCount = 0;
            return 0;
        }

        if (g_traceBuffer)
            free(g_traceBuffer);
        g_traceBuffer = 0;
        g_traceLength = 0;

        m_deltaTime = m_timer1.Update();
        if (m_unk_49A58)
            m_deltaTime = m_unk_49A5C;

        double scaled = (double)(int)m_deltaTime * (double)m_timeScale;
        m_deltaTime = (dword)(int)scaled;

        if (m_exclusiveEntity)
        {
            try
            {
                m_exclusiveEntity->Execute(m_deltaTime);
            }
            catch (char * text)
            {
                g_logPointer->v01(text);
                g_logPointer->v01(aExclusiveentit);
                throw;
            }
            catch (...)
            {
                g_logPointer->v01(aExclusiveentit);
                throw;
            }
        }

        try
        {
            for (int i = 0; i < (int)m_layerCount; ++i)
            {
                m_unk_49A68 = i;
                LAYER * layer = m_layerPtrs[i];
                if (layer)
                {
                    LAYER * globalLayer = g_server.m_layerPtrs[i];
                    dword kind = globalLayer->m_kind;
                    if (kind != 1 && kind != 3)
                        layer->Execute(m_deltaTime);
                }
            }
        }
        catch (char * text)
        {
            g_logPointer->v01(text);
            g_logPointer->v01(aServerExecuteL);
            throw;
        }
        catch (...)
        {
            g_logPointer->v01(aServerExecuteL);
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
        catch (char * text)
        {
            g_logPointer->v01(text);
            g_logPointer->v01(aCsoundExecuteD);
            throw;
        }
        catch (...)
        {
            g_logPointer->v01(aCsoundExecuteD);
            throw;
        }

        ENGINE_SERVER * owner = reinterpret_cast<ENGINE_SERVER *>(this);
        owner->Realize();
        owner->ProcessSystemMessages();
        owner->ProcessMessages();
        return 0;
    }
    catch (char * text)
    {
        AppendTrace(text);
        WriteTraceLog(g_traceBuffer);
        if (m_unk_4786C)
        {
            m_unk_477BC = m_frameFlags;
            m_api4.m_unk_08 = 0;
            m_frameFlags = 1;
            m_unk_49A74 = 1;
            m_unk_36B7C = 1;
        }
        return 0;
    }
    catch (...)
    {
        AppendTrace(aServerExecute);
        WriteTraceLog(g_traceBuffer);
        if (m_unk_4786C)
        {
            m_unk_477BC = m_frameFlags;
            m_api4.m_unk_08 = 0;
            m_frameFlags = 1;
            m_unk_49A74 = 1;
            m_unk_36B7C = 1;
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
        m_unk_49A74 = 1;
    return flags;
}

// 0x422930.
dword SERVER::SetCursorValue(dword value)
{
    m_cursorTexture = value;
    return 1;
}

// 0x422950: change the cursor mode / store its reference positions.
void SERVER::SetupCursor(dword mode, POINT * pos)
{
    if (mode == 4)
    {
        if (pos)
        {
            m_cursorPos.x = pos->x;
            m_cursorPos.y = pos->y;
            m_cursorSaved.x = pos->x;
            m_cursorSaved.y = pos->y;
            SetCursorPos(m_cursorPos.x, m_cursorPos.y);
            m_messageCount = 0;
            return;
        }
    }
    else if (pos)
    {
        m_cursorCenter.x = pos->x;
        m_cursorCenter.y = pos->y;
    }

    m_cursorMode = mode;
    m_unk_49A7C = mode;
    if (mode == 2)
    {
        m_cursorSaved.x = m_cursorPos.x;
        m_cursorSaved.y = m_cursorPos.y;
    }
    else
    {
        m_cursorPos.x = m_cursorSaved.x;
        m_cursorPos.y = m_cursorSaved.y;
        SetCursorPos(m_cursorPos.x, m_cursorPos.y);
    }
}

// 0x422a10.
dword SERVER::GetCursorValue()
{
    return m_cursorTexture;
}

// 0x422a20.
POINT * SERVER::GetCursorPosPtr()
{
    return &m_cursorPos;
}

// 0x422b90.
void SERVER::NotifyExclusiveLayer()
{
    if (!m_unk_49A78)
        return;
    if (!m_exclusiveEntity)
        return;
    g_apiBaseCon.v46(0x2A, 3, -1, 0);
}

// 0x422bc0.
void SERVER::SetSoundEnabled(dword enabled)
{
    if (!enabled)
        g_sound.SetMasterVolume(0.0f);
    else
        g_sound.SetMasterVolume(1.0f);
}

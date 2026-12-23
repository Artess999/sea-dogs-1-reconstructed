#include <windows.h>
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include "g02_server.h"

// ---------------------------------------------------------------------------
// Group-owned globals.
// ---------------------------------------------------------------------------

char g_consoleLines[4][256];
int g_renderedItemCount;
dword g_renderTicks;
int g_frameValue;  // ref 0x7C8D20
int g_soundCount;
int g_soundBufferCount;
char g_dllExtension[5] = ".dll";

// 0x431CB8: 1 / 1048576 (float bit pattern 0x35800000).
const float g_mbScale = 9.5367431640625e-07f;

// 0x437420: obfuscated credits string (xor 0x55).
const unsigned char g_creditsEncoded[0x25] = {
    0x7D, 0x14, 0x7C, 0x75, 0x11, 0x38, 0x3C, 0x21, 0x27, 0x2C, 0x75, 0x11, 0x30, 0x38, 0x2C, 0x34, 0x3B, 0x3A, 0x23,
    0x26, 0x3E, 0x2C, 0x75, 0x73, 0x75, 0x1B, 0x3C, 0x36, 0x3E, 0x75, 0x16, 0x3D, 0x3C, 0x27, 0x3E, 0x3A, 0x23};

static void AppendTraceText(const char *text)
{
    ViewAs<ENGINE_ERROR_STRING>(&g_traceBuffer)->Append(text);
}

char g_traceMessageBuffer[260];
short g_newlineString = 10;
const float g_cameraAngleSpeed = 0.001f;

// ---------------------------------------------------------------------------
// 0x41EB30
// ---------------------------------------------------------------------------

int ENGINE_SERVER::QueueMessage(const void *message)
{
    const dword *header = (const dword *)message;
    dword length = header[0];
    int offset = m_messageSize;

    if ((int)(offset + length) >= 0xFFFF)
        return 0;

    m_messageSize = offset + (int)length;
    memcpy(m_messageBuffer + offset, message, length);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x41EBA0
// ---------------------------------------------------------------------------

int ENGINE_SERVER::PushEvent(dword message, dword wParam, dword lParam)
{
    if (m_eventCount >= 255)
        return 0;

    m_events[m_eventCount].message = message;
    m_events[m_eventCount].wParam = wParam;
    m_events[m_eventCount].lParam = lParam;
    ++m_eventCount;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x41EC00
// ---------------------------------------------------------------------------

void ENGINE_SERVER::ChangeMode(const ENGINE_CONFIG *config, int directCopy)
{
    if (!config)
        return;

    if (directCopy)
    {
        dword saved = m_config.sleepTime;
        m_config = *config;
        m_restartRequested = 1;
        m_config.sleepTime = saved;
    }
    else
    {
        ENGINE_CONFIG tmp = *config;
        dword flags = tmp.changeFlags;

        if (flags & 4)
        {
            lpContext->SetGamma(tmp.gamma);
            m_config.gamma = tmp.gamma;
        }
        if (flags & 8)
        {
            m_config.windowMode = tmp.windowMode;
            m_config.windowWidth = tmp.windowWidth;
            m_config.windowHeight = tmp.windowHeight;
            m_config.bpp = 16;

            const char *error =
                ViewAs<EngineRenderDevice>(lpContext)->ResetDirect3D((int)tmp.windowWidth, (int)tmp.windowHeight);
            if (error)
            {
                ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
                MessageBoxA(lpContext->m_hwnd, error, g_strChangeModeTrace, 0);

                if (g_traceBuffer)
                {
                    if (g_traceLength > (int)strlen(error))
                    {
                        strcpy(g_traceBuffer, error);
                    }
                    else
                    {
                        ENGINE_ERROR_STRING *trace = ViewAs<ENGINE_ERROR_STRING>(&g_traceBuffer);
                        trace->Clear();
                        trace->Append(error);
                    }
                }
                else
                {
                    g_traceLength = (int)strlen(error) + 1;
                    g_traceBuffer = (char *)malloc(g_traceLength);
                    if (g_traceBuffer)
                        strcpy(g_traceBuffer, error);
                }
                WriteTraceLog(g_traceBuffer);

                if (m_config.systemMonitor)
                {
                    dword state = m_state;
                    if (state != 1)
                        m_savedState = state;
                    m_movieApi.m_unk_08 = 0;
                    m_state = 1;
                    m_frameActive = 1;
                    m_quitFlag = 1;
                }
            }
            else
            {
                SetClipScaleB(0x43800000u);
                lpContext->SetGamma(m_config.gamma);
            }
        }
        if (flags & 0x10)
        {
            byte value = (byte)tmp.clearScreen;
            m_config.clearScreen = tmp.clearScreen;
            dword ctxFlags = lpContext->m_flags;
            if (value & 1)
                lpContext->m_flags = ctxFlags | 2;
            else
                lpContext->m_flags = ctxFlags & ~2u;
        }
    }

    ViewAs<G04_INI_FILE>(&g_iniName)->Save(&m_config);
}

// ---------------------------------------------------------------------------
// 0x41EF10 : SERVER::HardwareRestart
// ---------------------------------------------------------------------------

int SERVER::HardwareRestart()
{
    try
    {
        m_restartRequested = 0;

        for (int i = 0; i < m_coreCount; ++i)
        {
            LAYER *core = m_cores[i];
            if (core)
            {
                core->Reset();
                core = m_cores[i];
                if (core)
                {
                    delete core;
                }
                m_cores[i] = 0;
            }
        }

        for (int j = 0; j < 1024; ++j)
            m_coreIndexMap[j] = -1;
        m_coreCount = 0;
        m_messageSize = 0;

        ViewAs<FontTextureCache>(&g_dataTable)->ReleaseAllPages();
        ViewAs<G04_CACHE>(&g_geometryCache)->DeleteRecord(m_api.m_texture);
        ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();

        if (m_coreModule)
        {
            delete m_coreModule;
            m_coreModule = 0;
        }

        for (int k = 0; k < m_moduleCount; ++k)
        {
            if (m_modules[k].refCount > 0)
            {
                FreeLibrary(m_modules[k].hModule);
                --m_loadedModules;
            }
            m_modules[k].refCount = 0;
        }

        lpContext->EnumerateDisplayDevices(&g_consoleLines[0][0]);
        MoveWindow(m_hwnd, 0, 0, m_config.windowWidth, m_config.windowHeight, 1);

        int flags = (int)m_config.windowMode | (4 * (int)m_config.antialiasMode);
        const char *error = lpContext->SetDisplayMode((int)m_config.ddrawDevice, (int)m_config.windowWidth,
                                                      (int)m_config.windowHeight, 16, flags, m_hwnd);
        if (error)
        {
            lpContext = &g_engineContext;
            if (lpContext->m_modeCounter > 1)
            {
                m_config.ddrawDevice = 0;
                for (;;)
                {
                    if (m_config.ddrawDevice >= lpContext->m_modeCounter)
                        break;
                    flags = (int)m_config.windowMode | (4 * (int)m_config.antialiasMode);
                    m_config.bpp = 16;
                    error = lpContext->SetDisplayMode((int)m_config.ddrawDevice, (int)m_config.windowWidth,
                                                      (int)m_config.windowHeight, 16, flags, m_hwnd);
                    if (!error)
                        break;
                    lpContext = &g_engineContext;
                    ++lpContext->m_modeCounter;
                }
                if (error)
                {
                    ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
                    MessageBoxA(lpContext->m_hwnd, error, g_strDxInitCaption, 0);
                }
            }
            else
            {
                ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
                MessageBoxA(lpContext->m_hwnd, error, g_strDxInitTitle, 0);
            }
            return 0;
        }

        ViewAs<FontTextureCache>(&g_dataTable)->SetDevice(lpContext->m_device);
        g_renderCache.ResetColors();
        ViewAs<SERVER>(this)->SetupCursor(2, 0);

        lpContext = &g_engineContext;
        m_cursorCenter.x = lpContext->m_width / 2;
        m_cursorCenter.y = lpContext->m_height / 2;
        m_cursorSaved.x = m_cursorCenter.x;
        m_cursorPos.x = m_cursorCenter.x;
        m_cursorPos.y = m_cursorCenter.y;
        m_cursorSaved.y = m_cursorCenter.y;
        SetCursorPos(m_cursorPos.x, m_cursorSaved.y);

        m_overrideDelta = 0;
        m_exitCode = 0;
        strcpy(m_coreName, m_config.moduleName);
        int module = LoadModule(m_coreName);
        if (module < 0)
        {
            m_state = 1;
            m_frameActive = 1;
        }
        else
        {
            m_coreModule = ViewAs<ENGINE_ENTITY>(m_modules[module].createProc(0));
            if (m_coreModule)
            {
                g_apiBaseCon.m_nLayerId = -1;
                g_apiBaseCon.m_nLayerIndex = -1;
                m_coreModule->Init(&g_apiBaseCon);
                m_coreModule->m.m_active = 1;
            }
        }

        SetClipScaleB(0x43800000u);
        m_api.m_texture = g_geometryCache.LoadFile(g_strCursorClf, -1);
        m_api.m_flags = 18;
        m_api.m_boundsRadius =
            ViewAs<G04_CACHE>(&g_geometryCache)->GetBounds((int)m_api.m_texture, &m_api.m_boundsA0, &m_api.m_boundsB0);
        m_api.m_unk_128 = 0;
        m_api.m_unk_12C = 0;
        m_api.m_unk_130 = 0;
        m_api.m_cameraPosZ = 2.0f;
        m_api.m_cameraPosX = -0.2f;
        m_api.m_cameraPosY = 0.2f;
        m_api.m_cameraAngleY = -1.57079637f;
        m_api.m_cameraAngleX = -0.78539819f;
        m_unk_36B74 = 1.0f;
        lpContext->SetGamma(m_config.gamma);
        return 1;
    }
    catch (char *text)
    {
        g_logPointer->AppendTrace(text);
        g_logPointer->AppendTrace(g_strTraceServerHardwareRestart);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceServerHardwareRestart);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x41F390 : SERVER::Init
// ---------------------------------------------------------------------------

int SERVER::Init(HWND hwnd)
{
    try
    {
        m_hwnd = hwnd;
        lpContext = &g_engineContext;

        ENGINE_LIGHT_CACHE *engine = new ENGINE_LIGHT_CACHE(lpContext, &g_geometryCache);
        g_lightCache = (dword)engine;

        m_messageBuffer = (char *)malloc(0xFFFF);
        if (!m_messageBuffer)
            return 0;

        ViewAs<G04_INI_FILE>(&g_iniName)->Parse(&m_config);
        m_config.bpp = 16;
        lpContext->EnumerateDisplayDevices(&g_consoleLines[0][0]);
        MoveWindow(hwnd, 0, 0, m_config.windowWidth, m_config.windowHeight, 1);

        int flags = (int)m_config.windowMode | (4 * (int)m_config.antialiasMode);
        const char *error = lpContext->SetDisplayMode((int)m_config.ddrawDevice, (int)m_config.windowWidth,
                                                      (int)m_config.windowHeight, 16, flags, hwnd);
        if (error)
        {
            if (lpContext->m_modeCounter > 1)
            {
                m_config.ddrawDevice = 0;
                for (;;)
                {
                    if (m_config.ddrawDevice >= lpContext->m_modeCounter)
                        break;
                    flags = (int)m_config.windowMode | (4 * (int)m_config.antialiasMode);
                    m_config.bpp = 16;
                    error = lpContext->SetDisplayMode((int)m_config.ddrawDevice, (int)m_config.windowWidth,
                                                      (int)m_config.windowHeight, 16, flags, m_hwnd);
                    if (!error)
                        break;
                    lpContext = &g_engineContext;
                    ++lpContext->m_modeCounter;
                }
                if (error)
                {
                    ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
                    MessageBoxA(lpContext->m_hwnd, error, g_strDxInitAlt2, 0);
                }
            }
            else
            {
                ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
                MessageBoxA(lpContext->m_hwnd, error, g_strDxInitAlt1, 0);
            }
            return 0;
        }

        lpContext->SetRenderState(8, 3);
        lpContext->SetGamma(m_config.gamma);

        HRSRC resourceInfo = FindResourceA(0, (LPCSTR)0x66, g_strBinaryType);
        HGLOBAL resource = LoadResource(0, resourceInfo);
        void *data = LockResource(resource);
        g_renderCache.Load(data);

        g_mciVideo.SetWnd(hwnd);

        if (m_config.soundOnRaw)
            m_api.m_soundEnabled = 1;
        else
            m_api.m_soundEnabled = 0;

        if (m_api.m_soundEnabled)
        {
            g_server.m_config.changeFlags |= 3;
            if (!g_sound.InitDirectSound(hwnd))
            {
                m_config.soundOff = 1;
                m_config.musicOff = 1;
            }
        }

        m_timing[0] = 0;
        m_timing[1] = 0;
        m_timing[2] = 0;
        m_timing[3] = 0;
        m_timing[2] = (int)(lpContext->m_width * 6) / 100;
        m_timing[3] = m_timing[2];

        m_mutex = CreateMutexA(0, 0, g_strThreadSyncName);
        ViewAs<SERVER>(this)->SetupCursor(2, 0);
        m_exitCode = 0;

        strcpy(m_coreName, m_config.moduleName);
        int module = LoadModule(m_coreName);
        if (module < 0)
        {
            wsprintfA(g_sharedMessageBuffer, g_strNoCoreFormat, m_coreName);

            if (g_traceBuffer)
            {
                if (g_traceLength > (int)strlen(g_sharedMessageBuffer))
                {
                    strcpy(g_traceBuffer, g_sharedMessageBuffer);
                }
                else
                {
                    free(g_traceBuffer);
                    g_traceBuffer = 0;
                    g_traceLength = 0;
                    AppendTraceText(g_sharedMessageBuffer);
                }
            }
            else
            {
                AppendTraceText(g_sharedMessageBuffer);
            }
            WriteTraceLog(g_traceBuffer);

            if (m_config.systemMonitor)
            {
                if (m_state != 1)
                    m_savedState = m_state;
                m_movieApi.m_unk_08 = 0;
                m_state = 1;
                m_frameActive = 1;
                m_quitFlag = 1;
            }
        }
        else
        {
            m_coreModule = ViewAs<ENGINE_ENTITY>(m_modules[module].createProc(0));
            if (m_coreModule)
            {
                g_apiBaseCon.m_nLayerId = -1;
                g_apiBaseCon.m_nLayerIndex = -1;
                m_coreModule->Init(&g_apiBaseCon);
                m_coreModule->m.m_active = 1;
            }
        }

        m_cursorCenter.x = lpContext->m_width / 2;
        m_cursorCenter.y = lpContext->m_height / 2;
        m_cursorSaved.x = m_cursorCenter.x;
        m_cursorPos.x = m_cursorCenter.x;
        m_cursorPos.y = m_cursorCenter.y;
        m_cursorSaved.y = m_cursorCenter.y;
        SetCursorPos(m_cursorPos.x, m_cursorSaved.y);

        ViewAs<FontTextureCache>(&g_dataTable)->SetDevice(lpContext->m_device);
        m_api.m_texture = g_geometryCache.LoadFile(g_strCursorClfAlt, -1);
        m_api.m_flags = 18;
        m_api.m_boundsRadius =
            ViewAs<G04_CACHE>(&g_geometryCache)->GetBounds((int)m_api.m_texture, &m_api.m_boundsA0, &m_api.m_boundsB0);
        m_api.m_unk_128 = 0;
        m_api.m_unk_12C = 0;
        m_api.m_unk_130 = 0;
        m_api.m_cameraPosZ = 2.0f;
        m_api.m_cameraPosX = -0.2f;
        m_api.m_cameraPosY = 0.2f;
        m_api.m_cameraAngleY = -1.57079637f;
        m_api.m_cameraAngleX = -0.78539819f;

        if (GetAsyncKeyState(16) >= 0)
        {
            g_server.m_config.changeFlags |= 3;
            g_sound.StopAllVoices();
            g_sound.ReleaseStreams();
            g_mciVideo.Play(g_strResourceWorldsLogo1Avi);
            m_frameActive = 0;
            ViewAs<EngineRenderDevice>(lpContext)->FlipToGDISurface();
            g_moviePlaying = 1;
        }
        return 1;
    }
    catch (char *text)
    {
        if (text)
        {
            if (g_traceBuffer && g_traceLength > (int)strlen(text))
                strcpy(g_traceBuffer, text);
            else
            {
                if (g_traceBuffer)
                {
                    free(g_traceBuffer);
                    g_traceBuffer = 0;
                    g_traceLength = 0;
                }
                AppendTraceText(text);
            }
        }
        if (g_traceBuffer && g_traceLength > (int)strlen(ViewAs<const char>(&g_newlineString)))
            strcpy(g_traceBuffer, ViewAs<const char>(&g_newlineString));
        else
            AppendTraceText(ViewAs<const char>(&g_newlineString));

        WriteTraceLog(g_traceBuffer);
        if (m_config.systemMonitor)
        {
            if (m_state != 1)
                m_savedState = m_state;
            m_movieApi.m_unk_08 = 0;
            m_state = 1;
            m_frameActive = 1;
            m_quitFlag = 1;
        }
        return 0;
    }
    catch (...)
    {
        if (g_traceBuffer && g_traceLength > (int)strlen(g_strTraceServerInit))
            strcpy(g_traceBuffer, g_strTraceServerInit);
        else
        {
            if (g_traceBuffer)
            {
                free(g_traceBuffer);
                g_traceBuffer = 0;
                g_traceLength = 0;
            }
            AppendTraceText(g_strTraceServerInit);
        }
        if (g_traceBuffer && g_traceLength > (int)strlen(ViewAs<const char>(&g_newlineString)))
            strcpy(g_traceBuffer, ViewAs<const char>(&g_newlineString));
        else
            AppendTraceText(ViewAs<const char>(&g_newlineString));

        WriteTraceLog(g_traceBuffer);
        if (m_config.systemMonitor)
        {
            if (m_state != 1)
                m_savedState = m_state;
            m_movieApi.m_unk_08 = 0;
            m_state = 1;
            m_frameActive = 1;
            m_quitFlag = 1;
        }
        return 0;
    }
}

// ---------------------------------------------------------------------------
// 0x41FC80 : SERVER::Shutdown
// ---------------------------------------------------------------------------

int ENGINE_SERVER::Shutdown()
{
    while (m_unk_36B78)
    {
    }

    if (m_mutex)
        CloseHandle(m_mutex);

    for (int i = 0; i < m_coreCount; ++i)
    {
        LAYER *core = m_cores[i];
        if (core)
        {
            core->Reset();
            core = m_cores[i];
            if (core)
            {
                delete core;
            }
            m_cores[i] = 0;
        }
    }

    for (int j = 0; j < 1024; ++j)
        m_coreIndexMap[j] = -1;
    m_coreCount = 0;
    m_messageSize = 0;
    if (m_messageBuffer)
    {
        free(m_messageBuffer);
        m_messageBuffer = 0;
    }

    ViewAs<FontTextureCache>(&g_dataTable)->ReleaseAllPages();
    ViewAs<G04_CACHE>(&g_geometryCache)->DeleteRecord(m_api.m_texture);

    if (g_lightCache)
        delete ViewAddress<ENGINE_LIGHT_CACHE>(g_lightCache);

    ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();

    if (m_coreModule)
    {
        delete m_coreModule;
        m_coreModule = 0;
    }

    for (int k = 0; k < m_moduleCount; ++k)
    {
        if (m_modules[k].refCount > 0)
        {
            FreeLibrary(m_modules[k].hModule);
            --m_loadedModules;
        }
        m_modules[k].refCount = 0;
    }

    if (m_auxHandle)
        CloseHandle(m_auxHandle);

    ViewAs<G04_INI_FILE>(&g_iniName)->Save(&m_config);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x41FDE0
// ---------------------------------------------------------------------------

int ENGINE_SERVER::OpenResourceStub(int, dword)
{
    return -1;
}

// ---------------------------------------------------------------------------
// 0x41FDF0
// ---------------------------------------------------------------------------

int ENGINE_SERVER::LoadResourceByName(int type, const char *name)
{
    if (!name)
        return -1;

    try
    {
        switch (type)
        {
            case 1:
                if (m_logLoading)
                    G03_LogNoop(this, g_strLoadingGeometry, name);
                return g_geometryCache.LoadFile(name, -1);
            case 2:
                if (m_logLoading)
                    G03_LogNoop(this, g_strLoadingTexture, name);
                return lpContext->CreateTexture(name);
            default:
                return -1;
        }
    }
    catch (...)
    {
        wsprintfA(g_traceMessageBuffer, g_strBadResourceNotLoaded, name);

        if (!g_traceBuffer)
        {
            AppendErrorMessage(ViewAs<ENGINE_ERROR_STRING>(&g_traceBuffer), g_traceMessageBuffer);
        }
        else
        {
            if (g_traceLength > (int)strlen(g_traceMessageBuffer))
            {
                strcpy(g_traceBuffer, g_traceMessageBuffer);
            }
            else
            {
                free(g_traceBuffer);
                g_traceBuffer = 0;
                g_traceLength = 0;
                AppendTraceText(g_traceMessageBuffer);
            }
        }
        WriteTraceLog(g_traceBuffer);

        if (m_config.systemMonitor)
        {
            dword state = m_state;
            if (state != 1)
                m_savedState = state;
            m_movieApi.m_unk_08 = 0;
            m_state = 1;
            m_frameActive = 1;
            m_quitFlag = 1;
        }
        return -1;
    }
}

// ---------------------------------------------------------------------------
// 0x41FFE0
// ---------------------------------------------------------------------------

struct LOADED_RESOURCE
{
    byte unk_00[0x0C];
    dword flags;      // +0x0C
    int firstHandle;  // +0x10
    byte unk_14[0x138 - 0x14];
    int secondHandle;  // +0x138
};

void ENGINE_SERVER::ReleaseLoadedResource(void *resource)
{
    LOADED_RESOURCE *res = ViewAs<LOADED_RESOURCE>(resource);
    if (!res)
        return;

    if (res->flags & 2)
        ViewAs<G04_CACHE>(&g_geometryCache)->DeleteRecord(res->firstHandle);
    if (res->flags & 0x80)
    {
        int second = res->secondHandle;
        if (second >= 0)
            ViewAs<G04_CACHE>(&g_geometryCache)->DeleteRecord(second);
    }
}

// ---------------------------------------------------------------------------
// 0x420020
// ---------------------------------------------------------------------------

int ENGINE_SERVER::SetErrorText(const char *text)
{
    char *buffer = g_traceBuffer;

    // Single pass over the buffer update; every skip path leaves the loop
    // for the shared log tail.
    do
    {
        if (buffer == 0)
        {
            if (!text)
                break;
            g_traceLength = (int)strlen(text);
            buffer = (char *)malloc(++g_traceLength);
            g_traceBuffer = buffer;
            if (!buffer)
                break;
        }
        else if (g_traceLength <= (int)strlen(text))
        {
            free(buffer);
            g_traceBuffer = 0;
            g_traceLength = 0;
            AppendTraceText(text);
            buffer = g_traceBuffer;
            break;
        }
        strcpy(buffer, text);
    } while (0);

    WriteTraceLog(buffer);

    int result = m_config.systemMonitor;
    if (result)
    {
        result = m_state;
        if (result != 1)
            m_savedState = result;
        m_movieApi.m_unk_08 = 0;
        m_state = 1;
        m_frameActive = 1;
        m_quitFlag = 1;
    }
    return result;
}

// ---------------------------------------------------------------------------
// 0x420120
// ---------------------------------------------------------------------------

void SERVER::Realize()
{
    try
    {
        if (m_state & 4)
            Realize_Layers();

        if (m_state & 2)
        {
            if (m_coreModule)
            {
                if (m_config.clearScreen)
                    lpContext->FillSprite(-1, 0);
                m_coreModule->Realize(m_delta, 0);
                lpContext->FlipFrameSimple();
            }
        }

        if (m_state & 1)
            Realize_Core();
    }
    catch (char *text)
    {
        g_logPointer->AppendTrace(text);
        g_logPointer->AppendTrace(g_strTraceServerRealize);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceServerRealize);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x420220
// ---------------------------------------------------------------------------

void SERVER::Realize_Core()
{
    try
    {
        if (lpContext->BeginFrame() != 0)
        {
            ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
            return;
        }
        lpContext->ClearViewport();

        int mode = m_movieApi.m_unk_08;
        if (mode == 0)
        {
            if (!g_traceBuffer)
            {
                dword state = m_savedState;
                m_state = state;
                if (state)
                    m_frameActive = 1;
                m_quitFlag = 0;
            }
            ENGINE_DrawFormattedText(&g_renderCache, 0, 0, g_strStormEngineSplash, 1, 5);
            ENGINE_DrawFormattedText(&g_renderCache, 0, g_debugLineHeight, g_strExceptionsStack, 1);
            ENGINE_DrawFormattedText(&g_renderCache, 0, 2 * g_debugLineHeight, g_traceBuffer);
        }
        else if (mode == 1)
        {
            int textures = 0;
            for (int t = 0; t < 1024; ++t)
            {
                if (lpContext->m_textureHandles[t])
                    ++textures;
            }

            ENGINE_DrawFormattedText(&g_renderCache, 0, 0, g_strDebugLayersLoadedModules, 1, m_coreCount, 0, 1,
                                     m_loadedModules, 0, 1, m_coreName, 0, 1, m_objectCount, 0, 1, g_renderedItemCount);

            int lineHeight = g_debugLineHeight;
            ENGINE_DrawFormattedText(&g_renderCache, 0, lineHeight, g_strDebugTexturesMemory, 1, g_textureNameCount, 0,
                                     1, g_loadedTextureCount, 0, 1, (double)g_loadedTextureBytes * g_mbScale);

            ENGINE_DrawFormattedText(&g_renderCache, 0, 2 * lineHeight, g_strDebugSoundsBuffers, 1, g_soundCount, 0, 1,
                                     g_soundBufferCount, 0, 1, textures);

            int line = 3;
            int y = line * lineHeight;
            int x = 0;
            for (int i = 0; i < m_moduleCount; ++i)
            {
                if (m_modules[i].refCount)
                {
                    ENGINE_DrawFormattedText(&g_renderCache, x, y, g_strFormatNameCharInt, m_modules[i].name, 1,
                                             m_modules[i].refCount);
                    int next = line + 1;
                    if (next * lineHeight <= (int)m_config.windowHeight - lineHeight)
                    {
                        line = next;
                    }
                    else
                    {
                        line = 2;
                        x = (int)m_config.windowWidth / 2;
                    }
                    y = line * lineHeight;
                }
            }
        }
        else if (mode == 2)
        {
            ENGINE_DrawFormattedText(&g_renderCache, 0, 0, g_strTopSleepers, 0x14);
            ENGINE_DrawFormattedText(&g_renderCache, 0, g_debugLineHeight, g_strDebugExecute, 0x14);
            ENGINE_DrawFormattedText(&g_renderCache, 0x140, g_debugLineHeight, g_strDebugRealize, 0x14);

            int line = 2;
            for (int i = 0; i < m_tableLayerCount; ++i)
            {
                ENGINE_DrawFormattedText(&g_renderCache, 0, line * g_debugLineHeight, g_strFormatNameCharIntAlt1,
                                         m_layersB[i].name, 1, m_layersB[i].unk_00);
                ENGINE_DrawFormattedText(&g_renderCache, 0x140, line * g_debugLineHeight, g_strFormatNameCharIntAlt2,
                                         m_layersA[i].name, 1, m_layersA[i].unk_00);
                ++line;
            }
        }
        lpContext->FlipFrame();
    }
    catch (char *text)
    {
        g_logPointer->AppendTrace(text);
        g_logPointer->AppendTrace(g_strTraceServerRealizeCore);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceServerRealizeCore);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x4205C0
// ---------------------------------------------------------------------------

static dword ReadTimestamp()
{
    return (dword)GetTickCount();
}

void SERVER::Realize_Layers()
{
    try
    {
        g_frameValue = 0;
        if (lpContext->BeginFrame() != 0)
        {
            ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
            return;
        }

        lpContext->SetTextureStageState(0, 16, 2);
        lpContext->SetTextureStageState(0, 17, 2);
        lpContext->SetTextureStageState(0, 18, 3);
        lpContext->SetRenderState(8, 3);

        m_objectCount = 0;
        g_renderedItemCount = 0;

        for (int ci = 0; ci < m_coreCount; ++ci)
        {
            LAYER *core = m_cores[ci];
            if (!core || core->m_paused)
                continue;

            int state = core->m_layerMode;
            if (state == 1 || state == 3)
            {
                if (core->m_exclusiveEntity)
                    core->m_exclusiveEntity->Realize(m_delta, 0);
                continue;
            }

            if (core->m_flags & 1)
                ViewAddress<ENGINE_LIGHT_CACHE>(g_lightCache)->RealizeLayer(core->m_layerTag, 5, 0);

            m_objectCount += core->m_entityCount;

            for (int li = 0; li < core->m_cameraCount; ++li)
            {
                ++g_renderedItemCount;
                ENGINE_CAMERA_RECORD *layer = &core->m_cameras[li];
                if (!layer->m_enabled)
                    continue;

                if (layer->m_renderValue >= g_f_zero)
                    lpContext->m_value = layer->m_renderValue;

                int left = (int)layer->m_rect[0];
                int top = (int)layer->m_rect[1];
                int right = (int)layer->m_rect[2];
                int bottom = (int)layer->m_rect[3];
                float width = (float)(right - left);
                float height = (float)(bottom - top);
                float centerX = width * g_f_half + (float)left;
                float centerY = height * g_f_half + (float)top;

                lpContext->SetProjection(layer->m_fov, width, height, centerX, centerY);

                LAYER *c = m_cores[ci];
                g_alphaRamp = c->m_layerData.m_alphaRamp;
                lpContext->SetRenderState(34, c->m_layerData.m_fogColor);
                SetClipScaleB(reinterpret_cast<dword &>(c->m_layerData.m_depthAlphaScale));
                ViewAs<ENGINE_G12_RENDERER>(lpContext)->SetupCamera(layer->m_vecA[0], layer->m_vecA[1],
                                                                    layer->m_vecA[2], layer->m_vecB[0],
                                                                    layer->m_vecB[1], layer->m_vecB[2]);

                for (int ii = 0; ii < core->m_entityCount; ++ii)
                {
                    ENGINE_ENTITY *item = core->m_entities[ii];
                    if (!item->m.m_active)
                        continue;
                    if (item->m.m_flags & 0x1000)
                        continue;

                    if (item->m.m_flags & 0x10)
                    {
                        if (item->m.m_ownerId <= 0)
                        {
                            ViewAs<ENGINE_G12_RENDERER>(lpContext)->ApplyCamera(
                                item->m_position[0], item->m_position[1], item->m_position[2], item->m_rotation[0],
                                item->m_rotation[1], item->m_rotation[2], ViewAs<ENGINE_G12_MATRIX4>(item->m_matrix),
                                1);
                        }
                        else if (item->m.m_ownerId < 10240 && core->GetEntity(item->m.m_ownerId))
                        {
                            ViewAs<ENGINE_G12_RENDERER>(lpContext)->ApplyCamera(
                                0.0f, 0.0f, 0.0f, item->m_angle[0], item->m_angle[1], item->m_angle[2],
                                ViewAs<ENGINE_G12_MATRIX4>(item->m_matrix), 0);
                        }
                        else
                        {
                            continue;
                        }
                    }

                    core->m_executingId2 = item->m.m_id;
                    g_renderTicks = ReadTimestamp();
                    if (item->m.m_flags & 1)
                    {
                        item->Realize(m_delta, (dword)li);
                    }
                    else
                    {
                        ViewAs<G04_CACHE>(&g_geometryCache)->DrawInstance(core->m_layerTag, item->m.m_id);
                    }
                    dword end = ReadTimestamp();
                    g_renderTicks = end - g_renderTicks;
                    item->m.m_time = g_renderTicks;
                    core->m_executingId2 = -1;
                }
            }

            if (core->m_layerMode == 2)
            {
                if (core->m_exclusiveEntity)
                    core->m_exclusiveEntity->Realize(m_delta, 0);
            }
        }

        if (m_showIntroFlag == 1 && m_coreCount > 0)
        {
            int idx = m_coreIndexMap[0];
            if (idx >= 0 && idx < 0x400 && idx < m_coreCount && m_cores[idx])
            {
                int size = 5 * lpContext->m_width / 100;
                int half = size / 2;
                float fsize = (float)size;
                float cx = (float)(m_cursorPos.x + half);
                float cy = (float)(m_cursorPos.y + half);
                lpContext->SetProjection(0.5f, fsize, fsize, cx, cy);
                ViewAs<ENGINE_G12_RENDERER>(lpContext)->SetupCamera(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                ViewAs<ENGINE_G12_RENDERER>(lpContext)->ApplyCamera(
                    m_api.m_cameraPosX, m_api.m_cameraPosY, m_api.m_cameraPosZ, m_api.m_cameraAngleX,
                    m_api.m_cameraAngleY, m_api.m_cameraAngleZ, ViewAs<ENGINE_G12_MATRIX4>(m_api.m_matrix), 1);
                lpContext->SetRenderState(7, 0);
                ViewAs<G04_CACHE>(&g_geometryCache)->DrawInstanceSimple(ViewAs<G04_TEXTURE_INSTANCE>(&m_api));
                lpContext->SetRenderState(7, 1);
                m_api.m_cameraAngleZ -= (float)m_delta * g_cameraAngleSpeed;
            }
        }

        if (GetAsyncKeyState('A') && GetAsyncKeyState('7'))
            ENGINE_DrawFormattedText(&g_renderCache, 2, 2, g_strStormEngineVersion16);

        if (g_cheatFlag && GetAsyncKeyState('A') < 0 && GetAsyncKeyState('R') < 0 && GetAsyncKeyState('C') < 0
            && GetAsyncKeyState('T') < 0)
        {
            char decoded[256];
            memset(decoded, 0, sizeof(decoded));
            for (int i = 0; i < 0x25; ++i)
                decoded[i] = (char)(g_creditsEncoded[i] ^ 0x55);
            ENGINE_DrawFormattedText(&g_renderCache, 0, 0, g_strStormEngineVersionFormat, 1, 5, decoded);
        }

        if (m_api.m_endSceneCountdown > 0)
        {
            --m_api.m_endSceneCountdown;
            lpContext->EndScene();
        }
        lpContext->FlipFrame();
    }
    catch (char *text)
    {
        g_logPointer->AppendTrace(text);
        g_logPointer->AppendTrace(g_strTraceServerRealizeLayers);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceServerRealizeLayers);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x420C70
// ---------------------------------------------------------------------------

void ENGINE_SERVER::RenderCoreItem(int handle, int itemIndex)
{
    if (m_coreCount <= 0)
        return;
    if (handle < 0 || handle >= 1024)
        return;

    int index = m_coreIndexMap[handle];
    if (index < 0 || index >= 1024)
        return;

    LAYER *core = m_cores[index];
    if (!core)
        return;

    ENGINE_ENTITY *item = core->GetEntity(itemIndex);
    if (!item)
        return;

    if (item->m.m_ownerId <= 0)
    {
        ViewAs<ENGINE_G12_RENDERER>(lpContext)->ApplyCamera(
            item->m_position[0], item->m_position[1], item->m_position[2], item->m_rotation[0], item->m_rotation[1],
            item->m_rotation[2], ViewAs<ENGINE_G12_MATRIX4>(item->m_matrix), 1);
        ViewAs<G04_CACHE>(&g_geometryCache)->DrawInstance(handle, item->m.m_id);
    }
    else if (item->m.m_ownerId < 10240)
    {
        if (core->GetEntity(item->m.m_ownerId))
        {
            ViewAs<ENGINE_G12_RENDERER>(lpContext)->ApplyCamera(0.0f, 0.0f, 0.0f, item->m_angle[0], item->m_angle[1],
                                                                item->m_angle[2],
                                                                ViewAs<ENGINE_G12_MATRIX4>(item->m_matrix), 0);
            ViewAs<G04_CACHE>(&g_geometryCache)->DrawInstance(handle, item->m.m_id);
        }
    }
}

// ---------------------------------------------------------------------------
// 0x420D80
// ---------------------------------------------------------------------------

void SERVER::ProcessSystemMessages()
{
    try
    {
        for (int i = 0; i < m_eventCount; ++i)
            ProcessSystemMessages_Direct(m_events[i].message, m_events[i].wParam, m_events[i].lParam);

        if (m_coreModule)
        {
            for (int j = 0; j < m_eventCount; ++j)
                m_coreModule->ProcessMessage(m_events[j].message, m_events[j].wParam, m_events[j].lParam);
        }

        for (int k = 0; k < m_coreCount; ++k)
        {
            if (!m_cores[k])
                continue;
            if (m_cores[k]->m_shareMode == 3 || m_cores[k]->m_shareMode == 1)
                continue;
            for (int m = 0; m < m_eventCount; ++m)
                m_cores[k]->ProcessInput(m_events[m].message, m_events[m].wParam, m_events[m].lParam);
        }

        m_eventCount = 0;
    }
    catch (char *text)
    {
        g_logPointer->AppendTrace(text);
        g_logPointer->AppendTrace(g_strTraceServerProcessSystemMessages);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceServerProcessSystemMessages);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x420F00
// ---------------------------------------------------------------------------

int ENGINE_SERVER::LoadModule(const char *name)
{
    if (!name)
        return -1;

    int count = m_moduleCount;
    if (count > 0)
    {
        for (int i = 0; i < count; ++i)
        {
            if (strcmp(name, m_modules[i].name) == 0 && m_modules[i].refCount != 0)
            {
                ++m_modules[i].refCount;
                return i;
            }
        }
    }

    int index = 0;
    int addCount = 0;
    if (count > 0)
    {
        for (index = 0; index < count; ++index)
        {
            if (m_modules[index].refCount == 0)
                break;
        }
        if (index >= count)
        {
            if (count >= 1024)
                return -1;
            index = count;
            addCount = 1;
        }
    }
    else
    {
        if (count >= 1024)
            return -1;
        index = count;
        addCount = 1;
    }

    char fileName[32];
    strcpy(fileName, g_strModulesDir);
    strcat(fileName, name);
    strcat(fileName, g_dllExtension);

    strcpy(m_modules[index].name, name);
    _strlwr(m_modules[index].name);

    HMODULE library = LoadLibraryA(fileName);
    m_modules[index].hModule = library;
    if (!library)
        return -1;

    void *proc = (void *)GetProcAddress(library, (LPCSTR)1);
    m_modules[index].createProc = (void *(*)(int))proc;
    if (!proc)
        return -1;

    m_modules[index].refCount = 1;
    ++m_loadedModules;
    if (addCount)
        ++m_moduleCount;
    return index;
}

// ---------------------------------------------------------------------------
// 0x421110
// ---------------------------------------------------------------------------

int ENGINE_SERVER::RegisterData(const char *name)
{
    if (!name)
        return 0;

    int count = m_dataCount;
    if (count > 0)
    {
        for (int i = 0; i < count; ++i)
        {
            if (strcmp(name, m_data[i].name) == 0 && m_data[i].refCount != 0)
            {
                ++m_data[i].refCount;
                return i;
            }
        }
    }

    int index = 0;
    int addCount = 0;
    if (count > 0)
    {
        for (index = 0; index < count; ++index)
        {
            if (m_data[index].refCount == 0)
                break;
        }
        if (index >= count)
        {
            if (count >= 1024)
                return -1;
            index = count;
            addCount = 1;
        }
    }
    else
    {
        if (count >= 1024)
            return -1;
        index = count;
        addCount = 1;
    }

    strcpy(m_data[index].name, name);
    _strlwr(m_data[index].name);
    m_data[index].refCount = 1;
    if (addCount)
        ++m_dataCount;
    return index;
}

// ---------------------------------------------------------------------------
// 0x421250
// ---------------------------------------------------------------------------

int ENGINE_SERVER::OpenResourceByName(const char *moduleName, const char *dataName)
{
    const char *module;
    const char *data;

    if (moduleName)
    {
        module = moduleName;
        data = dataName ? dataName : moduleName;
    }
    else
    {
        if (!dataName)
            return -1;
        module = dataName;
        data = dataName;
    }

    WaitForSingleObject(m_mutex, INFINITE);
    int moduleIndex = LoadModule(module);
    if (moduleIndex == -1)
    {
        ReleaseMutex(m_mutex);
        return -1;
    }
    int dataIndex = RegisterData(data);
    if (dataIndex == -1)
    {
        ReleaseMutex(m_mutex);
        return -1;
    }
    ReleaseMutex(m_mutex);
    return (moduleIndex & 0xFFFF) | (dataIndex << 16);
}

// ---------------------------------------------------------------------------
// 0x421300
// ---------------------------------------------------------------------------

int ENGINE_SERVER::InvokeModuleCreate(dword handle)
{
    unsigned short moduleIndex = (unsigned short)handle;
    unsigned short dataIndex = (unsigned short)(handle >> 16);
    return PointerToInt(m_modules[moduleIndex].createProc((int)&m_data[dataIndex].name));
}

// ---------------------------------------------------------------------------
// 0x421340
// ---------------------------------------------------------------------------

void ENGINE_SERVER::ReleaseResource(dword handle)
{
    unsigned short moduleIndex = (unsigned short)handle;
    unsigned short dataIndex = (unsigned short)(handle >> 16);

    if ((int)moduleIndex < 0 || (int)moduleIndex >= m_moduleCount)
        return;

    SERVER_MODULE *module = &m_modules[moduleIndex];
    if (--module->refCount == 0)
    {
        FreeLibrary(module->hModule);
        --m_loadedModules;
    }

    if ((int)dataIndex < 0 || (int)dataIndex >= m_dataCount)
        return;
    --m_data[dataIndex].refCount;
}

// ---------------------------------------------------------------------------
// 0x4213C0
// ---------------------------------------------------------------------------

int ENGINE_SERVER::GetResourceNames(dword handle, char **moduleName, char **dataName)
{
    unsigned short moduleIndex = (unsigned short)handle;
    unsigned short dataIndex = (unsigned short)(handle >> 16);

    if ((int)moduleIndex < 0 || (int)moduleIndex >= m_moduleCount)
        return 0;

    *moduleName = m_modules[moduleIndex].name;
    if ((int)dataIndex < 0 || (int)dataIndex >= m_dataCount)
        return 0;

    *dataName = m_data[dataIndex].name;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x421420
// ---------------------------------------------------------------------------

void ENGINE_SERVER::ReleaseModule(int index)
{
    if (index < 0 || index >= m_moduleCount)
        return;

    if (--m_modules[index].refCount == 0)
    {
        FreeLibrary(m_modules[index].hModule);
        --m_loadedModules;
    }
}

// ---------------------------------------------------------------------------
// 0x421470
// ---------------------------------------------------------------------------

void ENGINE_SERVER::ReleaseModuleByName(const char *name)
{
    for (int i = 0; i < m_moduleCount; ++i)
    {
        if (strcmp(name, m_modules[i].name) == 0)
        {
            if (--m_modules[i].refCount == 0)
            {
                FreeLibrary(m_modules[i].hModule);
                --m_loadedModules;
            }
            return;
        }
    }
}

// ---------------------------------------------------------------------------
// 0x421500
// ---------------------------------------------------------------------------

void ENGINE_SERVER::UnloadByName(const char *argModule, const char *argData)
{
    const char *dataName;
    const char *moduleName;

    if (!argModule)
    {
        if (!argData)
            return;
        dataName = argData;
        moduleName = dataName;
    }
    else
    {
        if (!argData)
            dataName = argModule;
        else
            dataName = argData;
        moduleName = argModule;
    }

    if (dataName)
    {
        for (int i = 0; i < m_dataCount; ++i)
        {
            if (strcmp(dataName, m_data[i].name) == 0)
                --m_data[i].refCount;
        }
    }

    for (int j = 0; j < m_moduleCount; ++j)
    {
        if (strcmp(moduleName, m_modules[j].name) == 0)
        {
            if (--m_modules[j].refCount == 0)
            {
                FreeLibrary(m_modules[j].hModule);
                --m_loadedModules;
                return;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// 0x421620
// ---------------------------------------------------------------------------

int ENGINE_SERVER::FindModule(const char *name)
{
    for (int i = 0; i < m_moduleCount; ++i)
    {
        if (strcmp(name, m_modules[i].name) == 0)
            return i;
    }
    return -1;
}

// ---------------------------------------------------------------------------
// 0x421690
// ---------------------------------------------------------------------------

int ENGINE_SERVER::FindResourceHandle(const char *argModule, const char *argData)
{
    const char *moduleName;
    const char *dataName;

    if (!argModule)
    {
        if (!argData)
            return -1;
        dataName = argData;
        moduleName = dataName;
    }
    else
    {
        if (!argData)
            dataName = argModule;
        else
            dataName = argData;
        moduleName = argModule;
    }

    int i;
    int moduleIndex = -1;
    for (i = 0; i < m_moduleCount; ++i)
    {
        if (_strcmpi(moduleName, m_modules[i].name) == 0)
        {
            moduleIndex = i;
            break;
        }
    }
    if (moduleIndex < 0)
        return -1;

    int dataIndex = -1;
    for (i = 0; i < m_dataCount; ++i)
    {
        if (_strcmpi(dataName, m_data[i].name) == 0)
        {
            dataIndex = i;
            break;
        }
    }
    if (dataIndex < 0)
        return -1;

    return (moduleIndex & 0xFFFF) | (dataIndex << 16);
}

// ---------------------------------------------------------------------------
// 0x421770
// ---------------------------------------------------------------------------

void *SERVER::Transfer_Message(MESSAGE *message)
{
    try
    {
        MESSAGE_HEAD head = message->head;

        switch (head.source)
        {
            case 2:
                return ProcessSystemMessage(message);

            default:
                if (m_coreModule)
                    return (void *)m_coreModule->ProcessMessage((LPBYTE)message);
                return 0;
        }
    }
    catch (...)
    {
        wsprintfA(g_traceMessageBuffer, g_strTraceExceptionServerTransferMessage);

        if (!g_traceBuffer)
        {
            AppendErrorMessage(ViewAs<ENGINE_ERROR_STRING>(&g_traceBuffer), g_traceMessageBuffer);
        }
        else
        {
            if (g_traceLength > (int)strlen(g_traceMessageBuffer))
            {
                strcpy(g_traceBuffer, g_traceMessageBuffer);
            }
            else
            {
                free(g_traceBuffer);
                g_traceBuffer = 0;
                g_traceLength = 0;
                AppendTraceText(g_traceMessageBuffer);
            }
        }
        WriteTraceLog(g_traceBuffer);

        if (m_config.systemMonitor)
        {
            dword state = m_state;
            if (state != 1)
                m_savedState = state;
            m_movieApi.m_unk_08 = 0;
            m_state = 1;
            m_frameActive = 1;
            m_quitFlag = 1;
        }
        return 0;
    }
}

// ---------------------------------------------------------------------------
// 0x421940
// ---------------------------------------------------------------------------

int SERVER::ProcessMessages()
{
    try
    {
        int offset = 0;
        if (m_messageSize < 0xFFFF)
        {
            m_messageAbort = 0;
            while (offset < m_messageSize)
            {
                MESSAGE *message = reinterpret_cast<MESSAGE *>(m_messageBuffer + offset);
                dword length = message->head.id;
                offset += (int)length;
                Transfer_Message(message);
                if (m_messageAbort)
                {
                    int result = m_messageAbort;
                    m_messageAbort = 0;
                    return result;
                }
            }
            m_messageSize = 0;
            m_messageAbort = 0;
        }
        return offset;
    }
    catch (char *text)
    {
        g_logPointer->AppendTrace(text);
        g_logPointer->AppendTrace(g_strTraceServerProcessMessages);
        throw 0;
    }
    catch (...)
    {
        g_logPointer->AppendTrace(g_strTraceServerProcessMessages);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x421A50 : system message processor (switch; the reference jump table at
// 0x421BF0 is compiler-generated data for this switch).
// ---------------------------------------------------------------------------

void *ENGINE_SERVER::ProcessSystemMessage(MESSAGE *message)
{
    dword type = message->head.type;
    dword value = message->reserved;

    switch (type)
    {
        case 0x0B:
            m_exitCode = 11;
            m_messageAbort = 1;
            return 0;

        case 0x18:
        {
            unsigned int length = value;
            if ((int)length < 0 || length >= 0x100)
                return 0;
            memset(g_sharedMessageBuffer, 0, sizeof(g_sharedMessageBuffer));
            memcpy(g_sharedMessageBuffer, &message->argument, length);
            if (lpContext->BeginFrame() != 0)
            {
                ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
            }
            else
            {
                ENGINE_DrawFormattedText(&g_renderCache, 0, 0, g_sharedMessageBuffer);
                lpContext->FlipFrame();
            }
            return 0;
        }

        case 0x20:
            m_eventCount = 0;
            return 0;

        case 0x23:
            m_overrideDelta = 1;
            m_overrideDeltaValue = (int)value;
            if ((int)value < 0)
                m_overrideDelta = 0;
            return 0;

        case 0x2A:
            m_exclusiveLayerActive = value ? 1 : 0;
            return 0;

        case 0x2B:
            if ((int)value < 0 || (int)value >= 4)
                return 0;
            return &g_consoleLines[value][0];

        case 0x2C:
            return (void *)lpContext->m_modeCounter;

        default:
            return 0;
    }
}

// ---------------------------------------------------------------------------
// 0x421C20
// ---------------------------------------------------------------------------

int ENGINE_SERVER::CreateCore(const char *fileName)
{
    if (m_coreCount >= 1024)
        return -1;

    int slot = 0;
    for (; slot < 1024; ++slot)
    {
        if (m_coreIndexMap[slot] < 0)
            break;
    }
    if (slot >= 1024)
        return -1;

    LAYER *core = new LAYER;

    int index = m_coreCount;
    m_cores[index] = core;
    if (!m_cores[index])
        return -1;

    m_coreIndexMap[slot] = index;
    core->Init(&m_idf, slot, index);

    if (fileName)
    {
        int result = core->CreateEntityDefault(fileName, 0, 0);
        if (result >= 0)
            core->SetControlledEntity(result);
    }

    ++m_coreCount;
    return slot;
}

// ---------------------------------------------------------------------------
// 0x421D90
// ---------------------------------------------------------------------------

int ENGINE_SERVER::GetCoreIndex(int handle)
{
    if (m_coreCount <= 0)
        return -1;
    if (handle < 0 || handle >= 1024)
        return -1;
    int index = m_coreIndexMap[handle];
    if (index < 0 || index >= 1024)
        return -1;
    return index;
}

// ---------------------------------------------------------------------------
// 0x421DD0
// ---------------------------------------------------------------------------

int ENGINE_SERVER::GetCoreId(int handle)
{
    if (handle < 0 || handle >= m_coreCount)
        return -1;
    LAYER *core = m_cores[handle];
    if (!core)
        return -1;
    return core->m_layerTag;
}

// ---------------------------------------------------------------------------
// 0x421E00
// ---------------------------------------------------------------------------

int ENGINE_SERVER::DestroyCore(int handle)
{
    if (m_coreCount <= 0)
        return 0;
    if (handle < 0 || handle >= 1024)
        return 0;
    int index = m_coreIndexMap[handle];
    if (index < 0 || index >= 1024)
        return 0;
    LAYER *core = m_cores[index];
    if (!core)
        return 0;

    delete core;
    m_cores[index] = 0;

    int last = m_coreCount - 1;
    if (index < last)
    {
        do
        {
            LAYER *next = m_cores[index + 1];
            m_cores[index] = next;
            m_coreIndexMap[next->m_layerTag] = index;
            next->SetLayerIndex(index);
            ++index;
        } while (index < m_coreCount - 1);
    }

    m_coreIndexMap[handle] = -1;
    --m_coreCount;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x421ED0
// ---------------------------------------------------------------------------

int ENGINE_SERVER::IsCoreValid(int handle)
{
    if (m_coreCount <= 0)
        return 0;
    if (handle < 0 || handle >= 1024)
        return 0;
    int index = m_coreIndexMap[handle];
    if (index < 0 || index >= 1024)
        return 0;
    if (index >= m_coreCount)
        return 0;
    return m_cores[index] != 0;
}

// ---------------------------------------------------------------------------
// 0x421F20
// ---------------------------------------------------------------------------

int ENGINE_SERVER::SetCoreState(int handle, int shareMode, int paused, int shareLimit)
{
    if (m_coreCount <= 0)
        return 0;
    if (handle < 0 || handle >= 1024)
        return 0;
    int index = m_coreIndexMap[handle];
    if (index < 0 || index >= 1024)
        return 0;
    LAYER *core = m_cores[index];
    if (!core)
        return 0;

    core->m_shareMode = shareMode;
    core->m_paused = paused;
    core->m_shareLimit = shareLimit;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x421F90
// ---------------------------------------------------------------------------

void *ENGINE_SERVER::GetCoreVisual(int handle)
{
    if (handle == -1)
        return &g_apiBaseCon;
    if (m_coreCount <= 0)
        return 0;
    if (handle < 0 || handle >= 1024)
        return 0;
    int index = m_coreIndexMap[handle];
    if (index < 0 || index >= 1024)
        return 0;
    LAYER *core = m_cores[index];
    if (!core)
        return 0;
    return &core->m_baseApi;
}

// ---------------------------------------------------------------------------
// 0x421FF0
// ---------------------------------------------------------------------------

int ENGINE_SERVER::MoveCoreZOrder(int handle, int direction)
{
    if (m_coreCount <= 0)
        return 0;
    if (handle < 0 || handle >= 1024)
        return 0;
    int index = m_coreIndexMap[handle];
    if (index < 0 || index >= 1024)
        return 0;
    LAYER *core = m_cores[index];
    if (!core)
        return 0;

    if (direction == 0)
    {
        while (index > 0)
        {
            LAYER *prev = m_cores[index - 1];
            m_cores[index] = prev;
            m_coreIndexMap[prev->m_layerTag] = index;
            prev->SetLayerIndex(index);
            --index;
        }
        m_cores[0] = core;
        core->SetLayerIndex(0);
        m_coreIndexMap[core->m_layerTag] = 0;
        return 1;
    }

    if (direction != 1)
        return 1;

    if (index < m_coreCount - 1)
    {
        do
        {
            LAYER *next = m_cores[index + 1];
            m_cores[index] = next;
            m_coreIndexMap[next->m_layerTag] = index;
            next->SetLayerIndex(index);
            ++index;
        } while (index < m_coreCount - 1);
    }
    m_cores[m_coreCount - 1] = core;
    core->SetLayerIndex(m_coreCount - 1);
    m_coreIndexMap[core->m_layerTag] = m_coreCount - 1;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x422120
// ---------------------------------------------------------------------------

int ENGINE_SERVER::SetWorldState(int mode, int handle, int value)
{
    m_api.m_endSceneCountdown = value;
    g_activeEntityId = 0;

    int result;
    if (mode == 0)
    {
        result = m_coreCount;
        for (int i = 0; i < m_coreCount; ++i)
        {
            m_cores[i]->SetLayerRange(0, 0);
            result = m_coreCount;
        }
    }
    else if (mode == 1)
    {
        result = m_coreCount;
        for (int i = 0; i < m_coreCount; ++i)
        {
            m_cores[i]->SetLayerRange(1, 1);
            result = m_coreCount;
        }
    }
    else
    {
        result = mode - 2;
        if (mode == 2 && m_coreCount > 0)
        {
            if (handle < 0 || handle >= 1024)
            {
                result = handle;
                return result;
            }
            int target = m_coreIndexMap[handle];
            if (target < 0 || target >= 1024)
            {
                result = handle;
                return result;
            }
            for (int i = 0; i < m_coreCount; ++i)
            {
                if (i == target)
                    m_cores[i]->SetLayerRange(0, 0);
                else
                    m_cores[i]->SetLayerRange(1, 1);
            }
            result = m_coreCount;
            m_state = 4;
            m_frameActive = 1;
        }
    }
    return result;
}

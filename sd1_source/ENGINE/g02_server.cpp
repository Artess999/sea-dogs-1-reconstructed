#include <windows.h>
#include "service.h"
#include "g_view.h"
#include <stdlib.h>
#include <string.h>
#include "game_entity.h"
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
const float g_cameraAngleSpeed = 0.001f;

// ---------------------------------------------------------------------------
// 0x41EB30
// ---------------------------------------------------------------------------

int ENGINE_SERVER::QueueMessage(const void *message)
{
    ENGINE_STREAM_PACKET packet = *(const ENGINE_STREAM_PACKET *)message;
    int newLength = m_messageSize + packet.m_size;
    if (newLength >= 0xFFFF)
        return 0;
    memcpy(m_messageBuffer + m_messageSize, message, packet.m_size);
    m_messageSize = newLength;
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

    if (!directCopy)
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
            m_config.bpp = 16;
            m_config.windowWidth = tmp.windowWidth;
            m_config.windowMode = tmp.windowMode;
            m_config.windowHeight = tmp.windowHeight;

            const char *error =
                ViewAs<EngineRenderDevice>(lpContext)->ResetDirect3D((int)tmp.windowWidth, (int)tmp.windowHeight);
            if (error)
            {
                ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
                MessageBoxA(lpContext->m_hwnd, error, "Change Mode", 0);

                if (!g_traceBuffer)
                {
                    g_traceLength = (int)strlen(error) + 1;
                    g_traceBuffer = (char *)malloc(g_traceLength);
                    if (!g_traceBuffer)
                        goto trace_log;
                }
                else
                {
                    if (g_traceLength > (int)strlen(error))
                        goto trace_copy;
                    ENGINE_ERROR_STRING *trace = ViewAs<ENGINE_ERROR_STRING>(&g_traceBuffer);
                    trace->Clear();
                    trace->Append(error);
                    goto trace_log;
                }
trace_copy:
                strcpy(g_traceBuffer, error);
trace_log:
                WriteTraceLog(g_traceBuffer);

                if (m_config.systemMonitor)
                {
                    dword state = m_state;
                    if (state != 1)
                        m_savedState = state;
                    m_movieApi.m_monitorPage = 0;
                    m_state = 1;
                    m_frameActive = 1;
                    m_quitFlag = 1;
                }
            }
            else
            {
                lpContext->SetClipScaleB(0x43800000u);
                lpContext->SetGamma(m_config.gamma);
            }
        }
        if (flags & 0x10)
        {
            m_config.clearScreen = tmp.clearScreen;
            if (tmp.clearScreen & 1)
                lpContext->m_flags |= 2;
            else
                lpContext->m_flags &= ~2u;
        }
    }
    else
    {
        dword saved = m_config.sleepTime;
        m_config = *config;
        m_restartRequested = 1;
        m_config.sleepTime = saved;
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
            if (m_cores[i])
            {
                m_cores[i]->Reset();
                delete m_cores[i];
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

        m_config.bpp = 16;
        const char *error =
            lpContext->SetDisplayMode((int)m_config.ddrawDevice, (int)m_config.windowWidth, (int)m_config.windowHeight,
                                      16, (int)m_config.windowMode | (4 * (int)m_config.antialiasMode), m_hwnd);
        if (error)
        {
            if (lpContext->m_modeCounter <= 1)
            {
                ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
                MessageBoxA(lpContext->m_hwnd, error, "DxInit", 0);
                return 0;
            }

            m_config.ddrawDevice = 0;
            while ((int)m_config.ddrawDevice < lpContext->m_modeCounter)
            {
                m_config.bpp = 16;
                error = lpContext->SetDisplayMode((int)m_config.ddrawDevice, (int)m_config.windowWidth,
                                                  (int)m_config.windowHeight, 16,
                                                  (int)m_config.windowMode | (4 * (int)m_config.antialiasMode), m_hwnd);
                if (!error)
                    break;
                ++lpContext->m_modeCounter;
            }
            if (error)
            {
                ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
                MessageBoxA(lpContext->m_hwnd, error, "DxInit", 0);
                return 0;
            }
        }

        ViewAs<FontTextureCache>(&g_dataTable)->SetDevice(lpContext->m_device);
        g_renderCache.ResetColors();
        SetupCursor(2, 0);

        m_cursorCenter.x = lpContext->m_width / 2;
        m_cursorCenter.y = lpContext->m_height / 2;
        m_cursorSaved = m_cursorCenter;
        m_cursorPos = m_cursorCenter;
        SetCursorPos(m_cursorPos.x, m_cursorSaved.y);

        m_overrideDelta = 0;
        m_exitCode = 0;
        strcpy(m_coreName, m_config.moduleName);
        int module = LoadModule(m_coreName);
        if (module >= 0)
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
        else
        {
            m_state = 1;
            m_frameActive = 1;
        }

        lpContext->SetClipScaleB(0x43800000u);
        m_api.m_texture = g_geometryCache.LoadFile("cursor.clf", -1);
        m_api.m_flags = 18;
        m_api.m_boundsRadius =
            ViewAs<G04_CACHE>(&g_geometryCache)->GetBounds((int)m_api.m_texture, m_api.m_boundsA.v, m_api.m_boundsB.v);
        memset(&m_api.unk_128, 0, 12);
        m_api.m_cameraPosZ = 2.0f;
        m_api.m_cameraPosX = -0.2f;
        m_api.m_cameraPosY = 0.2f;
        m_api.m_cameraAngleY = -1.57079637f;
        m_api.m_cameraAngleX = -0.78539819f;
        m_timeScale = 1.0f;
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

        const char *error =
            lpContext->SetDisplayMode((int)m_config.ddrawDevice, (int)m_config.windowWidth, (int)m_config.windowHeight,
                                      m_config.bpp, (int)m_config.windowMode | (4 * (int)m_config.antialiasMode), hwnd);
        if (error)
        {
            if (lpContext->m_modeCounter > 1)
            {
                m_config.ddrawDevice = 0;
                while ((int)m_config.ddrawDevice < lpContext->m_modeCounter)
                {
                    m_config.bpp = 16;
                    error = lpContext->SetDisplayMode(
                        (int)m_config.ddrawDevice, (int)m_config.windowWidth, (int)m_config.windowHeight, 16,
                        (int)m_config.windowMode | (4 * (int)m_config.antialiasMode), m_hwnd);
                    if (!error)
                        break;
                    ++lpContext->m_modeCounter;
                }
                if (error)
                {
                    ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
                    MessageBoxA(lpContext->m_hwnd, error, "DxInit", 0);
                }
            }
            else
            {
                ViewAs<EngineRenderDevice>(lpContext)->ShutdownDirect3D();
                MessageBoxA(lpContext->m_hwnd, error, "DxInit", 0);
            }
            return 0;
        }

        lpContext->SetRenderState(RENDER_STATE_FILLMODE, RENDER_FILL_SOLID);
        lpContext->SetGamma(m_config.gamma);

        HRSRC resourceInfo = FindResourceA(0, (LPCSTR)0x66, "BINARY");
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
                m_config.musicOff = 1;
                m_config.soundOff = 1;
            }
        }

        memset(m_timing, 0, sizeof(m_timing));
        m_timing[2] = (int)(lpContext->m_width * 6) / 100;
        m_timing[3] = m_timing[2];

        m_mutex = CreateMutexA(0, 0, "Threads_sync");
        ViewAs<SERVER>(this)->SetupCursor(2, 0);
        m_exitCode = 0;

        strcpy(m_coreName, m_config.moduleName);
        int module = LoadModule(m_coreName);
        if (module >= 0)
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
        else
        {
            wsprintfA(g_sharedMessageBuffer, "no core: %s", m_coreName);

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
                m_movieApi.m_monitorPage = 0;
                m_state = 1;
                m_frameActive = 1;
                m_quitFlag = 1;
            }
        }

        m_cursorCenter.x = lpContext->m_width / 2;
        m_cursorCenter.y = lpContext->m_height / 2;
        m_cursorSaved = m_cursorCenter;
        m_cursorPos = m_cursorCenter;
        SetCursorPos(m_cursorPos.x, m_cursorSaved.y);

        ViewAs<FontTextureCache>(&g_dataTable)->SetDevice(lpContext->m_device);
        m_api.m_texture = g_geometryCache.LoadFile("cursor.clf", -1);
        m_api.m_flags = 18;
        m_api.m_boundsRadius =
            ViewAs<G04_CACHE>(&g_geometryCache)->GetBounds((int)m_api.m_texture, m_api.m_boundsA.v, m_api.m_boundsB.v);
        memset(&m_api.unk_128, 0, 12);
        m_api.m_cameraPosZ = 2.0f;
        m_api.m_cameraPosX = -0.2f;
        m_api.m_cameraPosY = 0.2f;
        m_api.m_cameraAngleY = -1.57079637f;
        m_api.m_cameraAngleX = -0.78539819f;

        if (GetAsyncKeyState(VK_SHIFT) >= 0)
        {
            g_server.m_config.changeFlags |= 3;
            g_sound.StopAllVoices();
            g_sound.ReleaseStreams();
            g_mciVideo.Play("resource\\worlds\\logo1.avi");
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
        if (g_traceBuffer && g_traceLength > (int)strlen(g_strTraceNewline))
            strcpy(g_traceBuffer, g_strTraceNewline);
        else
            AppendTraceText(g_strTraceNewline);

        WriteTraceLog(g_traceBuffer);
        if (m_config.systemMonitor)
        {
            if (m_state != 1)
                m_savedState = m_state;
            m_movieApi.m_monitorPage = 0;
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
        if (g_traceBuffer && g_traceLength > (int)strlen(g_strTraceNewline))
            strcpy(g_traceBuffer, g_strTraceNewline);
        else
            AppendTraceText(g_strTraceNewline);

        WriteTraceLog(g_traceBuffer);
        if (m_config.systemMonitor)
        {
            if (m_state != 1)
                m_savedState = m_state;
            m_movieApi.m_monitorPage = 0;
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
        char *resourceName = (char *)name;
        switch (type)
        {
            case 1:
                if (m_logLoading)
                    G03_LogNoop(this, "Loading geometry: %s", resourceName);
                return g_geometryCache.LoadFile(resourceName, -1);
            case 2:
                if (m_logLoading)
                    G03_LogNoop(this, "Loading texture: %s", resourceName);
                return lpContext->CreateTexture(resourceName);
            default:
                return -1;
        }
    }
    catch (...)
    {
        wsprintfA(g_traceMessageBuffer, "Bad resource: %s not loaded", name);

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
            m_movieApi.m_monitorPage = 0;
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

void ENGINE_SERVER::ReleaseLoadedResource(void *resource)
{
    GAME_ENTITY *res = ViewAs<GAME_ENTITY>(resource);
    if (!res)
        return;

    if (res->m_flags & 2)
        ViewAs<G04_CACHE>(&g_geometryCache)->DeleteRecord(res->m_handle);
    if (res->m_flags & 0x80)
    {
        int secondHandle = res->m_secondHandle;
        if (secondHandle >= 0)
            ViewAs<G04_CACHE>(&g_geometryCache)->DeleteRecord(secondHandle);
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
        m_movieApi.m_monitorPage = 0;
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

        int line;
        int x;
        switch (m_movieApi.m_monitorPage)
        {
            case 0:
            {
                if (!g_traceBuffer)
                {
                    dword state = m_savedState;
                    m_state = state;
                    if (state)
                        m_frameActive = 1;
                    m_quitFlag = 0;
                }
                ENGINE_DrawFormattedText(&g_renderCache, 0, 0,
                                         "STORM ENGINE v %d.%d Press Enter to continue... [ALT + F4 - exit]", 1, 5);
                ENGINE_DrawFormattedText(&g_renderCache, 0, g_debugLineHeight, "%cexceptions stack", 1);
                ENGINE_DrawFormattedText(&g_renderCache, 0, 2 * g_debugLineHeight, g_traceBuffer);
                break;
            }
            case 1:
            {
                int textures = 0;
                for (int t = 0; t < 1024; ++t)
                {
                    if (lpContext->m_textureHandles[t])
                        ++textures;
                }

                ENGINE_DrawFormattedText(
                    &g_renderCache, 0, 0,
                    "Layers : %c%d  %cLoaded modules : %c%d  %cCore : [%c%s%c]  Objects : %c%d  %cViewports: %c%d", 1,
                    m_coreCount, 0, 1, m_loadedModules, 0, 1, m_coreName, 0, 1, m_objectCount, 0, 1,
                    g_renderedItemCount);

                ENGINE_DrawFormattedText(&g_renderCache, 0, g_debugLineHeight,
                                         "Textures Total : %c%d  %cvideo: %c%d  %cvideo_size : %c%f mb", 1,
                                         g_textureNameCount, 0, 1, g_loadedTextureCount, 0, 1,
                                         g_mbScale * (double)g_loadedTextureBytes);

                ENGINE_DrawFormattedText(&g_renderCache, 0, 2 * g_debugLineHeight,
                                         "Sounds : %c%d  %cbuffers: %c%d %cSprites num : %c%d", 1, g_soundCount, 0, 1,
                                         g_soundBufferCount, 0, 1, textures);

                line = 3;
                x = 0;
                for (int i = 0; i < m_moduleCount; ++i)
                {
                    if (m_modules[i].refCount > 0)
                    {
                        ENGINE_DrawFormattedText(&g_renderCache, x, line * g_debugLineHeight, "%s : %c%d",
                                                 m_modules[i].name, 1, m_modules[i].refCount);
                        ++line;
                        if (line * g_debugLineHeight > (int)m_config.windowHeight - g_debugLineHeight)
                        {
                            line = 2;
                            x = (int)m_config.windowWidth / 2;
                        }
                    }
                }
                break;
            }
            case 2:
            {
                ENGINE_DrawFormattedText(&g_renderCache, 0, 0, "Top %d Sleepers", 0x14);
                ENGINE_DrawFormattedText(&g_renderCache, 0, g_debugLineHeight, "[execute]", 0x14);
                ENGINE_DrawFormattedText(&g_renderCache, 0x140, g_debugLineHeight, "[realize]", 0x14);

                line = 2;
                for (int i = 0; i < m_tableLayerCount; ++i)
                {
                    ENGINE_DrawFormattedText(&g_renderCache, 0, line * g_debugLineHeight, "%s : %c%d",
                                             m_layersB[i].name, 1, m_layersB[i].unk_00);
                    ENGINE_DrawFormattedText(&g_renderCache, 0x140, line * g_debugLineHeight, "%s : %c%d",
                                             m_layersA[i].name, 1, m_layersA[i].unk_00);
                    ++line;
                }
                break;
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

// Capacity of the SERVER core slot/index tables (m_cores, m_coreIndexMap).
struct G02_ServerLimits
{
    enum
    {
        CoreSlotCount = 1024,
    };
};

// ---------------------------------------------------------------------------
// 0x4205C0
// ---------------------------------------------------------------------------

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

        lpContext->SetTextureStageState(0, TEXTURE_STAGE_MAGFILTER, RENDER_TMAG_LINEAR);
        lpContext->SetTextureStageState(0, TEXTURE_STAGE_MINFILTER, RENDER_TMIN_LINEAR);
        lpContext->SetTextureStageState(0, TEXTURE_STAGE_MIPFILTER, RENDER_TMIP_LINEAR);
        lpContext->SetRenderState(RENDER_STATE_FILLMODE, RENDER_FILL_SOLID);

        m_objectCount = 0;
        g_renderedItemCount = 0;

        for (int coreIndex = 0; coreIndex < m_coreCount; ++coreIndex)
        {
            if (!m_cores[coreIndex] || m_cores[coreIndex]->m_paused)
                continue;

            int state = m_cores[coreIndex]->m_layerMode;
            if (state == 1 || state == 3)
            {
                if (m_cores[coreIndex]->m_exclusiveEntity)
                    m_cores[coreIndex]->m_exclusiveEntity->Realize(m_delta, 0);
                continue;
            }

            if (m_cores[coreIndex]->m_flags & 1)
                ViewAddress<ENGINE_LIGHT_CACHE>(g_lightCache)->RealizeLayer(m_cores[coreIndex]->m_layerTag, 5, 0);

            m_objectCount += m_cores[coreIndex]->m_entityCount;

            for (int cameraIndex = 0; cameraIndex < m_cores[coreIndex]->m_cameraCount; ++cameraIndex)
            {
                ++g_renderedItemCount;
                if (!m_cores[coreIndex]->m_cameras[cameraIndex].m_enabled)
                    continue;

                if (m_cores[coreIndex]->m_cameras[cameraIndex].m_renderValue >= g_f_zero)
                    lpContext->m_value = m_cores[coreIndex]->m_cameras[cameraIndex].m_renderValue;

                RECT rect = m_cores[coreIndex]->m_cameras[cameraIndex].m_rect;
                int left = (int)rect.left;
                int top = (int)rect.top;
                int right = (int)rect.right;
                int bottom = (int)rect.bottom;
                float width = (float)(right - left);
                float height = (float)(bottom - top);
                float centerX = width;
                centerX = centerX * g_f_half + (float)left;
                float centerY = height;
                centerY = centerY * g_f_half + (float)top;

                lpContext->SetProjection(m_cores[coreIndex]->m_cameras[cameraIndex].m_fov, width, height, centerX,
                                         centerY);

                g_alphaRamp = m_cores[coreIndex]->m_layerData.m_alphaRamp;
                lpContext->SetRenderState(RENDER_STATE_FOGCOLOR, m_cores[coreIndex]->m_layerData.m_fogColor);
                lpContext->SetClipScaleB(reinterpret_cast<dword &>(m_cores[coreIndex]->m_layerData.m_depthAlphaScale));
                ViewAs<ENGINE_G12_RENDERER>(lpContext)->SetupCamera(
                    m_cores[coreIndex]->m_cameras[cameraIndex].m_vecA.x,
                    m_cores[coreIndex]->m_cameras[cameraIndex].m_vecA.y,
                    m_cores[coreIndex]->m_cameras[cameraIndex].m_vecA.z,
                    m_cores[coreIndex]->m_cameras[cameraIndex].m_vecB.x,
                    m_cores[coreIndex]->m_cameras[cameraIndex].m_vecB.y,
                    m_cores[coreIndex]->m_cameras[cameraIndex].m_vecB.z);

                for (int ii = 0; ii < m_cores[coreIndex]->m_entityCount; ++ii)
                {
                    ENGINE_ENTITY *item = m_cores[coreIndex]->m_entities[ii];
                    if (!item->m.m_active)
                        continue;
                    if (item->m.m_flags & 0x1000)
                        continue;

                    if (item->m.m_flags & 0x10)
                    {
                        if (item->m.m_ownerId <= 0)
                        {
                            ViewAs<ENGINE_G12_RENDERER>(lpContext)->ApplyCamera(
                                item->m_position.x, item->m_position.y, item->m_position.z, item->m_rotation.x,
                                item->m_rotation.y, item->m_rotation.z, &item->m_matrix, 1);
                        }
                        else if (item->m.m_ownerId < 10240 && m_cores[coreIndex]->GetEntity(item->m.m_ownerId))
                        {
                            ViewAs<ENGINE_G12_RENDERER>(lpContext)->ApplyCamera(0.0f, 0.0f, 0.0f, item->m_angle.x,
                                                                                item->m_angle.y, item->m_angle.z,
                                                                                &item->m_matrix, 0);
                        }
                        else
                        {
                            continue;
                        }
                    }

                    m_cores[coreIndex]->m_executingId2 = item->m.m_id;
                    if (item->m.m_flags & 1)
                    {
                        __asm
                            {
                            rdtsc
                            mov g_renderTicks, eax
                            }
                        item->Realize(m_delta, (dword)cameraIndex);
                        __asm
                            {
                            rdtsc
                            sub eax, g_renderTicks
                            mov g_renderTicks, eax
                            }
                        item->m.m_time = g_renderTicks;
                    }
                    else
                    {
                        __asm
                            {
                            rdtsc
                            mov g_renderTicks, eax
                            }
                        ViewAs<G04_CACHE>(&g_geometryCache)->DrawInstance(m_cores[coreIndex]->m_layerTag, item->m.m_id);
                        __asm
                            {
                            rdtsc
                            sub eax, g_renderTicks
                            mov g_renderTicks, eax
                            }
                        item->m.m_time = g_renderTicks;
                    }
                    m_cores[coreIndex]->m_executingId2 = -1;
                }
            }

            if (m_cores[coreIndex]->m_layerMode == 2)
            {
                if (m_cores[coreIndex]->m_exclusiveEntity)
                    m_cores[coreIndex]->m_exclusiveEntity->Realize(m_delta, 0);
            }
        }

        if (m_showIntroFlag == 1 && m_coreCount > 0)
        {
            int idx = m_coreIndexMap[0];
            if (idx >= 0 && idx < G02_ServerLimits::CoreSlotCount && idx < m_coreCount && m_cores[idx])
            {
                int size = 5 * lpContext->m_width / 100;
                float fsize = (float)size;
                int half = size / 2;
                lpContext->SetProjection(0.5f, fsize, fsize, (float)(m_cursorPos.x + half),
                                         (float)(m_cursorPos.y + half));
                ViewAs<ENGINE_G12_RENDERER>(lpContext)->SetupCamera(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                ViewAs<ENGINE_G12_RENDERER>(lpContext)->ApplyCamera(
                    m_api.m_cameraPosX, m_api.m_cameraPosY, m_api.m_cameraPosZ, m_api.m_cameraAngleX,
                    m_api.m_cameraAngleY, m_api.m_cameraAngleZ, ViewAs<GAME_MATRIX>(m_api.m_matrix), 1);
                lpContext->SetRenderState(RENDER_STATE_ZENABLE, 0);
                ViewAs<G04_CACHE>(&g_geometryCache)->DrawInstanceSimple(ViewAs<G04_TEXTURE_INSTANCE>(&m_api));
                lpContext->SetRenderState(RENDER_STATE_ZENABLE, 1);
                m_api.m_cameraAngleZ -= (float)m_delta * g_cameraAngleSpeed;
            }
        }

        if (GetAsyncKeyState('A') && GetAsyncKeyState('7'))
            ENGINE_DrawFormattedText(&g_renderCache, 2, 2, "STORM ENGINE v1.6");

        if (g_cheatFlag && GetAsyncKeyState('A') < 0 && GetAsyncKeyState('R') < 0 && GetAsyncKeyState('C') < 0
            && GetAsyncKeyState('T') < 0)
        {
            char decoded[256];
            memset(decoded, 0, sizeof(decoded));
            for (unsigned int i = 0; i < 0x25; ++i)
                decoded[i] = (char)(g_creditsEncoded[i] ^ 0x55);
            ENGINE_DrawFormattedText(&g_renderCache, 0, 0, "STORM ENGINE v %d.%d %s", 1, 5, decoded);
        }

        if ((int)m_api.m_endSceneCountdown > 0)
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
    if (!m_cores[index])
        return;

    ENGINE_ENTITY *item = m_cores[index]->GetEntity(itemIndex);
    if (!item)
        return;

    if (item->m.m_ownerId <= 0)
    {
        ViewAs<ENGINE_G12_RENDERER>(lpContext)->ApplyCamera(item->m_position.x, item->m_position.y, item->m_position.z,
                                                            item->m_rotation.x, item->m_rotation.y, item->m_rotation.z,
                                                            &item->m_matrix, 1);
    }
    else
    {
        if (item->m.m_ownerId >= 10240)
            return;
        if (!m_cores[index]->GetEntity(item->m.m_ownerId))
            return;
        ViewAs<ENGINE_G12_RENDERER>(lpContext)->ApplyCamera(0.0f, 0.0f, 0.0f, item->m_angle.x, item->m_angle.y,
                                                            item->m_angle.z, &item->m_matrix, 0);
    }
    ViewAs<G04_CACHE>(&g_geometryCache)->DrawInstance(handle, item->m.m_id);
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
    for (int i = 0; i < count; ++i)
    {
        if (strcmp(name, m_modules[i].name) == 0 && m_modules[i].refCount != 0)
        {
            ++m_modules[i].refCount;
            return i;
        }
    }

    int index = -1;
    int addCount = 0;
    for (int j = 0; j < count; ++j)
    {
        if (m_modules[j].refCount == 0)
        {
            index = j;
            break;
        }
    }
    if (index < 0)
    {
        index = count;
        addCount = 1;
        if (count >= 1024)
            return -1;
    }

    char fileName[32];
    strcpy(fileName, "MODULES\\");
    strcpy(m_modules[index].name, name);
    _strlwr(m_modules[index].name);
    strcat(fileName, name);
    strcat(fileName, ".dll");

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
    for (int i = 0; i < count; ++i)
    {
        if (strcmp(name, m_data[i].name) == 0 && m_data[i].refCount != 0)
        {
            ++m_data[i].refCount;
            return i;
        }
    }

    int index = -1;
    int addCount = 0;
    for (int j = 0; j < count; ++j)
    {
        if (m_data[j].refCount == 0)
        {
            index = j;
            break;
        }
    }
    if (index < 0)
    {
        index = count;
        addCount = 1;
        if (count >= 1024)
            return -1;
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

    if (!moduleName)
    {
        if (!dataName)
            return -1;
        module = dataName;
        data = dataName;
    }
    else
    {
        module = moduleName;
        data = dataName ? dataName : moduleName;
    }
    if (!module)
        return -1;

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
    int moduleIndex = (int)handle & 0xFFFF;
    int dataIndex = ((int)handle >> 16) & 0xFFFF;
    return PointerToInt(g_server.m_modules[moduleIndex].createProc((int)&m_data[dataIndex].name));
}

// ---------------------------------------------------------------------------
// 0x421340
// ---------------------------------------------------------------------------

void ENGINE_SERVER::ReleaseResource(dword handle)
{
    int moduleIndex = (int)handle & 0xFFFF;
    int dataIndex = ((int)handle >> 16) & 0xFFFF;

    if (moduleIndex < 0 || moduleIndex >= m_moduleCount)
        return;

    if (--m_modules[moduleIndex].refCount == 0)
    {
        FreeLibrary(m_modules[moduleIndex].hModule);
        --m_loadedModules;
    }

    if (dataIndex < 0 || dataIndex >= m_dataCount)
        return;
    --m_data[dataIndex].refCount;
}

// ---------------------------------------------------------------------------
// 0x4213C0
// ---------------------------------------------------------------------------

int ENGINE_SERVER::GetResourceNames(dword handle, char **moduleName, char **dataName)
{
    int moduleIndex = (int)handle & 0xFFFF;
    int dataIndex = ((int)handle >> 16) & 0xFFFF;

    if (moduleIndex < 0 || moduleIndex >= m_moduleCount)
        return 0;

    *moduleName = m_modules[moduleIndex].name;
    if (dataIndex < 0 || dataIndex >= m_dataCount)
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
                return;
            }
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
        dataName = argModule;
        if (argData)
        {
            dataName = argData;
            moduleName = argModule;
        }
        else
        {
            moduleName = argModule;
        }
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
        wsprintfA(g_traceMessageBuffer, "Exception: SERVER::Transfer_Message(...)");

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
            m_movieApi.m_monitorPage = 0;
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
        int result = m_messageSize;
        if (result < 0xFFFF)
        {
            char *cursor = m_messageBuffer;
            int offset = 0;
            m_messageAbort = 0;
            while (offset < m_messageSize)
            {
                MESSAGE *message = reinterpret_cast<MESSAGE *>(cursor);
                MESSAGE_HEAD head = message->head;
                dword length = head.id;
                offset += (int)length;
                Transfer_Message(message);
                if (m_messageAbort)
                {
                    int abort = m_messageAbort;
                    m_messageAbort = 0;
                    return abort;
                }
                cursor += length;
            }
            m_messageSize = 0;
            m_messageAbort = 0;
            result = offset;
        }
        return result;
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
    MESSAGE_HEAD head = message->head;

    switch (head.type)
    {
        case 0x2A:
        {
            dword reserved = message->reserved;
            if (!reserved)
                m_exclusiveLayerActive = reserved;
            else
                m_exclusiveLayerActive = 1;
            return 0;
        }

        case 0x0B:
            m_exitCode = 11;
            m_messageAbort = 1;
            return 0;

        case 0x18:
        {
            unsigned int length = message->reserved;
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
            m_overrideDeltaValue = (int)message->reserved;
            if ((int)message->reserved < 0)
                m_overrideDelta = 0;
            return 0;

        case 0x2B:
            if ((int)message->reserved < 0 || (int)message->reserved >= 4)
                return 0;
            return &g_consoleLines[message->reserved][0];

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

    m_cores[m_coreCount] = new LAYER;
    if (!m_cores[m_coreCount])
        return -1;

    m_coreIndexMap[slot] = m_coreCount;
    m_cores[m_coreCount]->Init(&m_idf, slot, m_coreCount);

    if (fileName)
    {
        int result = m_cores[m_coreCount]->CreateEntityDefault(fileName, 0, 0);
        if (result >= 0)
            m_cores[m_coreCount]->SetControlledEntity(result);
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
    if (GetCoreIndex(handle) < 0)
        return 0;
    int index = m_coreIndexMap[handle];
    if (!m_cores[index])
        return 0;

    delete m_cores[index];
    m_cores[index] = 0;

    if (index < m_coreCount - 1)
    {
        do
        {
            m_cores[index] = m_cores[index + 1];
            m_coreIndexMap[m_cores[index]->m_layerTag] = index;
            m_cores[index]->SetLayerIndex(index);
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
    if (m_coreCount > 0 && handle >= 0 && handle < 1024)
    {
        int index = m_coreIndexMap[handle];
        if (index >= 0 && index < 1024 && index < m_coreCount && m_cores[index] != 0)
            return 1;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0x421F20
// ---------------------------------------------------------------------------

int ENGINE_SERVER::SetCoreState(int handle, int shareMode, int paused, int shareLimit)
{
    int index = GetCoreIndex(handle);
    if (index < 0)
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
    int index = GetCoreIndex(handle);
    if (index < 0)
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
    int index = GetCoreIndex(handle);
    if (index < 0)
        return 0;
    LAYER *core = m_cores[index];
    if (!core)
        return 0;

    switch (direction)
    {
        case 0:
        {
            for (int i = index; i > 0; --i)
            {
                m_cores[i] = m_cores[i - 1];
                m_coreIndexMap[m_cores[i]->m_layerTag] = i;
                m_cores[i]->SetLayerIndex(i);
            }
            m_cores[0] = core;
            core->SetLayerIndex(0);
            m_coreIndexMap[core->m_layerTag] = 0;
            break;
        }

        case 1:
        {
            for (int i = index; i < m_coreCount - 1; ++i)
            {
                m_cores[i] = m_cores[i + 1];
                m_coreIndexMap[m_cores[i]->m_layerTag] = i;
                m_cores[i]->SetLayerIndex(i);
            }
            m_cores[m_coreCount - 1] = core;
            m_cores[m_coreCount - 1]->SetLayerIndex(m_coreCount - 1);
            m_coreIndexMap[core->m_layerTag] = m_coreCount - 1;
            break;
        }
    }
    return 1;
}

// ---------------------------------------------------------------------------
// 0x422120
// ---------------------------------------------------------------------------

int ENGINE_SERVER::SetWorldState(int mode, int handle, int value)
{
    g_server.m_api.m_endSceneCountdown = value;
    g_server.m_messageCount = 0;

    switch (mode)
    {
        case 0:
        {
            for (int i = 0; i < g_server.m_coreCount; ++i)
                g_server.m_cores[i]->SetLayerRange(0, 0);
            break;
        }
        case 1:
        {
            for (int i = 0; i < g_server.m_coreCount; ++i)
                g_server.m_cores[i]->SetLayerRange(1, 1);
            break;
        }
        case 2:
        {
            if (g_server.m_coreCount > 0)
            {
                if (handle < 0 || handle >= 1024)
                    return handle;
                int target = g_server.m_coreIndexMap[handle];
                if (target < 0 || target >= 1024)
                    return handle;
                for (int i = 0; i < g_server.m_coreCount; ++i)
                {
                    if (i == target)
                        g_server.m_cores[i]->SetLayerRange(0, 0);
                    else
                        g_server.m_cores[i]->SetLayerRange(1, 1);
                }
                m_state = 4;
                m_frameActive = 1;
            }
            break;
        }
    }
}

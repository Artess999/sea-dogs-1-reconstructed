#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g02_server.h"

// ---------------------------------------------------------------------------
// Group-owned globals.
// ---------------------------------------------------------------------------

char g_consoleLines[4][256];
int  g_renderedItemCount;
dword g_renderTicks;
int  g_frameValue;              // ref 0x7C8D20
int  g_717B18;
int  g_717B1C;
char g_dllExtension[5] = ".dll";

// 0x431CB8: 1 / 1048576 (float bit pattern 0x35800000).
const float g_mbScale = 9.5367431640625e-07f;

// 0x437420: obfuscated credits string (xor 0x55).
const unsigned char g_creditsEncoded[0x25] =
{
    0x7D, 0x14, 0x7C, 0x75, 0x11, 0x38, 0x3C, 0x21, 0x27, 0x2C, 0x75,
    0x11, 0x30, 0x38, 0x2C, 0x34, 0x3B, 0x3A, 0x23, 0x26, 0x3E, 0x2C,
    0x75, 0x73, 0x75, 0x1B, 0x3C, 0x36, 0x3E, 0x75, 0x16, 0x3D, 0x3C,
    0x27, 0x3E, 0x3A, 0x23
};

static void AppendTraceText(const char * text)
{
    if (!text)
        return;
    if (g_traceBuffer)
    {
        g_traceLength += (dword)strlen(text);
        g_traceBuffer = (char *)realloc(g_traceBuffer, g_traceLength);
        if (g_traceBuffer)
            strcat(g_traceBuffer, text);
    }
    else
    {
        g_traceLength = (dword)strlen(text) + 1;
        g_traceBuffer = (char *)malloc(g_traceLength);
        if (g_traceBuffer)
            strcpy(g_traceBuffer, text);
    }
}

char byte_77DC1C[260];
short word_437814 = 10;
const float flt_431B54 = 0.001f;

// ---------------------------------------------------------------------------
// 0x41EB30
// ---------------------------------------------------------------------------

int ENGINE_SERVER::QueueMessage(const void * message)
{
    const dword * header = (const dword *)message;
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

int ENGINE_SERVER::PushEvent(dword a, dword b, dword c)
{
    if (m_eventCount >= 255)
        return 0;

    m_events[m_eventCount].a = a;
    m_events[m_eventCount].b = b;
    m_events[m_eventCount].c = c;
    ++m_eventCount;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x41EC00
// ---------------------------------------------------------------------------

void ENGINE_SERVER::ChangeMode(const ENGINE_CONFIG * config, int directCopy)
{
    if (!config)
        return;

    if (directCopy)
    {
        dword saved = m_config.unk_AC;
        m_config = *config;
        m_flag_49A54 = 1;
        m_config.unk_AC = saved;
    }
    else
    {
        ENGINE_CONFIG tmp = *config;
        dword flags = tmp.flags;

        if (flags & 4)
        {
            lpContext->SetGamma(tmp.gamma);
            m_config.gamma = tmp.gamma;
        }
        if (flags & 8)
        {
            m_config.unk_00 = tmp.unk_00;
            m_config.width = tmp.width;
            m_config.height = tmp.height;
            m_config.unk_0C = 16;

            const char * error = ((EngineRenderDevice*)lpContext)->ResetDirect3D((int)tmp.width,
                                                                 (int)tmp.height);
            if (error)
            {
                ((EngineRenderDevice*)lpContext)->ShutdownDirect3D();
                MessageBoxA(lpContext->m_hwnd, error, aChangeMode, 0);

                if (g_traceBuffer)
                {
                    if (g_traceLength > (int)strlen(error))
                    {
                        strcpy(g_traceBuffer, error);
                    }
                    else
                    {
                        ENGINE_ERROR_STRING * trace =
                            (ENGINE_ERROR_STRING *)&g_traceBuffer;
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

                if (m_config.errorFlag)
                {
                    dword state = m_state;
                    if (state != 1)
                        m_savedState = state;
                    m_errorActive = 0;
                    m_state = 1;
                    m_flag_49A74 = 1;
                    m_quitFlag = 1;
                }
            }
            else
            {
                SetGlobal711F70(0x43800000u);
                lpContext->SetGamma(m_config.gamma);
            }
        }
        if (flags & 0x10)
        {
            byte value = (byte)tmp.unk_A0;
            m_config.unk_A0 = tmp.unk_A0;
            dword ctxFlags = lpContext->m_flags;
            if (value & 1)
                lpContext->m_flags = ctxFlags | 2;
            else
                lpContext->m_flags = ctxFlags & ~2u;
        }
    }

    ((G04_INI_FILE*)&g_iniName)->Save((G04_INI_CONFIG*)&m_config);
}

// ---------------------------------------------------------------------------
// 0x41EF10 : SERVER::HardwareRestart
// ---------------------------------------------------------------------------

int ENGINE_SERVER::HardwareRestart()
{
    try
    {
        m_flag_49A54 = 0;

        for (int i = 0; i < m_coreCount; ++i)
        {
            LAYER * core = m_cores[i];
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

        ((FontTextureCache*)&g_dataTable)->ReleaseAllPages();
        ((G04_CACHE*)&g_geometryCache)->DeleteRecord(m_api.texture);
        ((EngineRenderDevice*)lpContext)->ShutdownDirect3D();

        if (m_coreModule)
        {
            m_coreModule->Destroy(1);
            m_coreModule = 0;
        }

        for (int k = 0; k < m_moduleCount; ++k)
        {
            SERVER_MODULE * module = &m_modules[k];
            if (module->refCount)
            {
                FreeLibrary(module->hModule);
                --m_loadedModules;
            }
            module->refCount = 0;
        }

        ((ENGINE_CONTEXT*)lpContext)->EnumerateDisplayDevices(&g_consoleLines[0][0]);
        MoveWindow(m_hwnd, 0, 0, m_config.width, m_config.height, 1);

        int flags = (int)m_config.unk_00 | (4 * (int)m_config.unk_14);
        const char * error = lpContext->SetDisplayMode((int)m_config.mode,
                                                       (int)m_config.width,
                                                       (int)m_config.height,
                                                       16, flags, m_hwnd);
        if (error)
        {
            lpContext = &g_engineContext;
            if (lpContext->m_modeCounter > 1)
            {
                m_config.mode = 0;
                for (;;)
                {
                    if (m_config.mode >= lpContext->m_modeCounter)
                        break;
                    flags = (int)m_config.unk_00 | (4 * (int)m_config.unk_14);
                    m_config.unk_0C = 16;
                    error = lpContext->SetDisplayMode((int)m_config.mode,
                                                      (int)m_config.width,
                                                      (int)m_config.height,
                                                      16, flags, m_hwnd);
                    if (!error)
                        break;
                    lpContext = &g_engineContext;
                    ++lpContext->m_modeCounter;
                }
                if (error)
                {
                    ((EngineRenderDevice*)lpContext)->ShutdownDirect3D();
                    MessageBoxA(lpContext->m_hwnd, error, Caption, 0);
                }
            }
            else
            {
                ((EngineRenderDevice*)lpContext)->ShutdownDirect3D();
                MessageBoxA(lpContext->m_hwnd, error, aDxinit, 0);
            }
            return 0;
        }

        ((FontTextureCache*)&g_dataTable)->SetDevice((void*)lpContext->m_surface);
        g_renderCache.ResetColors();
        ((SERVER*)this)->SetupCursor(2, 0);

        lpContext = &g_engineContext;
        m_screenCenterX = lpContext->m_width / 2;
        m_screenCenterY = lpContext->m_height / 2;
        m_cursorX = m_screenCenterX;
        m_centerX = m_screenCenterX;
        m_centerY = m_screenCenterY;
        m_cursorY = m_screenCenterY;
        SetCursorPos(m_centerX, m_cursorY);

        m_flag_49A58 = 0;
        m_field_36AE8 = 0;
        strcpy(m_coreName, m_config.coreName);
        int module = LoadModule(m_coreName);
        if (module < 0)
        {
            m_state = 1;
            m_flag_49A74 = 1;
        }
        else
        {
            m_coreModule = (ENGINE_ENTITY *)m_modules[module].createProc(0);
            if (m_coreModule)
            {
                g_apiBaseCon.m_unk_08 = -1;
                g_apiBaseCon.m_destination = -1;
                m_coreModule->Init(&g_apiBaseCon);
                m_coreModule->m_enabled = 1;
            }
        }

        SetGlobal711F70(0x43800000u);
        m_api.texture = g_geometryCache.LoadFile(aCursorClf, -1);
        m_api.field_0C = 18;
        m_api.m_49A28 = ((G04_CACHE*)&g_geometryCache)->GetBounds((int)m_api.texture, &m_api.m_49A10, &m_api.m_49A04);
        m_api.m_49A1C = 0;
        m_api.m_49A20 = 0;
        m_api.m_49A24 = 0;
        m_api.m_49A3C = 2.0f;
        m_api.m_49A34 = -0.2f;
        m_api.m_49A38 = 0.2f;
        m_api.m_49A44 = -1.57079637f;
        m_api.m_49A40 = -0.78539819f;
        m_unk_36B74 = 1.0f;
        lpContext->SetGamma(m_config.gamma);
        return 1;
    }
    catch (char * text)
    {
        g_logPointer->v01(text);
        g_logPointer->v01(aServerHardware);
        throw;
    }
    catch (...)
    {
        g_logPointer->v01(aServerHardware);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x41F390 : SERVER::Init
// ---------------------------------------------------------------------------

int ENGINE_SERVER::Init(HWND hwnd)
{
    try
    {
        m_hwnd = hwnd;
        lpContext = &g_engineContext;

        ENGINE_LIGHT_CACHE * engine = new ENGINE_LIGHT_CACHE(lpContext, &g_geometryCache);
        g_77DD20 = (dword)engine;

        m_messageBuffer = (char *)malloc(0xFFFF);
        if (!m_messageBuffer)
            return 0;

        ((G04_INI_FILE*)&g_iniName)->Parse((G04_INI_CONFIG*)&m_config);
        m_config.unk_0C = 16;
        ((ENGINE_CONTEXT*)lpContext)->EnumerateDisplayDevices(&g_consoleLines[0][0]);
        MoveWindow(hwnd, 0, 0, m_config.width, m_config.height, 1);

        int flags = (int)m_config.unk_00 | (4 * (int)m_config.unk_14);
        const char * error = lpContext->SetDisplayMode((int)m_config.mode,
                                                       (int)m_config.width,
                                                       (int)m_config.height,
                                                       16, flags, hwnd);
        if (error)
        {
            if (lpContext->m_modeCounter > 1)
            {
                m_config.mode = 0;
                for (;;)
                {
                    if (m_config.mode >= lpContext->m_modeCounter)
                        break;
                    flags = (int)m_config.unk_00 | (4 * (int)m_config.unk_14);
                    m_config.unk_0C = 16;
                    error = lpContext->SetDisplayMode((int)m_config.mode,
                                                      (int)m_config.width,
                                                      (int)m_config.height,
                                                      16, flags, m_hwnd);
                    if (!error)
                        break;
                    lpContext = &g_engineContext;
                    ++lpContext->m_modeCounter;
                }
                if (error)
                {
                    ((EngineRenderDevice*)lpContext)->ShutdownDirect3D();
                    MessageBoxA(lpContext->m_hwnd, error, aDxinit_2, 0);
                }
            }
            else
            {
                ((EngineRenderDevice*)lpContext)->ShutdownDirect3D();
                MessageBoxA(lpContext->m_hwnd, error, aDxinit_1, 0);
            }
            return 0;
        }

        ((ENGINE_CONTEXT*)lpContext)->SetRenderState(8, 3);
        lpContext->SetGamma(m_config.gamma);

        HRSRC resourceInfo = FindResourceA(0, (LPCSTR)0x66, Type);
        HGLOBAL resource = LoadResource(0, resourceInfo);
        void * data = LockResource(resource);
        g_renderCache.Load(data);

        g_mciVideo.SetWnd(hwnd);

        if (m_config.fullscreen)
            m_api.m_49A50 = 1;
        else
            m_api.m_49A50 = 0;

        if (m_api.m_49A50)
        {
            g_7C5564 |= 3;
            if (!g_sound.InitDirectSound(hwnd))
            {
                m_config.unk_1C = 1;
                m_config.unk_20 = 1;
            }
        }

        m_timing[0] = 0;
        m_timing[1] = 0;
        m_timing[2] = 0;
        m_timing[3] = 0;
        m_timing[2] = (int)(lpContext->m_width * 6) / 100;
        m_timing[3] = m_timing[2];

        m_mutex = CreateMutexA(0, 0, Name);
        ((SERVER*)this)->SetupCursor(2, 0);
        m_field_36AE8 = 0;

        strcpy(m_coreName, m_config.coreName);
        int module = LoadModule(m_coreName);
        if (module < 0)
        {
            wsprintfA(byte_7C8E44, aNoCoreS, m_coreName);

            if (g_traceBuffer)
            {
                if (g_traceLength > (int)strlen(byte_7C8E44))
                {
                    strcpy(g_traceBuffer, byte_7C8E44);
                }
                else
                {
                    free(g_traceBuffer);
                    g_traceBuffer = 0;
                    g_traceLength = 0;
                    AppendTraceText(byte_7C8E44);
                }
            }
            else
            {
                AppendTraceText(byte_7C8E44);
            }
            WriteTraceLog(g_traceBuffer);

            if (m_config.errorFlag)
            {
                if (m_state != 1)
                    m_savedState = m_state;
                m_errorActive = 0;
                m_state = 1;
                m_flag_49A74 = 1;
                m_quitFlag = 1;
            }
        }
        else
        {
            m_coreModule = (ENGINE_ENTITY *)m_modules[module].createProc(0);
            if (m_coreModule)
            {
                g_apiBaseCon.m_unk_08 = -1;
                g_apiBaseCon.m_destination = -1;
                m_coreModule->Init(&g_apiBaseCon);
                m_coreModule->m_enabled = 1;
            }
        }

        m_screenCenterX = lpContext->m_width / 2;
        m_screenCenterY = lpContext->m_height / 2;
        m_cursorX = m_screenCenterX;
        m_centerX = m_screenCenterX;
        m_centerY = m_screenCenterY;
        m_cursorY = m_screenCenterY;
        SetCursorPos(m_centerX, m_cursorY);

        ((FontTextureCache*)&g_dataTable)->SetDevice((void*)lpContext->m_surface);
        m_api.texture = g_geometryCache.LoadFile(aCursorClf_0, -1);
        m_api.field_0C = 18;
        m_api.m_49A28 = ((G04_CACHE*)&g_geometryCache)->GetBounds((int)m_api.texture, &m_api.m_49A10, &m_api.m_49A04);
        m_api.m_49A1C = 0;
        m_api.m_49A20 = 0;
        m_api.m_49A24 = 0;
        m_api.m_49A3C = 2.0f;
        m_api.m_49A34 = -0.2f;
        m_api.m_49A38 = 0.2f;
        m_api.m_49A44 = -1.57079637f;
        m_api.m_49A40 = -0.78539819f;

        if (GetAsyncKeyState(16) >= 0)
        {
            g_7C5564 |= 3;
            g_sound.StopAllVoices();
            g_sound.ReleaseStreams();
            g_mciVideo.Play(aResourceWorlds);
            m_flag_49A74 = 0;
            ((EngineRenderDevice*)lpContext)->FlipToGDISurface();
            g_9A3DDC = 1;
        }
        return 1;
    }
    catch (char * text)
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
        if (g_traceBuffer && g_traceLength > (int)strlen((const char *)&word_437814))
            strcpy(g_traceBuffer, (const char *)&word_437814);
        else
            AppendTraceText((const char *)&word_437814);

        WriteTraceLog(g_traceBuffer);
        if (m_config.errorFlag)
        {
            if (m_state != 1)
                m_savedState = m_state;
            m_errorActive = 0;
            m_state = 1;
            m_flag_49A74 = 1;
            m_quitFlag = 1;
        }
        return 0;
    }
    catch (...)
    {
        if (g_traceBuffer && g_traceLength > (int)strlen(aServerInit))
            strcpy(g_traceBuffer, aServerInit);
        else
        {
            if (g_traceBuffer)
            {
                free(g_traceBuffer);
                g_traceBuffer = 0;
                g_traceLength = 0;
            }
            AppendTraceText(aServerInit);
        }
        if (g_traceBuffer && g_traceLength > (int)strlen((const char *)&word_437814))
            strcpy(g_traceBuffer, (const char *)&word_437814);
        else
            AppendTraceText((const char *)&word_437814);

        WriteTraceLog(g_traceBuffer);
        if (m_config.errorFlag)
        {
            if (m_state != 1)
                m_savedState = m_state;
            m_errorActive = 0;
            m_state = 1;
            m_flag_49A74 = 1;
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
        LAYER * core = m_cores[i];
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

    memset(m_coreIndexMap, 0xFF, 0x1000);
    m_coreCount = 0;
    if (m_messageBuffer)
    {
        free(m_messageBuffer);
        m_messageBuffer = 0;
    }
    m_messageSize = 0;

    ((FontTextureCache*)&g_dataTable)->ReleaseAllPages();
    ((G04_CACHE*)&g_geometryCache)->DeleteRecord(m_api.texture);

    if (g_77DD20)
    {
        G03_LogNoop((void *)g_77DD20, 0);
        operator delete((void *)g_77DD20);
    }

    ((EngineRenderDevice*)lpContext)->ShutdownDirect3D();

    if (m_coreModule)
    {
        m_coreModule->Destroy(1);
        m_coreModule = 0;
    }

    for (int k = 0; k < m_moduleCount; ++k)
    {
        SERVER_MODULE * module = &m_modules[k];
        if (module->refCount)
        {
            FreeLibrary(module->hModule);
            --m_loadedModules;
        }
        module->refCount = 0;
    }

    if (m_handle_498B8)
        CloseHandle(m_handle_498B8);

    ((G04_INI_FILE*)&g_iniName)->Save((G04_INI_CONFIG*)&m_config);
    return 1;
}

// ---------------------------------------------------------------------------
// 0x41FDE0
// ---------------------------------------------------------------------------

int ENGINE_SERVER::OpenResourceStub(int a, dword b)
{
    (void)a;
    (void)b;
    return -1;
}

// ---------------------------------------------------------------------------
// 0x41FDF0
// ---------------------------------------------------------------------------

int ENGINE_SERVER::LoadResourceByName(int type, const char * name)
{
    try
    {
        if (!name)
            return -1;

        if (type == 2)
        {
            if (m_logLoading)
                G03_LogNoop(this, aLoadingTexture, name);
            return ((ENGINE_CONTEXT*)lpContext)->LoadTextureResource(name);
        }
        if (type == 1)
        {
            if (m_logLoading)
                G03_LogNoop(this, aLoadingGeometr, name);
            return g_geometryCache.LoadFile(name, -1);
        }
        return -1;
    }
    catch (...)
    {
        wsprintfA(byte_77DC1C, aBadResourceSNo, name);

        if (g_traceBuffer)
        {
            if (g_traceLength > (int)strlen(byte_77DC1C))
            {
                strcpy(g_traceBuffer, byte_77DC1C);
            }
            else
            {
                free(g_traceBuffer);
                g_traceBuffer = 0;
                g_traceLength = 0;
                AppendTraceText(byte_77DC1C);
            }
        }
        else
        {
            AppendTraceText(byte_77DC1C);
        }
        WriteTraceLog(g_traceBuffer);

        if (m_config.errorFlag)
        {
            dword state = m_state;
            if (state != 1)
                m_savedState = state;
            m_errorActive = 0;
            m_state = 1;
            m_flag_49A74 = 1;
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
    byte  unk_00[0x0C];
    dword flags;                // +0x0C
    int   firstHandle;          // +0x10
    byte  unk_14[0x138 - 0x14];
    int   secondHandle;         // +0x138
};

void ENGINE_SERVER::ReleaseLoadedResource(void * resource)
{
    LOADED_RESOURCE * res = (LOADED_RESOURCE *)resource;
    if (!res)
        return;

    if (res->flags & 2)
        ((G04_CACHE*)&g_geometryCache)->DeleteRecord(res->firstHandle);
    if ((signed char)res->flags < 0)
    {
        int second = res->secondHandle;
        if (second >= 0)
            ((G04_CACHE*)&g_geometryCache)->DeleteRecord(second);
    }
}

// ---------------------------------------------------------------------------
// 0x420020
// ---------------------------------------------------------------------------

int ENGINE_SERVER::SetErrorText(const char * text)
{
    char * buffer = g_traceBuffer;

    if (buffer)
    {
        if (g_traceLength > (int)strlen(text))
        {
            strcpy(buffer, text);
        }
        else
        {
            free(g_traceBuffer);
            g_traceBuffer = 0;
            g_traceLength = 0;
            AppendTraceText(text);
            buffer = g_traceBuffer;
        }
    }
    else if (text)
    {
        g_traceLength = (int)strlen(text);
        buffer = (char *)malloc(++g_traceLength);
        g_traceBuffer = buffer;
        if (buffer)
            strcpy(buffer, text);
    }

    WriteTraceLog(buffer);

    int result = m_config.errorFlag;
    if (result)
    {
        result = m_state;
        if (result != 1)
            m_savedState = result;
        m_errorActive = 0;
        m_state = 1;
        m_flag_49A74 = 1;
        m_quitFlag = 1;
    }
    return result;
}

// ---------------------------------------------------------------------------
// 0x420120
// ---------------------------------------------------------------------------

void ENGINE_SERVER::Realize()
{
    try
    {
        if (m_state & 4)
            Realize_Layers();

        if (m_state & 2)
        {
            if (m_coreModule)
            {
                if (m_config.unk_A0)
                    ((ENGINE_CONTEXT*)lpContext)->FillSprite(-1, 0);
                m_coreModule->f4(m_delta, 0);
                ((ENGINE_CONTEXT*)lpContext)->FlipFrameSimple();
            }
        }

        if (m_state & 1)
            Realize_Core();
    }
    catch (char * text)
    {
        g_logPointer->v01(text);
        g_logPointer->v01(aServerRealize);
        throw;
    }
    catch (...)
    {
        g_logPointer->v01(aServerRealize);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x420220
// ---------------------------------------------------------------------------

void ENGINE_SERVER::Realize_Core()
{
    try
    {
        if (((ENGINE_CONTEXT*)lpContext)->BeginFrame() != 0)
        {
            ((EngineRenderDevice*)lpContext)->ShutdownDirect3D();
            return;
        }
        ((ENGINE_CONTEXT*)lpContext)->ClearViewport();

        int mode = m_errorActive;
        if (mode == 0)
        {
            if (!g_traceBuffer)
            {
                dword state = m_savedState;
                m_state = state;
                if (state)
                    m_flag_49A74 = 1;
                m_quitFlag = 0;
            }
            ENGINE_DrawFormattedText(&g_renderCache, 0, 0, aStormEngineVDD, 1, 5);
            ENGINE_DrawFormattedText(&g_renderCache, 0, g_global7C87F4, aCexceptionsSta, 1);
            ENGINE_DrawFormattedText(&g_renderCache, 0, 2 * g_global7C87F4, g_traceBuffer);
        }
        else if (mode == 1)
        {
            int textures = 0;
            for (int t = 0; t < 1024; ++t)
            {
                if (lpContext->m_textureHandles[t])
                    ++textures;
            }

            ENGINE_DrawFormattedText(&g_renderCache, 0, 0, aLayersCDCloade,
                       1, m_coreCount, 0, 1, m_loadedModules, 0, 1,
                       m_coreName, 0, 1, m_objectCount, 0, 1,
                       g_renderedItemCount);

            int lineHeight = g_global7C87F4;
            ENGINE_DrawFormattedText(&g_renderCache, 0, lineHeight, aTexturesTotalC,
                       1, dword_9A3DE8, 0, 1, dword_9A3DEC, 0, 1,
                       (double)dword_9A3DF0 * g_mbScale);

            ENGINE_DrawFormattedText(&g_renderCache, 0, 2 * lineHeight, aSoundsCDCbuffe,
                       1, g_717B18, 0, 1, g_717B1C, 0, 1, textures);

            int line = 3;
            int y = line * lineHeight;
            int x = 0;
            for (int i = 0; i < m_moduleCount; ++i)
            {
                if (m_modules[i].refCount)
                {
                    ENGINE_DrawFormattedText(&g_renderCache, x, y, aSCD_1,
                               m_modules[i].name, 1, m_modules[i].refCount);
                    int next = line + 1;
                    if (next * lineHeight <= (int)m_config.height - lineHeight)
                    {
                        line = next;
                    }
                    else
                    {
                        line = 2;
                        x = (int)m_config.width / 2;
                    }
                    y = line * lineHeight;
                }
            }
        }
        else if (mode == 2)
        {
            ENGINE_DrawFormattedText(&g_renderCache, 0, 0, aTopDSleepers, 0x14);
            ENGINE_DrawFormattedText(&g_renderCache, 0, g_global7C87F4, aExecute, 0x14);
            ENGINE_DrawFormattedText(&g_renderCache, 0x140, g_global7C87F4, aRealize, 0x14);

            int line = 2;
            for (int i = 0; i < m_layerCount; ++i)
            {
                ENGINE_DrawFormattedText(&g_renderCache, 0, line * g_global7C87F4, aSCD,
                           m_layersB[i].name, 1, m_layersB[i].unk_00);
                ENGINE_DrawFormattedText(&g_renderCache, 0x140, line * g_global7C87F4, aSCD_0,
                           m_layersA[i].name, 1, m_layersA[i].unk_00);
                ++line;
            }
        }
        ((ENGINE_CONTEXT*)lpContext)->FlipFrame();
    }
    catch (char * text)
    {
        g_logPointer->v01(text);
        g_logPointer->v01(aServerRealizeC);
        throw;
    }
    catch (...)
    {
        g_logPointer->v01(aServerRealizeC);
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

void ENGINE_SERVER::Realize_Layers()
{
    try
    {
        g_frameValue = 0;
        if (((ENGINE_CONTEXT*)lpContext)->BeginFrame() != 0)
        {
            ((EngineRenderDevice*)lpContext)->ShutdownDirect3D();
            return;
        }

        ((ENGINE_CONTEXT*)lpContext)->SetTextureStageState(0, 16, 2);
        ((ENGINE_CONTEXT*)lpContext)->SetTextureStageState(0, 17, 2);
        ((ENGINE_CONTEXT*)lpContext)->SetTextureStageState(0, 18, 3);
        ((ENGINE_CONTEXT*)lpContext)->SetRenderState(8, 3);

        m_objectCount = 0;
        g_renderedItemCount = 0;

        for (int ci = 0; ci < m_coreCount; ++ci)
        {
            LAYER * core = m_cores[ci];
            if (!core || core->m_paused)
                continue;

            int state = core->m_state;
            if (state == 1 || state == 3)
            {
                if (core->m_controller)
                    core->m_controller->f4(m_delta, 0);
                continue;
            }

            if (core->m_flags & 1)
                ((ENGINE_LIGHT_CACHE*)g_77DD20)->RealizeLayer(core->m_id, 5, 0);

            m_objectCount += core->m_itemCount;

            for (int li = 0; li < core->m_layerCount; ++li)
            {
                ++g_renderedItemCount;
                CORE_LAYER * layer = &core->m_layers[li];
                if (!layer->m_active)
                    continue;

                if (layer->m_param.Get() >= g_f_zero)
                    lpContext->m_value = layer->m_param.Get();

                int left = layer->m_rect[0].GetInt();
                int top = layer->m_rect[1].GetInt();
                int right = layer->m_rect[2].GetInt();
                int bottom = layer->m_rect[3].GetInt();
                float width = (float)(right - left);
                float height = (float)(bottom - top);
                float centerX = width * g_f_half + (float)left;
                float centerY = height * g_f_half + (float)top;

                ((ENGINE_CONTEXT*)lpContext)->SetProjection(layer->m_color.Get(), width, height, centerX, centerY);

                LAYER * c = m_cores[ci];
                g_alphaRamp = (byte *)c->m_field_2D00;
                ((ENGINE_CONTEXT*)lpContext)->SetRenderState(34, c->m_field_2D18);
                SetGlobal711F70(c->m_field_2D04);
                ((ENGINE_G12_RENDERER*)lpContext)->SetupCamera(layer->m_arg0.Get(),
                                                       layer->m_arg1.Get(),
                                                       layer->m_arg2.Get(),
                                                       layer->m_arg3.Get(),
                                                       layer->m_arg4.Get(),
                                                       layer->m_arg5.Get());

                for (int ii = 0; ii < core->m_itemCount; ++ii)
                {
                    ENGINE_ENTITY * item = core->m_items[ii];
                    if (!item->m_enabled)
                        continue;
                    if (item->m_flags & 0x1000)
                        continue;

                    if (item->m_flags & 0x10)
                    {
                        if (item->m_subtype <= 0)
                        {
                            ((ENGINE_G12_RENDERER*)lpContext)->ApplyCamera(item->m_pose[0], item->m_pose[1], item->m_pose[2], item->m_pose[3], item->m_pose[4], item->m_pose[5], (ENGINE_G12_MATRIX4*)item->m_rect, 1);
                        }
                        else if (item->m_subtype < 10240 &&
                                 core->GetEntity(item->m_subtype))
                        {
                            ((ENGINE_G12_RENDERER*)lpContext)->ApplyCamera(0.0f, 0.0f, 0.0f, item->m_x, item->m_y, item->m_z, (ENGINE_G12_MATRIX4*)item->m_rect, 0);
                        }
                        else
                        {
                            continue;
                        }
                    }

                    core->m_currentItem = item->m_id;
                    g_renderTicks = ReadTimestamp();
                    if (item->m_flags & 1)
                    {
                        item->f4(m_delta, (dword)li);
                    }
                    else
                    {
                        ((G04_CACHE*)&g_geometryCache)->DrawInstance(core->m_id, item->m_id);
                    }
                    dword end = ReadTimestamp();
                    g_renderTicks = end - g_renderTicks;
                    item->m_time = g_renderTicks;
                    core->m_currentItem = -1;
                }
            }

            if (core->m_state == 2)
            {
                if (core->m_controller)
                    core->m_controller->f4(m_delta, 0);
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
                float cx = (float)(m_centerX + half);
                float cy = (float)(m_centerY + half);
                ((ENGINE_CONTEXT*)lpContext)->SetProjection(0.5f, fsize, fsize, cx, cy);
                ((ENGINE_G12_RENDERER*)lpContext)->SetupCamera(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
                ((ENGINE_G12_RENDERER*)lpContext)->ApplyCamera(m_api.m_49A34, m_api.m_49A38, m_api.m_49A3C, m_api.m_49A40, m_api.m_49A44, m_api.m_49A48, (ENGINE_G12_MATRIX4*)m_api.rect, 1);
                ((ENGINE_CONTEXT*)lpContext)->SetRenderState(7, 0);
                ((G04_CACHE*)&g_geometryCache)->DrawInstanceSimple((G04_TEXTURE_INSTANCE*)&m_api);
                ((ENGINE_CONTEXT*)lpContext)->SetRenderState(7, 1);
                m_api.m_49A48 -= (float)m_delta * flt_431B54;
            }
        }

        if (GetAsyncKeyState('A') && GetAsyncKeyState('7'))
            ENGINE_DrawFormattedText(&g_renderCache, 2, 2, aStormEngineV16);

        if (g_9A3DD4 && GetAsyncKeyState('A') < 0 &&
            GetAsyncKeyState('R') < 0 && GetAsyncKeyState('C') < 0 &&
            GetAsyncKeyState('T') < 0)
        {
            char decoded[256];
            memset(decoded, 0, sizeof(decoded));
            for (int i = 0; i < 0x25; ++i)
                decoded[i] = (char)(g_creditsEncoded[i] ^ 0x55);
            ENGINE_DrawFormattedText(&g_renderCache, 0, 0, aStormEngineVDD_0, 1, 5, decoded);
        }

        if (m_api.m_49A4C > 0)
        {
            --m_api.m_49A4C;
            ((ENGINE_CONTEXT*)lpContext)->EndScene();
        }
        ((ENGINE_CONTEXT*)lpContext)->FlipFrame();
    }
    catch (char * text)
    {
        g_logPointer->v01(text);
        g_logPointer->v01(aServerRealizeL);
        throw;
    }
    catch (...)
    {
        g_logPointer->v01(aServerRealizeL);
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

    LAYER * core = m_cores[index];
    if (!core)
        return;

    ENGINE_ENTITY * item = core->GetEntity(itemIndex);
    if (!item)
        return;

    if (item->m_subtype <= 0)
    {
        ((ENGINE_G12_RENDERER*)lpContext)->ApplyCamera(item->m_pose[0], item->m_pose[1], item->m_pose[2], item->m_pose[3], item->m_pose[4], item->m_pose[5], (ENGINE_G12_MATRIX4*)item->m_rect, 1);
        ((G04_CACHE*)&g_geometryCache)->DrawInstance(handle, item->m_id);
    }
    else if (item->m_subtype < 10240)
    {
        if (core->GetEntity(item->m_subtype))
        {
            ((ENGINE_G12_RENDERER*)lpContext)->ApplyCamera(0.0f, 0.0f, 0.0f, item->m_x, item->m_y, item->m_z, (ENGINE_G12_MATRIX4*)item->m_rect, 0);
            ((G04_CACHE*)&g_geometryCache)->DrawInstance(handle, item->m_id);
        }
    }
}

// ---------------------------------------------------------------------------
// 0x420D80
// ---------------------------------------------------------------------------

void ENGINE_SERVER::ProcessSystemMessages()
{
    try
    {
        for (int i = 0; i < m_eventCount; ++i)
            ((SERVER*)this)->ProcessSystemMessageDirect(m_events[i].a, m_events[i].b, m_events[i].c);

        if (m_coreModule)
        {
            for (int j = 0; j < m_eventCount; ++j)
                m_coreModule->f5(m_events[j].a, m_events[j].b, m_events[j].c);
        }

        for (int k = 0; k < m_coreCount; ++k)
        {
            LAYER * core = m_cores[k];
            if (!core)
                continue;
            if (core->m_state == 3 || core->m_state == 1)
                continue;
            for (int m = 0; m < m_eventCount; ++m)
                core->ProcessInput(m_events[m].a, m_events[m].b, m_events[m].c);
        }

        m_eventCount = 0;
    }
    catch (char * text)
    {
        g_logPointer->v01(text);
        g_logPointer->v01(aServerProcesss);
        throw;
    }
    catch (...)
    {
        g_logPointer->v01(aServerProcesss);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x420F00
// ---------------------------------------------------------------------------

int ENGINE_SERVER::LoadModule(const char * name)
{
    if (!name)
        return -1;

    int count = m_moduleCount;
    if (count > 0)
    {
        for (int i = 0; i < count; ++i)
        {
            if (strcmp(name, m_modules[i].name) == 0 &&
                m_modules[i].refCount != 0)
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
    strcpy(fileName, aModules);
    strcat(fileName, name);
    strcat(fileName, g_dllExtension);

    strcpy(m_modules[index].name, name);
    _strlwr(m_modules[index].name);

    HMODULE library = LoadLibraryA(fileName);
    m_modules[index].hModule = library;
    if (!library)
        return -1;

    void * proc = (void *)GetProcAddress(library, (LPCSTR)1);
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

int ENGINE_SERVER::RegisterData(const char * name)
{
    if (!name)
        return 0;

    int count = m_dataCount;
    if (count > 0)
    {
        for (int i = 0; i < count; ++i)
        {
            if (strcmp(name, m_data[i].name) == 0 &&
                m_data[i].refCount != 0)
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

int ENGINE_SERVER::OpenResourceByName(const char * moduleName,
                                      const char * dataName)
{
    const char * module;
    const char * data;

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
    return (int)(dword)m_modules[moduleIndex].createProc((int)&m_data[dataIndex].name);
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

    SERVER_MODULE * module = &m_modules[moduleIndex];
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

int ENGINE_SERVER::GetResourceNames(dword handle, char ** moduleName,
                                    char ** dataName)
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

    SERVER_MODULE * module = &m_modules[index];
    if (--module->refCount == 0)
    {
        FreeLibrary(module->hModule);
        --m_loadedModules;
    }
}

// ---------------------------------------------------------------------------
// 0x421470
// ---------------------------------------------------------------------------

void ENGINE_SERVER::ReleaseModuleByName(const char * name)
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

void ENGINE_SERVER::UnloadByName(const char * a, const char * b)
{
    const char * moduleName;
    const char * dataName;

    if (a)
    {
        moduleName = a;
        dataName = b ? b : a;
    }
    else
    {
        if (!b)
            return;
        moduleName = b;
        dataName = b;
    }

    for (int i = 0; i < m_dataCount; ++i)
    {
        if (strcmp(dataName, m_data[i].name) == 0)
            --m_data[i].refCount;
    }

    for (int j = 0; j < m_moduleCount; ++j)
    {
        if (strcmp(moduleName, m_modules[j].name) == 0)
        {
            if (--m_modules[j].refCount == 0)
            {
                FreeLibrary(m_modules[j].hModule);
                --m_loadedModules;
            }
        }
    }
}

// ---------------------------------------------------------------------------
// 0x421620
// ---------------------------------------------------------------------------

int ENGINE_SERVER::FindModule(const char * name)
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

int ENGINE_SERVER::FindResourceHandle(const char * a, const char * b)
{
    const char * moduleName;
    const char * dataName;

    if (a)
    {
        moduleName = a;
        dataName = b ? b : a;
    }
    else
    {
        if (!b)
            return -1;
        moduleName = b;
        dataName = b;
    }

    int moduleIndex = -1;
    for (int i = 0; i < m_moduleCount; ++i)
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
    for (int j = 0; j < m_dataCount; ++j)
    {
        if (_strcmpi(dataName, m_data[j].name) == 0)
        {
            dataIndex = j;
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

void * ENGINE_SERVER::TransferMessage(MESSAGE * message)
{
    try
    {
        dword source = message->head.source;

        if (source == 2)
            return ProcessSystemMessage(message);

        if (m_coreModule)
            return (void *)m_coreModule->ProcessMessage(message);
        return 0;
    }
    catch (...)
    {
        wsprintfA(byte_77DC1C, aExceptionServe);

        if (g_traceBuffer)
        {
            if (g_traceLength > (int)strlen(byte_77DC1C))
            {
                strcpy(g_traceBuffer, byte_77DC1C);
            }
            else
            {
                free(g_traceBuffer);
                g_traceBuffer = 0;
                g_traceLength = 0;
                AppendTraceText(byte_77DC1C);
            }
        }
        else
        {
            AppendTraceText(byte_77DC1C);
        }
        WriteTraceLog(g_traceBuffer);

        if (m_config.errorFlag)
        {
            dword state = m_state;
            if (state != 1)
                m_savedState = state;
            m_errorActive = 0;
            m_state = 1;
            m_flag_49A74 = 1;
            m_quitFlag = 1;
        }
        return 0;
    }
}

// ---------------------------------------------------------------------------
// 0x421940
// ---------------------------------------------------------------------------

int ENGINE_SERVER::ProcessMessages()
{
    try
    {
        int offset = 0;
        if (m_messageSize < 0xFFFF)
        {
            char * cursor = m_messageBuffer;
            m_messageAbort = 0;
            while (offset < m_messageSize)
            {
                dword length = *(dword *)cursor;
                offset += (int)length;
                ProcessSystemMessage((MESSAGE *)cursor);
                if (m_messageAbort)
                {
                    int result = m_messageAbort;
                    m_messageAbort = 0;
                    return result;
                }
                cursor += length;
            }
            m_messageSize = 0;
            m_messageAbort = 0;
        }
        return offset;
    }
    catch (char * text)
    {
        g_logPointer->v01(text);
        g_logPointer->v01(aServerProcessm);
        throw;
    }
    catch (...)
    {
        g_logPointer->v01(aServerProcessm);
        throw;
    }
}

// ---------------------------------------------------------------------------
// 0x421A50 : system message processor (switch; the reference jump table at
// 0x421BF0 is compiler-generated data for this switch).
// ---------------------------------------------------------------------------

void * ENGINE_SERVER::ProcessSystemMessage(MESSAGE * message)
{
    dword type = message->head.type;
    dword value = message->reserved;

    switch (type)
    {
    case 0x0B:
        m_field_36AE8 = 11;
        m_messageAbort = 1;
        return 0;

    case 0x18:
        {
            unsigned int length = value;
            if ((int)length < 0 || length >= 0x100)
                return 0;
            memset(byte_7C8E44, 0, sizeof(byte_7C8E44));
            memcpy(byte_7C8E44, &message->argument, length);
            if (((ENGINE_CONTEXT*)lpContext)->BeginFrame() != 0)
            {
                ((EngineRenderDevice*)lpContext)->ShutdownDirect3D();
            }
            else
            {
                ENGINE_DrawFormattedText(&g_renderCache, 0, 0, byte_7C8E44);
                ((ENGINE_CONTEXT*)lpContext)->FlipFrame();
            }
            return 0;
        }

    case 0x20:
        m_eventCount = 0;
        return 0;

    case 0x23:
        m_flag_49A58 = 1;
        m_value_49A5C = (int)value;
        if ((int)value < 0)
            m_flag_49A58 = 0;
        return 0;

    case 0x2A:
        m_flag_49A78 = value ? 1 : 0;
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

int ENGINE_SERVER::CreateCore(const char * fileName)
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

    LAYER * core = new LAYER;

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
    LAYER * core = m_cores[handle];
    if (!core)
        return -1;
    return core->m_id;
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
    LAYER * core = m_cores[index];
    if (!core)
        return 0;

    delete core;
    m_cores[index] = 0;

    int last = m_coreCount - 1;
    if (index < last)
    {
        do
        {
            LAYER * next = m_cores[index + 1];
            m_cores[index] = next;
            m_coreIndexMap[next->m_id] = index;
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

int ENGINE_SERVER::SetCoreState(int handle, int a3, int a4, int a5)
{
    if (m_coreCount <= 0)
        return 0;
    if (handle < 0 || handle >= 1024)
        return 0;
    int index = m_coreIndexMap[handle];
    if (index < 0 || index >= 1024)
        return 0;
    LAYER * core = m_cores[index];
    if (!core)
        return 0;

    core->m_status = a3;
    core->m_paused = a4;
    core->m_extra = a5;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x421F90
// ---------------------------------------------------------------------------

void * ENGINE_SERVER::GetCoreVisual(int handle)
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
    LAYER * core = m_cores[index];
    if (!core)
        return 0;
    return &core->m_embedded[0];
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
    LAYER * core = m_cores[index];
    if (!core)
        return 0;

    if (direction == 0)
    {
        while (index > 0)
        {
            LAYER * prev = m_cores[index - 1];
            m_cores[index] = prev;
            m_coreIndexMap[prev->m_id] = index;
            prev->SetLayerIndex(index);
            --index;
        }
        m_cores[0] = core;
        core->SetLayerIndex(0);
        m_coreIndexMap[core->m_id] = 0;
        return 1;
    }

    if (direction != 1)
        return 1;

    if (index < m_coreCount - 1)
    {
        do
        {
            LAYER * next = m_cores[index + 1];
            m_cores[index] = next;
            m_coreIndexMap[next->m_id] = index;
            next->SetLayerIndex(index);
            ++index;
        } while (index < m_coreCount - 1);
    }
    m_cores[m_coreCount - 1] = core;
    core->SetLayerIndex(m_coreCount - 1);
    m_coreIndexMap[core->m_id] = m_coreCount - 1;
    return 1;
}

// ---------------------------------------------------------------------------
// 0x422120
// ---------------------------------------------------------------------------

int ENGINE_SERVER::SetWorldState(int mode, int handle, int value)
{
    m_api.m_49A4C = value;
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
        if (mode == 2 && m_coreCount > 0 && handle >= 0 && handle < 1024)
        {
            int target = m_coreIndexMap[handle];
            if (target >= 0 && target < 1024)
            {
                result = m_coreCount;
                for (int i = 0; i < m_coreCount; ++i)
                {
                    if (i == target)
                        m_cores[i]->SetLayerRange(0, 0);
                    else
                        m_cores[i]->SetLayerRange(1, 1);
                    result = m_coreCount;
                }
                m_state = 4;
                m_flag_49A74 = 1;
            }
        }
    }
    return result;
}





#include "g01_types.h"
#include "g_view.h"

static ENGINE_SERVER *EngineServer()
{
    return ViewAs<ENGINE_SERVER>(&g_server);
}

// ---------------------------------------------------------------------------
// WinMain 0x417b20.
// ---------------------------------------------------------------------------
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int)
{

    WNDCLASSEXA wc;
    g_hInstance = hInstance;
    wc.cbSize = sizeof(WNDCLASSEXA);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = EngineWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 2;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconA(NULL, (LPCSTR)0x7F00);
    wc.hCursor = LoadCursorA(NULL, (LPCSTR)0x7F00);
    wc.hbrBackground = (HBRUSH)GetStockObject(4);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = g_strWindowClassName;
    wc.hIconSm = LoadIconA(NULL, (LPCSTR)0x7F00);

    RegisterClassExA(&wc);

    HWND hWnd = CreateWindowExA(0, g_strWindowClassName, g_strWindowClassName, WS_POPUP, 0, 0, 800, 600, NULL, NULL,
                                hInstance, NULL);
    g_hWnd = hWnd;
    ShowWindow(hWnd, 1);
    UpdateWindow(hWnd);

    MSG Msg;
    try
    {
        for (;;)
        {
            if (PeekMessageA(&Msg, NULL, 0, 0, 1))
            {
                if (Msg.message == WM_QUIT)
                    break;
                TranslateMessage(&Msg);
                DispatchMessageA(&Msg);
            }
            else if (g_engineRunning && g_server.Execute() < 0)
            {
                SendMessageA(hWnd, WM_CLOSE, 0, 0);
            }
        }
    }
    catch (...)
    {
        ExitProcess(0xFFBADBAD);
    }
    ClipCursor(NULL);
    return Msg.wParam;
}

// ---------------------------------------------------------------------------
// Engine window procedure 0x417c80.
// ---------------------------------------------------------------------------
LRESULT CALLBACK EngineWndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    RECT Rect;

    switch (Msg)
    {
        case WM_CREATE:
            if (!EngineServer()->Init(hWnd))
                return -1;
            g_server.m_savedCursorMode = g_server.m_cursorMode;
            g_savedFrameFlags = g_server.m_frameFlags;
            ShowCursor(0);
            g_engineRunning = 1;
            return 0;

        case WM_ACTIVATE:
            g_windowActivateState = (word)wParam;
            if (g_windowActivateState == 1 || g_windowActivateState == 2)
            {
                g_server.m_cursorMode = g_server.m_savedCursorMode;
                g_server.SetFrameFlags(g_savedFrameFlags);
                g_server.SetSoundEnabled(1);
                // A float-typed zero store yields the reference allocation
                // (wParam=ebx, lParam=edi) in the VC6 build (notes/engine.md).
                *(float *)&Rect.left = 0.0f;
                Rect.top = 0;
                Rect.right = g_server.m_config.windowWidth;
                Rect.bottom = g_server.m_config.windowHeight;
                ClipCursor(&Rect);
            }
            if (g_windowActivateState == 0)
            {
                g_savedFrameFlags = g_server.m_frameFlags;
                g_server.SetFrameFlags(0);
                g_server.m_savedCursorMode = g_server.m_cursorMode;
                g_server.m_cursorMode = 1;
                g_server.SetSoundEnabled(0);
            }
            break;

        case WM_CLOSE:
            DestroyWindow(hWnd);
            return 0;

        case WM_DESTROY:
            EngineServer()->Shutdown();
            PostQuitMessage(0);
            return 0;

        case WM_KEYDOWN:
            break;

        case WM_KEYUP:
            break;

        case WM_RBUTTONUP:
            EngineServer()->PushEvent(WM_KEYUP, 2, lParam);
            break;

        case WM_RBUTTONDOWN:
            EngineServer()->PushEvent(WM_KEYDOWN, 2, lParam);
            break;

        case WM_LBUTTONUP:
            EngineServer()->PushEvent(WM_KEYUP, 1, lParam);
            break;

        case WM_LBUTTONDOWN:
            EngineServer()->PushEvent(WM_KEYDOWN, 1, lParam);
            break;

        case WM_MBUTTONDOWN:
            EngineServer()->PushEvent(WM_KEYDOWN, 4, lParam);
            break;

        case WM_MBUTTONUP:
            EngineServer()->PushEvent(WM_KEYUP, 4, lParam);
            break;

        case 0x3B9:
            break;

        case WM_LBUTTONDBLCLK:
            break;

        case WM_CHAR:
            break;

        case WM_MOUSEMOVE:
            break;

        case WM_MOUSEWHEEL:
            break;

        default:
            goto defproc;
    }

    EngineServer()->PushEvent(Msg, wParam, lParam);
defproc:
    return DefWindowProcA(hWnd, Msg, wParam, lParam);
}

// ---------------------------------------------------------------------------
// MCI AVI player: 0x417f30 Play, 0x418060 Stop.
// (0x417f20 SetWnd is already implemented in b_small_classes.cpp.)
// ---------------------------------------------------------------------------
MCIERROR ENGINE_MCI_VIDEO::Play(const char *fileName)
{
    if (m_device)
    {
        mciSendCommandA(m_device, MCI_STOP, 0, 0);
        mciSendCommandA(m_device, MCI_CLOSE, MCI_WAIT, (DWORD_PTR)&m_closeParms);
        m_device = 0;
    }

    m_open.lpstrDeviceType = g_strMciDeviceAvivideo;
    m_open.lpstrElementName = fileName;
    MCIERROR err = mciSendCommandA(0, MCI_OPEN, MCI_OPEN_TYPE | MCI_OPEN_ELEMENT, (DWORD_PTR)&m_open);
    mciGetErrorStringA(err, m_errorText, 0x100);

    m_device = m_open.wDeviceID;
    m_break.nVirtKey = 0x1B;
    m_break.hwndBreak = m_hwnd;
    mciSendCommandA(m_device, MCI_BREAK, MCI_WAIT, (DWORD_PTR)&m_break);

    m_window.hWnd = m_hwnd;
    err = mciSendCommandA(m_device, MCI_WINDOW, MCI_ANIM_WINDOW_HWND, (DWORD_PTR)&m_window);
    mciGetErrorStringA(err, m_errorText, 0x100);

    RECT rect;
    GetWindowRect(m_hwnd, &rect);
    m_rect.rc = rect;
    err = mciSendCommandA(m_device, MCI_PUT, MCI_ANIM_RECT | MCI_ANIM_PUT_DESTINATION | MCI_WAIT, (DWORD_PTR)&m_rect);
    mciGetErrorStringA(err, m_errorText, 0x100);

    m_play.dwCallback = (DWORD_PTR)m_hwnd;
    err = mciSendCommandA(m_device, MCI_PLAY, MCI_NOTIFY, (DWORD_PTR)&m_play);
    mciGetErrorStringA(err, m_errorText, 0x100);
    return err;
}

MCIERROR ENGINE_MCI_VIDEO::Stop()
{
    mciSendCommandA(m_device, MCI_STOP, 0, 0);
    MCIERROR err = mciSendCommandA(m_device, MCI_CLOSE, MCI_WAIT, (DWORD_PTR)&m_closeParms);
    m_device = 0;
    return err;
}

// ---------------------------------------------------------------------------
// 0x418100: store a global dword and return it.
// ---------------------------------------------------------------------------
dword ENGINE::SetClipScaleB(dword value)
{
    memcpy(&g_clipScaleB, &value, sizeof(g_clipScaleB));
    return value;
}

#include <windows.h>
#include <d3dtypes.h>
#include "log.h"
#include <string.h>
#include "MESSAGE_TERMINAL.h"
#include "message_cursor.h"
#include "player_types.h"

#define MESSAGE_TERMINAL_RENDER_STATE_COUNT 4

static const char g_traceMessageTerminalInit[] = "MESSAGE_TERMINAL::Init(void * _API)";
static const char g_traceMessageTerminalProcessMessageArgs[] =
    "MESSAGE_TERMINAL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
static const char g_traceMessageTerminalProcessMessageData[] = "MESSAGE_TERMINAL::ProcessMessage(LPBYTE pMData)";
static const char g_traceMessageTerminalRealize[] = "MESSAGE_TERMINAL::Realize(DWORD DeltaTime,long viewport_code)";

static void *g_log = 0;
static KEY_TABLE *g_keytable = 0;

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    return new MESSAGE_TERMINAL;
}

static void AppendTraceSafe(void *value)
{
    if (g_log)
    {
        ((LOG *)g_log)->AppendTrace(value);
    }
}

static void CopyTextLine(char *destination, const char *source)
{
    strncpy(destination, source, MESSAGE_TERMINAL_TEXT_CAPACITY - 1);
    destination[MESSAGE_TERMINAL_TEXT_CAPACITY - 1] = 0;
}

MESSAGE_TERMINAL::MESSAGE_TERMINAL()
{
    m_api = 0;
    m_event = 0;
    m_renderService = 0;
    m_secondaryService = 0;
    m_font = INVALID_FONT;
    m_player = 0;
    m_statePlayer = 0;
    m_lineCount = 0;
    m_visible = 0;
    m_keyDown = 0;
    m_textHeight = 0;
    memset(m_textLines, 0, sizeof(m_textLines));
}

MESSAGE_TERMINAL::~MESSAGE_TERMINAL()
{
    if (m_api && m_font >= 0)
    {
        m_api->ReleaseFontPage(m_font);
    }
}

BOOL MESSAGE_TERMINAL::Init(void *_API)
{
    m_api = (VAPI *)_API;

    if (!_API)
        return 0;

    g_log = (void *)m_api->GetLog();

    try
    {
        m_event = m_api->GetCoreInterface(-1);

        if (!m_event)
            return 0;

        g_keytable = (KEY_TABLE *)VAPI_SEND_MESSAGE_OF(m_event)(m_event, MSG_CORE_GET_CONTROLS, 3, 0, 0);

        m_renderService = (SERVICE *)m_api->GetService(m_api->GetLayerId(), 2);

        if (!m_renderService)
            return 0;

        m_secondaryService = (SOUND_API *)m_api->GetService(m_api->GetLayerId(), 3);

        if (!m_secondaryService)
            return 0;

        m_flags |= 1;

        m_player = (PLAYER *)VAPI_SEND_MESSAGE_OF(m_event)(m_event, MSG_CORE_GET_PLAYER, 5, m_id, 0);
        m_statePlayer = m_player;
        m_textHeight = 0;
        m_keyDown = 0;

        long size[2];
        m_api->GetScreenSize(size);

        dword texture = m_renderService->LoadTextureResource((dword) "icons\\message_terminal.tf");

        {
            RECT base;
            memset(&base, 0, sizeof(base));
            base.right = 0x100;
            base.bottom = 0x34;
            base.top = 1;
            RECT uvA = base;
            uvA.bottom = 0x40;
            RECT rect = base;
            rect.bottom = 0x32;
            rect.top = 0;
            OffsetRect(&rect, 5, 5);

            m_mainRect = rect;

            m_panel0.SetupTextured((long)texture, rect, m_renderService, uvA, base);
        }

        texture = m_renderService->LoadTextureResource((dword) "icons\\message_terminal_ext.tf");

        {
            RECT base;
            memset(&base, 0, sizeof(base));
            base.right = 0x80;
            base.bottom = 0x34;
            base.top = 1;
            RECT uvA = base;
            uvA.bottom = 0x40;
            RECT rect = base;
            rect.bottom = 0x32;
            rect.top = 0;
            OffsetRect(&rect, 0xFD, 5);

            m_extensionRect = rect;

            m_panel1.SetupTextured((long)texture, rect, m_renderService, uvA, base);
        }

        m_font = m_api->LoadFontPage("arial", 0x0A, 2);

        memset(m_textLines, 0, sizeof(m_textLines));

        m_visible = 1;
        m_lineCount = 0;

        m_api->SetWatcher(1, m_id, 0);

        {
            RECT rect = {0, 0, 0x40, 0x32};
            OffsetRect(&rect, 5, 5);
            RECT timeImageRegion = {0, 0, 0x40, 0x40};
            RECT timeSourceSpan = {0, 0, 0x40, 0x33};

            texture = m_renderService->LoadTextureResource((dword) "icons\\time_a.tf");

            m_panel2.SetupTextured((long)texture, rect, m_renderService, timeImageRegion, timeSourceSpan);

            RECT speedImageRect = {0, 0, 0x40, 0x40};
            RECT speedSourceRegion = {0, 0, 0x40, 0x34};

            texture = m_renderService->LoadTextureResource((dword) "icons\\uskorenie_frame1.tf");

            m_panel3.SetupTextured((long)texture, rect, m_renderService, speedImageRect, speedSourceRegion);
        }

        return 1;
    }
    catch (int errorValue)
    {
        AppendTraceSafe((void *)errorValue);
        AppendTraceSafe((void *)g_traceMessageTerminalInit);
        throw 0;
    }
    catch (...)
    {
        AppendTraceSafe((void *)g_traceMessageTerminalInit);
        throw;
    }
}

long MESSAGE_TERMINAL::Execute(dword delta)
{
    return 0;
}

long MESSAGE_TERMINAL::Realize(dword DeltaTime, long viewport_code)
{
    float fade;
    long ids[MESSAGE_TERMINAL_RENDER_STATE_COUNT];
    long flags[MESSAGE_TERMINAL_RENDER_STATE_COUNT];
    long old[MESSAGE_TERMINAL_RENDER_STATE_COUNT];
    long state[MESSAGE_TERMINAL_RENDER_STATE_COUNT];
    long shift;
    RECT rect;
    RECT panelRect;
    RECT_F rectF;
    RECT clip;
    long x;
    long j;
    long lineHeight;

    try
    {
        if (m_keyDown)
            return 0;

        m_api->GetSetTimeScale(-1.0f, &fade);

        if (!m_visible)
        {
            if (fade != 0.0)
                return 0;
        }

        ids[0] = D3DRENDERSTATE_ZFUNC;
        ids[1] = D3DRENDERSTATE_ALPHABLENDENABLE;
        ids[2] = D3DRENDERSTATE_TEXTUREMIN;
        ids[3] = D3DRENDERSTATE_TEXTUREMAG;
        flags[0] = 8;
        flags[1] = 0;
        flags[2] = 1;
        flags[3] = 1;

        for (int i = 0; i < (int)(MESSAGE_TERMINAL_RENDER_STATE_COUNT); ++i)
        {
            state[i] = (long)m_renderService->GetRenderState(ids[i], (dword)&old[i]);
            m_renderService->SetRenderState(ids[i], flags[i]);
        }

        m_renderService->SetRenderState(D3DRENDERSTATE_ZFUNC, 8);

        shift = 0;

        if (fade > 1.0f)
        {
            m_panel3.Draw();
            shift = 1;
        }

        if (fade == 0.0f)
        {
            m_panel2.Draw();
            shift = 1;
        }

        if (m_visible)
        {
            if (m_statePlayer)
            {
                dword clipState = m_statePlayer->m_pointers.m_stateFlags;

                if ((clipState & 2) && (clipState & 0x40))
                    shift = 1;

                if (clipState & 4)
                    shift = 1;

                if ((clipState & 0x10) && (clipState & 0x40))
                    shift = 1;
            }

            rect = m_mainRect;

            if (shift)
                OffsetRect(&rect, 0x42, 0);

            m_panel0.SetRect(&rect);

            rectF.left = (float)rect.left;
            rectF.right = (float)rect.right;
            rectF.top = (float)rect.top;
            rectF.bottom = (float)rect.bottom;

            if (m_textHeight >= 0xFA)
            {
                panelRect = m_extensionRect;

                if (shift)
                    OffsetRect(&panelRect, 0x42, 0);

                m_panel1.SetRect(&panelRect);
                rectF.right = (float)panelRect.right;

                if (m_textHeight >= 0x172)
                {
                    panelRect = m_extensionRect;
                    OffsetRect(&panelRect, 0x78, 0);

                    if (shift)
                        OffsetRect(&panelRect, 0x42, 0);

                    m_panel1.SetRect(&panelRect);
                    rectF.right = (float)panelRect.right;
                }
            }

            float leftPos = rectF.left + 10.0f;
            rectF.top = rectF.top + 3.0f;

            x = (long)leftPos;
            clip.left = x;
            clip.right = (long)rectF.right;
            clip.top = (long)rectF.top;
            clip.bottom = (long)rectF.bottom;

            m_api->SetFontCacheClipRect(&clip);
            m_api->SetCurrentFontPage(m_font);
            m_api->SetFontColor(0xFF, 0xFF, 0xC8);

            for (j = 0; j < MESSAGE_TERMINAL_TEXT_LINE_COUNT; ++j)
            {
                m_api->DrawCurrentPageText((dword)x, (long)rectF.top, m_textLines[j]);

                lineHeight = (long)m_api->GetFontHeight();
                rectF.top = (float)lineHeight + rectF.top;
            }
        }

        for (long k = 0; k < (int)(MESSAGE_TERMINAL_RENDER_STATE_COUNT); ++k)
        {
            if (!state[k])
                m_renderService->SetRenderState(ids[k], old[k]);
        }

        return 0;
    }
    catch (int errorValue)
    {
        AppendTraceSafe((void *)errorValue);
        AppendTraceSafe((void *)g_traceMessageTerminalRealize);
        throw 0;
    }
    catch (...)
    {
        AppendTraceSafe((void *)g_traceMessageTerminalRealize);
        throw;
    }
}

long MESSAGE_TERMINAL::ProcessMessage(dword iMsg, dword wParam, dword lParam)
{

    try
    {
        switch (iMsg)
        {
            case WM_KEYDOWN:
                if (wParam == VK_ESCAPE)
                    return 0;

                if (wParam == VK_OEM_MINUS)
                    m_visible = (m_visible == 0) ? 1 : 0;

                if (g_keytable && g_keytable->Find(0, wParam) == 0x15)
                {
                    m_keyDown = 1;
                }

                break;

            case WM_KEYUP:
                if (g_keytable && g_keytable->Find(0, wParam) == 0x15)
                {
                    m_keyDown = 0;
                }

                break;
        }
    }
    catch (int errorValue)
    {
        AppendTraceSafe((void *)errorValue);
        AppendTraceSafe((void *)g_traceMessageTerminalProcessMessageArgs);
        throw 0;
    }
    catch (...)
    {
        AppendTraceSafe((void *)g_traceMessageTerminalProcessMessageArgs);
        throw;
    }

    return 0;
}

long MESSAGE_TERMINAL::ProcessMessage(LPBYTE pMData)
{
    try
    {
        if (!pMData)
            return 0;

        MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pMData)->head;

        if (head.type != MSG_ENGINE_SET_DATA)
            return 0;

        if (head.id != 0 && head.id < sizeof(MESSAGE_HEAD) + sizeof(dword))
        {
            return 0;
        }
        MESSAGE_PAYLOAD_STRING *payload = (MESSAGE_PAYLOAD_STRING *)&((MESSAGE_CURSOR *)pMData)->payload.word.firstWord;
        char *text = payload->text;

        if (m_lineCount < MESSAGE_TERMINAL_TEXT_LINE_COUNT)
        {
            CopyTextLine(m_textLines[m_lineCount], text);
            ++m_lineCount;
        }
        else
        {
            for (long i = 0; i < MESSAGE_TERMINAL_TEXT_LINE_COUNT - 1; ++i)
                CopyTextLine(m_textLines[i], m_textLines[i + 1]);

            CopyTextLine(m_textLines[MESSAGE_TERMINAL_TEXT_LINE_COUNT - 1], text);
        }

        m_textHeight = 0;

        for (long i = 0; i < m_lineCount; ++i)
        {
            m_api->MeasureText(m_font, m_textLines[i]);
            m_api->SetCurrentFontPage(m_font);

            long lineHeight = (long)m_api->MeasureCurrentText(m_textLines[i]) + 2;

            if (lineHeight > m_textHeight)
                m_textHeight = lineHeight;
        }
    }
    catch (int errorValue)
    {
        AppendTraceSafe((void *)errorValue);
        AppendTraceSafe((void *)g_traceMessageTerminalProcessMessageData);
        throw 0;
    }
    catch (...)
    {
        AppendTraceSafe((void *)g_traceMessageTerminalProcessMessageData);
        throw;
    }

    return 0;
}

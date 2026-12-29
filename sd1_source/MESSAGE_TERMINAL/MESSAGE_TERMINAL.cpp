// MESSAGE_TERMINAL: the reference links the C++ exception runtime (its Init,
// ProcessMessage and the big handlers are SEH-wrapped and throw/catch), so this
// target builds with /GX (targets.json cflags) while the other modules keep
// /GX-.
#include <windows.h>
#include <d3dtypes.h>
#include "log.h"
#include <string.h>
#include "MESSAGE_TERMINAL.h"
#include "message_cursor.h"

static const char g_traceMessageTerminalInit[] = "MESSAGE_TERMINAL::Init(void * _API)";
static const char g_traceMessageTerminalProcessMessageArgs[] =
    "MESSAGE_TERMINAL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)";
static const char g_traceMessageTerminalProcessMessageData[] = "MESSAGE_TERMINAL::ProcessMessage(LPBYTE pMData)";
static const char g_traceMessageTerminalRealize[] = "MESSAGE_TERMINAL::Realize(DWORD DeltaTime,long viewport_code)";

static void *g_log = 0;
static KEY_TABLE *g_keytable = 0;

// The vapi event entry (slot 0xB8) is cdecl with the interface as its first
// stack argument, the same shape the other WS modules use.

__declspec(dllexport) Entity *CreateEntity(char *name)
{

    return new MESSAGE_TERMINAL;
}

MESSAGE_TERMINAL::~MESSAGE_TERMINAL()
{
    if (m_font >= 0)
        m_api->ReleaseFontPage(m_font);
}

BOOL MESSAGE_TERMINAL::Init(void *_API)
{
    m_api = (VAPI *)_API;

    if (!_API)
        return 0;

    g_log = (void *)((VAPI *)m_api)->GetLog();

    try
    {
        m_event = (VAPI *)((VAPI *)m_api)->GetCoreInterface(-1);

        if (!m_event)
            return 0;

        g_keytable = (KEY_TABLE *)VAPI_SEND_MESSAGE_OF(m_event)(m_event, 0xBD4, 3, 0, 0);

        m_renderService = (SERVICE *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 2);

        if (!m_renderService)
            return 0;

        m_secondaryService = (SOUND_API *)((VAPI *)m_api)->GetService(((VAPI *)m_api)->GetLayerId(), 3);

        if (!m_secondaryService)
            return 0;

        m_flags |= 1;

        m_widgetHandle = (dword)VAPI_SEND_MESSAGE_OF(m_event)(m_event, 0xBC5, 5, m_id, 0);
        m_widgetState = m_widgetHandle;
        m_textHeight = 0;
        m_keyDown = 0;

        long size[2];
        ((VAPI *)m_api)->GetScreenSize(size);

        dword texture = m_renderService->LoadTextureResource((dword) "icons\\message_terminal.tf");

        {
            RECT base;
            memset(&base, 0, sizeof(base));
            base.right = 0x100;
            base.bottom = 0x34;
            base.top = 1;
            RECT uvA = base;
            uvA.bottom = 0x40;
            RECT rc = base;
            rc.bottom = 0x32;
            rc.top = 0;
            OffsetRect(&rc, 5, 5);

            m_mainRect = rc;

            m_panel0.SetupTextured((long)texture, rc, m_renderService, uvA, base);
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
            RECT rc = base;
            rc.bottom = 0x32;
            rc.top = 0;
            OffsetRect(&rc, 0xFD, 5);

            m_extensionRect = rc;

            m_panel1.SetupTextured((long)texture, rc, m_renderService, uvA, base);
        }

        m_font = ((VAPI *)m_api)->LoadFontPage("arial", 0x0A, 2);

        memset(m_textLines, 0, 0x300);

        m_visible = 1;
        m_lineCount = 0;

        ((VAPI *)m_api)->SetWatcher(1, m_id, 0);

        {
            RECT rc = {0, 0, 0x40, 0x32};
            OffsetRect(&rc, 5, 5);
            RECT uvA2 = {0, 0, 0x40, 0x40};
            RECT uvB2 = {0, 0, 0x40, 0x33};

            texture = m_renderService->LoadTextureResource((dword) "icons\\time_a.tf");

            m_panel2.SetupTextured((long)texture, rc, m_renderService, uvA2, uvB2);

            RECT uvA3 = {0, 0, 0x40, 0x40};
            RECT uvB3 = {0, 0, 0x40, 0x34};

            texture = m_renderService->LoadTextureResource((dword) "icons\\uskorenie_frame1.tf");

            m_panel3.SetupTextured((long)texture, rc, m_renderService, uvA3, uvB3);
        }

        return 1;
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_traceMessageTerminalInit);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_traceMessageTerminalInit);
        throw;
    }
}

// Realize: switch the panel textures on, draw the visible panels, and pump the
// three text lines through the frame.
long MESSAGE_TERMINAL::Execute(dword delta)
{
    return 0;
}

long MESSAGE_TERMINAL::Realize(dword DeltaTime, long viewport_code)
{
    float fade;
    long ids[4];
    long flags[4];
    long old[4];
    long state[4];
    long shift;
    RECT rc;
    RECT rc2;
    RECT_F rectF;
    RECT clip;
    long x;
    long j;
    long lineHeight;

    try
    {
        if (m_keyDown)
            return 0;

        ((VAPI *)m_api)->GetSetTimeScale(-1.0f, &fade);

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

        for (int i = 0; i < 4; ++i)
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
            if (m_widgetState)
            {
                MT_WIDGET_STATE *widgetState = (MT_WIDGET_STATE *)m_widgetState;
                dword clipState = widgetState->clipState;

                if ((clipState & 2) && (clipState & 0x40))
                    shift = 1;

                if (clipState & 4)
                    shift = 1;

                if ((clipState & 0x10) && (clipState & 0x40))
                    shift = 1;
            }

            rc = m_mainRect;

            if (shift)
                OffsetRect(&rc, 0x42, 0);

            m_panel0.SetRect(&rc);

            rectF.left = (float)rc.left;
            rectF.right = (float)rc.right;
            rectF.top = (float)rc.top;
            rectF.bottom = (float)rc.bottom;

            if (m_textHeight >= 0xFA)
            {
                rc2 = m_extensionRect;

                if (shift)
                    OffsetRect(&rc2, 0x42, 0);

                m_panel1.SetRect(&rc2);
                rectF.right = (float)rc2.right;

                if (m_textHeight >= 0x172)
                {
                    rc2 = m_extensionRect;
                    OffsetRect(&rc2, 0x78, 0);

                    if (shift)
                        OffsetRect(&rc2, 0x42, 0);

                    m_panel1.SetRect(&rc2);
                    rectF.right = (float)rc2.right;
                }
            }

            float leftPos = rectF.left + 10.0f;
            rectF.top = rectF.top + 3.0f;

            x = (long)leftPos;
            clip.left = x;
            clip.right = (long)rectF.right;
            clip.top = (long)rectF.top;
            clip.bottom = (long)rectF.bottom;

            ((VAPI *)m_api)->SetFontCacheClipRect(&clip);
            ((VAPI *)m_api)->SetCurrentFontPage(m_font);
            ((VAPI *)m_api)->SetFontColor(0xFF, 0xFF, 0xC8);

            for (j = 0; j < 3; ++j)
            {
                ((VAPI *)m_api)->DrawCurrentPageText((dword)x, (long)rectF.top, &m_textLines[j << 8]);

                lineHeight = (long)((VAPI *)m_api)->GetFontHeight();
                rectF.top = (float)lineHeight + rectF.top;
            }
        }

        for (long k = 0; k < 4; ++k)
        {
            if (!state[k])
                m_renderService->SetRenderState(ids[k], old[k]);
        }

        return 0;
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_traceMessageTerminalRealize);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_traceMessageTerminalRealize);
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

                if (g_keytable->Find(0, wParam) == 0x15)
                    m_keyDown = 1;

                break;

            case WM_KEYUP:
                if (g_keytable->Find(0, wParam) == 0x15)
                    m_keyDown = 0;

                break;
        }
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_traceMessageTerminalProcessMessageArgs);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_traceMessageTerminalProcessMessageArgs);
        throw;
    }

    return 0;
}

// Add one line to the terminal and measure the block height.
long MESSAGE_TERMINAL::ProcessMessage(LPBYTE pMData)
{
    try
    {
        if (!pMData)
            return 0;

        MESSAGE_HEAD head = ((MESSAGE_CURSOR *)pMData)->head;

        if (head.type != 0x0E)
            return 0;

        MESSAGE_PAYLOAD_STRING *payload = (MESSAGE_PAYLOAD_STRING *)&((MESSAGE_CURSOR *)pMData)->payload.word.word0;
        char *text = payload->text;

        if (m_lineCount < 3)
        {
            strcpy(&m_textLines[m_lineCount << 8], text);
            ++m_lineCount;
        }
        else
        {
            for (long i = 0; i < 2; ++i)
                strcpy(&m_textLines[i << 8], &m_textLines[(i + 1) << 8]);

            strcpy(&m_textLines[2 << 8], text);
        }

        m_textHeight = 0;

        for (long i = 0; i < m_lineCount; ++i)
        {
            ((VAPI *)m_api)->MeasureText(m_font, &m_textLines[i << 8]);
            ((VAPI *)m_api)->SetCurrentFontPage(m_font);

            long lineHeight = (long)((VAPI *)m_api)->MeasureCurrentText(&m_textLines[i << 8]) + 2;

            if (lineHeight > m_textHeight)
                m_textHeight = lineHeight;
        }
    }
    catch (int e)
    {
        ((LOG *)g_log)->AppendTrace((void *)e);
        ((LOG *)g_log)->AppendTrace((void *)g_traceMessageTerminalProcessMessageData);
        throw 0;
    }
    catch (...)
    {
        ((LOG *)g_log)->AppendTrace((void *)g_traceMessageTerminalProcessMessageData);
        throw;
    }

    return 0;
}

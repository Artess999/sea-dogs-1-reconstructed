// MESSAGE_TERMINAL: the reference links the C++ exception runtime (its Init,
// ProcessMessage and the big handlers are SEH-wrapped and throw/catch), so this
// target builds with /GX (targets.json cflags) while the other modules keep
// /GX-.
#include <windows.h>
#include <string.h>
#include "MESSAGE_TERMINAL.h"

static void * g_log = 0;
static MT_KEYTABLE * g_keytable = 0;

// The vapi event entry (slot 0xB8) is cdecl with the interface as its first
// stack argument, the same shape the other WS modules use.
typedef dword (__cdecl * MT_EVENT)(void * api, dword cmd, dword a, dword b,
                                   dword c);

#define MT_EVENT_OF(iface) (((MT_EVENT *)*(void **)(iface))[0xB8 / 4])

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;

    return new MESSAGE_TERMINAL;
}

MESSAGE_TERMINAL::~MESSAGE_TERMINAL()
{
    if (m_94 >= 0)
        m_api->v89((dword)m_94);
}

dword MESSAGE_TERMINAL::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    try
    {
        g_log = (void *)((MT_API *)m_api)->v12();

        m_88 = ((MT_API *)m_api)->v60(0xFFFFFFFF);

        if (!m_88)
            return 0;

        g_keytable = (MT_KEYTABLE *)MT_EVENT_OF(m_88)(m_88, 0xBD4, 3, 0, 0);

        m_serviceA = ((MT_API *)m_api)->v59(((MT_API *)m_api)->v50(), 2);

        if (!m_serviceA)
            return 0;

        m_serviceB = ((MT_API *)m_api)->v59(((MT_API *)m_api)->v50(), 3);

        if (!m_serviceB)
            return 0;

        m_flags |= 1;

        m_50 = (dword)MT_EVENT_OF(m_88)(m_88, 0xBC5, 5, m_id, 0);
        m_7A0 = m_50;
        m_7A8 = 0;
        m_7A4 = 0;

        long size[2];
        ((MT_API *)m_api)->v29(size);

        dword texture = ((MT_API *)m_serviceA)->v06("icons\\message_terminal.tf");

        RECT rc = {0, 0, 0x100, 0x32};
        OffsetRect(&rc, 5, 5);

        m_rect = rc;

        {
            RECT uvA = {0, 1, 0x100, 0x40};
            RECT uvB = {0, 1, 0x100, 0x34};

            m_panel0.SetupTextured((long)texture, rc, (SERVICE *)m_serviceA, uvA,
                                   uvB);
        }

        texture = ((MT_API *)m_serviceA)->v06("icons\\message_terminal_ext.tf");

        rc.left = 0;
        rc.top = 0;
        rc.right = 0x80;
        rc.bottom = 0x32;
        OffsetRect(&rc, 0xFD, 5);

        m_rect2 = rc;

        {
            RECT uvA = {0, 1, 0x80, 0x40};
            RECT uvB = {0, 1, 0x80, 0x34};

            m_panel1.SetupTextured((long)texture, rc, (SERVICE *)m_serviceA, uvA,
                                   uvB);
        }

        m_94 = (long)((MT_API *)api)->v87("arial", 0x0A, 2);

        memset(m_lines, 0, 0x300);

        m_79C = 1;
        m_798 = 0;

        ((MT_API *)api)->v62(1, m_id, 0);

        rc.left = 0;
        rc.top = 0;
        rc.right = 0x40;
        rc.bottom = 0x32;
        OffsetRect(&rc, 5, 5);

        texture = ((MT_API *)m_serviceA)->v06("icons\\time_a.tf");

        {
            RECT uvA = {0, 0, 0x40, 0x40};
            RECT uvB = {0, 0, 0x40, 0x33};

            m_panel2.SetupTextured((long)texture, rc, (SERVICE *)m_serviceA, uvA,
                                   uvB);
        }

        texture = ((MT_API *)m_serviceA)->v06("icons\\uskorenie_frame1.tf");

        {
            RECT uvA = {0, 0, 0x40, 0x40};
            RECT uvB = {0, 0, 0x40, 0x34};

            m_panel3.SetupTextured((long)texture, rc, (SERVICE *)m_serviceA, uvA,
                                   uvB);
        }

        return 1;
    }
    catch (int e)
    {
        ((MT_LOG *)g_log)->v01((void *)&e);
        ((MT_LOG *)g_log)->v01((void *)">MESSAGE_TERMINAL::Init(void * _API)");
        throw;
    }
    catch (...)
    {
        ((MT_LOG *)g_log)->v01((void *)">MESSAGE_TERMINAL::Init(void * _API)");
        throw;
    }
}

// Realize: switch the panel textures on, draw the visible panels, and pump the
// three text lines through the frame.
dword MESSAGE_TERMINAL::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword MESSAGE_TERMINAL::f4(dword delta, dword code)
{
    (void)delta;
    (void)code;

    try
    {
        if (m_7A4)
            return 0;

        float fade;
        ((MT_API *)m_api)->v33(-1.0f, &fade);

        if (!m_79C)
        {
            if (fade != 0.0)
                return 0;
        }

        long ids[4] = {0x17, 0x1B, 0x12, 0x11};
        long flags[4] = {8, 0, 1, 1};
        long old[4];
        long state[4];

        for (int i = 0; i < 4; ++i)
        {
            state[i] = (long)((MT_API *)m_serviceA)->v28(ids[i], &old[i]);
            ((MT_API *)m_serviceA)->v27(ids[i], flags[i]);
        }

        ((MT_API *)m_serviceA)->v27(0x17, 8);

        long shift = 0;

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

        if (m_79C)
        {
            if (m_7A0)
            {
                MT_WIDGET_STATE * widgetState = (MT_WIDGET_STATE *)m_7A0;
                dword st = widgetState->clipState;

                if ((st & 2) && (st & 0x40))
                    shift = 1;

                if (st & 4)
                    shift = 1;

                if ((st & 0x10) && (st & 0x40))
                    shift = 1;
            }

            RECT rc = m_rect;

            if (shift)
                OffsetRect(&rc, 0x42, 0);

            m_panel0.SetRect(&rc);

            float left = (float)rc.left;
            float right = (float)rc.right;
            float top = (float)rc.top;
            float bottom = (float)rc.bottom;

            if (m_7A8 >= 0xFA)
            {
                RECT rc2 = m_rect2;

                if (shift)
                    OffsetRect(&rc2, 0x42, 0);

                m_panel1.SetRect(&rc2);
                right = (float)rc2.right;

                if (m_7A8 >= 0x172)
                {
                    RECT rc3 = m_rect2;
                    OffsetRect(&rc3, 0x78, 0);

                    if (shift)
                        OffsetRect(&rc3, 0x42, 0);

                    m_panel1.SetRect(&rc3);
                    right = (float)rc3.right;
                }
            }

            top = top + 3.0f;

            RECT clip;
            long x = (long)(left + 10.0f);
            clip.left = x;
            clip.right = (long)right;
            clip.top = (long)top;
            clip.bottom = (long)bottom;

            ((MT_API *)m_api)->v22(&clip);
            ((MT_API *)m_api)->v88(m_94);
            ((MT_API *)m_api)->v90(0xFF, 0xFF, 0xC8);

            for (long j = 0; j < 3; ++j)
            {
                ((MT_API *)m_api)->v94((dword)x, (long)top,
                       &m_lines[j << 8]);

                long lineHeight = (long)((MT_API *)m_api)->v92();
                top = (float)lineHeight + top;
            }
        }

        for (long k = 0; k < 4; ++k)
        {
            if (!state[k])
                ((MT_API *)m_serviceA)->v27(ids[k], old[k]);
        }

        return 0;
    }
    catch (int e)
    {
        ((MT_LOG *)g_log)->v01((void *)&e);
        ((MT_LOG *)g_log)->v01((void *)"MESSAGE_TERMINAL::Realize(DWORD DeltaTime,long viewport_code)");
        throw;
    }
    catch (...)
    {
        ((MT_LOG *)g_log)->v01((void *)"MESSAGE_TERMINAL::Realize(DWORD DeltaTime,long viewport_code)");
        throw;
    }
}

dword MESSAGE_TERMINAL::f5(dword msg, dword wparam, dword lparam)
{
    (void)lparam;

    try
    {
        switch (msg)
        {
        case 0x100:
            if (wparam == 0x1B)
                return 0;

            if (wparam == 0xBD)
                m_79C = (m_79C == 0) ? 1 : 0;

            if (g_keytable->Find(0, wparam) == 0x15)
                m_7A4 = 1;

            break;

        case 0x101:
            if (g_keytable->Find(0, wparam) == 0x15)
                m_7A4 = 0;

            break;
        }
    }
    catch (int e)
    {
        ((MT_LOG *)g_log)->v01((void *)&e);
        ((MT_LOG *)g_log)->v01((void *)"MESSAGE_TERMINAL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }
    catch (...)
    {
        ((MT_LOG *)g_log)->v01((void *)"MESSAGE_TERMINAL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)");
        throw;
    }

    return 0;
}

// Add one line to the terminal and measure the block height.
dword MESSAGE_TERMINAL::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    if (head.type != 0x0E)
        return 0;

    char * text = (char *)&message->argument;

    try
    {
        if (m_798 < 3)
        {
            strcpy(&m_lines[m_798 << 8], text);
            ++m_798;
        }
        else
        {
            for (long i = 0; i < 2; ++i)
                strcpy(&m_lines[i << 8], &m_lines[(i + 1) << 8]);

            strcpy(&m_lines[2 << 8], text);
        }

        m_7A8 = 0;

        for (long i = 0; i < m_798; ++i)
        {
            ((MT_API *)m_api)->v17(m_94, &m_lines[i << 8]);
            ((MT_API *)m_api)->v88(m_94);

            long h = (long)((MT_API *)m_api)->v93(&m_lines[i << 8]) + 2;

            if (h > m_7A8)
                m_7A8 = h;
        }
    }
    catch (int e)
    {
        ((MT_LOG *)g_log)->v01((void *)&e);
        ((MT_LOG *)g_log)->v01((void *)"MESSAGE_TERMINAL::ProcessMessage(LPBYTE pMData)");
        throw;
    }
    catch (...)
    {
        ((MT_LOG *)g_log)->v01((void *)"MESSAGE_TERMINAL::ProcessMessage(LPBYTE pMData)");
        throw;
    }

    return 0;
}

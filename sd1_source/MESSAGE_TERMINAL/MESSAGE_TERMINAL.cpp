// MESSAGE_TERMINAL: the reference links the C++ exception runtime (its Init,
// ProcessMessage and the big handlers are SEH-wrapped and throw/catch), so this
// target builds with /GX (targets.json cflags) while the other modules keep
// /GX-.
#include <windows.h>
#include <string.h>
#include "MESSAGE_TERMINAL.h"

// The face gradient constant: 0.4 / (bottom - left), plus 1.0 for the other end.
static const float MT_GRADIENT = 0.4000000059604645f;

static void * g_log = 0;
static MT_KEYTABLE * g_keytable = 0;

// The vapi event entry (slot 0xB8) is cdecl with the interface as its first
// stack argument, the same shape the other WS modules use.
typedef dword (__cdecl * MT_EVENT)(void * api, dword cmd, dword a, dword b,
                                   dword c);

#define MT_EVENT_OF(iface) (((MT_EVENT *)*(void **)(iface))[0xB8 / 4])

MT_PANEL::MT_PANEL()
{
    m_owner = 0;
    m_handle = 0;
    m_rectA.left = 0;
    m_rectA.top = 0;
    m_rectA.right = 0;
    m_rectA.bottom = 0;
}

MT_PANEL::~MT_PANEL()
{
}

// The engine's key table: one row matches when its first dword is the key and
// one of its two codes is the requested one.
dword MT_KEYTABLE::Find(dword a, dword b)
{
    for (dword i = 0; i < 0x60; ++i)
    {
        if (m_entries[i].m_0 != a)
            continue;

        if (m_entries[i].m_C == b || m_entries[i].m_10 == b)
            return i;
    }

    return (dword)-1;
}

// Draw the panel's two triangles through the owner's service slot 0x30.
void MT_PANEL::Draw()
{
    if (!m_owner)
        return;

    m_owner->v12(&m_face[0], (dword)m_handle);
    m_owner->v12(&m_face[3], (dword)m_handle);
}

// Place the panel on a rectangle and fill in its vertices. Returns 0 when the
// owner or the handle is missing.
dword MT_PANEL::Setup(long handle, RECT rc, SERVICE * owner)
{
    m_owner = owner;

    if (!owner)
        return 0;

    m_handle = handle;

    if (handle < 0)
        return 0;

    m_rectA = rc;

    memset(&m_face[0], 0, sizeof(m_face));

    for (int i = 0; i < 6; ++i)
    {
        m_face[i].color = 0x0FFFFFF;
        m_face[i].back = 0xFF000000;
        m_face[i].v = 0.5f;
        m_face[i].u = 0.99999f;
    }

    float left = (float)m_rectA.left;
    float right = (float)m_rectA.right;
    float top = (float)m_rectA.top;
    float span = (float)(m_rectA.bottom - m_rectA.left);

    m_face[0].x = left;
    m_face[0].y = right;
    m_face[1].x = left;
    m_face[1].y = top;
    m_face[2].x = span;
    m_face[2].y = right;
    m_face[3].x = span;
    m_face[3].y = right;
    m_face[4].x = left;
    m_face[4].y = top;
    m_face[5].x = span;
    m_face[5].y = top;

    float k = MT_GRADIENT / (float)(m_rectA.bottom - m_rectA.left);

    m_face[0].a = k;
    m_face[0].b = k;
    m_face[1].a = k;
    m_face[1].b = k + 1.0f;
    m_face[2].a = k + 1.0f;
    m_face[2].b = k;
    m_face[3].a = k + 1.0f;
    m_face[3].b = k;
    m_face[4].a = k;
    m_face[4].b = k + 1.0f;
    m_face[5].a = k + 1.0f;
    m_face[5].b = k + 1.0f;

    return 1;
}

// Place the panel on a rectangle with two texture sub-rectangles and recompute
// the gradient ends.
dword MT_PANEL::SetupTextured(long texture, RECT rcA, SERVICE * owner,
                              RECT rcB, RECT rcC)
{
    if (!Setup(texture, rcA, owner))
        return 0;

    m_rectB = rcB;
    m_rectC = rcC;

    float k = MT_GRADIENT / (float)(m_rectA.bottom - m_rectA.left);
    float u1 = (float)m_rectC.left / (float)m_rectB.right;
    float u2 = (float)m_rectC.right / (float)m_rectB.right;
    float v1 = (float)m_rectC.top / (float)m_rectB.bottom;
    float v2 = (float)m_rectC.bottom / (float)m_rectB.bottom;

    m_face[0].a = k + u1;
    m_face[0].b = k + v1;
    m_face[1].a = k + u1;
    m_face[1].b = k + v2;
    m_face[2].a = k + u2;
    m_face[2].b = k + v1;
    m_face[3].a = k + u2;
    m_face[3].b = k + v1;
    m_face[4].b = k + v2;
    m_face[5].a = k + u2;
    m_face[5].b = k + v2;

    return 1;
}

// Move the panel to a rectangle and redraw it.
void MT_PANEL::SetRect(RECT * rc)
{
    m_rectA = *rc;

    m_face[0].x = (float)m_rectA.left;
    m_face[0].y = (float)m_rectA.right;
    m_face[1].x = (float)m_rectA.left;
    m_face[1].y = (float)m_rectA.top;
    m_face[2].x = (float)m_rectA.bottom;
    m_face[2].y = (float)m_rectA.top;
    m_face[3].x = (float)m_rectA.bottom;
    m_face[3].y = (float)m_rectA.top;
    m_face[4].x = (float)m_rectA.left;
    m_face[4].y = (float)m_rectA.top;
    m_face[5].x = (float)m_rectA.bottom;
    m_face[5].y = (float)m_rectA.top;

    Draw();
}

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
    MT_API * a = (MT_API *)api;

    m_api = (VAPI *)api;

    if (!api)
        return 0;

    try
    {
        g_log = (void *)a->v12();

        m_88 = a->v60(0xFFFFFFFF);

        if (!m_88)
            return 0;

        g_keytable = (MT_KEYTABLE *)MT_EVENT_OF(m_88)(m_88, 0xBD4, 3, 0, 0);

        m_serviceA = a->v59(a->v50(), 2);

        if (!m_serviceA)
            return 0;

        m_serviceB = a->v59(a->v50(), 3);

        if (!m_serviceB)
            return 0;

        m_flags |= 1;

        m_50 = (dword)MT_EVENT_OF(m_88)(m_88, 0xBC5, 5, m_id, 0);
        m_7A0 = m_50;

        long size[2];
        a->v29(size);

        dword texture = ((MT_API *)m_serviceA)->v06("icons\\message_terminal.tf");

        RECT rc = {0, 0, 0x100, 0x32};
        OffsetRect(&rc, 5, 5);

        RECT rcB = {0, 1, 0x100, 0x34};
        RECT rcC = {0, 1, 0x100, 0x40};

        m_rect = rc;

        m_panel0.SetupTextured((long)texture, rc, (SERVICE *)m_serviceA, rcB, rcC);

        texture = ((MT_API *)m_serviceA)->v06("icons\\message_terminal_ext.tf");

        RECT rc1 = {0, 0, 0x80, 0x32};
        OffsetRect(&rc1, 0xFD, 5);

        m_rect2 = rc1;

        m_panel1.SetupTextured((long)texture, rc1, (SERVICE *)m_serviceA, rcB, rcC);

        m_94 = (long)((MT_API *)api)->v87(2, 0x0A, "arial");

        memset(m_lines, 0, 0x300);

        m_79C = 1;
        m_798 = 0;

        ((MT_API *)api)->v62(1, m_id, 0);

        RECT rc2 = {0, 0, 0x40, 0x32};
        OffsetRect(&rc2, 5, 5);

        texture = ((MT_API *)m_serviceA)->v06("icons\\time_a.tf");

        m_panel2.SetupTextured((long)texture, rc2, (SERVICE *)m_serviceA, rcB, rcC);

        texture = ((MT_API *)m_serviceA)->v06("icons\\uskorenie_frame1.tf");

        m_panel3.SetupTextured((long)texture, rc2, (SERVICE *)m_serviceA, rcB, rcC);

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
dword MESSAGE_TERMINAL::f4(dword delta, dword code)
{
    (void)delta;
    (void)code;

    MT_API * a = (MT_API *)m_api;

    try
    {
        if (m_7A4)
            return 0;

        float fade;
        a->v33(-1.0f, &fade);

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
                dword st = *(dword *)((char *)m_7A0 + 0x94);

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
            float top = (float)rc.top;
            float bottom = (float)rc.bottom;

            if (m_7A8 >= 0xFA)
            {
                RECT rc2 = m_rect2;

                if (shift)
                    OffsetRect(&rc2, 0x42, 0);

                m_panel1.SetRect(&rc2);

                if (m_7A8 >= 0x172)
                {
                    RECT rc3 = m_rect2;
                    OffsetRect(&rc3, 0x78, 0);

                    if (shift)
                        OffsetRect(&rc3, 0x42, 0);

                    m_panel1.SetRect(&rc3);
                }
            }

            RECT clip;
            clip.left = (long)(left + 10.0f);
            clip.top = (long)(top + 3.0f);
            clip.right = (long)bottom;
            clip.bottom = (long)(bottom + 3.0f);

            a->v22(&clip);
            a->v88(m_94);
            a->v90(0xFF, 0xFF, 0xC8);

            for (long j = 0; j < 3; ++j)
            {
                a->v94((dword)(long)(top + 3.0f), (long)clip.left,
                       &m_lines[j << 8]);

                top = (float)(long)a->v92() + top;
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
        if (msg == 0x100)
        {
            if (wparam == 0x1B)
                return 0;

            if (wparam == 0xBD)
                m_79C = (m_79C == 0) ? 1 : 0;

            if (g_keytable->Find(0, wparam) == 0x15)
                m_7A4 = 1;
        }
        else if (msg == 0x101)
        {
            if (g_keytable->Find(0, wparam) == 0x15)
                m_7A4 = 0;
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

    char * text = (char *)message + 0x14;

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

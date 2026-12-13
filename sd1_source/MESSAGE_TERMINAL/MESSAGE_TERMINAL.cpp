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
    float bottom = (float)m_rectA.bottom;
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

    (void)bottom;

    return 1;
}

// Place the panel on a rectangle with two texture sub-rectangles (the source
// rect and the target rect) and recompute the gradient ends.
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
    (void)api;
    return 0;
}

dword MESSAGE_TERMINAL::f4(dword delta, dword code)
{
    (void)delta;
    (void)code;
    return 0;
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
    catch (...)
    {
        throw;
    }

    return 0;
}

dword MESSAGE_TERMINAL::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

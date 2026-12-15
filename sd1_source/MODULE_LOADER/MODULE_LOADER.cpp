#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "MODULE_LOADER.h"

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format ("ffl", "ll", "s", ...); it is reached through the
// interface's own table, not as a thiscall member.
typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);

#define API_EVENT_OF(iface) (((API_EVENT *)*(void **)(iface))[0xB8 / 4])

// Set by Init, consumed by the first Realize: the world may only be populated
// after the engine has finished creating the module. Lives at 0x10007800.
static dword g_pending = 0;

// The original translation unit carries a text/number helper that nothing in
// the image calls. /OPT:REF discards its body, but the undefined symbols it
// carries still pull their CRT members: the whole printf float-conversion
// cluster (__cfltcvt_init, __cftoe/f/g, __fltout, __fptostr, ___strgtold12,
// __ld12cvt, _$I10_OUTPUT, the FPU control word package) and the ctype tables
// (__isctype/_tolower -> __setmbcp). The reference .text is 0x4372 bytes and
// .rdata 0x856 because of it; without it ours is 0x2a6e / 0x7c6. The same
// closure shape is what notes/player.md records for the empty PLAYER module.
float MODULE_LOADER_TextValue(char * text)
{
    char scratch[64];
    double value = atof(text);

    strncpy(scratch, _ecvt(value, 6, 0, 0), 6);

    for (int i = 0; scratch[i]; ++i)
        scratch[i] = (char)tolower(scratch[i]);

    if (isalpha(scratch[0]))
        scratch[0] = 'a';

    return (float)value;
}

// The world's view descriptor (slot 0x110): a mode dword, then an integer
// rectangle at +0x30. The reference frame is 0x6C: the eight-byte screen size
// at +0x04 and this 0x64-byte object at +0x0C.
struct LOADER_VIEW
{
    dword mode;         // +0x00
    dword pad0;         // +0x04
    dword handle;       // +0x08 camera_follow
    dword flag;         // +0x0C
    float scale;        // +0x10
    dword pad1[7];      // +0x14 .. +0x2F
    long  left;         // +0x30
    long  top;          // +0x34
    long  right;        // +0x38
    long  bottom;       // +0x3C
    dword pad2[9];      // +0x40 .. +0x63
};

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new MODULE_LOADER;
}

dword MODULE_LOADER::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_world = (VAPI *)m_api->v60((void *)(m_8C = (dword)m_api->v51(0)));

    if (!m_world)
        return 0;

    long size[2];
    m_world->v29(size);

    LOADER_VIEW view;
    view.mode = 1;
    memset(&view.left, 0, 0x10);
    view.right = size[0];
    view.bottom = size[1];
    m_world->v68(&view);

    m_api->v30(4);

    g_pending = 1;
    return 1;
}

dword MODULE_LOADER::Realize(dword delta)
{
    (void)delta;

    if (g_pending)
    {
        m_world->v35("coordinator", 0, 0);
        m_world->v35("sky", 0, 0);
        m_world->v35("shelf", 0, 0);
        m_world->v35("sea", 0x40, 0);

        dword sun = m_world->v35("sun", 0, 0);
        Entity * entity = (Entity *)m_world->v40(sun);

        if (entity)
            entity->f4(1, 0);

        entity = (Entity *)m_world->v40(m_world->v42("coordinator", 0));

        if (entity)
            entity->Realize(1);

        (API_EVENT_OF(m_world))(m_world, 0x0E, sun, 0, "ffl", 0, 0x40160000, 0, 0, -1);

        LOADER_VIEW * camera = (LOADER_VIEW *)m_world->v75(0);

        if (camera)
            camera->handle = m_world->v35("camera_follow", 0x200, 0);

        entity = (Entity *)m_world->v40(m_world->v42("camera_follow", 0));

        long rect[2];
        m_api->v78(rect);

        if (entity)
        {
            dword id = (((rect[1] + 1) & 0xFFFF) << 16) ^ ((rect[0] + 1) & 0xFFFF);
            entity->f5(0x200, 0, id);
        }

        g_pending = 0;
    }

    return 0;
}

dword MODULE_LOADER::f5(dword a, dword b, dword c)
{
    (void)a;
    (void)b;
    (void)c;
    return 0;
}

dword MODULE_LOADER::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword MODULE_LOADER::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 0;
}

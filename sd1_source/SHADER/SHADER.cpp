#include <windows.h>
#include <string.h>
#include "SHADER.h"

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format; it is reached through the interface's own table.
typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);

#define API_EVENT_OF(iface) (((API_EVENT *)*(void ***)(iface))[0xB8 / 4])

// Slot 0xA8 is reached as a one-argument thiscall here (this module's copy of
// the interface has no second parameter, unlike MODULE_LOADER's), so the call
// is made through a declaration that matches it: 42 slots, then the finder.
// The class is only used through a cast of the live interface object, so none
// of its slots are ever emitted.
class VAPI_NAME_FIND
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual dword Find(char * name);    // slot 42, 0xA8
};

// The five faces of the full-screen veil, then the copied interface descriptor
// and the fill texture. g_face[4] is a copy of the first face, made in Init.
static SHADER_FACE g_face[5];       // 0x100077d0
static dword g_gap[2];              // 0x10007870
static char g_interface[0xE4];      // 0x10007878
static dword g_texture;             // 0x1000795c

dword SHADER::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_render = (SERVICE *)m_api->v59(m_api->v50(2));
    m_material = (SERVICE *)m_api->v59(m_api->v50(3));

    if (!m_render)
        return 0;

    long size[2];
    m_0C = 1;
    m_api->v29(size);

    g_face[0].color = 0xFFFFFF;
    g_face[1].color = 0xFFFFFF;
    g_face[2].color = 0xFFFFFF;
    g_face[3].color = 0xFFFFFF;

    g_face[0].back = 0xFF000000;
    g_face[1].back = 0xFF000000;
    g_face[2].back = 0xFF000000;
    g_face[3].back = 0xFF000000;

    g_face[1].x = (float)size[0];
    g_face[2].x = (float)size[0];
    g_face[2].y = (float)size[1];
    g_face[3].y = (float)size[1];

    g_face[0].x = 0.0f;
    g_face[0].y = 0.0f;
    g_face[0].u = 0.0f;
    g_face[0].v = 0.5f;
    g_face[0].a = 0.0f;
    g_face[0].b = 0.0f;

    g_face[1].y = 0.0f;
    g_face[1].u = 0.0f;
    g_face[1].v = 0.5f;
    g_face[1].a = 0.0f;
    g_face[1].b = 0.0f;

    g_face[2].u = 0.0f;
    g_face[2].v = 0.5f;
    g_face[2].a = 0.0f;
    g_face[2].b = 0.0f;

    g_face[3].x = 0.0f;
    g_face[3].u = 0.0f;
    g_face[3].v = 0.5f;
    g_face[3].a = 0.0f;
    g_face[3].b = 0.0f;

    g_face[4] = g_face[0];

    m_ratio = 1.0f;
    m_base = 1.0f;
    m_alpha = 1.0f;
    m_base2 = 1.0f;

    g_texture = m_render->v06("toolbar\\white-zapolnenie.tf");

    memcpy(g_interface, m_api->v31(), sizeof(g_interface));

    for (long shader = (long)((VAPI_NAME_FIND *)m_api)->Find("shader");
         shader > 0;
         shader = (long)m_api->v43())
    {
        if ((dword)shader != m_04)
            (API_EVENT_OF(m_api))(m_api, 12, 0, shader, 0);
    }

    return 1;
}

dword SHADER::Realize(dword delta)
{
    (void)delta;
    return 1;
}

// One step of the veil above the scene: the current value is turned into a grey
// level, written into every face's colour, the alpha is pushed to the material
// and the same texture is drawn over the two halves of the screen. When the
// fade has run its course the engine gets event 12 and the veil stops drawing.
dword SHADER::f4(dword a, dword b)
{
    (void)b;

    if (m_current < m_end)
    {
        m_render->v27(15, 0);
        m_render->v27(0x1B, 1);
        m_render->v27(0x13, 1);
        m_render->v27(0x14, 3);

        long current = (long)m_current;
        float span = (float)m_end;

        float ratio = (float)current * m_scale / span + m_base;

        dword level = (dword)(long)(ratio * 255.0f);

        m_ratio = ratio;
        level = level | (level << 8) | (level << 16);

        dword * color = &g_face[0].color;

        while ((long)color < (long)&g_face[5].color)
        {
            *color = level;
            color += 8;
        }

        long next = current + (long)a;

        m_current = next;

        if (m_flag)
        {
            m_alpha = (float)next * m_scale2 / span + m_base2;

            if (m_alpha < 0.0f)
                m_alpha = 0.0f;
            if (m_alpha > 1.0)
                m_alpha = 1.0f;

            m_material->v09(m_alpha);
        }

        m_render->v12(g_face, g_texture);
        m_render->v12(&g_face[2], g_texture);
        m_render->v27(0x1B, 0);
        return 0;
    }

    if (m_flag)
        m_material->v09(1.0f);

    (API_EVENT_OF(m_api))(m_api, 12, 0, m_04, 0);
    return 0;
}

// Type 0x4046 seeks the fade to the value in the first word; type 0x0D starts a
// fade: target sign picks the direction, the second word is the "apply alpha"
// flag and the third the frame count.
dword SHADER::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return (dword)-1;

    dword * arg = &message->reserved;
    MESSAGE_HEAD msg = message->head;

    if (msg.type == 0x4046)
    {
        m_current = (long)arg[0];
        return 1;
    }

    if (msg.type != 0x0D)
        return 1;

    m_base = m_ratio;
    m_base2 = m_alpha;
    m_target = arg[0];
    m_current = 0;
    m_flag = arg[1];
    m_end = (long)arg[2];

    if ((long)m_target > 0)
    {
        m_base = 0.0f;
        m_base2 = 0.0f;

        if (m_flag)
            m_material->v09(0.0f);

        m_scale = 1.0f - m_base;
        m_scale2 = 1.0f - m_base2;
    }

    if ((long)m_target < 0)
    {
        m_base = 1.0f;
        m_base2 = 1.0f;

        if (m_flag)
            m_material->v09(1.0f);

        m_scale = -m_base;
        m_scale2 = -m_base2;
    }

    return 1;
}

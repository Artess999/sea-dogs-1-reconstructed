// Probe: which source shape makes VC6 keep the message payload pointer in
// esi (lea esi,[ecx+0x10]) instead of edx? WS_PROGRESS::ProcessMessage needs
// that: the reference keeps the payload in esi and its whole body follows
// (no ebp save in 0x0D, pushes esi/edi after the NULL check).
// Build: pm.ps1. The variants are the same body with a different declaration
// and initialisation of the `msg` head copy and the `arg` payload pointer.
#include <windows.h>
#include <string.h>
#include "d_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

typedef dword(__cdecl *API_EVENT)(void *api, dword cmd, dword target, dword id, char *fmt, ...);
#define API_EVENT_OF(iface) (((API_EVENT *)*(void **)(iface))[0xB8 / 4])

struct LAYOUT
{
    dword m_id;
    dword m_unused08;
    dword m_visible;
    char m_pad[0x74];
    VAPI *m_api;
    SERVICE *m_service;
    dword unk_8C;
    char m_text[0x100];
    dword m_child;
    dword m_color;
    long m_direction;
    float m_value;
    dword unk_1A0;
    dword m_ready;
    dword m_flags;
    long m_width;
    long m_height;
    dword m_texture;
    RECT_F m_rect;
    RECT_F m_fillRect;
    dword unk_1D8;
    dword unk_1DC;
    dword unk_1E0;
    long m_owner;
    dword unk_1E8;
    dword unk_1EC;
    dword m_user;

    void SetText();
};

#define PM_BODY(DECL, ASSIGN, SWITCH_EXPR)                                                                             \
    char text[0x100];                                                                                                  \
    DECL if (!message) return 0xFFFFFFFF;                                                                             \
    ASSIGN                                                                                                             \
    switch (SWITCH_EXPR)                                                                                               \
    {                                                                                                                  \
        case 0x386:                                                                                                    \
            m_flags = *arg;                                                                                            \
            (API_EVENT_OF(m_api))(m_api, 0x385, m_child, m_id, "l", m_flags);                                          \
            SetText();                                                                                                 \
            return 0;                                                                                                  \
        case 0x0E:                                                                                                     \
            m_color = arg[0];                                                                                          \
            m_direction = arg[1];                                                                                      \
            return 0;                                                                                                  \
        case 0x0D:                                                                                                     \
            strcpy(m_text, (char *)&arg[2]);                                                                           \
            m_value = *(float *)&arg[0];                                                                               \
            return 0;                                                                                                  \
        case 0x387:                                                                                                    \
            m_fillRect = *(RECT_F *)&arg[1];                                                                           \
            m_rect = *(RECT_F *)&arg[1];                                                                               \
            m_rect.left = m_rect.left * (float)m_width;                                                                \
            m_rect.right = m_rect.right * (float)m_width;                                                              \
            m_rect.top = m_rect.top * (float)m_height;                                                                 \
            m_rect.bottom = m_rect.bottom * (float)m_height;                                                           \
            SetText();                                                                                                 \
            m_rect.Floor();                                                                                            \
            m_ready = 1;                                                                                               \
            return 0;                                                                                                  \
        case 0x38A:                                                                                                    \
            m_owner = arg[0];                                                                                          \
            m_user = arg[1];                                                                                           \
            return 0;                                                                                                  \
        case 0x389:                                                                                                    \
            (API_EVENT_OF(m_api))(m_api, 0x388, m_child, m_id, "s", arg[0], (char *)&arg[1]);                          \
            return 0;                                                                                                  \
        case 0x388:                                                                                                    \
        {                                                                                                              \
            long len = (long)*arg++;                                                                                   \
            if (len >= 0x104)                                                                                          \
                len = 0x103;                                                                                           \
            memset(text, 0, 0x104);                                                                                    \
            memcpy(text, arg, len);                                                                                    \
            (API_EVENT_OF(m_api))(m_api, 0x388, m_child, m_id, "s", strlen(text) + 1, text);                           \
            m_flags |= 4;                                                                                              \
            return 0;                                                                                                  \
        }                                                                                                              \
    }                                                                                                                  \
    return 0

#define PM_VARIANT(NAME)                                                                                               \
    class NAME : public LAYOUT                                                                                         \
    {                                                                                                                  \
    public:                                                                                                            \
        dword ProcessMessage(MESSAGE *message);                                                                        \
    };

PM_VARIANT(V1)
PM_VARIANT(V2)
PM_VARIANT(V3)
PM_VARIANT(V4)
PM_VARIANT(V5)
PM_VARIANT(V6)
PM_VARIANT(V7)
PM_VARIANT(V8)

PM_VARIANT(V9)
PM_VARIANT(V10)
PM_VARIANT(V11)
PM_VARIANT(V12)
PM_VARIANT(V13)

// V11: payload pointer used after a call (cross-call liveness test).
dword V11::ProcessMessage(MESSAGE *message)
{
    char text[0x100];
    MESSAGE_HEAD msg = message->head;
    dword *arg = &message->reserved;

    if (!message)
        return 0xFFFFFFFF;

    switch ((long)msg.type)
    {
        case 0x386:
            (API_EVENT_OF(m_api))(m_api, 0x385, m_child, m_id, "l", 0);
            m_flags = *arg;
            return 0;
        case 0x0E:
            m_color = arg[0];
            m_direction = arg[1];
            return 0;
        case 0x0D:
            strcpy(m_text, (char *)&arg[2]);
            m_value = *(float *)&arg[0];
            return 0;
        case 0x387:
            m_fillRect = *(RECT_F *)&arg[1];
            m_rect = *(RECT_F *)&arg[1];
            SetText();
            m_rect.Floor();
            m_ready = 1;
            return 0;
        case 0x38A:
            m_owner = arg[0];
            m_user = arg[1];
            return 0;
        case 0x389:
            (API_EVENT_OF(m_api))(m_api, 0x388, m_child, m_id, "s", arg[0], (char *)&arg[1]);
            return 0;
        case 0x388:
            memset(text, 0, 0x104);
            memcpy(text, arg, (long)*arg++);
            (API_EVENT_OF(m_api))(m_api, 0x388, m_child, m_id, "s", strlen(text) + 1, text);
            m_flags |= 4;
            return 0;
    }
    return 0;
}

// V12: 0x388 first in source order.
dword V12::ProcessMessage(MESSAGE *message)
{
    char text[0x100];
    MESSAGE_HEAD msg = message->head;
    dword *arg = &message->reserved;

    if (!message)
        return 0xFFFFFFFF;

    switch ((long)msg.type)
    {
        case 0x388:
        {
            long len = (long)*arg++;
            if (len >= 0x104)
                len = 0x103;
            memset(text, 0, 0x104);
            memcpy(text, arg, len);
            (API_EVENT_OF(m_api))(m_api, 0x388, m_child, m_id, "s", strlen(text) + 1, text);
            m_flags |= 4;
            return 0;
        }
        case 0x386:
            m_flags = *arg;
            (API_EVENT_OF(m_api))(m_api, 0x385, m_child, m_id, "l", m_flags);
            SetText();
            return 0;
        case 0x0E:
            m_color = arg[0];
            m_direction = arg[1];
            return 0;
        case 0x0D:
            strcpy(m_text, (char *)&arg[2]);
            m_value = *(float *)&arg[0];
            return 0;
        case 0x387:
            m_fillRect = *(RECT_F *)&arg[1];
            m_rect = *(RECT_F *)&arg[1];
            SetText();
            m_rect.Floor();
            m_ready = 1;
            return 0;
        case 0x38A:
            m_owner = arg[0];
            m_user = arg[1];
            return 0;
        case 0x389:
            (API_EVENT_OF(m_api))(m_api, 0x388, m_child, m_id, "s", arg[0], (char *)&arg[1]);
            return 0;
    }
    return 0;
}

// V9: explicit head field assignments instead of a struct copy.
dword V9::ProcessMessage(MESSAGE *message)
{
    PM_BODY(MESSAGE_HEAD msg; msg.id = message->head.id; msg.type = message->head.type;
            msg.source = message->head.source; msg.command = message->head.command; dword *arg = &message->reserved;
            , (void)0;, (long)msg.type);
}

// V10: same, payload pointer first.
dword V10::ProcessMessage(MESSAGE *message)
{
    PM_BODY(dword *arg = &message->reserved; MESSAGE_HEAD msg; msg.id = message->head.id; msg.type = message->head.type;
            msg.source = message->head.source; msg.command = message->head.command;, (void)0;, (long)msg.type);
}

// V13: head copy through a pointer local (keeps that pointer live at the lea).
dword V13::ProcessMessage(MESSAGE *message)
{
    PM_BODY(MESSAGE_HEAD *p = &message->head; MESSAGE_HEAD msg = *p; dword *arg = &message->reserved;, (void)0;
            , (long)msg.type);
}

// V1: head copy first, payload from message->reserved (the module's shape).
dword V1::ProcessMessage(MESSAGE *message)
{
    PM_BODY(MESSAGE_HEAD msg = message->head; dword *arg = &message->reserved;, (void)0;, (long)msg.type);
}

// V2: payload first, then the head copy.
dword V2::ProcessMessage(MESSAGE *message)
{
    PM_BODY(dword *arg = &message->reserved; MESSAGE_HEAD msg = message->head;, (void)0;, (long)msg.type);
}

// V3: payload as message + 1.
dword V3::ProcessMessage(MESSAGE *message)
{
    PM_BODY(MESSAGE_HEAD msg = message->head; dword *arg = (dword *)(message + 1);, (void)0;, (long)msg.type);
}

// V4: payload as long *.
dword V4::ProcessMessage(MESSAGE *message)
{
    PM_BODY(MESSAGE_HEAD msg = message->head; long *arg = (long *)&message->reserved;, (void)0;, (long)msg.type);
}

// V5: declared before the check, assigned after it.
dword V5::ProcessMessage(MESSAGE *message)
{
    PM_BODY(MESSAGE_HEAD msg; dword * arg;, msg = message->head; arg = &message->reserved;, (long)msg.type);
}

// V6: through a local message alias.
dword V6::ProcessMessage(MESSAGE *message)
{
    PM_BODY(MESSAGE *m = message; MESSAGE_HEAD msg = m->head; dword *arg = &m->reserved;, (void)0;, (long)msg.type);
}

// V7: switch on a separate signed local.
dword V7::ProcessMessage(MESSAGE *message)
{
    PM_BODY(MESSAGE_HEAD msg = message->head; dword *arg = &message->reserved; long type = (long)msg.type;, (void)0;
            , type);
}

// V8: as V1 but the switch keeps msg.type (unsigned cast form).
dword V8::ProcessMessage(MESSAGE *message)
{
    PM_BODY(MESSAGE_HEAD msg = message->head; dword *arg = &message->reserved;, (void)0;, (long)msg.type);
}

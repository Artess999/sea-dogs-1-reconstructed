#include <windows.h>
#include <math.h>
#include <string.h>
#include "coordinator.h"

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format; it is reached through the interface's own table.
typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);

#define API_EVENT_OF(iface) (((API_EVENT *)*(void **)(iface))[0xB8 / 4])

// The nine encoded cheat strings (each byte is XORed with a position-dependent
// key at comparison time).  They live in .rdata as const character arrays; the
// pointer table lives in .data.
static const char g_cheat0[] = "\170\350\021\263\310\140\233\033\247\240\103\346\014\217\163";
static const char g_cheat1[] = "\166\215\013\326\300\141\233\037\250\307\136\355\105";
static const char g_cheat2[] = "\167\201\015\263\255\142\351\035\244\240\124\357\010\231\041\113\241";
static const char g_cheat3[] = "\171\211\011\263\255\150\362\004\254\200";
static const char g_cheat4[] = "\145\215\023\263\335\153\351\006\351";
static const char g_cheat5[] = "\177\207\010\326\304\004\375\036\260\311\131\351\105";
static const char g_cheat6[] = "\174\211\024\263\255\167\370\000\254\305\131\216\026\224\074\136\362\070";
static const char g_cheat7[] = "\164\220\017\243\255\151\365\027\351";
static const char g_cheat8[] = "\165\215\021\263\312\004\377\023\260\200";

static char * g_cheats[] =
{
    (char *)g_cheat0,
    (char *)g_cheat1,
    (char *)g_cheat2,
    (char *)g_cheat3,
    (char *)g_cheat4,
    (char *)g_cheat5,
    (char *)g_cheat6,
    (char *)g_cheat7,
    (char *)g_cheat8,
    0
};

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new COORDINATOR;
}

COORDINATOR::COORDINATOR()
{
    m_32C = 0;
    m_328 = 0;
    m_330 = -1;

    memset(m_ints, 0, sizeof(m_ints));
    memset(m_floats, 0, sizeof(m_floats));
    memset(m_vecs, 0, sizeof(m_vecs));

    m_floats[0] = 1.0f;
    m_floats[5] = 9.8f;

    m_texbuf = new byte[0x10000];
    m_314 = -1;
    m_318 = -1;
    m_31C = -1;
    m_320 = -1;
    m_324 = -1;
}

dword COORDINATOR::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)api)->v50(2));
    if (!m_service)
        return 0;

    m_0C = 1;
    m_dirty = 0;
    m_314 = m_service->v38();
    m_api->v62(1, m_04, 0);
    return 1;
}

dword COORDINATOR::Execute(dword delta)
{
    (void)delta;
    return 1;
}

dword COORDINATOR::Realize(dword delta)
{
    (void)delta;

    if (m_328)
    {
        if (m_32C <= 0)
        {
            m_32C = 0;
            m_328 = 0;
            m_330 = -1;
        }
        else
        {
            m_32C--;
        }
    }

    if (m_dirty)
    {
        COORDINATOR_STATE * state = (COORDINATOR_STATE *)m_service->v29();
        byte * buffer = m_texbuf;
        double v = 255.0;
        double k;

        state->m_00 = 0;
        state->m_04 = buffer;
        state->m_08 = 256.0f;
        state->m_1C = m_ints[2];

        k = pow(2.71828, -m_floats[3] * 0.00390625);

        for (long i = 0; i < 0x10000; i++)
        {
            v *= k;
            long c = 255 - (long)v;

            if (c > (long)m_ints[0])
                c = (long)m_ints[0];

            buffer[i] = (byte)(255 - c);
        }

        state->m_0C = m_floats[2];
        state->m_10 = m_vecs[2];
        m_service->v30();

        if (m_314 >= 0)
        {
            COORDINATOR_NODE * node =
                (COORDINATOR_NODE *)m_service->v40(m_314);
            COORDINATOR_VEC3 pos;

            node->m_kind = 1;
            node->m_34 = 0;
            pos.x = m_vecs[1].x * 300.0f;
            pos.y = m_vecs[1].y * 300.0f;
            pos.z = m_vecs[1].z * 300.0f;
            node->pos = pos;
            node->m_30 = m_floats[4];
            node->colour = m_vecs[0];
        }

        m_dirty = 0;
    }

    return 1;
}

dword COORDINATOR::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;

    if (head.type == 0xBD2)
    {
        UpdateWeather();

        if (m_320 != -1)
            (API_EVENT_OF(m_api))(m_api, 0x0E, m_320, 0, 0);
    }

    return 0;
}

dword COORDINATOR::f5(dword msg, dword wparam, dword lparam)
{
    (void)lparam;

    if (msg == 0x100)
    {
        if (wparam == 0x5A)
        {
            if (GetAsyncKeyState(0x11) < 0)
            {
                m_328 = 0;
                m_330 = -1;
                m_32C = 1000;
            }
            return 0;
        }

        if (m_32C > 0)
        {
            if (GetAsyncKeyState(0x11) < 0)
            {
                m_328 = 0;
                m_330 = -1;
                m_32C = 0;
                return 0;
            }

            char * p = m_328;

            if (!p)
            {
                m_330 = 0;
                m_334 = 1;

                while (1)
                {
                    char * s = g_cheats[m_330];

                    m_328 = s;
                    if (!s || *s == (char)(wparam ^ 0x31))
                        break;

                    m_330++;
                }

                if (m_328 != 0)
                {
                    m_328++;
                    return 0;
                }

                m_330 = -1;
                m_32C = 0;
                return 0;
            }

            if (*p == (char)(wparam ^ (char)(0x31 - 0x69 * (char)m_334)))
            {
                m_328 = p + 1;
                m_334++;
                m_32C = 1000;
            }

            if ((*m_328 ^ (char)(0x31 - 0x69 * (char)m_334)) == 0)
            {
                SetInt(0x0D, GetInt(0x0D) ^ (1 << m_330));
                m_328 = 0;
                m_330 = -1;
                m_32C = 0;
                return 0;
            }
        }
        else
        {
            m_328 = 0;
        }
    }

    return 0;
}

dword COORDINATOR::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 0;
}

dword COORDINATOR::GetValue(dword type, int index, dword * out)
{
    if (index < 0 || index >= 0x20 || out == 0)
        return 0;

    switch (type)
    {
    case 0:
        *out = m_ints[index];
        return 1;
    case 1:
        *out = *(dword *)&m_floats[index];
        return 1;
    case 2:
        memcpy(out, &m_ints[index], 12);
        return 1;
    }

    return 0;
}

dword COORDINATOR::SetValue(dword type, int index, dword * in)
{
    if (index < 0 || index >= 0x20 || in == 0)
        return 0;

    switch (type)
    {
    case 0:
        m_ints[index] = *in;
        return 1;
    case 1:
        *(dword *)&m_floats[index] = *in;
        return 1;
    case 2:
        memcpy(&m_ints[index], in, 12);
        return 1;
    }

    return 0;
}

float COORDINATOR::GetFloat(int index)
{
    if (index < 0 || index >= 0x20)
        return 0.0f;
    return m_floats[index];
}

dword COORDINATOR::SetFloat(int index, float value)
{
    if (index < 0 || index >= 0x20)
        return 0;

    m_floats[index] = value;

    if (index == 2 || index == 3 || index == 4)
        m_dirty = 1;

    return 1;
}

dword COORDINATOR::GetInt(int index)
{
    if (index < 0 || index >= 0x20)
        return 0;
    return m_ints[index];
}

dword COORDINATOR::SetInt(int index, dword value)
{
    if (index < 0 || index >= 0x20)
        return 0;

    m_ints[index] = value;

    if (index == 2 || index == 0)
        m_dirty = 1;

    if (index == 11)
        UpdateWeather();

    return 1;
}

dword COORDINATOR::GetVec3(int index, COORDINATOR_VEC3 * out)
{
    if (index < 0 || index >= 0x20)
        return 0;

    *out = m_vecs[index];
    return 1;
}

dword COORDINATOR::SetVec3(int index, const COORDINATOR_VEC3 * in)
{
    if (index < 0 || index >= 0x20)
        return 0;

    m_vecs[index] = *in;

    if (index == 0 || index == 1 || index == 2)
        m_dirty = 1;

    return 1;
}

dword * COORDINATOR::GetData()
{
    return m_ints;
}

void COORDINATOR::UpdateWeather()
{
    if (m_ints[11] & 1)
    {
        if (m_318 == -1)
            m_318 = m_api->v35("rain", 0x40, 0);
    }
    else
    {
        if (m_318 != -1)
            m_api->v37(m_318);
        m_318 = -1;
    }

    if (m_ints[11] & 2)
    {
        if (m_31C == -1)
            m_31C = m_api->v35("l_flare", 0x200, 0);
    }
    else
    {
        if (m_31C != -1)
            m_api->v37(m_31C);
        m_31C = -1;
    }

    if (m_ints[11] & 4)
    {
        if (m_320 == -1)
            m_320 = m_api->v35("tornado", 0x2D, 0);
    }
    else
    {
        if (m_320 != -1)
            m_api->v37(m_320);
        m_320 = -1;
    }

    if (m_ints[11] & 8)
    {
        if (m_324 == -1)
            m_324 = m_api->v35("lightning", 0x3F, 0);
    }
    else
    {
        if (m_324 != -1)
            m_api->v37(m_324);
        m_324 = -1;
    }
}

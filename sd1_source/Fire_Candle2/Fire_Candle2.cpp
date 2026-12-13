#include <windows.h>
#include <string.h>
#include <stdlib.h>
#include "Fire_Candle2.h"

FIRE_CANDLE2_BASE::FIRE_CANDLE2_BASE()
{
    memset(m_84, 0, 0x40);
    memset(m_104, 0, 0x0C);
    memset(&m_pos, 0, 0x18);
    m_18 = 1;
    m_handle = -1;
}

dword FIRE_CANDLE2_BASE::Init(void * api)
{
    (void)api;
    m_flags = 0x10;
    return 1;
}

dword FIRE_CANDLE2_BASE::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword FIRE_CANDLE2_BASE::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

dword FIRE_CANDLE2_BASE::Set6(dword a, dword b, dword c, dword d, dword e, dword f)
{
    float * values = (float *)&m_pos;

    *(dword *)&values[0] = a;
    *(dword *)&values[1] = b;
    *(dword *)&values[2] = c;
    *(dword *)&values[3] = d;
    *(dword *)&values[4] = e;
    *(dword *)&values[5] = f;
    return 1;
}

dword FIRE_CANDLE2_BASE::SetValue(dword index, float value)
{
    ((float *)&m_pos)[index] = value;
    return 1;
}

dword FIRE_CANDLE2_BASE::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

__declspec(dllexport) Entity * CreateEntity()
{
    return new FIRE_CANDLE2;
}

dword FIRE_CANDLE2::Init(void * api)
{
    m_660 = 0;
    m_664 = 0;

    m_api = (VAPI *)api;
    m_service = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(2));

    m_flags = 0x13;
    m_tex[0] = m_service->v06("fire3.tf");
    m_tex[1] = m_service->v06("fire4.tf");

    if (m_tex[0] < 0 || m_tex[1] < 0)
        return 0;

    memset(m_state, 0, 0x100);
    memset(m_handles, -1, 0x100);
    return 1;
}

FIRE_CANDLE2::~FIRE_CANDLE2()
{
    long i;

    for (i = 0; i < 64; ++i)
    {
        if (m_handles[i] >= 0)
            m_service->v39(m_handles[i]);
    }
}

dword FIRE_CANDLE2::ProcessMessage(MESSAGE * message)
{
    dword * values;
    FIRE_CANDLE2_POS offset;
    long id;
    long frames;
    long i;

    if (!message)
        return -1;

    MESSAGE_HEAD head = message->head;

    if (head.type == 0x0E)
    {
        values = (dword *)&message->reserved;

        m_pos.x = *(float *)values++;
        m_pos.y = *(float *)values++;
        m_pos.z = *(float *)values;

        id = message->argument;   /* +0x1C, the node the frames are read from */

        frames = m_service->v20(id);

        for (i = 0; i < frames; ++i)
        {
            float a;
            float b;
            FIRE_CANDLE2_FRAME * frame;

            frame = (FIRE_CANDLE2_FRAME *)m_service->v21(&a, &b, id, i);

            if (strncmp(frame->name, "LS", 2) == 0)
            {
                if (m_664 < 64)
                {
                    FIRE_CANDLE2_OBJ * obj;
                    FIRE_CANDLE2_POS scale;

                    offset.x = frame->pos.x + m_pos.x;
                    offset.y = frame->pos.y + m_pos.y + 0.01f;
                    offset.z = frame->pos.z + m_pos.z;
                    m_points[m_664] = offset;

                    m_state[m_664].flag = rand() % 2;
                    m_state[m_664].frame = rand() % 16;
                    m_state[m_664].gen = rand() % 16;
                    m_state[m_664].timer = rand() % 100;

                    m_handles[m_664] = m_service->v38();

                    if (m_handles[m_664] >= 0)
                    {
                        obj = (FIRE_CANDLE2_OBJ *)m_service->v40(m_handles[m_664]);

                        scale.x = 0.6f;
                        scale.y = 0.36f;
                        scale.z = 0.6f;

                        obj->a = 0.3f;
                        obj->b = 2.0f;
                        obj->pos = frame->pos;
                        obj->scale = scale;
                    }

                    ++m_664;
                }
            }
        }

        if (m_664 > 0)
            m_660 = 1;
    }
    return 1;
}
dword FIRE_CANDLE2::Realize(dword delta)
{
    byte step;
    long i;

    if (!m_660)
        return 0;

    step = (byte)delta;

    for (i = 0; i < (long)m_664; ++i)
    {
        m_state[i].timer += step;

        if (m_state[i].timer >= 100)
        {
            ++m_state[i].frame;
            m_state[i].timer = 0;

            if (m_state[i].frame >= 16)
            {
                m_state[i].frame = 0;
                ++m_state[i].gen;

                if (m_state[i].gen >= 16)
                {
                    m_state[i].gen = 0;
                    m_state[i].flag = (m_state[i].flag == 0);
                }
            }
        }
    }
    return 1;
}

dword FIRE_CANDLE2::f4(dword a, dword b)
{
    long i;

    (void)a;
    (void)b;

    if (!m_660)
        return 0;

    if (!m_points)
        return 0;

    m_service->v27(0x0F, 0);
    m_service->v27(0x1B, 1);
    m_service->v27(0x13, 0x0A);
    m_service->v27(0x14, 2);
    m_service->v27(0x0E, 0);

    for (i = 0; i < (long)m_664; ++i)
    {
        m_service->v11(m_points[i].x, m_points[i].y, m_points[i].z, 0.15f,
                       m_tex[m_state[i].flag], 1.0f, 4, 4, m_state[i].frame);
    }

    m_service->v27(0x0E, 1);
    m_service->v27(0x1B, 0);
    return 1;
}


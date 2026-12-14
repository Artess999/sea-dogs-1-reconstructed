#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "BLOOD.h"

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new BLOOD;
}

BLOOD::BLOOD()
{
    m_items = 0;
    m_count = 0;
}

dword BLOOD::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_service = (SERVICE *)((VAPI *)m_api)->v59(((VAPI *)m_api)->v50(2));

    if (!m_service)
        return 0;

    m_flags = 1;
    return 1;
}

BLOOD::~BLOOD()
{
    if (m_items)
    {
        for (dword i = 0; i < m_count; ++i)
        {
            if (m_items[i])
            {
                delete m_items[i];
                m_items[i] = 0;
            }
        }
        operator delete(m_items);
    }
}

dword BLOOD::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword BLOOD::f4(dword delta, dword b)
{
    (void)b;

    for (dword i = 0; i < m_count; ++i)
        m_items[i]->Update(m_service, delta);

    return 0;
}

dword BLOOD::ProcessMessage(MESSAGE * message)
{
    if (message->head.type != 0x1000)
        return 1;

    dword count = m_count;
    dword index;

    for (index = 0; index < count; ++index)
    {
        if (m_items[index]->m_04)
        {
            Spawn(index, message->head.command);
            return 1;
        }
    }

    m_items = (BLOOD_ITEM **)realloc(m_items, 4 * count + 4);
    BLOOD_ITEM * item = new BLOOD_ITEM;
    m_items[m_count] = item;
    Spawn(m_count++, message->head.command);
    return 1;
}

dword BLOOD::Spawn(dword index, dword target)
{
    dword result;
    float * scale;
    float unused;
    float matrix[16];
    BLOOD_FRAME * frame;
    BLOOD_NODE * node;
    long id;
    long count;
    long i;

    result = m_api->v40(target);
    if (result)
    {
        node = (BLOOD_NODE *)result;
        id = (long)node->m_texture;

        if (id >= 0)
        {
            scale = 0;
            unused = 0.0f;
            result = m_service->v20(id);

            if ((long)result > 0)
            {
                count = (long)result;
                i = 0;

                for (;;)
                {
                    frame = (BLOOD_FRAME *)m_service->v21((float *)&scale, &unused, id, i);
                    if (frame)
                    {
                        if (_strcmpi(frame->name, "sab2") == 0)
                        {
                            // Sequential term evaluation matches the
                            // reference's x87 operand and add order.
                            float acc;
                            float term;
                            term = frame->matrix[3];
                            term = term * node->matrix[12];
                            acc = term;
                            term = frame->matrix[0];
                            term = term * node->matrix[0];
                            acc = acc + term;
                            term = frame->matrix[2];
                            term = term * node->matrix[8];
                            acc = acc + term;
                            term = node->matrix[4];
                            term = term * frame->matrix[1];
                            acc = acc + term;
                            matrix[0] = acc;
                            term = node->matrix[9];
                            term = term * frame->matrix[2];
                            acc = term;
                            term = node->matrix[13];
                            term = term * frame->matrix[3];
                            acc = acc + term;
                            term = frame->matrix[1];
                            term = term * node->matrix[5];
                            acc = acc + term;
                            term = frame->matrix[0];
                            term = term * node->matrix[1];
                            acc = acc + term;
                            matrix[1] = acc;
                            term = frame->matrix[3];
                            term = term * node->matrix[14];
                            acc = term;
                            term = node->matrix[10];
                            term = term * frame->matrix[2];
                            acc = acc + term;
                            term = frame->matrix[0];
                            term = term * node->matrix[2];
                            acc = acc + term;
                            term = node->matrix[6];
                            term = term * frame->matrix[1];
                            acc = acc + term;
                            matrix[2] = acc;
                            matrix[3] = 0.0f;
                            term = frame->matrix[6];
                            term = term * node->matrix[8];
                            acc = term;
                            term = frame->matrix[5];
                            term = term * node->matrix[4];
                            acc = acc + term;
                            term = frame->matrix[4];
                            term = term * node->matrix[0];
                            acc = acc + term;
                            term = node->matrix[12];
                            term = term * frame->matrix[7];
                            acc = acc + term;
                            matrix[4] = acc;
                            term = frame->matrix[5];
                            term = term * node->matrix[5];
                            acc = term;
                            term = node->matrix[13];
                            term = term * frame->matrix[7];
                            acc = acc + term;
                            term = node->matrix[9];
                            term = term * frame->matrix[6];
                            acc = acc + term;
                            term = frame->matrix[4];
                            term = term * node->matrix[1];
                            acc = acc + term;
                            matrix[5] = acc;
                            term = node->matrix[6];
                            term = term * frame->matrix[5];
                            acc = term;
                            term = frame->matrix[4];
                            term = term * node->matrix[2];
                            acc = acc + term;
                            term = node->matrix[14];
                            term = term * frame->matrix[7];
                            acc = acc + term;
                            term = node->matrix[10];
                            term = term * frame->matrix[6];
                            acc = acc + term;
                            matrix[6] = acc;
                            matrix[7] = 0.0f;
                            term = frame->matrix[9];
                            term = term * node->matrix[4];
                            acc = term;
                            term = frame->matrix[11];
                            term = term * node->matrix[12];
                            acc = acc + term;
                            term = node->matrix[0];
                            term = term * frame->matrix[8];
                            acc = acc + term;
                            term = frame->matrix[10];
                            term = term * node->matrix[8];
                            acc = acc + term;
                            matrix[8] = acc;
                            term = node->matrix[13];
                            term = term * frame->matrix[11];
                            acc = term;
                            term = node->matrix[9];
                            term = term * frame->matrix[10];
                            acc = acc + term;
                            term = frame->matrix[9];
                            term = term * node->matrix[5];
                            acc = acc + term;
                            term = node->matrix[1];
                            term = term * frame->matrix[8];
                            acc = acc + term;
                            matrix[9] = acc;
                            term = frame->matrix[11];
                            term = term * node->matrix[14];
                            acc = term;
                            term = frame->matrix[10];
                            term = term * node->matrix[10];
                            acc = acc + term;
                            term = frame->matrix[9];
                            term = term * node->matrix[6];
                            acc = acc + term;
                            term = frame->matrix[8];
                            term = term * node->matrix[2];
                            acc = acc + term;
                            matrix[10] = acc;
                            matrix[11] = 0.0f;
                            term = frame->matrix[13];
                            term = term * node->matrix[4];
                            acc = term;
                            term = node->matrix[0];
                            term = term * frame->matrix[12];
                            acc = acc + term;
                            term = frame->matrix[14];
                            term = term * node->matrix[8];
                            acc = acc + term;
                            acc = acc + node->matrix[12];
                            matrix[12] = acc;
                            term = frame->matrix[13];
                            term = term * node->matrix[5];
                            acc = term;
                            term = frame->matrix[14];
                            term = term * node->matrix[9];
                            acc = acc + term;
                            term = node->matrix[1];
                            term = term * frame->matrix[12];
                            acc = acc + term;
                            acc = acc + node->matrix[13];
                            matrix[13] = acc;
                            term = frame->matrix[14];
                            term = term * node->matrix[10];
                            acc = term;
                            term = frame->matrix[13];
                            term = term * node->matrix[6];
                            acc = acc + term;
                            term = frame->matrix[12];
                            term = term * node->matrix[2];
                            acc = acc + term;
                            acc = acc + node->matrix[14];
                            matrix[14] = acc;
                            matrix[15] = 1.0f;

                            m_items[index]->Spawn(matrix, scale, frame);
                        }
                    }

                    result = (dword)count;
                    if (++i >= count)
                        break;
                }
            }
        }
    }

    return result;
}

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ZOMBI.h"

ZOMBI::ZOMBI()
{
}

ZOMBI::~ZOMBI()
{
}

dword ZOMBI::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service2 = (ZOMBI_SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service2)
        return 0;

    m_service3 = (ZOMBI_SERVICE *)m_api->v59(m_api->v50(), 3);
    if (!m_service3)
        return 0;

    m_flags = 19;
    m_40 = 4;
    m_api->v29(&m_22D8C);
    m_api->v62(1, m_id, 2);

    m_22CE8 = 0;
    m_23808 = 0;
    m_2246C = 0;
    m_23800 = 0;
    m_22470 = 0;
    m_frame = m_actions[0].start_action;
    m_actionEnd = m_actions[0].end_action;
    m_22458 = 0;
    m_22464 = 1;
    m_22CF0 = 0;
    m_22CF4 = 0;
    m_22CF8 = 0;
    m_22CFC = 0;
    m_22D00 = 0;
    m_22D04 = 0;
    m_22D08 = 0;
    m_22D0C = 0;
    m_22D10 = 0;
    m_22D44 = 0;
    m_22D14 = 0;
    m_22CE4 = 0;
    m_22D74 = 0;
    m_23D00 = 0;
    m_23CFC = 0;
    m_23894 = 0;
    m_23890 = 0;

    for (int i = 0; i < 17; ++i)
        m_ring[i] = 1;

    m_currentIndex = 0;
    m_224BC = (dword)-1;
    m_22D54 = 0;
    m_22CEC = 0;
    m_22D68 = 0;
    m_22D6E = 0;
    m_22D6F = 0;
    m_22D6D = 1;
    m_22D70 = 0;
    m_22D71 = 0;
    m_22D72 = 0;
    m_22D73 = 0;
    m_22E40 = 0;
    m_22D6C = 0;
    m_22E44 = 1;
    m_22E20 = 0;
    m_22D80 = 0;
    m_22E3C = 0;
    m_22E48 = 0;
    m_22E58 = (dword)-2;
    m_22E5C = (dword)-2;
    m_23800 = 1;
    m_23804 = 0;
    m_23814 = 0;
    m_23818 = 0;
    m_2381C = 0;
    m_23864 = 0;
    m_23868 = 0;
    m_2386C = 0;
    m_23880 = 0;
    m_2388C = 0;
    m_23CF8 = 0;
    m_23D04 = 1;
    return 1;
}

union ZOMBI_PAYLOAD_CURSOR
{
    dword *words;
    float *floats;
    char *bytes;
};

dword ZOMBI::ProcessMessage(MESSAGE *message)
{
    if (!message)
        return 0;

    ZOMBI_PAYLOAD_CURSOR cur;
    cur.words = &message->reserved;
    MESSAGE_HEAD head = message->head;

    switch (head.type)
    {
        case 0x2398:
        {
            int id = (int)m_api->v42("zombi", 0);
            while (id >= 0)
            {
                if (id != (int)m_id)
                {
                    ZOMBI_ENTITY_OBJ *obj = (ZOMBI_ENTITY_OBJ *)m_api->v40(id);
                    if (CalcDistance(m_value[0], m_value[2], obj->x, obj->z) < 1.7f)
                        m_api->v46(0x2396, id, 0, 0);
                }
                id = (int)m_api->v43();
            }
            return 1;
        }

        case 0x238C:
        {
            if (m_23890 == 0x0B)
                return 1;
            m_23824 = cur.words[0];
            if (m_23824 != m_api->v42("man", 0))
            {
                if (m_2381C)
                {
                    if (m_23824 != m_api->v42("man", 0))
                        m_api->v46(0x2396, m_23824, 0, "l", 0);
                }
            }
            m_23814 = 1;
            m_2381C = 1;
            m_23820 = m_23824;
            m_2380C = (float)(sin(m_model->angle) * 0.5) + m_model->x;
            m_23810 = (float)(cos(m_model->angle) * 0.5) + m_model->z;
            return 1;
        }

        case 0x7E9:
        {
            m_23D04 = (dword)(rand() % 5 - 5);
            dword len = cur.words[0];
            cur.words += 1;
            memcpy(m_buf_22E60, cur.bytes, len);
            cur.bytes += len;

            sprintf(m_path_23828, "RESOURCE\\WORLDS\\%s", m_buf_22E60);
            LoadActions(m_path_23828);

            len = cur.words[0];
            cur.words += 1;
            memcpy(m_name_23898, cur.bytes, len);
            cur.bytes += len;
            strcpy(m_snd_238E8, m_name_23898);
            LoadSounds(m_snd_238E8);

            int pos = (int)strlen(m_path_23828) + 1;
            do
                --pos;
            while (pos >= 0 && m_path_23828[pos] != '\\');
            char *fname = &m_path_23828[pos + 1];

            m_23878 = (dword)-1;
            if (!_strcmpi(fname, "devka1.idf") || !_strcmpi(fname, "devka2.idf") || !_strcmpi(fname, "devka3.idf"))
                m_23878 = 1;
            if (!_strcmpi(fname, "citizen1.idf") || !_strcmpi(fname, "citizen2.idf") || !_strcmpi(fname, "citizen3.idf")
                || !_strcmpi(fname, "citizen4.idf") || !_strcmpi(fname, "doc.idf"))
                m_23878 = 0;
            if (!_strcmpi(fname, "chicken.idf"))
                m_23878 = 3;

            m_modelId = m_api->v35("model", 2, 0);
            m_model = (ZOMBI_ENTITY_OBJ *)m_api->v40(m_modelId);
            if (m_model)
            {
                m_api->v08(m_model->m_16);
                m_22460 = m_api->v06(1, m_buf_22E60);
                m_model->m_16 = m_22460;
                m_model->m_flags = 0x813;
                m_model->m_134 = (float)m_service2->v19(m_model->m_16, m_model->m_11C, m_model->m_110);
                m_model->m_128[0] = 0.0f;
                m_model->m_128[1] = 0.0f;
                m_model->m_128[2] = 0.0f;
                m_model->x = 0.0f;
                m_model->y = 0.0f;
                m_model->z = 4.0f;
            }

            if (!_strcmpi(m_buf_22E60 + strlen(m_buf_22E60) - 7, "_fk.cff"))
            {
                dword id = m_api->v35("fakel2", 2, 0);
                if ((int)id >= 0)
                    m_api->v46(0x0E, id, (dword)-1, "l", m_modelId);
            }

            dword count = (dword)m_service2->v20(m_model->m_16);
            m_sab1Count = 0;
            m_sab2Count = 0;
            for (int n = 0; n < (int)count; ++n)
            {
                ZOMBI_SEGMENT *seg = (ZOMBI_SEGMENT *)m_service2->v21(&m_2248C, &m_22490, m_model->m_16, (dword)n);
                memcpy(m_buf_22E60, seg->m_name, 4);
                m_22E1C = (dword)seg;
                m_buf_22E60[4] = 0;
                if (strcmp(m_buf_22E60, "sab1") == 0)
                    m_sab1[m_sab1Count++] = seg;
                if (strcmp(m_buf_22E60, "sab2") == 0)
                    m_sab2[m_sab2Count++] = (ZOMBI_SEGMENT *)m_22E1C;
            }

            m_22D40 = m_22460;
            m_service2->v23(m_22460, 0.0f);

            m_22D24 = cur.words[0];
            cur.words += 1;
            m_22D48 = cur.words[0];
            cur.words += 1;
            m_model->x = m_22D48f;
            m_22D48 = cur.words[0];
            cur.words += 1;
            m_model->y = m_22D48f;
            m_22D48 = cur.words[0];
            cur.words += 1;
            m_model->z = m_22D48f;
            m_22D48 = cur.words[0];
            cur.words += 1;
            m_model->angle = m_22D48f;
            m_value[4] = m_model->angle;
            m_22D84 = cur.words[0];
            m_7C = cur.words[0];
            cur.words += 1;
            m_23890 = cur.words[0];
            cur.words += 1;

            m_value[0] = m_model->x;
            m_value[1] = m_model->y;
            m_value[2] = m_model->z;

            m_22D6F = 0;
            do
            {
                m_points[(signed char)m_22D6F].x = m_value[0];
                m_points[(signed char)m_22D6F].z = m_value[2];
                ++m_22D6F;
            } while ((signed char)m_22D6F < 15);

            m_service2->v23(m_22460, 1.0f);
            SetRingActions(1, -1, -1, -1);

            m_22D6F = 1;
            m_22E20 = 1;
            m_frame = 0.0f;
            m_actionEnd = 0;

            m_api->v46(0x0E, m_api->v35("shadow", 4, 0), m_id, "ll", m_modelId, m_22D24);
            m_22458 = 0;
            return 1;
        }

        case 0x0BD2:
            m_model->x = m_158;
            m_model->z = m_15C;
            m_23808 = m_164;
            m_model->angle = m_160;
            return 1;

        case 0x2381:
        {
            ZOMBI_VALUE v1;
            ZOMBI_VALUE v2;
            v1.w = message->reserved;
            v2.w = message->argument;
            AddTrajectoryPoint(v1.f, v2.f);
            return 1;
        }

        case 0x2396:
            m_23880 = 1;
            return 1;

        case 0x2397:
            if (m_23890 == 0x0B)
                return 1;
            if (m_22D84 == 0)
            {
                m_23818 = 1;
                m_2381C = 0;
            }
            m_2381C = 0;
            m_23880 = 1;
            return 1;

        case 3:
            return 1;

        default:
            return 1;
    }
}

dword ZOMBI::f5(dword msg, dword wParam, dword lParam)
{
    (void)msg;
    (void)wParam;
    (void)lParam;
    return 1;
}

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "MAN.h"

MAN::MAN()
{
}

dword MAN::Execute(dword delta)
{
    (void)delta;
    return 1;
}

dword MAN::Init(void *api)
{
    m_api = (VAPI *)api;
    if (!api)
        return 0;

    m_service2 = (MAN_SERVICE *)m_api->v59(m_api->v50(), 2);
    if (!m_service2)
        return 0;

    m_service3 = (MAN_SERVICE *)m_api->v59(m_api->v50(), 3);
    if (!m_service3)
        return 0;

    m_extra = (VAPI *)m_api->v60(-1);
    if (!m_extra)
        return 0;

    m_controls = (MAN_CONTROLS *)m_extra->v46(3028, 5, 0, 0);

    m_gameInfo = (MAN_GAME_INFO *)m_api->v31();
    if (!m_gameInfo)
        return 0;

    m_flags = 27;
    m_40 = 4;
    m_api->v29(&m_22CC4);
    m_api->v62(1, m_id, 2);

    m_22E50 = 30;
    m_22C74 = 0;
    m_22C18 = 0;
    m_22434 = 0;
    m_2247C = 0;
    m_22430 = 0;
    m_22480 = 0;
    m_actionId = (dword)m_actions[0].start_action;
    m_actionEnd = (dword)m_actions[0].end_action;
    m_22464 = 0;
    m_22470 = 1;
    m_22C1C = 0;
    m_22C20 = 0;
    m_22C24 = 0;
    m_22C28 = 0;
    m_22C2C = 0;
    m_22C30 = 0;
    m_22C34 = 0;
    m_22C38 = 0;
    m_22C3C = 0;
    m_22C40 = 0;
    m_22C74 = 0;
    m_22C44 = 0;
    m_22C14 = 0;
    m_22CB8 = 0;
    m_2332C = 0;
    m_22F00 = 0;
    m_22EFC = 0;
    m_22E90 = 0.0f;
    m_22E54 = 0.0f;
    m_22E58 = 0.0f;
    m_22CBC = 0;
    m_22CA4 = 0;
    m_22E4C = 0;
    m_23330 = 0;
    m_22C80 = m_api->v42("toolbarB", 0);

    for (int i = 0; i < 17; ++i)
        m_ring[i] = 1;

    m_22C9D = 1;
    m_currentIndex = 0;
    m_224DC = (dword)-1;
    m_22C84 = 0;
    m_22C1C = 0;
    m_22C98 = 0;
    m_22C9E = 0;
    m_22C9F = 0;
    m_22CA0 = 0;
    m_22CA1 = 0;
    m_22CA2 = 0;
    m_22CA3 = 0;
    m_22D84 = 0;
    m_22C9C = 0;
    m_22D88 = 0;
    m_22D64 = 0;
    m_22CB0 = 0;
    m_22D80 = 0;
    m_22D8C = 0;
    m_22D9C = (dword)-2;
    m_22DA0 = (dword)-2;
    m_22464 = 0;
    m_22E94 = 0;
    m_22E98 = 0;
    m_22ED0 = 0;
    m_22ED4 = 0;
    m_22EE0 = 0;
    m_22EE4 = 0;
    m_22F04 = 0;
    return 1;
}

dword MAN::ProcessMessage(MESSAGE *message)
{
    if (!message)
        return 0;

    MAN_PAYLOAD_CURSOR cur = {&message->reserved};
    MESSAGE_HEAD head = message->head;
    int type = (int)head.type;

    switch (type)
    {
        case 3:
            return 1;
        case 23:
            m_model->angle = m_model->angle + 3.1415927f;
            return 1;
        case 1919:
            m_22C74 = cur.words[0];
            return 1;
        case 2025:
        {
            dword len = cur.words[0];
            cur.words += 1;
            m_22EE4 = 0;
            memcpy(m_buf_22DF4, cur.bytes, len);
            cur.bytes += len;

            sprintf(m_path_22E9C, "RESOURCE\\WORLDS\\%s", m_buf_22DF4);
            m_path_22E9C[strlen(m_path_22E9C) - 4] = 0;
            strcat(m_path_22E9C, ".idf");
            LoadActions(m_path_22E9C);

            len = cur.words[0];
            cur.words += 1;
            memcpy(m_buf_22F1C, cur.bytes, len);
            cur.bytes += len;
            strcpy(m_buf_22DA4, m_buf_22F1C);
            LoadSnd(m_buf_22DA4);

            m_modelId = m_api->v35("model", 2, 0);
            m_model = (MAN_ENTITY_OBJ *)m_api->v40(m_modelId);
            if (m_model)
            {
                m_api->v08(m_model->m_handle);
                m_2246C = m_api->v06(1, m_buf_22DF4);
                m_model->m_handle = m_2246C;
                m_model->m_flags |= 0x802;
                m_model->m_134 = (float)m_service2->v19(m_model->m_handle, m_model->m_11C, m_model->m_110);
                m_model->m_128[0] = 0.0f;
                m_model->m_128[1] = 0.0f;
                m_model->m_128[2] = 0.0f;
                m_model->x = 0.0f;
                m_model->y = 0.0f;
                m_model->z = 4.0f;
            }

            if (_strcmpi(m_buf_22DF4 + strlen(m_buf_22DF4) - 7, "_fk.cff") == 0)
            {
                m_22EE4 = 1;
                dword id = m_api->v35("fakel2", 5, 0);
                if ((int)id >= 0)
                    m_api->v46(0x0E, id, (dword)-1, "l", m_modelId);
            }

            dword count = (dword)m_service2->v20(m_model->m_handle);
            m_sab1Count = 0;
            m_sab2Count = 0;
            if ((int)count > 0)
            {
                for (int n = 0; n < (int)count; ++n)
                {
                    MAN_SEGMENT *seg = (MAN_SEGMENT *)m_service2->v21(&m_2249C, &m_224A0, m_model->m_handle, (dword)n);
                    memcpy(m_buf_22DF4, seg->m_name, 4);
                    m_buf_22DF4[4] = 0;
                    m_22D60 = seg;
                    if (strcmp(m_buf_22DF4, "sab1") == 0)
                        m_sab1[m_sab1Count++] = seg;
                    if (strcmp(m_buf_22DF4, "sab2") == 0)
                        m_sab2[m_sab2Count++] = m_22D60;
                }
            }

            m_22C70 = m_2246C;
            m_service2->v23(m_2246C, 0.0f);

            m_22C54 = cur.words[0];
            cur.words += 1;
            m_22C78.w = cur.words[0];
            cur.words += 1;
            m_model->x = m_22C78.f;
            m_22C78.w = cur.words[0];
            cur.words += 1;
            m_model->y = m_22C78.f;
            m_22C78.w = cur.words[0];
            cur.words += 1;
            m_model->z = m_22C78.f;
            m_22C78.w = cur.words[0];
            cur.words += 1;
            dword p5 = cur.words[0];
            m_22CB4 = p5;
            m_7C = p5;
            m_model->angle = m_22C78.f;
            m_value[4] = m_22C78.f;
            m_value[0] = m_model->x;
            m_value[2] = m_model->z;
            m_value[1] = m_model->y;

            m_service2->v23(m_2246C, 1.0f);

            m_ring[(m_currentIndex + 1) % 15] = 27;
            m_actionId = 0;
            m_actionEnd = 0;
            m_22D64 = 1;

            int repeat = 30;
            do
            {
                m_api->v46(5435, m_api->v42("cam_city", 0), 0, "ff", m_model->x, m_model->z);
            } while (--repeat);

            m_api->v46(0x0E, m_api->v35("shadow", 4, 0), m_id, "ll", m_modelId, m_22C54);

            return 1;
        }
        case 3026:
            m_model->x = m_158;
            m_model->z = m_15C;
            m_model->angle = m_160;
            return 1;
        case 9100:
            m_22E90 = 0.0f;
            m_22E94 = 1;
            m_22C20 = 0;
            m_22C24 = 0;
            m_22E4C = 0;
            return 1;
        case 9111:
            m_22E90 = 0.0f;
            m_22E94 = 0;
            return 1;
        case 9191:
            m_22CB8 = 0;
            m_22C9F = 0;
            return 1;
        case 9211:
            m_22EEC = cur.words[0];
            m_22EF0 = 0.0f;
            m_22EE8 = m_model->angle;
            m_22E94 = 1;
            m_22E98 = 1;
            return 1;
        default:
            return 1;
    }
}

dword MAN::f5(dword msg, dword wParam, dword lParam)
{
    float fade;
    m_api->v33(-1.0f, &fade);
    if (fade == 0.0)
        return 0;

    switch (msg)
    {
        case 0x100:
        {
            int idx = m_controls->Find(1, (int)wParam);
            idx -= 24;
            if ((unsigned int)idx > 15)
                return 1;
            switch (idx)
            {
                case 0:
                    m_22F04 = 0;
                    if (!m_22E94)
                        m_22C9F = 1;
                    m_22E4C = 1;
                    return 1;
                case 1:
                    m_22F04 = 0;
                    if (!m_22E94)
                    {
                        m_22CA1 = 1;
                        m_22F00 = 1;
                    }
                    return 1;
                case 2:
                    m_22EFC = 0;
                    m_22CB8 = 1;
                    return 1;
                case 3:
                    m_api->v46(0x0B80, m_api->v42("land_sector", 0), 0, 0, 0);
                    return 1;
                case 14:
                    m_model->angle -= 0.062831856f;
                    m_22F04 = 0;
                    m_22ED4 = 0;
                    m_22ED0 = 1;
                    return 1;
                case 15:
                    m_model->angle += 0.062831856f;
                    m_22F04 = 0;
                    m_22ED0 = 0;
                    m_22ED4 = 1;
                    return 1;
                default:
                    return 1;
            }
        }
        case 0x101:
        {
            int idx = m_controls->Find(1, (int)wParam);
            idx -= 24;
            switch (idx)
            {
                case 0:
                    m_22C9F = 0;
                    m_22E4C = 0;
                    return 1;
                case 1:
                    m_22CA1 = 0;
                    m_22F00 = 0;
                    return 1;
                case 2:
                    m_22EFC = 0;
                    m_22CB8 = 0;
                    return 1;
                default:
                    return 1;
            }
        }
        case 0x200:
        {
            if (!m_22E94)
            {
                int x = (int)(lParam & 0xFFFF);
                int y = (int)(lParam >> 16);
                m_224B8 = (float)x;
                m_224C4 = (float)y;

                int point[2];
                m_api->v78(point);
                m_224BC = (float)point[0];
                m_224C8 = (float)point[1];
                m_224B4 = (m_224B8 - m_224BC) * 0.0015f;
                m_224C0 = (m_224C4 - m_224C8) * 0.0015f;

                if (m_gameInfo->m_flagsA8 & 1)
                    m_224B4 = -m_224B4;
                if (m_gameInfo->m_flagsA8 & 2)
                    m_224C0 = -m_224C0;

                m_23330 = m_224B4;
                m_model->angle += m_224B4;
            }

            m_22ED0 = 0;
            m_22ED4 = 0;
            if (m_224B4 != 0.0f && m_224C0 != 0.0f)
                m_22F04 = 0;
            if (m_224B4 > 0.1f)
                m_22ED0 = 1;
            if (m_224B4 < -0.1f)
            {
                m_22ED4 = 1;
                return 1;
            }
            return 1;
        }
        default:
            return 1;
    }
}

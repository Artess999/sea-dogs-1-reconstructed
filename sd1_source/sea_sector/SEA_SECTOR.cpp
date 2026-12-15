#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SEA_SECTOR.h"

// vapi slot 0xB8 takes the interface pointer as its first stack argument and a
// printf-style format ("l", "s", "ll", ...); it is reached through the
// interface's own table, not as a thiscall member.
typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);

#define API_EVENT_OF(iface) (((API_EVENT *)*(void **)(iface))[0xB8 / 4])

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new SEA_SECTOR;
}

SEA_SECTOR::~SEA_SECTOR()
{
    m_api->v37(m_api->v42("alphablender", 0));
    m_api->v37(m_api->v42("explosion_x", 0));
    m_api->v37(m_api->v42("fountain", 0));
    m_api->v37(m_api->v42("fish", 0));
    m_api->v03("ballistic", 0);
    m_api->v03("canclouds", 0);
    m_api->v03("explosion", 0);
}

dword SEA_SECTOR::Init(void * api)
{
    m_api = (VAPI *)api;

    if (!api)
        return 0;

    m_extra = (void *)m_api->v60((void *)-1);

    if (!m_extra)
        return 0;

    m_service2 = (SERVICE *)m_api->v59(m_api->v50(2));

    if (!m_service2)
        return 0;

    m_service2->v15(0.05f);

    m_service3 = (SERVICE *)m_api->v59(m_api->v50(3));

    if (!m_service3)
        return 0;

    m_api->v62(1, m_04, 0);

    long data[6];
    m_api->v29(data);
    m_0C = 1;

    m_api->v35("alphablender", 0x2D, 0);

    if ((long)m_api->v42("explosion_x", 0) == -1)
        m_api->v35("explosion_x", 0x2D, 0);

    m_B8 = m_api->v35("camera_follow", 0x200, 0);

    data[3] = 0;
    data[4] = 0;
    data[5] = 0;

    SEA_SECTOR_VIEW z_view;
    z_view.mode = 0x0D;
    z_view.flag = 0xFFFFFFFF;
    z_view.scale = 1.2f;
    z_view.left = 0;
    z_view.top = 0;
    z_view.right = data[0];
    z_view.bottom = data[1];
    z_view.handle = m_B8;
    m_B0 = m_api->v68(&z_view);

    if ((long)m_api->v35("sea", 0x20, 0) <= 0)
    {
        FILE * f = fopen("errors.err", "a");

        if (f)
        {
            fprintf(f, "sea_id < 0\n");
            fclose(f);
        }
    }

    m_AC = m_api->v35("shelf", 2, 0);
    m_api->v35("touch", 5, 0);
    m_C0 = m_api->v35("plane", 5, 0);

    m_api->v40(m_api->v35("coordinator", 0, 0));

    m_api->v35("sky", 4, 0);

    m_api->v40(m_api->v35("sun", 5, 0));

    m_B4 = m_api->v35("navigator", 0x100, 0);

    SEA_SECTOR_LINK * nav = (SEA_SECTOR_LINK *)m_api->v40(m_B4);

    if (nav)
        nav->m_50 = m_50;

    m_api->v35("squad_control", 0x1FE, 0);
    m_api->v35("fountain", 0x32, 0);
    m_api->v35("fish", 3, 0);

    m_api->v01("ballistic", 0);
    m_api->v01("canclouds", 0);
    m_api->v01("explosion", 0);

    m_9C = 1;
    m_A0 = 1;
    m_A8 = 0;
    m_api->v54((dword)m_api->v50(1));

    return 1;
}

dword SEA_SECTOR::Execute(dword delta)
{
    m_api = (VAPI *)delta;

    if (!delta)
        return 0;

    m_0C = 1;
    return 1;
}

dword SEA_SECTOR::Realize(dword delta)
{
    if (m_9C)
    {
        m_service3->v01("sea", 0, 1);
        m_9C = 0;
    }

    m_A8 = (long)m_A8 + (long)delta;

    if (m_A0 && m_A8 >= 0x1388)
        m_A0 = 0;

    return 1;
}

dword SEA_SECTOR::f5(dword msg, dword wparam, dword lparam)
{
    (void)msg;
    (void)wparam;
    (void)lparam;
    return 1;
}

dword SEA_SECTOR::ProcessMessage(MESSAGE * message)
{
    if (!message)
        return 0;

    MESSAGE_HEAD head = message->head;
    long type = (long)head.type;

    switch (type)
    {
    case 0x17:
    {
        m_service2->v15(0.05f);

        dword reserved = message->reserved;

        if (reserved == 1)
        {
            (API_EVENT_OF(m_api))(m_api, 0x17, m_B8, m_04, "l", reserved);
            (API_EVENT_OF(m_api))(m_api, 0x17, m_B4, m_04, "l", reserved);
        }

        m_9C = 1;
        SEA_SECTOR_LINK * entity = (SEA_SECTOR_LINK *)m_api->v40(
            m_api->v42("sun", 0));

        if (entity)
            entity->m_50 = m_50;

        return 0;
    }

    case 0x13:
        return (dword)"ship";

    case 0x204:
        (API_EVENT_OF(m_api))(m_api, 0x204, m_B4, m_04, "s",
                              message->reserved, &message->argument);
        return 0;

    case 0x7D1:
    {
        dword v9 = message->reserved;
        SEA_SECTOR_SHIP * shipData = (SEA_SECTOR_SHIP *)v9;

        if (!v9)
            return (dword)-1;

        if (!strlen(shipData->name))
            return (dword)-1;

        dword ship = m_api->v35("ship", 4, 0);
        SEA_SECTOR_LINK * entity = (SEA_SECTOR_LINK *)m_api->v40(ship);

        if (entity)
        {
            entity->m_50 = v9;
            shipData->m_1BC = ship;

            if (!strlen(shipData->cargo))
                strcpy(shipData->cargo, "Cannonballs");

            if (shipData->m_1C4 == 1)
            {
                (API_EVENT_OF(m_api))(m_api, 0x7EA, m_B4, m_04, "l", ship);
                (API_EVENT_OF(m_api))(m_api, 0x7EA, m_B8, m_04, "ll", 0, ship);
                (API_EVENT_OF(m_api))(m_api, 0x7EA, m_C0, m_04, "l", ship);
            }
        }

        return ship;
    }

    case 0x7D4:
    {
        dword data[3];
        memcpy(data, &message->argument, 12);
        (API_EVENT_OF(m_api))(m_api, 0x7D4, m_B4, m_04, "s", 0x0C, data);
        (API_EVENT_OF(m_api))(m_api, 0x7D4, m_C0, m_04, 0);
        return 0;
    }

    case 0x7D8:
    {
        byte buffer[0x550];
        memcpy(buffer, &message->argument, 0x550);
        (API_EVENT_OF(m_api))(m_api, 0x7D8, m_B4, m_04, "s", 0x550, buffer);
        (API_EVENT_OF(m_api))(m_api, 0x7D4, m_C0, m_04, 0);
        return 0;
    }

    case 0x7D9:
        (API_EVENT_OF(m_api))(m_api, 0x7D9, m_B4, m_04, "s",
                              message->reserved, &message->argument);
        return 0;

    case 0xBB8:
        (API_EVENT_OF(m_api))(m_api, 0x0E, m_B4, m_04, "s",
                              message->reserved, &message->argument);
        (API_EVENT_OF(m_api))(m_api, 0x13, m_B4, m_04, "l", m_B0);
        return 0;
    }

    return 0;
}

dword SEA_SECTOR::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 1;
}

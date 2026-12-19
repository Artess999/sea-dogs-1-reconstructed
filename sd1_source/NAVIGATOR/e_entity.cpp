#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "NAVIGATOR.h"
#include "NAVIGATOR_data.h"

NAVIGATOR::NAVIGATOR()
{
}

NAVIGATOR::~NAVIGATOR()
{
    m_api->a62(0, m_id, 0);
    if (m_map.m_o73118 >= 0)
        m_service2->s02((dword)m_map.m_o73118);
    m_api->a89((dword)m_map.m_o7E070);
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;
    return new NAVIGATOR;
}

// Temporary placeholders, replaced by their real translation units.
dword NAVIGATOR::Init(void * api)
{
    (void)api;
    return 0;
}

dword NAVIGATOR::Realize(dword delta)
{
    (void)delta;
    return 0;
}

dword NAVIGATOR::f4(dword a, dword b)
{
    (void)a;
    (void)b;
    return 0;
}

dword NAVIGATOR::f5(dword iMsg, dword wParam, dword lParam)
{
    (void)iMsg;
    (void)wParam;
    (void)lParam;
    return 0;
}

dword NAVIGATOR::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

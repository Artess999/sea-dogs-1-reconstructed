// MESSAGE_TERMINAL: the reference links the C++ exception runtime (its Init,
// ProcessMessage and the big handlers are SEH-wrapped and throw/catch), so this
// target builds with /GX (targets.json cflags) while the other modules keep
// /GX-.
#include <windows.h>
#include <string.h>
#include "MESSAGE_TERMINAL.h"

MT_PANEL::MT_PANEL()
{
    m_owner = 0;
    m_handle = 0;
    m_rectA.left = 0;
    m_rectA.top = 0;
    m_rectA.right = 0;
    m_rectA.bottom = 0;
}

__declspec(dllexport) Entity * CreateEntity(char * name)
{
    (void)name;

    return new MESSAGE_TERMINAL;
}

MESSAGE_TERMINAL::~MESSAGE_TERMINAL()
{
    if (m_94 >= 0)
        m_api->v89((dword)m_94);
}

dword MESSAGE_TERMINAL::Init(void * api)
{
    (void)api;
    return 0;
}

dword MESSAGE_TERMINAL::f4(dword delta, dword code)
{
    (void)delta;
    (void)code;
    return 0;
}

dword MESSAGE_TERMINAL::f5(dword msg, dword wparam, dword lparam)
{
    (void)msg;
    (void)wparam;
    (void)lparam;
    return 0;
}

dword MESSAGE_TERMINAL::ProcessMessage(MESSAGE * message)
{
    (void)message;
    return 0;
}

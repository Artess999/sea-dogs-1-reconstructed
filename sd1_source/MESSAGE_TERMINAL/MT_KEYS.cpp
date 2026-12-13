// The engine's key table lives in its own translation unit, as in the
// reference (three module objects): the terminal's slot-5 handler then calls it
// as an external function, so VC6 keeps the try/catch frame.
#include <windows.h>
#include "MESSAGE_TERMINAL.h"

dword MT_KEYTABLE::Find(dword a, dword b)
{
    for (dword i = 0; i < 0x60; ++i)
    {
        if (m_entries[i].m_0 != a)
            continue;

        if (m_entries[i].m_C == b || m_entries[i].m_10 == b)
            return i;
    }

    return (dword)-1;
}

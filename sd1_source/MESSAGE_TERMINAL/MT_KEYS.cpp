// The engine's key table lives in its own translation unit, as in the
// reference (three module objects): the terminal's slot-5 handler then calls it
// as an external function, so VC6 keeps the try/catch frame.
#include <windows.h>
#include "MESSAGE_TERMINAL.h"

dword MT_KEYTABLE::Find(dword key, dword code)
{
    for (long i = 0; i < 0x60; ++i)
    {
        if (m_entries[i].m_key != key)
            continue;

        if (m_entries[i].m_code1 == code || m_entries[i].m_code2 == code)
            return i;
    }

    return 0xFFFFFFFF;
}

#include <windows.h>
#include <string.h>
#include "token_search.h"
#include "SQUAD_CONTROL.h"

dword KEY_TABLE::Find(dword type, dword code)
{
    for (int i = 0; i < (int)(KEY_TABLE_ENTRY_CAPACITY); ++i)
    {
        if (m_entries[i].m_type == type && (m_entries[i].m_primaryKey == code || m_entries[i].m_secondaryKey == code))
            return i;
    }
    return -1;
}

const char *__fastcall SQC_FindChar(const char *text, const char *substring)
{
    return FindTokenAfterMarker(text, substring);
}

const char *__fastcall SQC_SkipToChar(const char *text, char *out, const char *stop)
{
    if (!text || !out || !stop)
        return 0;

    char *dst = out;
    int count = (int)strlen(text);
    while (count--)
    {
        if (*text == *stop)
            break;
        *dst++ = *text++;
    }
    *dst = 0;
    return count > 0 ? text + 1 : text;
}

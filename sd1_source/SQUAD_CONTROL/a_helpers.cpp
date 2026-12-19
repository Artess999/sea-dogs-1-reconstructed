#include <windows.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

int SQC_KEY_TABLE::Find(dword a2, dword a3)
{
    for (int i = 0; i < 96; ++i)
    {
        if (m_entries[i].m_00 == a2 &&
            (m_entries[i].m_0C == a3 || m_entries[i].m_10 == a3))
            return i;
    }
    return -1;
}

const char * __fastcall SQC_FindChar(const char * text, const char * ch)
{
    if (!text || !ch)
        return 0;

    int textLen = (int)strlen(text);
    if (!textLen)
        return 0;

    int chLen = (int)strlen(ch);
    int pos = 0;
    const char * p = text;
    const char * q = ch;

    if (textLen > 0)
    {
        do
        {
            if (*p == *q)
            {
                int i = 0;
                const char * p0 = p;
                if (chLen <= 0)
                    goto found;
                while (1)
                {
                    char c0 = *q;
                    char c1 = *p;
                    ++q;
                    ++p;
                    if (c1 != c0)
                        break;
                    if (++i >= chLen)
                        goto found;
                }
                q = ch;
                p = p0;
            }
            ++p;
            ++pos;
        }
        while (pos < textLen);
        return 0;
    }
    if (textLen + 1 == 1)
        return 0;

found:
    while (*p == ' ')
        ++p;
    return p;
}

const char * __fastcall SQC_SkipToChar(const char * text, char * out,
                                       const char * stop)
{
    if (!text || !out || !stop)
        return 0;

    const char * p = text;
    char * d = out;
    int len = (int)strlen(text);
    int remain = len - 1;
    if (len + 1 != 1)
    {
        char delim = *stop;
        do
        {
            if (*p == delim)
                break;
            *d++ = *p++;
        }
        while (remain--);
    }
    *d = 0;
    if (remain <= 0)
        return p;
    return p + 1;
}

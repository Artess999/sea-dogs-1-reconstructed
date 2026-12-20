#include <windows.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

int SQC_KEY_TABLE::Find(dword eventType, dword keyCode)
{
    for (int i = 0; i < 96; ++i)
    {
        if (m_keys[i].m_eventType == eventType
            && (m_keys[i].m_primaryKey == keyCode || m_keys[i].m_secondaryKey == keyCode))
            return i;
    }
    return -1;
}

const char *__fastcall SQC_FindChar(const char *text, const char *substring)
{
    if (!text || !substring)
        return 0;
    if (!strlen(text))
        return 0;

    int textLen = (int)strlen(text);
    int subLen = (int)strlen(substring);
    const char *scan = text;
    const char *subScan = substring;
    int pos = 0;

    if (textLen > 0)
    {
        do
        {
            const char *matchStart = scan;
            if (*scan == *subScan)
            {
                int i = 0;
                if (subLen <= 0)
                    goto found;
                while (1)
                {
                    char subChar = *subScan;
                    char textChar = *scan;
                    ++subScan;
                    ++scan;
                    if (textChar != subChar)
                        break;
                    if (++i >= subLen)
                        goto found;
                }
                subScan = substring;
                scan = matchStart;
            }
            ++scan;
            ++pos;
        } while (pos < textLen);
        return 0;
    }
    if (textLen + 1 == 1)
        return 0;

found:
    while (*scan == ' ')
        ++scan;
    return scan;
}

const char *__fastcall SQC_SkipToChar(const char *text, char *out, const char *stop)
{
    if (!text || !out || !stop)
        return 0;

    const char *src = text;
    char *dst = out;
    int len = (int)strlen(text);
    int remain = len - 1;
    if (len != 0)
    {
        char delimiter = *stop;
        do
        {
            if (*src == delimiter)
                break;
            *dst++ = *src++;
        } while (remain--);
    }
    *dst = 0;
    if (remain <= 0)
        return src;
    return src + 1;
}

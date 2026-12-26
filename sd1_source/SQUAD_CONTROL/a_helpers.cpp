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
    const char *substringStart;
    int textLen;
    int subLen;
    int pos;
    /*
     * Matches the reference spilled-length tail test shared by the sibling
     * scanner helpers: spilledLength is assigned the non-empty length inside
     * the guard and read only on the dead textLen <= 0 path (the earlier
     * strlen guard already rejected empty strings). VC6 emits C4700 for that
     * path and reproduces the reference mov eax,[textLen]; test eax,eax tail.
     */
    int spilledLength;
    if (!text || !substring)
        goto fail;
    substringStart = substring;
    if (!strlen(text))
        goto fail;
    textLen = (int)strlen(text);
    subLen = (int)strlen(substring);
    pos = 0;
    if (textLen > 0)
    {
        spilledLength = textLen;
        do
        {
            const char *matchStart = text;
            if (*text == *substring)
            {
                int i = 0;
                if (subLen <= 0)
                    goto found;
                while (1)
                {
                    if (*text++ != *substring++)
                        break;
                    if (++i >= subLen)
                        goto found;
                }
                substring = substringStart;
                text = matchStart;
            }
            ++text;
            ++pos;
        } while (pos < textLen);
        goto fail;
    }
    if (spilledLength == 0)
        goto fail;
found:
    while (*text == ' ')
        ++text;
    return text;
fail:
    return 0;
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

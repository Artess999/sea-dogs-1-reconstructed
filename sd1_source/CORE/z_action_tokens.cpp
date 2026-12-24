#include <windows.h>
#include <string.h>
#include "CORE.h"

static int IsTokenDelimiter(char c)
{
    for (int i = 0; i < 5; ++i)
    {
        if (c == g_tokenDelimiters[i])
            return 1;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 0x10003580 . 0x10003680: action token parsing.
// ---------------------------------------------------------------------------

int CORE_ACTION::FindCommand(char *text, dword *outPos)
{
    int start = 0;
    while (IsTokenDelimiter(text[start]))
        ++start;
    int end = start;
    while (!IsTokenDelimiter(text[end]))
        ++end;
    text[end] = 0;
    *outPos = (dword)end;
    for (int c = 0; c < 13; ++c)
    {
        if (!_strcmpi(g_cmdNames[c], &text[start]))
            return c;
    }
    return -1;
}

int CORE_ACTION::FindArgDesc(char *text, dword *outPos)
{
    int start = 0;
    while (IsTokenDelimiter(text[start]))
        ++start;
    int end = start;
    while (!IsTokenDelimiter(text[end]))
        ++end;
    text[end] = 0;
    *outPos = (dword)end;
    for (int c = 0; c < 29; ++c)
    {
        if (!_strcmpi(g_argDesc[c].name, &text[start]))
            return c;
    }
    return -1;
}

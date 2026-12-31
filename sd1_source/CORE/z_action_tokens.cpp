#include <windows.h>
#include <string.h>
#include "CORE.h"

static int IsTokenDelimiter(char ch)
{
    for (int i = 0; i < (int)(sizeof(g_tokenDelimiters) / sizeof(g_tokenDelimiters[0])); ++i)
    {
        if (ch == g_tokenDelimiters[i])
            return 1;
    }
    return 0;
}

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
    for (int c = 0; c < CORE_ACTION_COMMAND_COUNT; ++c)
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
    for (int c = 0; c < (int)(sizeof(g_argDesc) / sizeof(g_argDesc[0])); ++c)
    {
        if (!_strcmpi(g_argDesc[c].name, &text[start]))
            return c;
    }
    return -1;
}

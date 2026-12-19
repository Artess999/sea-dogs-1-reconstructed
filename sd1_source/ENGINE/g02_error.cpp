#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g02_server.h"

// ---------------------------------------------------------------------------
// Error/trace string buffer helpers (ref 0x41EE30 / 0x41EE60).
// The buffer pair lives at 0x7C8E38/0x7C8E3C (g_traceBuffer/g_traceLength).
// ---------------------------------------------------------------------------

void ENGINE_ERROR_STRING::Clear()
{
    if (data)
        free(data);
    data = 0;
    capacity = 0;
}

void ENGINE_ERROR_STRING::Append(const char * text)
{
    if (!text)
        return;

    if (data)
    {
        capacity += (int)strlen(text);
        data = (char *)realloc(data, capacity);
        if (data)
            strcat(data, text);
    }
    else
    {
        capacity = (int)strlen(text) + 1;
        data = (char *)malloc(capacity);
        if (data)
            strcpy(data, text);
    }
}

#include "g01_types.h"

// ---------------------------------------------------------------------------
// Trace buffer append helper (Block / g_traceLength).
// ---------------------------------------------------------------------------

static void AppendTracePart(const char *text)
{
    if (!text)
        return;

    if (!g_traceBuffer)
    {
        g_traceLength = (int)strlen(text) + 1;
        g_traceBuffer = (char *)malloc(g_traceLength);
        if (g_traceBuffer)
            strcpy(g_traceBuffer, text);
    }
    else
    {
        g_traceLength += (int)strlen(text);
        g_traceBuffer = (char *)realloc(g_traceBuffer, g_traceLength);
        if (g_traceBuffer)
            strcat(g_traceBuffer, text);
    }
}

// 0x422a30: append one line to the global trace buffer.
void SERVER::AppendTrace(const char *text)
{
    if (!text)
        return;
    AppendTracePart(text);
    AppendTracePart("\n");
}

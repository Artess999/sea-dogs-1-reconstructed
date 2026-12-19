#include "g01_types.h"

// ---------------------------------------------------------------------------
// Trace buffer append helpers (Block / dword_7C8E3C).
// ---------------------------------------------------------------------------

static void AppendTracePart(const char * text)
{
    if (!text)
        return;

    dword len = (dword)strlen(text);
    if (!g_traceBuffer)
    {
        dword alloc = len + 1;
        g_traceLength = alloc;
        g_traceBuffer = (char *)malloc(alloc);
        if (g_traceBuffer)
            memcpy(g_traceBuffer, text, alloc);
    }
    else
    {
        dword oldLen = g_traceLength;
        dword newLen = oldLen + len;
        g_traceLength = newLen;
        char * buf = (char *)realloc(g_traceBuffer, newLen);
        g_traceBuffer = buf;
        if (buf)
            memcpy(&buf[oldLen - 1], text, len + 1);
    }
}

// 0x422a30: append one line to the global trace buffer and flush it.
void SERVER::AppendTrace(const char * text)
{
    if (!text)
        return;
    AppendTracePart(text);
    AppendTracePart("\n");
    WriteTraceLog(g_traceBuffer);
}

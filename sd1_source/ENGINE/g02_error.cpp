#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g02_server.h"

void ClearTraceBuffer()
{
    if (g_traceBuffer)
        free(g_traceBuffer);
    g_traceBuffer = 0;
    g_traceLength = 0;
}

void AppendErrorMessage(const char *text)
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

void SetTraceMessage(const char *text)
{
    if (g_traceBuffer == 0)
    {
        if (!text)
            return;
        g_traceLength = (int)strlen(text);
        g_traceBuffer = (char *)malloc(++g_traceLength);
        if (g_traceBuffer)
            strcpy(g_traceBuffer, text);
    }
    else if (g_traceLength <= (int)strlen(text))
    {
        ClearTraceBuffer();
        AppendErrorMessage(text);
    }
    else
    {
        strcpy(g_traceBuffer, text);
    }
}

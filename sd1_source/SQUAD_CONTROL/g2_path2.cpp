#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

const char *SQC_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyBuffer[1024];
    char iniValue[1024];
    memset(destination, 0, sizeof(destination));

    const char *result = SQC_FindChar(source, "#");
    const char *marker = result;
    char *cursor = source;
    if (marker)
    {
        do
        {
            strncat(destination, cursor, marker - cursor - 1);
            cursor = (char *)SQC_SkipToChar(marker, keyBuffer, "#");
            ReadIni(g_strIniAppName, keyBuffer, iniValue);
            strcat(destination, iniValue);
            marker = SQC_FindChar(cursor, "#");
        } while (marker);
        if (cursor)
            strcat(destination, cursor);
        result = (const char *)(strlen(destination) + 1);
        memcpy(source, destination, (unsigned)result);
    }
    return result;
}

const char *SQC_PATH::GetString(char *buffer, const char *key)
{
    if (buffer)
    {
        if (!key)
            return 0;
        sprintf(buffer, g_strKeyTemplate, key);
        return ResolveIni(buffer);
    }
    return 0;
}

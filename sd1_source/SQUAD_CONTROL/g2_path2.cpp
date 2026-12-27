#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

void LOCALIZED_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyBuffer[1024];
    char iniValue[1024];
    memset(destination, 0, sizeof(destination));

    char *cursor = source;
    const char *marker = SQC_FindChar(source, "#");
    if (marker)
    {
        do
        {
            strncat(destination, cursor, marker - cursor - 1);
            cursor = (char *)SQC_SkipToChar(marker, keyBuffer, "#");
            GetIniString(g_strIniAppName, keyBuffer, iniValue);
            strcat(destination, iniValue);
            marker = SQC_FindChar(cursor, "#");
        } while (marker);
        if (cursor)
            strcat(destination, cursor);
        strcpy(source, destination);
    }
}

void LOCALIZED_PATH::ResolveKey(char *buffer, const char *key)
{
    if (buffer)
    {
        if (key)
        {
            sprintf(buffer, g_strKeyTemplate, key);
            ResolveIni(buffer);
        }
    }
}

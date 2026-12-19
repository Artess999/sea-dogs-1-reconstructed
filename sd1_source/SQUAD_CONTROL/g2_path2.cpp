#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

const char * SQC_PATH::ResolveIni(char * source)
{
    char destination[1024];
    char key[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));

    const char * result = SQC_FindChar(source, "#");
    const char * marker = result;
    char * p = source;
    if (marker)
    {
        do
        {
            strncat(destination, p, marker - p - 1);
            p = (char *)SQC_SkipToChar(marker, key, "#");
            ReadIni(AppName, key, returned);
            strcat(destination, returned);
            marker = SQC_FindChar(p, "#");
        }
        while (marker);
        if (p)
            strcat(destination, p);
        result = (const char *)(strlen(destination) + 1);
        memcpy(source, destination, (unsigned)result);
    }
    return result;
}

const char * SQC_PATH::GetString(char * buffer, const char * key)
{
    if (buffer)
    {
        if (!key)
            return 0;
        sprintf(buffer, aS, key);
        return ResolveIni(buffer);
    }
    return 0;
}

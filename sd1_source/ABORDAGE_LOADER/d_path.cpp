#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "token_search.h"
#include "ABORDAGE_LOADER.h"

char g_defaultPath[ABORDAGE_LOADER_DEFAULT_PATH_CAPACITY];
char g_iniDefaultValue[ABORDAGE_LOADER_INI_DEFAULT_VALUE_CAPACITY];

static const char *__fastcall FindMarker(const char *source, const char *marker)
{
    return FindTokenAfterMarker(source, marker);
}

static const char *__fastcall ExtractToken(const char *source, char *destination, const char *delimiter)
{
    if (!source || !destination || !delimiter)
        return 0;

    char *dst = destination;
    int remainingChars = (int)strlen(source);
    while (remainingChars--)
    {
        char delimiterChar = *delimiter;
        if (*source == delimiterChar)
            break;
        *dst++ = *source++;
    }

    *dst = 0;
    return remainingChars > 0 ? source + 1 : source;
}

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *pathSuffix, const char *pathPrefix, const char *languageName)
{
    GetCurrentDirectoryA(sizeof(m_dir) - 1, m_dir);
    strcat(m_dir, "\\");

    if (pathPrefix)
        strcat(m_dir, pathPrefix);
    if (pathSuffix)
        strcat(m_dir, pathSuffix);

    m_language[0] = 0;
    if (languageName)
        strcpy(m_language, languageName);

    m_ini[0] = 0;
    if (languageName)
        sprintf(m_ini, "RESOURCE\\TEXTS\\%s\\INI\\interface.ini", languageName);
}

dword LOCALIZED_PATH::GetIniString(const char *appName, const char *keyName, char *output)
{
    output[0] = 0;
    return GetPrivateProfileStringA(appName, keyName, g_iniDefaultValue, output, sizeof(m_key), m_ini);
}

void LOCALIZED_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char iniValue[1024];
    const char *scan;

    memset(destination, 0, sizeof(destination));
    scan = source;
    const char *marker = FindMarker(source, "#");
    if (marker)
    {
        do
        {
            strncat(destination, scan, marker - scan - 1);
            scan = ExtractToken(marker, keyName, "#");
            GetIniString("main", keyName, iniValue);
            strcat(destination, iniValue);
            marker = FindMarker(scan, "#");
        } while (marker);

        if (scan)
            strcat(destination, scan);

        strcpy(source, destination);
    }
}

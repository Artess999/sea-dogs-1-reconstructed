#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "ABORDAGE_LOADER.h"

static char g_pathSlash[2] = "\\";
static char g_interfaceIniFormat[] = "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
static char g_markerOpen[4] = "#";
static char g_markerToken[4] = "#";
static char g_iniAppName[8] = "main";
static char g_markerNext[4] = "#";

char g_defaultPath[28];
char g_iniDefaultValue[28];

static const char *__fastcall FindMarker(const char *source, const char *marker)
{
    const char *scan = source;
    const char *markerOrigin;
    int sourceLength;
    int markerLength;
    int scanPosition;
    /*
     * Mirrors the reference's spilled-length tail test: spilledLength is
     * assigned the same non-empty length inside the loop guard and is only
     * read on the unreachable sourceLength <= 0 path (the earlier strlen
     * guard already rejected empty strings). VC6 emits C4700 for that dead
     * path, but this is the exact source shape that produces the reference
     * 177-byte code.
     */
    int spilledLength;
    if (!source || !marker)
        goto fail;
    markerOrigin = marker;
    if (!strlen(source))
        goto fail;
    sourceLength = (int)strlen(source);
    markerLength = (int)strlen(marker);
    scanPosition = 0;
    if (sourceLength > 0)
    {
        spilledLength = sourceLength;
        do
        {
            const char *matchStart = scan;
            if (*scan == *marker)
            {
                int markerIndex = 0;
                if (markerLength <= 0)
                    goto found;
                while (1)
                {
                    if (*scan++ != *marker++)
                        break;
                    if (++markerIndex >= markerLength)
                        goto found;
                }
                marker = markerOrigin;
                scan = matchStart;
            }
            ++scan;
            ++scanPosition;
        } while (scanPosition < sourceLength);
        goto fail;
    }
    if (spilledLength == 0)
        goto fail;
found:
    while (*scan == ' ')
        ++scan;
    return scan;
fail:
    return 0;
}

static const char *__fastcall ExtractToken(const char *source, char *destination, const char *delimiter)
{
    if (!source || !destination || !delimiter)
        return 0;

    int sourceLength = (int)strlen(source);
    int remainingChars = sourceLength - 1;

    if (sourceLength != 0)
    {
        char delimiterChar = *delimiter;
        do
        {
            if (*source == delimiterChar)
                break;
            *destination++ = *source++;
        } while (remainingChars--);
    }

    *destination = 0;

    if (remainingChars > 0)
        return source + 1;
    return source;
}

ABORDAGE_LOADER_PATH::~ABORDAGE_LOADER_PATH()
{
}

ABORDAGE_LOADER_PATH::ABORDAGE_LOADER_PATH(const char *pathSuffix, const char *pathPrefix, const char *languageName)
{
    GetCurrentDirectoryA(0xFF, m_dir);
    memcpy(&m_dir[strlen(m_dir)], g_pathSlash, 2);

    if (pathPrefix)
        strcat(m_dir, pathPrefix);
    if (pathSuffix)
        strcat(m_dir, pathSuffix);

    m_language[0] = 0;
    if (languageName)
        strcpy(m_language, languageName);

    m_ini[0] = 0;
    if (languageName)
        sprintf(m_ini, g_interfaceIniFormat, languageName);
}

dword ABORDAGE_LOADER_PATH::GetIniString(const char *appName, const char *keyName, char *output)
{
    output[0] = 0;
    return GetPrivateProfileStringA(appName, keyName, g_iniDefaultValue, output, 0x400, m_ini);
}

void ABORDAGE_LOADER_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char iniValue[1024];
    const char *scan;

    memset(destination, 0, sizeof(destination));
    scan = source;
    const char *marker = FindMarker(source, g_markerOpen);
    if (marker)
    {
        do
        {
            strncat(destination, scan, marker - scan - 1);
            scan = ExtractToken(marker, keyName, g_markerToken);
            GetIniString(g_iniAppName, keyName, iniValue);
            strcat(destination, iniValue);
            marker = FindMarker(scan, g_markerNext);
        } while (marker);

        if (scan)
            strcat(destination, scan);

        strcpy(source, destination);
    }
}

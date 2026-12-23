#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "LAND_SECTOR.h"

static const char *__fastcall FindMarker(const char *text, const char *marker)
{
    const char *cursor = text;
    const char *markerSaved;
    int textLen;
    int markerLen;
    int offset;
    int lengthCheck;
    if (!text || !marker)
        goto fail;
    markerSaved = marker;
    if (!strlen(text))
        goto fail;
    textLen = (int)strlen(text);
    markerLen = (int)strlen(marker);
    offset = 0;
    if (textLen > 0)
    {
        lengthCheck = textLen;
        do
        {
            const char *candidateStart = cursor;
            if (*cursor == *marker)
            {
                int matchIndex = 0;
                if (markerLen <= 0)
                    goto found;
                while (1)
                {
                    if (*cursor++ != *marker++)
                        break;
                    if (++matchIndex >= markerLen)
                        goto found;
                }
                marker = markerSaved;
                cursor = candidateStart;
            }
            ++cursor;
            ++offset;
        } while (offset < textLen);
        goto fail;
    }
    if (lengthCheck == 0)
        goto fail;
found:
    while (*cursor == ' ')
        ++cursor;
    return cursor;
fail:
    return 0;
}

LAND_SECTOR_PATH::~LAND_SECTOR_PATH()
{
}

LAND_SECTOR_PATH::LAND_SECTOR_PATH(const char *file, const char *dir, const char *lang)
{
    GetCurrentDirectoryA(0xFF, m_dir);
    strcat(m_dir, "\\");

    if (dir)
        strcat(m_dir, dir);
    if (file)
        strcat(m_dir, file);

    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);

    m_ini[0] = 0;
    if (lang)
        sprintf(m_ini, g_strResourceTextsIniInterfaceIni, lang);
}

void LAND_SECTOR_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    const char *scan;
    const char *marker;
    char *dst;

    memset(destination, 0, sizeof(destination));
    scan = source;
    marker = FindMarker(source, g_iniHashMarker);
    if (marker)
    {
        dst = keyName;
        do
        {
            strncat(destination, scan, marker - scan - 1);
            scan = marker;
            if (marker && keyName && g_iniKeyDelim)
            {
                int remaining = (int)strlen(marker) - 1;
                if (remaining >= 0)
                {
                    char delim = g_iniKeyDelim[0];
                    while (1)
                    {
                        if (*scan == delim)
                            break;
                        *dst++ = *scan++;
                        if (!remaining--)
                            break;
                    }
                }
                *dst = 0;
                if (remaining > 0)
                    ++scan;
            }
            else
            {
                scan = 0;
            }
            dst = keyName;
            returned[0] = 0;
            GetPrivateProfileStringA(g_strIniAppName, keyName, g_defaultStrings, returned, 0x400, m_ini);
            strcat(destination, returned);
            marker = FindMarker(scan, g_iniNextMarker);
        } while (marker);

        if (scan)
            strcat(destination, scan);

        strcpy(source, destination);
    }
}

char *LAND_SECTOR_PATH::GetKey(const char *key)
{
    char *buf = m_key;
    *buf = 0;
    if (key)
    {
        sprintf(buf, g_strFormatHashStrHash, key);
        ResolveIni(buf);
    }
    return buf;
}

void LAND_SECTOR_PATH::GetKey(char *buffer, const char *key)
{
    if (!buffer)
        return;
    if (!key)
        return;
    sprintf(buffer, g_strFormatHashStrHash_2, key);
    ResolveIni(buffer);
}

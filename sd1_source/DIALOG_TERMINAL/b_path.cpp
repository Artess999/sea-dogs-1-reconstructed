#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "DIALOG_TERMINAL.h"

static char g_strInterfaceIniFormat[] = "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
static char g_iniHashMarker[4] = "#";
static char g_iniKeyDelim[4] = "#";
static char g_strIniAppName[8] = "main";
static char g_iniNextMarker[4] = "#";
static char g_strFormatHashStrHash_2[5] = "#%s#";
static char g_strFormatHashStrHash[5] = "#%s#";
static char g_iniAtMarker[4] = "@";
static char g_iniAtKeyDelim[4] = "@";
static char g_iniAtNextMarker[4] = "@";
static char g_strFormatInt4[12] = "%d,%d,%d,%d";
static char g_strFormatInt4Str[15] = "%d,%d,%d,%d,%s";
static char g_strFormatInt4_2[12] = "%d,%d,%d,%d";
static char g_strFormatInt4Str_2[15] = "%d,%d,%d,%d,%s";
static char g_strFormatInt2[6] = "%d,%d";
char g_iniDefaultValues[28];

static const char *__fastcall FindMarker(const char *text, const char *marker)
{
    const char *cursor = text;
    const char *markerStart;
    int textLength;
    int markerLength;
    int scanPos;
    int scanLength;
    if (!text || !marker)
        goto fail;
    markerStart = marker;
    if (!strlen(text))
        goto fail;
    textLength = (int)strlen(text);
    markerLength = (int)strlen(marker);
    scanPos = 0;
    if (textLength > 0)
    {
        scanLength = textLength;
        do
        {
            const char *matchStart = cursor;
            if (*cursor == *marker)
            {
                int matchedLength = 0;
                if (markerLength <= 0)
                    goto found;
                while (1)
                {
                    if (*cursor++ != *marker++)
                        break;
                    if (++matchedLength >= markerLength)
                        goto found;
                }
                marker = markerStart;
                cursor = matchStart;
            }
            ++cursor;
            ++scanPos;
        } while (scanPos < textLength);
        goto fail;
    }
    if (scanLength == 0)
        goto fail;
found:
    while (*cursor == ' ')
        ++cursor;
    return cursor;
fail:
    return 0;
}

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *file, const char *dir, const char *lang)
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
        sprintf(m_ini, g_strInterfaceIniFormat, lang);
}

void LOCALIZED_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char iniValue[1024];
    memset(destination, 0, sizeof(destination));
    const char *marker = FindMarker(source, g_iniHashMarker);
    if (marker)
    {
        const char *cursor = source;
        do
        {
            strncat(destination, cursor, marker - cursor - 1);
            cursor = marker;
            if (cursor && keyName && g_iniKeyDelim)
            {
                int len = (int)strlen(cursor);
                char *dst = keyName;
                while (len--)
                {
                    if (*cursor == g_iniKeyDelim[0])
                        break;
                    *dst++ = *cursor++;
                }
                *dst = 0;
                if (len > 0)
                    ++cursor;
            }
            else
            {
                cursor = 0;
            }
            iniValue[0] = 0;
            GetPrivateProfileStringA(g_strIniAppName, keyName, g_iniDefaultValues, iniValue, 0x400, m_ini);
            strcat(destination, iniValue);
            marker = FindMarker(cursor, g_iniNextMarker);
        } while (marker);
        if (cursor)
            strcat(destination, cursor);
        strcpy(source, destination);
    }
}

void LOCALIZED_PATH::ResolveKey(char *buffer, const char *key)
{
    if (buffer && key)
    {
        sprintf(buffer, g_strFormatHashStrHash, key);
        ResolveIni(buffer);
    }
}

#pragma warning(push)
#pragma warning(disable : 4716)

void LOCALIZED_PATH::ResolveAt(const char *app, char *source)
{
    char returned[1024];
    char expanded[1024];
    char destination[1024];
    char keyName[1024];
    memset(destination, 0, sizeof(destination));
    const char *segmentStart = source;
    const char *marker = FindMarker(source, g_iniAtMarker);
    const char *afterKey;
    const char *segmentResume;
    if (marker)
    {
        while (1)
        {
            strncat(destination, segmentStart, marker - segmentStart - 1);
            const char *keyCursor = marker;
            if (keyCursor && keyName && g_iniAtKeyDelim)
            {
                int remaining = (int)strlen(marker);
                int len = remaining;
                char *dst = keyName;
                --remaining;
                if (len != 0)
                {
                    char delim = g_iniAtKeyDelim[0];
                    while (1)
                    {
                        if (*keyCursor == delim)
                            break;
                        *dst++ = *keyCursor++;
                        if (!remaining--)
                            break;
                    }
                }
                *dst = 0;
                if (remaining > 0)
                    ++keyCursor;
                afterKey = keyCursor;
                segmentResume = afterKey;
            }
            else
            {
                afterKey = 0;
                segmentResume = afterKey;
            }
            GetPrivateProfileStringA(app, keyName, &g_iniDefaultValues[4], returned, 0x400, m_dir);
            ResolveIni(returned);
            ResolveAt(app, returned);
            unsigned int expandedLength = 0;
            expanded[0] = 0;
            if (returned)
            {
                for (unsigned int charIndex = 0; charIndex < strlen(returned) + 1; ++charIndex)
                {
                    char ch = returned[charIndex];
                    if (ch == 36)
                    {
                        strcat(expanded, m_language);
                        expandedLength = (unsigned int)strlen(expanded);
                    }
                    else
                    {
                        expanded[expandedLength++] = ch;
                    }
                    expanded[expandedLength] = 0;
                }
                strcpy(returned, expanded);
            }
            strcat(destination, returned);
            marker = FindMarker(afterKey, g_iniAtNextMarker);
            if (!marker)
                break;
            segmentStart = afterKey;
        }
        if (segmentResume)
            strcat(destination, segmentResume);
        strcpy(source, destination);
    }
}

#pragma warning(pop)

char *LOCALIZED_PATH::GetString(const char *app, const char *key)
{
    char expandedValue[1024];
    char *value = m_key;
    GetPrivateProfileStringA(app, key, &g_iniDefaultValues[8], value, 0x400, m_dir);
    ResolveIni(value);
    ResolveAt(app, value);
    expandedValue[0] = 0;
    unsigned int expandedLength = 0;
    if (value)
    {
        for (unsigned int i = 0; i < strlen(value) + 1; ++i)
        {
            char ch = value[i];
            if (ch == '$')
            {
                strcat(expandedValue, m_language);
                expandedLength = (unsigned int)strlen(expandedValue);
                expandedValue[expandedLength] = 0;
            }
            else
            {
                expandedValue[expandedLength++] = ch;
                expandedValue[expandedLength] = 0;
            }
        }
        strcpy(value, expandedValue);
    }
    return value;
}

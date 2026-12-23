#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "FORT_CANNON.h"

static char g_strResourceTextsIniInterfaceIni[] = "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
static char g_iniHashMarker[4] = "#";
static char g_iniKeyDelim[4] = "#";
static char g_strIniAppName[8] = "main";
static char g_iniNextMarker[4] = "#";
static char g_strFormatHashStrHash[5] = "#%s#";
static char g_strFormatHashStrHash_2[5] = "#%s#";
static int g_unusedConst64A = 0x40;
static int g_unusedConst64B = 0x40;
static int g_unusedConst64C = 0x40;
static char g_strFormatInt4[12] = "%d,%d,%d,%d";
static char g_strFormatInt4Str[15] = "%d,%d,%d,%d,%s";
static char g_strFormatInt4_2[12] = "%d,%d,%d,%d";
static char g_strFormatInt4Str_2[15] = "%d,%d,%d,%d,%s";
static char g_strFormatInt2[6] = "%d,%d";
char g_defaultStrings[28];

static const char *__fastcall FindMarker(const char *text, const char *marker)
{
    const char *result;
    const char *cursor;
    const char *candidateStart;
    const char *markerSaved;

    result = 0;
    cursor = text;
    if (text && marker && strlen(text))
    {
        int textLen = (int)strlen(text);
        int markerLen = (int)strlen(marker);
        markerSaved = marker;
        if (textLen > 0)
        {
            int offset = 0;
            do
            {
                candidateStart = cursor;
                if (*cursor == *marker)
                {
                    int matchIndex = 0;
                    if (markerLen <= 0)
                    {
                        result = cursor;
                        break;
                    }
                    while (1)
                    {
                        char markerChar = *marker;
                        char textChar = *cursor;
                        ++marker;
                        ++cursor;
                        if (textChar != markerChar)
                            break;
                        if (++matchIndex >= markerLen)
                        {
                            result = cursor;
                            break;
                        }
                    }
                    if (result)
                        break;
                    marker = markerSaved;
                    cursor = candidateStart;
                }
                ++cursor;
                ++offset;
            } while (offset < textLen);
        }
    }
    if (result)
    {
        while (*result == 32)
            ++result;
    }
    return result;
}

FORT_CANNON_PATH::~FORT_CANNON_PATH()
{
}

FORT_CANNON_PATH::FORT_CANNON_PATH(const char *file, const char *dir, const char *lang)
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

void FORT_CANNON_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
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
                int remaining = (int)strlen(cursor);
                int len = remaining;
                char *dst = keyName;
                --remaining;
                if (len != 0)
                {
                    char delim = g_iniKeyDelim[0];
                    while (1)
                    {
                        if (*cursor == delim)
                            break;
                        *dst++ = *cursor++;
                        if (!remaining--)
                            break;
                    }
                }
                *dst = 0;
                if (remaining > 0)
                    ++cursor;
            }
            else
            {
                cursor = 0;
            }
            returned[0] = 0;
            GetPrivateProfileStringA(g_strIniAppName, keyName, &g_defaultStrings[12], returned, 0x400, m_ini);
            strcat(destination, returned);
            marker = FindMarker(cursor, g_iniNextMarker);
        } while (marker);
        if (cursor)
            strcat(destination, cursor);
        strcpy(source, destination);
    }
}

char *FORT_CANNON_PATH::GetKey(const char *key)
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

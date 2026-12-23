#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "TARGET.h"

char g_strInterfaceIniPath[] = "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
char g_iniTagOpenMarker[4] = "#";
char g_iniTagDelimiter[4] = "#";
char g_iniSectionName[8] = "main";
char g_iniTagCloseMarker[4] = "#";
char g_strIniKeyFormat[5] = "#%s#";
char g_strIniKeyFormatUnused[5] = "#%s#";
int g_dead40a = 0x40;
int g_dead40b = 0x40;
int g_dead40c = 0x40;
char g_deadFormat1[12] = "%d,%d,%d,%d";
char g_deadFormat2[15] = "%d,%d,%d,%d,%s";
char g_deadFormat3[12] = "%d,%d,%d,%d";
char g_deadFormat4[15] = "%d,%d,%d,%d,%s";
char g_deadFormat5[6] = "%d,%d";

static const char *__fastcall FindMarker(const char *text, const char *marker)
{
    const char *cursor = text;
    const char *savedMarker;
    int textLen;
    int markerLen;
    int scanPos;
    int remainingLength;
    if (!text || !marker)
        goto fail;
    savedMarker = marker;
    if (!strlen(text))
        goto fail;
    textLen = (int)strlen(text);
    markerLen = (int)strlen(marker);
    scanPos = 0;
    if (textLen > 0)
    {
        remainingLength = textLen;
        do
        {
            const char *matchStart = cursor;
            if (*cursor == *marker)
            {
                int matchedChars = 0;
                if (markerLen <= 0)
                    goto found;
                while (1)
                {
                    if (*cursor++ != *marker++)
                        break;
                    if (++matchedChars >= markerLen)
                        goto found;
                }
                marker = savedMarker;
                cursor = matchStart;
            }
            ++cursor;
            ++scanPos;
        } while (scanPos < textLen);
        goto fail;
    }
    if (remainingLength == 0)
        goto fail;
found:
    while (*cursor == ' ')
        ++cursor;
    return cursor;
fail:
    return 0;
}

TARGET_PATH::~TARGET_PATH()
{
}

TARGET_PATH::TARGET_PATH(const char *sub, const char *logic, const char *lang)
{
    GetCurrentDirectoryA(0xFF, m_dir);
    strcat(m_dir, "\\");

    if (logic)
        strcat(m_dir, logic);
    if (sub)
        strcat(m_dir, sub);

    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);

    m_ini[0] = 0;
    if (lang)
        sprintf(m_ini, g_strInterfaceIniPath, lang);
}

void TARGET_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    const char *cursor;

    memset(destination, 0, sizeof(destination));
    cursor = source;
    const char *marker = FindMarker(source, g_iniTagOpenMarker);
    if (marker)
    {
        char *iniFile = m_ini;
        do
        {
            strncat(destination, cursor, marker - cursor - 1);
            cursor = marker;
            char *dst = keyName;
            if (cursor && dst && g_iniTagDelimiter)
            {
                int remainingChars = (int)strlen(cursor) - 1;
                if (remainingChars >= 0)
                {
                    char delimiterChar = *g_iniTagDelimiter;
                    while (1)
                    {
                        if (*cursor == delimiterChar)
                            break;
                        *dst++ = *cursor++;
                        if (!remainingChars--)
                            break;
                    }
                }
                *dst = 0;
                if (remainingChars > 0)
                    ++cursor;
            }
            else
            {
                cursor = 0;
            }
            returned[0] = 0;
            GetPrivateProfileStringA(g_iniSectionName, keyName, Default.m_iniDefault, returned, 0x400, iniFile);
            strcat(destination, returned);
            marker = FindMarker(cursor, g_iniTagCloseMarker);
        } while (marker);

        if (cursor)
            strcat(destination, cursor);

        strcpy(source, destination);
    }
}

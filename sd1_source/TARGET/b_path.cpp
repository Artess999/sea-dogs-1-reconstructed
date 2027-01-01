#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "token_search.h"
#include "TARGET.h"

char g_iniTagDelimiter[] = "#";

static const char *__fastcall FindMarker(const char *text, const char *marker)
{
    return FindTokenAfterMarker(text, marker);
}

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *sub, const char *logic, const char *lang)
{
    GetCurrentDirectoryA(sizeof(m_dir) - 1, m_dir);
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
        sprintf(m_ini, "RESOURCE\\TEXTS\\%s\\INI\\interface.ini", lang);
}

void LOCALIZED_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char *marker = FindMarker(source, "#");
    if (marker)
    {
        const char *cursor = source;
        do
        {
            strncat(destination, cursor, marker - cursor - 1);
            cursor = marker;
            if (cursor && keyName && g_iniTagDelimiter)
            {
                int length = (int)strlen(cursor);
                char *dst = keyName;
                while (length--)
                {
                    if (*cursor == g_iniTagDelimiter[0])
                        break;
                    *dst++ = *cursor++;
                }
                *dst = 0;
                if (length > 0)
                    ++cursor;
            }
            else
            {
                cursor = 0;
            }
            returned[0] = 0;
            GetPrivateProfileStringA("main", keyName, Default.m_iniDefault, returned, sizeof(returned), m_ini);
            strcat(destination, returned);
            marker = FindMarker(cursor, "#");
        } while (marker);
        if (cursor)
            strcat(destination, cursor);
        strcpy(source, destination);
    }
}

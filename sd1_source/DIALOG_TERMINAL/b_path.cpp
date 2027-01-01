#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "DIALOG_TERMINAL.h"

static char g_iniKeyDelim[] = "#";
static char g_iniAtKeyDelim[] = "@";
char g_iniDefaultValues[DIALOG_TERMINAL_INI_DEFAULT_VALUE_CAPACITY];

static const char *__fastcall FindMarker(const char *text, const char *marker)
{
    const char *cursor = text;
    const char *markerStart;
    int textLength;
    int markerLength;
    int scanPos;
    int scanLength = 0;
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
    GetCurrentDirectoryA(sizeof(m_dir) - 1, m_dir);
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
        sprintf(m_ini, "RESOURCE\\TEXTS\\%s\\INI\\interface.ini", lang);
}

void LOCALIZED_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char iniValue[1024];
    memset(destination, 0, sizeof(destination));
    const char *marker = FindMarker(source, "#");
    if (marker)
    {
        const char *cursor = source;
        do
        {
            strncat(destination, cursor, marker - cursor - 1);
            cursor = marker;
            if (cursor && keyName && g_iniKeyDelim)
            {
                int length = (int)strlen(cursor);
                char *dst = keyName;
                while (length--)
                {
                    if (*cursor == g_iniKeyDelim[0])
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
            iniValue[0] = 0;
            GetPrivateProfileStringA("main", keyName, g_iniDefaultValues, iniValue, sizeof(iniValue), m_ini);
            strcat(destination, iniValue);
            marker = FindMarker(cursor, "#");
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
        sprintf(buffer, "#%s#", key);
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
    const char *marker = FindMarker(source, "@");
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
                int length = remaining;
                char *dst = keyName;
                --remaining;
                if (length != 0)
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
            GetPrivateProfileStringA(app, keyName, &g_iniDefaultValues[4], returned, sizeof(returned), m_dir);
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
            marker = FindMarker(afterKey, "@");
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
    char *localizedKey = m_key;
    GetPrivateProfileStringA(app, key, &g_iniDefaultValues[8], localizedKey, sizeof(m_key), m_dir);
    ResolveIni(localizedKey);
    ResolveAt(app, localizedKey);
    expandedValue[0] = 0;
    unsigned int expandedLength = 0;
    if (localizedKey)
    {
        for (unsigned int i = 0; i < strlen(localizedKey) + 1; ++i)
        {
            char ch = localizedKey[i];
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
        strcpy(localizedKey, expandedValue);
    }
    return localizedKey;
}

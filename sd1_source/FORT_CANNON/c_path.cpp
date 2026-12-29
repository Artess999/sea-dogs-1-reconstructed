#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "FORT_CANNON.h"
static char g_iniKeyDelim[4] = "#";

static int g_unusedConst64A = 0x40;
static int g_unusedConst64B = 0x40;
static int g_unusedConst64C = 0x40;
char g_defaultStrings[28];

static const char *__fastcall FindMarker(const char *text, const char *marker)
{
    const char *cursor = text;
    const char *markerOrigin;
    int textLength;
    int markerLength;
    int scanPosition;
    /*
     * Mirrors the reference's spilled-length tail test: spilledLength is
     * assigned the same non-empty length inside the loop guard and is only
     * read on the unreachable textLength <= 0 path (the earlier strlen guard
     * already rejected empty strings). VC6 emits C4700 for that dead path, but
     * this is the exact source shape that produces the reference 177-byte code.
     */
    int spilledLength;
    if (!text || !marker)
        goto fail;
    markerOrigin = marker;
    if (!strlen(text))
        goto fail;
    textLength = (int)strlen(text);
    markerLength = (int)strlen(marker);
    scanPosition = 0;
    if (textLength > 0)
    {
        spilledLength = textLength;
        do
        {
            const char *matchStart = cursor;
            if (*cursor == *marker)
            {
                int matchedChars = 0;
                if (markerLength <= 0)
                    goto found;
                while (1)
                {
                    if (*cursor++ != *marker++)
                        break;
                    if (++matchedChars >= markerLength)
                        goto found;
                }
                marker = markerOrigin;
                cursor = matchStart;
            }
            ++cursor;
            ++scanPosition;
        } while (scanPosition < textLength);
        goto fail;
    }
    if (spilledLength == 0)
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
        sprintf(m_ini, "RESOURCE\\TEXTS\\%s\\INI\\interface.ini", lang);
}

static __inline char *ExtractIniToken(const char *source, char *out, const char *delim)
{
    if (!source || !out || !delim)
        return 0;
    char *dst = out;
    int remaining = (int)strlen(source);
    while (remaining-- != 0)
    {
        if (*source == *delim)
            break;
        *dst++ = *source++;
    }
    *dst = 0;
    return remaining > 0 ? (char *)(source + 1) : (char *)source;
}

void LOCALIZED_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char *cursor = source;
    const char *marker = FindMarker(source, "#");
    if (marker)
    {
        do
        {
            strncat(destination, cursor, (size_t)(marker - cursor - 1));
            const char *next = ExtractIniToken(marker, keyName, g_iniKeyDelim);
            cursor = next;
            returned[0] = 0;
            GetPrivateProfileStringA("main", keyName, &g_defaultStrings[12], returned, 0x400, m_ini);
            strcat(destination, returned);
            marker = FindMarker(cursor, "#");
        } while (marker);
        if (cursor)
            strcat(destination, cursor);
        strcpy(source, destination);
    }
}

char *LOCALIZED_PATH::GetKey(const char *key)
{
    char *buf = m_key;
    *buf = 0;
    if (key)
    {
        sprintf(buf, "#%s#", key);
        ResolveIni(buf);
    }
    return buf;
}

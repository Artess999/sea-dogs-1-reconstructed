#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"

const char *__fastcall FindMarker(const char *text, const char *marker)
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

INTRO_PATH::~INTRO_PATH()
{
}

extern "C" void __fastcall IgnoreTextNotify(void *widget, dword user)
{
}

INTRO_PATH::INTRO_PATH(const char *file, const char *dir, const char *lang)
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

const char *INTRO_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char *scan = source;
    const char *result = FindMarker(source, g_iniHashMarker);
    const char *nextMarker = result;
    if (result)
    {
        do
        {
            strncat(destination, scan, nextMarker - scan - 1);
            scan = nextMarker;
            if (nextMarker && g_iniKeyDelim)
            {
                int len = (int)strlen(nextMarker) + 1;
                char *dst = keyName;
                int remaining = len - 2;
                if (len != 1)
                {
                    char delim = g_iniKeyDelim[0];
                    do
                    {
                        if (*scan == delim)
                            break;
                        *dst++ = *scan++;
                    } while (remaining--);
                }
                *dst = 0;
                if (remaining > 0)
                    ++scan;
            }
            else
            {
                scan = 0;
            }
            returned[0] = 0;
            GetPrivateProfileStringA(g_strIniAppName, keyName, g_defaultStrings, returned, 0x400, m_ini);
            strcat(destination, returned);
            nextMarker = FindMarker(scan, g_iniNextMarker);
        } while (nextMarker);
        if (scan)
            strcat(destination, scan);
        result = (const char *)(strlen(destination) + 1);
        memcpy(source, destination, (size_t)result);
    }
    return result;
}

const char *INTRO_PATH::ResolveAt(const char *app, char *source)
{
    char ReturnedString[1024];
    char expandedText[1024];
    char Destination[1024];
    char KeyName[1024];
    memset(Destination, 0, sizeof(Destination));
    const char *segmentStart = source;
    const char *result = FindMarker(source, g_atMarker);
    const char *marker = result;
    const char *markerCursor = 0;
    const char *nextSegment = 0;
    if (result)
    {
        while (1)
        {
            strncat(Destination, segmentStart, marker - segmentStart - 1);
            markerCursor = marker;
            if (marker && g_atKeyDelim)
            {
                unsigned int len = (unsigned int)strlen(marker) + 1;
                char *dst = KeyName;
                int remaining = (int)len - 2;
                if (len != 1)
                {
                    char delim = g_atKeyDelim[0];
                    do
                    {
                        if (*markerCursor == delim)
                            break;
                        *dst++ = *markerCursor++;
                    } while (remaining--);
                }
                *dst = 0;
                if (remaining > 0)
                    ++markerCursor;
            }
            else
            {
                markerCursor = 0;
            }
            nextSegment = markerCursor;
            GetPrivateProfileStringA(app, KeyName, &g_defaultStrings[4], ReturnedString, 0x400, m_ini);
            ResolveIni(ReturnedString);
            ResolveAt(app, ReturnedString);
            unsigned int outIndex = 0;
            expandedText[0] = 0;
            unsigned int charIndex = 0;
            if (strlen(ReturnedString) != (unsigned int)-1)
            {
                do
                {
                    char ch = ReturnedString[charIndex];
                    if (ch == 36)
                    {
                        strcat(expandedText, m_language);
                        outIndex = (unsigned int)strlen(expandedText);
                    }
                    else
                    {
                        expandedText[outIndex++] = ch;
                    }
                    ++charIndex;
                    expandedText[outIndex] = 0;
                } while (charIndex < strlen(ReturnedString) + 1);
            }
            strcpy(ReturnedString, expandedText);
            strcat(Destination, ReturnedString);
            marker = FindMarker(markerCursor, g_atNextMarker);
            if (!marker)
                break;
            segmentStart = nextSegment;
        }
        if (nextSegment)
            strcat(Destination, nextSegment);
        result = (const char *)(strlen(Destination) + 1);
        memcpy(source, Destination, (size_t)result);
    }
    return result;
}

char *INTRO_PATH::GetString(const char *app, const char *key)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, &g_defaultStrings[8], m_key, 0x400, m_dir);
    ResolveIni(m_key);
    ResolveAt(app, m_key);
    expanded[0] = 0;
    unsigned int out = 0;
    if (m_key)
    {
        const char *text = m_key;
        for (unsigned int i = 0; i < strlen(m_key) + 1; ++i)
        {
            char c = text[i];
            if (c == '$')
            {
                strcat(expanded, m_language);
                out = (unsigned int)strlen(expanded);
                expanded[out] = 0;
            }
            else
            {
                expanded[out++] = c;
                expanded[out] = 0;
            }
        }
        strcpy(m_key, expanded);
    }
    return m_key;
}

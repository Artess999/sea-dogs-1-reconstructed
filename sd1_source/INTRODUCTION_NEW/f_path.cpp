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
    int lengthCheck = 0;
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

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

extern "C" void __fastcall IgnoreTextNotify(void *widget, dword user)
{
}

static void CopyBoundedText(char *destination, size_t capacity, const char *source)
{
    if (!destination || capacity == 0)
    {
        return;
    }
    if (!source)
    {
        destination[0] = 0;
        return;
    }
    size_t length = strlen(source);
    if (length >= capacity)
    {
        length = capacity - 1;
    }
    memcpy(destination, source, length);
    destination[length] = 0;
}

static void AppendBoundedText(char *destination, size_t capacity, const char *source)
{
    if (!destination || capacity == 0 || !source)
    {
        return;
    }
    size_t used = strlen(destination);
    if (used >= capacity - 1)
    {
        return;
    }
    size_t available = capacity - 1 - used;
    size_t length = strlen(source);
    if (length > available)
    {
        length = available;
    }
    memcpy(destination + used, source, length);
    destination[used + length] = 0;
}

static void AppendBoundedTextCount(char *destination, size_t capacity, const char *source, int count)
{
    if (!destination || capacity == 0 || !source || count <= 0)
    {
        return;
    }
    size_t used = strlen(destination);
    if (used >= capacity - 1)
    {
        return;
    }
    size_t available = capacity - 1 - used;
    if ((size_t)count > available)
    {
        count = (int)available;
    }
    memcpy(destination + used, source, (size_t)count);
    destination[used + (size_t)count] = 0;
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *file, const char *dir, const char *lang)
{
    GetCurrentDirectoryA(sizeof(m_dir) - 1, m_dir);
    m_dir[sizeof(m_dir) - 1] = 0;
    AppendBoundedText(m_dir, sizeof(m_dir), "\\");

    if (dir)
        AppendBoundedText(m_dir, sizeof(m_dir), dir);
    if (file)
        AppendBoundedText(m_dir, sizeof(m_dir), file);

    m_language[0] = 0;
    if (lang)
        CopyBoundedText(m_language, sizeof(m_language), lang);

    m_ini[0] = 0;
    if (lang)
    {
        _snprintf(m_ini, sizeof(m_ini), "RESOURCE\\TEXTS\\%s\\INI\\interface.ini", lang);
        m_ini[sizeof(m_ini) - 1] = 0;
    }
}

static __inline const char *ExtractIniToken(const char *source, char *out, size_t capacity, const char *delim)
{
    if (!source || !out || !delim || capacity == 0)
    {
        return 0;
    }
    size_t keyLength = 0;
    const char *cursor = source;
    while (*cursor && *cursor != *delim && keyLength < capacity - 1)
    {
        out[keyLength++] = *cursor++;
    }
    out[keyLength] = 0;
    if (*cursor == *delim)
    {
        ++cursor;
    }
    return cursor;
}

void LOCALIZED_PATH::ResolveIni(char *source)
{
    if (!source)
    {
        return;
    }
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
            AppendBoundedTextCount(destination, sizeof(destination), cursor, marker - cursor - 1);
            const char *next = ExtractIniToken(marker, keyName, sizeof(keyName), g_iniKeyDelim);
            cursor = next;
            returned[0] = 0;
            GetPrivateProfileStringA("main", keyName, g_defaultStrings, returned, sizeof(returned), m_ini);
            AppendBoundedText(destination, sizeof(destination), returned);
            marker = FindMarker(cursor, "#");
        } while (marker);
        if (cursor)
            AppendBoundedText(destination, sizeof(destination), cursor);
        CopyBoundedText(source, sizeof(destination), destination);
    }
}

void LOCALIZED_PATH::ResolveAt(const char *app, char *source)
{
    if (!source)
    {
        return;
    }
    char ReturnedString[1024];
    char expandedText[1024];
    char Destination[1024];
    char KeyName[1024];
    memset(Destination, 0, sizeof(Destination));
    const char *segmentStart = source;
    const char *marker = FindMarker(segmentStart, "@");
    const char *afterKey = 0;
    const char *segmentResume = 0;
    if (marker)
    {
        while (marker)
        {
            AppendBoundedTextCount(Destination, sizeof(Destination), segmentStart, marker - segmentStart - 1);
            const char *keyCursor = marker;
            if (keyCursor && g_atKeyDelim)
            {
                int length = (int)strlen(marker);
                int keyLength = 0;
                while (keyLength < length && keyCursor[keyLength] != g_atKeyDelim[0]
                       && keyLength < (int)sizeof(KeyName) - 1)
                {
                    ++keyLength;
                }
                memcpy(KeyName, keyCursor, (size_t)keyLength);
                KeyName[keyLength] = 0;
                keyCursor += keyLength;
                if (*keyCursor == g_atKeyDelim[0])
                {
                    ++keyCursor;
                }
                afterKey = keyCursor;
                segmentResume = afterKey;
            }
            else
            {
                KeyName[0] = 0;
                afterKey = 0;
                segmentResume = afterKey;
            }
            GetPrivateProfileStringA(app, KeyName, &g_defaultStrings[4], ReturnedString, sizeof(ReturnedString), m_dir);
            ResolveIni(ReturnedString);
            ResolveAt(app, ReturnedString);
            unsigned int outIndex = 0;
            expandedText[0] = 0;
            for (unsigned int charIndex = 0; charIndex < strlen(ReturnedString) + 1; ++charIndex)
            {
                char ch = ReturnedString[charIndex];
                if (ch == '$')
                {
                    AppendBoundedText(expandedText, sizeof(expandedText), m_language);
                    outIndex = (unsigned int)strlen(expandedText);
                }
                else if (outIndex + 1 < sizeof(expandedText))
                {
                    expandedText[outIndex++] = ch;
                    expandedText[outIndex] = 0;
                }
            }
            CopyBoundedText(ReturnedString, sizeof(ReturnedString), expandedText);
            AppendBoundedText(Destination, sizeof(Destination), ReturnedString);
            marker = FindMarker(afterKey, "@");
            if (marker)
            {
                segmentStart = afterKey;
            }
        }
        if (segmentResume)
            AppendBoundedText(Destination, sizeof(Destination), segmentResume);
        CopyBoundedText(source, sizeof(Destination), Destination);
    }
}

char *LOCALIZED_PATH::GetString(const char *app, const char *key)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, &g_defaultStrings[8], m_key, sizeof(m_key), m_dir);
    ResolveIni(m_key);
    ResolveAt(app, m_key);
    expanded[0] = 0;
    unsigned int out = 0;
    const char *text = m_key;
    for (unsigned int i = 0; i < strlen(m_key) + 1; ++i)
    {
        char ch = text[i];
        if (ch == '$')
        {
            AppendBoundedText(expanded, sizeof(expanded), m_language);
            out = (unsigned int)strlen(expanded);
            expanded[out] = 0;
        }
        else if (out + 1 < sizeof(expanded))
        {
            expanded[out++] = ch;
            expanded[out] = 0;
        }
    }
    CopyBoundedText(m_key, sizeof(m_key), expanded);
    return m_key;
}

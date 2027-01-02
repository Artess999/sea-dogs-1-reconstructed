#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "DIALOG_TERMINAL.h"

static char g_iniKeyDelim[] = "#";
static char g_iniAtKeyDelim[] = "@";
char g_iniDefaultValues[DIALOG_TERMINAL_INI_DEFAULT_VALUE_CAPACITY];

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

void LOCALIZED_PATH::ResolveIni(char *source)
{
    if (!source)
    {
        return;
    }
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
            AppendBoundedTextCount(destination, sizeof(destination), cursor, marker - cursor - 1);
            const char *keyCursor = marker;
            if (keyCursor && g_iniKeyDelim)
            {
                int length = (int)strlen(keyCursor);
                int keyLength = 0;
                while (keyLength < length && keyCursor[keyLength] != g_iniKeyDelim[0]
                       && keyLength < (int)sizeof(keyName) - 1)
                {
                    ++keyLength;
                }
                memcpy(keyName, keyCursor, (size_t)keyLength);
                keyName[keyLength] = 0;
                keyCursor += keyLength;
                if (*keyCursor == g_iniKeyDelim[0])
                {
                    ++keyCursor;
                }
            }
            else
            {
                keyName[0] = 0;
                keyCursor = 0;
            }
            cursor = keyCursor;
            iniValue[0] = 0;
            GetPrivateProfileStringA("main", keyName, g_iniDefaultValues, iniValue, sizeof(iniValue), m_ini);
            AppendBoundedText(destination, sizeof(destination), iniValue);
            marker = FindMarker(cursor, "#");
        } while (marker);
        if (cursor)
            AppendBoundedText(destination, sizeof(destination), cursor);
        CopyBoundedText(source, sizeof(destination), destination);
    }
}

void LOCALIZED_PATH::ResolveKey(char *buffer, const char *key)
{
    if (buffer && key)
    {
        char keyBuffer[LOCALIZED_PATH_KEY_CAPACITY];
        _snprintf(keyBuffer, sizeof(keyBuffer), "#%s#", key);
        keyBuffer[sizeof(keyBuffer) - 1] = 0;
        ResolveIni(keyBuffer);
        CopyBoundedText(buffer, DIALOG_TERMINAL_TEXT_CAPACITY, keyBuffer);
    }
}

#pragma warning(push)
#pragma warning(disable : 4716)

void LOCALIZED_PATH::ResolveAt(const char *app, char *source)
{
    if (!source)
    {
        return;
    }
    char returned[1024];
    char expanded[1024];
    char destination[1024];
    char keyName[1024];
    memset(destination, 0, sizeof(destination));
    const char *segmentStart = source;
    const char *marker = FindMarker(source, "@");
    const char *afterKey = 0;
    const char *segmentResume = 0;
    if (marker)
    {
        while (1)
        {
            AppendBoundedTextCount(destination, sizeof(destination), segmentStart, marker - segmentStart - 1);
            const char *keyCursor = marker;
            if (keyCursor && g_iniAtKeyDelim)
            {
                int length = (int)strlen(marker);
                int keyLength = 0;
                while (keyLength < length && keyCursor[keyLength] != g_iniAtKeyDelim[0]
                       && keyLength < (int)sizeof(keyName) - 1)
                {
                    ++keyLength;
                }
                memcpy(keyName, keyCursor, (size_t)keyLength);
                keyName[keyLength] = 0;
                keyCursor += keyLength;
                if (*keyCursor == g_iniAtKeyDelim[0])
                {
                    ++keyCursor;
                }
                afterKey = keyCursor;
                segmentResume = afterKey;
            }
            else
            {
                keyName[0] = 0;
                afterKey = 0;
                segmentResume = afterKey;
            }
            GetPrivateProfileStringA(app, keyName, &g_iniDefaultValues[4], returned, sizeof(returned), m_dir);
            ResolveIni(returned);
            ResolveAt(app, returned);
            unsigned int expandedLength = 0;
            expanded[0] = 0;
            for (unsigned int charIndex = 0; charIndex < strlen(returned) + 1; ++charIndex)
            {
                char ch = returned[charIndex];
                if (ch == 36)
                {
                    AppendBoundedText(expanded, sizeof(expanded), m_language);
                    expandedLength = (unsigned int)strlen(expanded);
                }
                else if (expandedLength + 1 < sizeof(expanded))
                {
                    expanded[expandedLength++] = ch;
                    expanded[expandedLength] = 0;
                }
            }
            CopyBoundedText(returned, sizeof(returned), expanded);
            AppendBoundedText(destination, sizeof(destination), returned);
            marker = FindMarker(afterKey, "@");
            if (!marker)
                break;
            segmentStart = afterKey;
        }
        if (segmentResume)
            AppendBoundedText(destination, sizeof(destination), segmentResume);
        CopyBoundedText(source, sizeof(destination), destination);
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
    for (unsigned int i = 0; i < strlen(localizedKey) + 1; ++i)
    {
        char ch = localizedKey[i];
        if (ch == '$')
        {
            AppendBoundedText(expandedValue, sizeof(expandedValue), m_language);
            expandedLength = (unsigned int)strlen(expandedValue);
            expandedValue[expandedLength] = 0;
        }
        else if (expandedLength + 1 < sizeof(expandedValue))
        {
            expandedValue[expandedLength++] = ch;
            expandedValue[expandedLength] = 0;
        }
    }
    CopyBoundedText(localizedKey, sizeof(m_key), expandedValue);
    return localizedKey;
}

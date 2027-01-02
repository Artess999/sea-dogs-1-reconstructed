#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "token_search.h"
#include "RANSACK.h"
#include "RANSACK_path.h"

enum
{
    RANSACK_PATH_OUTPUT_CAPACITY = 1024
};

char g_templateDefault[RANSACK_INI_DEFAULT_VALUE_CAPACITY];

const char *__fastcall RansackFindToken(const char *text, const char *token)
{
    return FindTokenAfterMarker(text, token);
}

RansackPath::RansackPath(const char *file, const char *dir, const char *lang)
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

    m_interface[0] = 0;
    if (lang)
        sprintf(m_interface, "RESOURCE\\TEXTS\\%s\\INI\\interface.ini", lang);
}

RansackPath::~RansackPath()
{
}

static __inline const char *SplitPathToken(const char *source, char *out, const char *delim)
{
    if (!source || !out || !delim)
        return 0;
    char *dst = out;
    int remaining = (int)strlen(source);
    while (remaining--)
    {
        if (*source == *delim)
            break;
        *dst++ = *source++;
    }
    *dst = 0;
    return remaining > 0 ? source + 1 : source;
}

static void CopyBoundedText(char *destination, int capacity, const char *source)
{
    if (!destination || capacity <= 0)
    {
        return;
    }
    int length = source ? (int)strlen(source) : 0;
    if (length >= capacity)
    {
        length = capacity - 1;
    }
    if (length > 0)
    {
        memcpy(destination, source, (size_t)length);
    }
    destination[length] = 0;
}

static void AppendBoundedText(char *destination, int capacity, const char *source)
{
    if (!destination || capacity <= 0 || !source)
    {
        return;
    }
    int used = (int)strlen(destination);
    if (used >= capacity - 1)
    {
        return;
    }
    int available = capacity - 1 - used;
    int length = (int)strlen(source);
    if (length > available)
    {
        length = available;
    }
    if (length > 0)
    {
        memcpy(destination + used, source, (size_t)length);
    }
    destination[used + length] = 0;
}

static void AppendBoundedTextCount(char *destination, int capacity, const char *source, int count)
{
    if (!destination || capacity <= 0 || !source || count <= 0)
    {
        return;
    }
    int used = (int)strlen(destination);
    if (used >= capacity - 1)
    {
        return;
    }
    int available = capacity - 1 - used;
    if (count > available)
    {
        count = available;
    }
    memcpy(destination + used, source, (size_t)count);
    destination[used + count] = 0;
}

static void ExpandLanguageTokens(const char *source, const char *language, char *out, int capacity)
{
    if (!out || capacity <= 0)
    {
        return;
    }
    int outCount = 0;
    if (source)
    {
        for (const char *cursor = source; *cursor; ++cursor)
        {
            if (*cursor == '$')
            {
                if (language)
                {
                    for (const char *lang = language; *lang && outCount < capacity - 1; ++lang)
                    {
                        out[outCount++] = *lang;
                    }
                }
            }
            else if (outCount < capacity - 1)
            {
                out[outCount++] = *cursor;
            }
        }
    }
    out[outCount] = 0;
}

void RansackPath::ResolveTemplate(char *source)
{
    char destination[RANSACK_PATH_OUTPUT_CAPACITY];
    char keyName[RANSACK_PATH_OUTPUT_CAPACITY];
    char returned[RANSACK_PATH_OUTPUT_CAPACITY];
    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *cursor = RansackFindToken(source, "#");
    if (cursor)
    {
        do
        {
            strncat(destination, segment, (size_t)(cursor - segment - 1));
            const char *next = SplitPathToken(cursor, keyName, &g_templateDelimiter);
            segment = next;
            returned[0] = 0;
            GetPrivateProfileStringA("main", keyName, g_templateDefault, returned, sizeof(returned), m_interface);
            strcat(destination, returned);
            cursor = RansackFindToken(segment, "#");
        } while (cursor);
        if (segment)
            strcat(destination, segment);
        strcpy(source, destination);
    }
}

void RansackPath::ResolveKey(char *buffer, const char *token)
{
    if (buffer && token)
    {
        sprintf(buffer, "#%s#", token);
        ResolveTemplate(buffer);
    }
}

const char *RansackPath::ResolveApp(const char *app, char *source)
{
    char returned[RANSACK_PATH_OUTPUT_CAPACITY];
    char destination[RANSACK_PATH_OUTPUT_CAPACITY];
    char expanded[RANSACK_PATH_OUTPUT_CAPACITY];
    char keyName[RANSACK_PATH_OUTPUT_CAPACITY];
    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *cursor = RansackFindToken(source, "@");
    if (!cursor)
    {
        return 0;
    }
    {
        do
        {
            AppendBoundedTextCount(destination, sizeof(destination), segment, (int)(cursor - segment - 1));
            const char *next = SplitPathToken(cursor, keyName, &g_appDelimiter);
            segment = next;
            GetPrivateProfileStringA(app, keyName, g_readKeyDefault, returned, sizeof(returned), m_dir);
            ResolveTemplate(returned);
            ResolveApp(app, returned);
            ExpandLanguageTokens(returned, m_language, expanded, sizeof(expanded));
            CopyBoundedText(returned, sizeof(returned), expanded);
            AppendBoundedText(destination, sizeof(destination), returned);
            cursor = RansackFindToken(next, "@");
        } while (cursor);
        if (segment)
            AppendBoundedText(destination, sizeof(destination), segment);
        CopyBoundedText(source, RANSACK_PATH_OUTPUT_CAPACITY, destination);
    }
    return source;
}

void RansackPath::ReadKey(const char *app, const char *key, char *out, int outCapacity)
{
    if (!out || outCapacity <= 0)
    {
        return;
    }
    char resolved[RANSACK_PATH_OUTPUT_CAPACITY];
    int readSize = outCapacity < (int)sizeof(resolved) ? outCapacity : (int)sizeof(resolved);
    resolved[0] = 0;
    GetPrivateProfileStringA(app, key, g_readKeyDefault, resolved, readSize, m_dir);
    ResolveTemplate(resolved);
    ResolveApp(app, resolved);
    ExpandLanguageTokens(resolved, m_language, out, outCapacity);
}

char *RansackPath::GetKey(const char *app, const char *key)
{
    char expanded[RANSACK_PATH_OUTPUT_CAPACITY];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, sizeof(m_value), m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    ExpandLanguageTokens(m_value, m_language, expanded, sizeof(expanded));
    strcpy(m_value, expanded);
    return m_value;
}

void RansackPath::GetKeyInto(const char *app, const char *key, char *source, int sourceCapacity)
{
    if (!source || sourceCapacity <= 0)
    {
        return;
    }
    char expanded[RANSACK_PATH_OUTPUT_CAPACITY];
    char unescaped[RANSACK_PATH_OUTPUT_CAPACITY];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, sizeof(m_value), m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    ExpandLanguageTokens(m_value, m_language, expanded, sizeof(expanded));

    int out = 0;
    unsigned int i = 0;
    for (; expanded[i];)
    {
        char ch = expanded[i];
        if (ch == '\\' && expanded[i + 1] == 'n')
        {
            if (out < (int)sizeof(unescaped) - 1)
            {
                unescaped[out++] = '\n';
            }
            i += 2;
        }
        else
        {
            if (out < (int)sizeof(unescaped) - 1)
            {
                unescaped[out++] = ch;
            }
            ++i;
        }
    }
    unescaped[out] = 0;
    ResolveTemplate(unescaped);
    CopyBoundedText(source, sourceCapacity, unescaped);
}

void RansackPath::GetRectKey(const char *app, const char *key, int *out, float scaleX, float scaleY)
{
    char expanded[RANSACK_PATH_OUTPUT_CAPACITY];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, sizeof(m_value), m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    ExpandLanguageTokens(m_value, m_language, expanded, sizeof(expanded));
    int left = 0;
    int top = 0;
    int width = 0;
    int height = 0;
    sscanf(expanded, "%d,%d,%d,%d", &left, &top, &width, &height);
    out[0] = (int)(left * scaleX);
    out[1] = (int)(top * scaleY);
    out[2] = (int)((width + left) * scaleX);
    out[3] = (int)((height + top) * scaleY);
}

void RansackPath::GetIntList(const char *app, const char *key, int *out, int trailingDest)
{
    char expanded[RANSACK_PATH_OUTPUT_CAPACITY];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, sizeof(m_value), m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    ExpandLanguageTokens(m_value, m_language, expanded, sizeof(expanded));
    int left = 0;
    int top = 0;
    int width = 0;
    int height = 0;
    char trailing[256];
    trailing[0] = 0;
    int parsed = sscanf(expanded, "%d,%d,%d,%d,%255s", &left, &top, &width, &height, trailing);
    if (trailingDest && parsed >= 5)
    {
        strcpy((char *)trailingDest, trailing);
    }
    out[0] = left;
    out[1] = top;
    out[2] = width + left;
    out[3] = height + top;
}

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "RANSACK.h"
#include "RANSACK_path.h"

enum
{
    RANSACK_PATH_OUTPUT_CAPACITY = 1024
};

char g_templateDefault[RANSACK_INI_DEFAULT_VALUE_CAPACITY];

const char *__fastcall RansackFindToken(const char *text, const char *token)
{
    const char *cursor = text;
    const char *tokenBase;
    int textLength;
    int tokenLength;
    int index;
    int spilledLength;
    if (!text || !token)
        goto fail;
    tokenBase = token;
    if (!strlen(text))
        goto fail;
    textLength = (int)strlen(text);
    tokenLength = (int)strlen(token);
    index = 0;
    if (textLength > 0)
    {
        spilledLength = textLength;
        do
        {
            const char *start = cursor;
            if (*cursor == *token)
            {
                int matched = 0;
                if (tokenLength <= 0)
                    goto found;
                while (1)
                {
                    if (*cursor++ != *token++)
                        break;
                    if (++matched >= tokenLength)
                        goto found;
                }
                token = tokenBase;
                cursor = start;
            }
            ++cursor;
            ++index;
        } while (index < textLength);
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

#pragma warning(push)
#pragma warning(disable : 4716)
const char *RansackPath::ResolveApp(const char *app, char *source)
{
    char returned[RANSACK_PATH_OUTPUT_CAPACITY];
    char destination[RANSACK_PATH_OUTPUT_CAPACITY];
    char expanded[RANSACK_PATH_OUTPUT_CAPACITY];
    char keyName[RANSACK_PATH_OUTPUT_CAPACITY];
    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *cursor = RansackFindToken(source, "@");
    if (cursor)
    {
        do
        {
            strncat(destination, segment, (size_t)(cursor - segment - 1));
            const char *next = SplitPathToken(cursor, keyName, &g_appDelimiter);
            segment = next;
            GetPrivateProfileStringA(app, keyName, g_readKeyDefault, returned, sizeof(returned), m_dir);
            ResolveTemplate(returned);
            ResolveApp(app, returned);
            unsigned int out = 0;
            expanded[0] = 0;
            if (returned)
            {
                unsigned int in = 0;
                if (strlen(returned) + 1 != 0)
                {
                    do
                    {
                        char ch = returned[in];
                        if (ch == '$')
                        {
                            strcat(expanded, m_language);
                            out = (unsigned int)strlen(expanded);
                        }
                        else
                        {
                            expanded[out++] = ch;
                        }
                        expanded[out] = 0;
                        ++in;
                    } while (in < strlen(returned) + 1);
                }
                strcpy(returned, expanded);
            }
            strcat(destination, returned);
            cursor = RansackFindToken(next, "@");
        } while (cursor);
        if (segment)
            strcat(destination, segment);
        strcpy(source, destination);
    }
}

#pragma warning(pop)

void RansackPath::ReadKey(const char *app, const char *key, char *out)
{
    char expanded[RANSACK_PATH_OUTPUT_CAPACITY];
    GetPrivateProfileStringA(app, key, g_readKeyDefault, out, RANSACK_PATH_OUTPUT_CAPACITY, m_dir);
    ResolveTemplate(out);
    ResolveApp(app, out);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (out)
    {
        unsigned int in = 0;
        if (strlen(out) + 1 != 0)
        {
            do
            {
                char ch = out[in];
                if (ch == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                    expanded[outCount] = 0;
                }
                else
                {
                    expanded[outCount++] = ch;
                    expanded[outCount] = 0;
                }
                ++in;
            } while (in < strlen(out) + 1);
        }
        strcpy(out, expanded);
    }
}

char *RansackPath::GetKey(const char *app, const char *key)
{
    char expanded[RANSACK_PATH_OUTPUT_CAPACITY];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, sizeof(m_value), m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    unsigned int out = 0;
    expanded[0] = 0;
    if (m_value)
    {
        char *localizedKey = m_value;
        for (unsigned int in = 0; in < strlen(m_value) + 1; ++in)
        {
            char ch = localizedKey[in];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                out = (unsigned int)strlen(expanded);
                expanded[out] = 0;
            }
            else
            {
                expanded[out++] = ch;
                expanded[out] = 0;
            }
        }
        strcpy(m_value, expanded);
    }
    return m_value;
}

void RansackPath::GetKeyInto(const char *app, const char *key, char *source)
{
    char expanded[RANSACK_PATH_OUTPUT_CAPACITY];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, sizeof(m_value), m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (m_value)
    {
        char *localizedKey = m_value;
        for (unsigned int in = 0; in < strlen(m_value) + 1; ++in)
        {
            char ch = localizedKey[in];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outCount = (unsigned int)strlen(expanded);
                expanded[outCount] = 0;
            }
            else
            {
                expanded[outCount++] = ch;
                expanded[outCount] = 0;
            }
        }
        strcpy(m_value, expanded);
    }

    int out = 0;
    unsigned int i = 0;
    source[0] = 0;
    do
    {
        char ch = m_value[i];
        if (ch == '\\' && m_value[i + 1] == 'n')
        {
            source[out++] = '\n';
            i += 2;
        }
        else
        {
            source[out++] = ch;
            ++i;
        }
    } while (i < strlen(m_value));
    source[out] = 0;
    ResolveTemplate(source);
}

void RansackPath::GetRectKey(const char *app, const char *key, int *out, float scaleX, float scaleY)
{
    char expanded[RANSACK_PATH_OUTPUT_CAPACITY];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, sizeof(m_value), m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (m_value)
    {
        char *localizedKey = m_value;
        unsigned int in = 0;
        if (strlen(m_value) + 1 != 0)
        {
            do
            {
                char ch = localizedKey[in];
                if (ch == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                    expanded[outCount] = 0;
                }
                else
                {
                    expanded[outCount++] = ch;
                    expanded[outCount] = 0;
                }
                ++in;
            } while (in < strlen(m_value) + 1);
        }
        strcpy(m_value, expanded);
    }
    int left, top, width, height;
    sscanf(m_value, "%d,%d,%d,%d", &left, &top, &width, &height);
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
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (m_value)
    {
        char *localizedKey = m_value;
        for (unsigned int in = 0; in < strlen(m_value) + 1; ++in)
        {
            char ch = localizedKey[in];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outCount = (unsigned int)strlen(expanded);
                expanded[outCount] = 0;
            }
            else
            {
                expanded[outCount++] = ch;
                expanded[outCount] = 0;
            }
        }
        strcpy(m_value, expanded);
    }
    int left, top, width, height;
    sscanf(m_value, "%d,%d,%d,%d,%s", &left, &top, &width, &height, (char *)trailingDest);
    out[0] = left;
    out[1] = top;
    out[2] = width + left;
    out[3] = height + top;
}

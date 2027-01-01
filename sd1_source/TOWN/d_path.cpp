#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "TOWN.h"

const char *__fastcall TWN_FindToken(const char *text, const char *token)
{
    const char *cursor = text;
    const char *tokenOrigin;
    int textLength;
    int tokenLength;
    int scanPosition;
    int spilledLength = 0;
    if (!text || !token)
        goto fail;
    tokenOrigin = token;
    if (!strlen(text))
        goto fail;
    textLength = (int)strlen(text);
    tokenLength = (int)strlen(token);
    scanPosition = 0;
    if (textLength > 0)
    {
        spilledLength = textLength;
        do
        {
            const char *matchStart = cursor;
            if (*cursor == *token)
            {
                int matchedChars = 0;
                if (tokenLength <= 0)
                    goto found;
                while (1)
                {
                    if (*cursor++ != *token++)
                        break;
                    if (++matchedChars >= tokenLength)
                        goto found;
                }
                token = tokenOrigin;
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

static __inline const char *SplitPathToken(const char *source, char *out, const char *delim)
{
    if (!source || !out || !delim)
        return 0;
    char *dst = out;
    int length = (int)strlen(source);
    while (length--)
    {
        char delimiter = *delim;
        if (*source == delimiter)
            break;
        *dst++ = *source++;
    }
    *dst = 0;
    return length > 0 ? source + 1 : source;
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

void LOCALIZED_PATH::ResolveTemplate(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *cursor = TWN_FindToken(source, "#");
    if (cursor)
    {
        do
        {
            strncat(destination, segment, (size_t)(cursor - segment - 1));
            const char *next = SplitPathToken(cursor, keyName, &g_templateDelimiter);
            segment = next;
            returned[0] = 0;
            GetPrivateProfileStringA("main", keyName, g_templateDefault, returned, sizeof(returned), m_ini);
            strcat(destination, returned);
            cursor = TWN_FindToken(segment, "#");
        } while (cursor);
        if (segment)
            strcat(destination, segment);
        strcpy(source, destination);
    }
}

void LOCALIZED_PATH::ResolveKey(char *buffer, const char *token)
{
    if (buffer && token)
    {
        sprintf(buffer, "#%s#", token);
        ResolveTemplate(buffer);
    }
}

void LOCALIZED_PATH::GetText(char *source)
{
    if (!source)
        return;
    ResolveTemplate(source);
    strcpy(m_key, source);
    int out = 0;
    source[0] = 0;
    unsigned int i = 0;
    do
    {
        char ch = m_key[i];
        if (ch == '\\' && m_key[i + 1] == 'n')
        {
            source[out++] = '\n';
            i += 2;
        }
        else
        {
            source[out++] = ch;
            ++i;
        }
    } while (i < strlen(m_key));
    source[out] = 0;
}

void LOCALIZED_PATH::ResolveApp(const char *app, char *source)
{
    char returned[1024];
    char destination[1024];
    char expanded[1024];
    char keyName[1024];
    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *cursor = TWN_FindToken(source, "@");
    if (!cursor)
        return;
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
            for (unsigned int in = 0; in < strlen(returned) + 1; ++in)
            {
                next = segment;
                char ch = returned[in];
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
            strcpy(returned, expanded);
        }
        strcat(destination, returned);
        cursor = TWN_FindToken(next, "@");
    } while (cursor);
    if (segment)
        strcat(destination, segment);
    strcpy(source, destination);
}

void LOCALIZED_PATH::ReadKey(const char *app, const char *key, char *out)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, g_readKeyDefault, out, sizeof(m_key), m_dir);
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

char *LOCALIZED_PATH::GetKey(const char *app, const char *key)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_key, sizeof(m_key), m_dir);
    ResolveTemplate(m_key);
    ResolveApp(app, m_key);
    unsigned int out = 0;
    expanded[0] = 0;
    if (m_key)
    {
        char *localizedKey = m_key;
        for (unsigned int in = 0; in < strlen(m_key) + 1; ++in)
        {
            char sourceChar = localizedKey[in];
            if (sourceChar == '$')
            {
                strcat(expanded, m_language);
                out = (unsigned int)strlen(expanded);
                expanded[out] = 0;
            }
            else
            {
                expanded[out++] = sourceChar;
                expanded[out] = 0;
            }
        }
        strcpy(m_key, expanded);
    }
    return m_key;
}

void LOCALIZED_PATH::GetKey(const char *app, const char *key, char *source)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_key, sizeof(m_key), m_dir);
    ResolveTemplate(m_key);
    ResolveApp(app, m_key);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (m_key)
    {
        char *localizedKey = m_key;
        for (unsigned int in = 0; in < strlen(m_key) + 1; ++in)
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
        strcpy(m_key, expanded);
    }

    int out = 0;
    unsigned int i = 0;
    source[0] = 0;
    do
    {
        char sourceChar = m_key[i];
        if (sourceChar == '\\' && m_key[i + 1] == 'n')
        {
            source[out++] = '\n';
            i += 2;
        }
        else
        {
            source[out++] = sourceChar;
            ++i;
        }
    } while (i < strlen(m_key));
    source[out] = 0;
    ResolveTemplate(source);
}

void LOCALIZED_PATH::GetRectKey(const char *app, const char *key, int *out, float scaleX, float scaleY)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_key, sizeof(m_key), m_dir);
    ResolveTemplate(m_key);
    ResolveApp(app, m_key);
    unsigned int outCount = 0;
    expanded[0] = 0;
    char *localizedKey = m_key;
    if (localizedKey)
    {
        unsigned int in = 0;
        if (strlen(localizedKey) + 1 != 0)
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
            } while (in < strlen(m_key) + 1);
        }
        strcpy(m_key, expanded);
    }
    int left;
    int top;
    int width;
    int height;
    sscanf(m_key, "%d,%d,%d,%d", &left, &top, &width, &height);
    out[0] = (int)(left * scaleX);
    out[1] = (int)(top * scaleY);
    out[2] = (int)((width + left) * scaleX);
    out[3] = (int)((height + top) * scaleY);
}

void LOCALIZED_PATH::GetIntList(const char *app, const char *key, int *out, int trailingDest)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_key, sizeof(m_key), m_dir);
    ResolveTemplate(m_key);
    ResolveApp(app, m_key);
    unsigned int outCount = 0;
    expanded[0] = 0;
    char *localizedKey = m_key;
    if (localizedKey)
    {
        unsigned int in = 0;
        if (strlen(localizedKey) + 1 != 0)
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
            } while (in < strlen(m_key) + 1);
        }
        strcpy(m_key, expanded);
    }
    int left;
    int top;
    int width;
    int height;
    char *trailing = (char *)trailingDest;
    sscanf(m_key, "%d,%d,%d,%d,%s", &left, &top, &width, &height, trailing);
    out[0] = left;
    out[1] = top;
    out[2] = width + left;
    out[3] = height + top;
}

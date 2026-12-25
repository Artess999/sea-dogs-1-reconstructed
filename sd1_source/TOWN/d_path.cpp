#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "TOWN.h"

// 0x1000BA60
// Find the first occurrence of token in text.  On success returns the
// character following the token with leading spaces skipped.
const char *__fastcall TWN_FindToken(const char *text, const char *token)
{
    const char *cursor = text;
    const char *tokenOrigin;
    int textLength;
    int tokenLength;
    int scanPosition;
    /*
     * Mirrors the reference's spilled-length tail test: spilledLength is
     * assigned the same non-empty length inside the loop guard and is only
     * read on the unreachable textLength <= 0 path (the earlier strlen
     * guard already rejected empty strings). VC6 emits C4700 for that dead
     * path, but this is the exact source shape that produces the reference
     * 177-byte code.
     */
    int spilledLength;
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

static __inline const char *SplitPathToken(const char *s, char *out, const char *delim)
{
    if (!s || !out || !delim)
        return 0;
    char *dst = out;
    int length = (int)strlen(s);
    while (length--)
    {
        char delimiter = *delim;
        if (*s == delimiter)
            break;
        *dst++ = *s++;
    }
    *dst = 0;
    return length > 0 ? s + 1 : s;
}

TWN_PATH::~TWN_PATH()
{
}

// 0x1000BB20
TWN_PATH::TWN_PATH(const char *file, const char *dir, const char *lang)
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

    m_interface[0] = 0;
    if (lang)
        sprintf(m_interface, g_strResourceTextsIniInterfaceIni, lang);
}

// 0x1000BC00
// Expand #key# tokens from the localized interface.ini file.
void TWN_PATH::ResolveTemplate(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *p = TWN_FindToken(source, g_templateOpenMarker);
    if (p)
    {
        do
        {
            strncat(destination, segment, (size_t)(p - segment - 1));
            const char *next = SplitPathToken(p, keyName, &g_templateDelimiter);
            segment = next;
            returned[0] = 0;
            GetPrivateProfileStringA(g_strIniAppName, keyName, g_templateDefault, returned, 0x400, m_interface);
            strcat(destination, returned);
            p = TWN_FindToken(segment, g_templateCloseMarker);
        } while (p);
        if (segment)
            strcat(destination, segment);
        strcpy(source, destination);
    }
}

// 0x1000BD80
void TWN_PATH::ResolveKey(char *buffer, const char *token)
{
    if (buffer && token)
    {
        sprintf(buffer, g_strFormatHashStrHash, token);
        ResolveTemplate(buffer);
    }
}

// 0x1000F270
void TWN_PATH::ResolveText(char *source)
{
    if (!source)
        return;
    ResolveTemplate(source);
    strcpy(m_value, source);
    int out = 0;
    source[0] = 0;
    unsigned int i = 0;
    do
    {
        char c = m_value[i];
        if (c == '\\' && m_value[i + 1] == 'n')
        {
            source[out++] = '\n';
            i += 2;
        }
        else
        {
            source[out++] = c;
            ++i;
        }
    } while (i < strlen(m_value));
    source[out] = 0;
}

// 0x1000BDB0
// Expand @key@ tokens from the main INI file (m_dir).
const char *TWN_PATH::ResolveApp(const char *app, char *source)
{
    char returned[1024];
    char destination[1024];
    char expanded[1024];
    char keyName[1024];
    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *p = TWN_FindToken(source, g_appOpenMarker);
    if (!p)
        return 0;
    do
    {
        strncat(destination, segment, (size_t)(p - segment - 1));
        const char *next = SplitPathToken(p, keyName, &g_appDelimiter);
        segment = next;
        GetPrivateProfileStringA(app, keyName, g_readKeyDefault, returned, 0x400, m_dir);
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
                    char c = returned[in];
                    if (c == '$')
                    {
                        strcat(expanded, m_language);
                        out = (unsigned int)strlen(expanded);
                    }
                    else
                    {
                        expanded[out++] = c;
                    }
                    expanded[out] = 0;
                    ++in;
                } while (in < strlen(returned) + 1);
            }
            strcpy(returned, expanded);
        }
        strcat(destination, returned);
        p = TWN_FindToken(next, g_appCloseMarker);
    } while (p);
    if (segment)
        strcat(destination, segment);
    strcpy(source, destination);
}

// 0x1000eee0
void TWN_PATH::ReadKey(const char *app, const char *key, char *out)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, g_readKeyDefault, out, 0x400, m_dir);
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
                char c = out[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                    expanded[outCount] = 0;
                }
                else
                {
                    expanded[outCount++] = c;
                    expanded[outCount] = 0;
                }
                ++in;
            } while (in < strlen(out) + 1);
        }
        strcpy(out, expanded);
    }
}

// 0x1000C130
char *TWN_PATH::GetKey(const char *app, const char *key)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, 0x400, m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    unsigned int out = 0;
    expanded[0] = 0;
    if (m_value)
    {
        unsigned int in = 0;
        if (strlen(m_value) + 1 != 0)
        {
            do
            {
                char c = m_value[in];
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
                ++in;
            } while (in < strlen(m_value) + 1);
        }
        strcpy(m_value, expanded);
    }
    return m_value;
}

// 0x1000C250
void TWN_PATH::GetKeyInto(const char *app, const char *key, char *source)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, 0x400, m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (m_value)
    {
        unsigned int in = 0;
        if (strlen(m_value) + 1 != 0)
        {
            do
            {
                char c = m_value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                    expanded[outCount] = 0;
                }
                else
                {
                    expanded[outCount++] = c;
                    expanded[outCount] = 0;
                }
                ++in;
            } while (in < strlen(m_value) + 1);
        }
        strcpy(m_value, expanded);
    }

    int out = 0;
    unsigned int i = 0;
    source[0] = 0;
    do
    {
        char c = m_value[i];
        if (c == '\\' && m_value[i + 1] == 'n')
        {
            source[out++] = '\n';
            i += 2;
        }
        else
        {
            source[out++] = c;
            ++i;
        }
    } while (i < strlen(m_value));
    source[out] = 0;
    ResolveTemplate(source);
}

// 0x1000C3B0
void TWN_PATH::GetRectKey(const char *app, const char *key, int *out, float scaleX, float scaleY)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, 0x400, m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    char *value = m_value;
    if (value)
    {
        unsigned int in = 0;
        if (strlen(value) + 1 != 0)
        {
            do
            {
                char c = value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                    expanded[outCount] = 0;
                }
                else
                {
                    expanded[outCount++] = c;
                    expanded[outCount] = 0;
                }
                ++in;
            } while (in < strlen(m_value) + 1);
        }
        strcpy(m_value, expanded);
    }
    int left;
    int top;
    int width;
    int height;
    sscanf(m_value, g_strFormatInt4_2, &left, &top, &width, &height);
    out[0] = (int)(left * scaleX);
    out[1] = (int)(top * scaleY);
    out[2] = (int)((width + left) * scaleX);
    out[3] = (int)((height + top) * scaleY);
}

// 0x1000C550
void TWN_PATH::GetIntList(const char *app, const char *key, int *out, int trailingDest)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, g_getKeyDefault, m_value, 0x400, m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    char *value = m_value;
    if (value)
    {
        unsigned int in = 0;
        if (strlen(value) + 1 != 0)
        {
            do
            {
                char c = value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                    expanded[outCount] = 0;
                }
                else
                {
                    expanded[outCount++] = c;
                    expanded[outCount] = 0;
                }
                ++in;
            } while (in < strlen(m_value) + 1);
        }
        strcpy(m_value, expanded);
    }
    int left;
    int top;
    int width;
    int height;
    // The reference uses the fourth stack argument as the %s destination
    // pointer (callers pass 0 when no trailing token is expected).
    char *trailing = (char *)trailingDest;
    sscanf(m_value, g_strFormatInt4Str, &left, &top, &width, &height, trailing);
    out[0] = left;
    out[1] = top;
    out[2] = width + left;
    out[3] = height + top;
}

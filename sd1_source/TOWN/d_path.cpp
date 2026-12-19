#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "TOWN.h"

// 0x1000BA60
// Find the first occurrence of token in text.  On success returns the
// character following the token with leading spaces skipped.
const char * __fastcall TWN_FindToken(const char * text, const char * token)
{
    if (!text || !token)
        return 0;
    if (!strlen(text))
        return 0;

    const char * search = text;
    const char * tokenBase = token;
    unsigned int textSize = (unsigned int)strlen(text) + 1;
    int scanLimit = (int)textSize - 1;
    int tokenLength = (int)strlen(token);
    bool matched = false;

    for (int scanned = 0; scanned < scanLimit; ++scanned, ++search)
    {
        const char * start = search;
        token = tokenBase;
        if (*search == *token)
        {
            int matchedChars = 0;
            bool stop = false;
            while (matchedChars < tokenLength)
            {
                char tokenChar = *token;
                char textChar = *search;
                ++token;
                ++search;
                if (textChar != tokenChar)
                {
                    stop = true;
                    break;
                }
                ++matchedChars;
            }
            if (!stop && matchedChars >= tokenLength)
            {
                matched = true;
                break;
            }
            token = tokenBase;
            search = start;
        }
    }
    if (!matched)
        return 0;

    while (*search == ' ')
        ++search;
    return search;
}

TWN_PATH::~TWN_PATH()
{
}

// 0x1000BB20
TWN_PATH::TWN_PATH(const char * file, const char * dir, const char * lang)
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
        sprintf(m_interface, aResourceTextsS_2, lang);
}

// 0x1000BC00
// Expand #key# tokens from the localized interface.ini file.
const char * TWN_PATH::ResolveTemplate(char * source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char * segment = source;
    const char * p = TWN_FindToken(source, asc_1001CF00);
    const char * result = p;
    if (p)
    {
        do
        {
            strncat(destination, segment, (size_t)(p - segment - 1));
            segment = p;
            int len = (int)strlen(segment) + 1;
            char * dst = keyName;
            int remaining = len - 2;
            if (len != 1)
            {
                char delim = byte_1001CF04;
                do
                {
                    if (*segment == delim)
                        break;
                    *dst++ = *segment++;
                }
                while (remaining--);
            }
            *dst = 0;
            if (remaining > 0)
                ++segment;
            returned[0] = 0;
            GetPrivateProfileStringA(AppName, keyName, Default, returned,
                                     0x400, m_interface);
            strcat(destination, returned);
            p = TWN_FindToken(segment, asc_1001CF10);
            result = p;
        }
        while (p);
        if (segment)
            strcat(destination, segment);
        result = (const char *)(strlen(destination) + 1);
        memcpy(source, destination, (size_t)result);
    }
    return result;
}

// 0x1000BD80
void TWN_PATH::ResolveKey(char * buffer, const char * token)
{
    if (buffer && token)
    {
        sprintf(buffer, aS_6, token);
        ResolveTemplate(buffer);
    }
}

// 0x1000F270
void TWN_PATH::ResolveText(char * source)
{
    if (!source)
        return;
    ResolveTemplate(source);
    strcpy(m_value, source);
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
    }
    while (i < strlen(m_value));
    source[out] = 0;
}

// 0x1000BDB0
// Expand @key@ tokens from the main INI file (m_dir).
const char * TWN_PATH::ResolveApp(const char * app, char * source)
{
    char returned[1024];
    char expanded[1024];
    char destination[1024];
    char keyName[1024];
    memset(destination, 0, sizeof(destination));
    const char * segment = source;
    const char * p = TWN_FindToken(source, asc_1001CF24);
    const char * result = p;
    const char * next = 0;
    if (p)
    {
        while (1)
        {
            strncat(destination, segment, (size_t)(p - segment - 1));
            const char * keyPos = p;
            if (p)
            {
                int len = (int)strlen(p) + 1;
                char * dst = keyName;
                int remaining = len - 2;
                if (len != 1)
                {
                    char delim = byte_1001CF28;
                    do
                    {
                        if (*keyPos == delim)
                            break;
                        *dst++ = *keyPos++;
                    }
                    while (remaining--);
                }
                *dst = 0;
                if (remaining > 0)
                    ++keyPos;
                next = keyPos;
            }
            else
            {
                next = 0;
            }
            GetPrivateProfileStringA(app, keyName, byte_1001F598,
                                     returned, 0x400, m_dir);
            ResolveTemplate(returned);
            ResolveApp(app, returned);
            expanded[0] = 0;
            unsigned int out = 0;
            if (strlen(returned) != (unsigned int)-1)
            {
                unsigned int in = 0;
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
                }
                while (in <= strlen(returned));
            }
            strcpy(returned, expanded);
            strcat(destination, returned);
            p = TWN_FindToken(next, asc_1001CF2C);
            if (!p)
                break;
            segment = next;
        }
        if (next)
            strcat(destination, next);
        result = (const char *)(strlen(destination) + 1);
        memcpy(source, destination, (size_t)result);
    }
    return result;
}

// 0x1000C020
const char * TWN_PATH::ReadKey(const char * app, const char * key,
                                  char * out)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, byte_1001F598, out, 0x400, m_dir);
    ResolveTemplate(out);
    const char * result = ResolveApp(app, out);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (out)
    {
        unsigned int in = 0;
        if (strlen(out) != (unsigned int)-1)
        {
            do
            {
                char c = out[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                }
                else
                {
                    expanded[outCount++] = c;
                }
                expanded[outCount] = 0;
                ++in;
            }
            while (in < strlen(out) + 1);
        }
        result = (const char *)(strlen(expanded) + 1);
        memcpy(out, expanded, (size_t)result);
    }
    return result;
}

// 0x1000C130
char * TWN_PATH::GetKey(const char * app, const char * key)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, byte_1001F59C, m_value, 0x400, m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    unsigned int out = 0;
    expanded[0] = 0;
    if (m_value)
    {
        unsigned int in = 0;
        if (strlen(m_value) != (unsigned int)-1)
        {
            do
            {
                char c = m_value[in];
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
            }
            while (in < strlen(m_value) + 1);
        }
        strcpy(m_value, expanded);
    }
    return m_value;
}

// 0x1000C250
const char * TWN_PATH::GetKeyInto(const char * app, const char * key,
                                     char * source)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, byte_1001F59C, m_value, 0x400, m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (m_value)
    {
        unsigned int in = 0;
        if (strlen(m_value) != (unsigned int)-1)
        {
            do
            {
                char c = m_value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                }
                else
                {
                    expanded[outCount++] = c;
                }
                expanded[outCount] = 0;
                ++in;
            }
            while (in < strlen(m_value) + 1);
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
    }
    while (i < strlen(m_value));
    source[out] = 0;
    return ResolveTemplate(source);
}

// 0x1000C3B0
void TWN_PATH::GetRectKey(const char * app, const char * key, int * out,
                             float scaleX, float scaleY)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, byte_1001F59C, m_value, 0x400, m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (m_value)
    {
        unsigned int in = 0;
        if (strlen(m_value) != (unsigned int)-1)
        {
            do
            {
                char c = m_value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                }
                else
                {
                    expanded[outCount++] = c;
                }
                expanded[outCount] = 0;
                ++in;
            }
            while (in < strlen(m_value) + 1);
        }
        strcpy(m_value, expanded);
    }
    int left = 0;
    int top = 0;
    int width = 0;
    int height = 0;
    sscanf(m_value, aDDDD, &left, &top, &width, &height);
    out[0] = (int)(left * scaleX);
    out[1] = (int)(top * scaleY);
    out[2] = (int)((width + left) * scaleX);
    out[3] = (int)((height + top) * scaleY);
}

// 0x1000C550
void TWN_PATH::GetIntList(const char * app, const char * key, int * out,
                             int count)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, byte_1001F59C, m_value, 0x400, m_dir);
    ResolveTemplate(m_value);
    ResolveApp(app, m_value);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (m_value)
    {
        unsigned int in = 0;
        if (strlen(m_value) != (unsigned int)-1)
        {
            do
            {
                char c = m_value[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                }
                else
                {
                    expanded[outCount++] = c;
                }
                expanded[outCount] = 0;
                ++in;
            }
            while (in < strlen(m_value) + 1);
        }
        strcpy(m_value, expanded);
    }
    int left = 0;
    int top = 0;
    int width = 0;
    int height = 0;
    // The reference uses the fourth stack argument as the %s destination
    // pointer (callers pass 0 when no trailing token is expected).
    char * trailing = (char *)count;
    sscanf(m_value, aDDDDS, &left, &top, &width, &height, trailing);
    out[0] = left;
    out[1] = top;
    out[2] = width + left;
    out[3] = height + top;
}

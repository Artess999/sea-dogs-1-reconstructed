// Path/localized INI helper (0x700 bytes at 0x100559DC).
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "MAP.h"

MAP_PATH::~MAP_PATH()
{
}

MAP_PATH::MAP_PATH(const char * file, const char * dir, const char * lang)
{
    GetCurrentDirectoryA(0xFF, m_path);
    strcat(m_path, sz_1001f920);
    if (dir)
        strcat(m_path, dir);
    if (file)
        strcat(m_path, file);

    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);

    m_interface[0] = 0;
    if (lang)
        sprintf(m_interface, aResourceTextsS_1, lang);
}

void MAP_PATH::ResolveTemplate(char * source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char * segment = source;
    const char * p = MapFindToken(source, sz_1001f948);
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
                char delim = sz_1001f94c[0];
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
            p = MapFindToken(segment, sz_1001f958);
        }
        while (p);
        if (segment)
            strcat(destination, segment);
        size_t result = strlen(destination) + 1;
        memcpy(source, destination, result);
    }
}

void MAP_PATH::ResolveApp(const char * app, char * source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    char expanded[1024];
    memset(destination, 0, sizeof(destination));
    const char * segment = source;
    const char * p = MapFindToken(source, sz_1001f96c);
    const char * next = 0;
    if (!p)
        return;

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
                char delim = sz_1001f970[0];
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

        GetPrivateProfileStringA(app, keyName, g_empty1, returned, 0x400, m_path);
        ResolveTemplate(returned);
        ResolveApp(app, returned);

        expanded[0] = 0;
        unsigned int out = 0;
        unsigned int in = 0;
        if (strlen(returned) != (unsigned int)-1)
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
            }
            while (in <= strlen(returned));
        }
        strcpy(returned, expanded);
        strcat(destination, returned);
        p = MapFindToken(next, sz_1001f974);
        if (!p)
            break;
        segment = next;
    }
    if (segment)
        strcat(destination, segment);
    strcpy(source, destination);
}

static void ExpandLanguage(MAP_PATH * path, char * dest, const char * src)
{
    dest[0] = 0;
    unsigned int out = 0;
    unsigned int in = 0;
    if (!src)
        return;
    if (strlen(src) != (unsigned int)-1)
    {
        do
        {
            char c = src[in];
            if (c == '$')
            {
                strcat(dest, path->m_language);
                out = (unsigned int)strlen(dest);
            }
            else
            {
                dest[out++] = c;
            }
            dest[out] = 0;
            ++in;
        }
        while (in <= (unsigned int)strlen(src));
    }
}

void MAP_PATH::GetLocalized(char * buffer, char * key)
{
    if (buffer && key)
    {
        sprintf(buffer, aS_18, key);
        ResolveTemplate(buffer);
    }
}

void MAP_PATH::GetKey(const char * app, const char * key, char * out)
{
    GetPrivateProfileStringA(app, key, g_empty1, out, 0x400, m_path);
    ResolveTemplate(out);
    ResolveApp(app, out);
    ExpandLanguage(this, out, out);
}

char * MAP_PATH::GetKey(const char * app, const char * key)
{
    char * out = m_value;
    GetPrivateProfileStringA(app, key, g_empty2, out, 0x400, m_path);
    ResolveTemplate(out);
    ResolveApp(app, out);
    ExpandLanguage(this, out, out);
    return out;
}

void MAP_PATH::GetText(char * text)
{
    if (text)
    {
        ResolveTemplate(text);
        strcpy(m_value, text);
        text[0] = 0;
        unsigned int i = 0;
        unsigned int j = 0;
        do
        {
            if (m_value[i] == '\\' && m_value[i + 1] == 'n')
            {
                text[j] = '\n';
                i += 2;
            }
            else
            {
                text[j] = m_value[i];
                i += 1;
            }
            ++j;
        }
        while (i < strlen(m_value));
        text[j] = 0;
    }
}

void MAP_PATH::WriteKey(const char * app, const char * key, const char * value)
{
    WritePrivateProfileStringA(app, key, value, m_path);
    WritePrivateProfileStringA(0, 0, 0, m_path);
}

void MAP_PATH::GetRectKey(const char * app, const char * key, int * out,
                          float scaleX, float scaleY)
{
    char * value = GetKey(app, key);
    sscanf(value, aDDDD, &out[0], &out[1], &out[2], &out[3]);
    out[0] = (int)((float)out[0] * scaleX);
    out[1] = (int)((float)out[1] * scaleY);
    out[2] = (int)((float)out[2] * scaleX);
    out[3] = (int)((float)out[3] * scaleY);
}

void MAP_PATH::GetPointKey(const char * app, const char * key, int * out,
                           float scaleX, float scaleY)
{
    char * value = GetKey(app, key);
    sscanf(value, aDD_5, &out[0], &out[1]);
    out[0] = (int)((float)out[0] * scaleX);
    out[1] = (int)((float)out[1] * scaleX);
}

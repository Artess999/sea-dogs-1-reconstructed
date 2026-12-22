// Path/localized INI helper (0x700 bytes at 0x100559DC).
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "MAP.h"

MAP_PATH::~MAP_PATH()
{
}

MAP_PATH::MAP_PATH(const char *file, const char *dir, const char *lang)
{
    GetCurrentDirectoryA(0xFF, m_path);
    strcat(m_path, "\\");
    if (dir)
        strcat(m_path, dir);
    if (file)
        strcat(m_path, file);

    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);

    m_interface[0] = 0;
    if (lang)
        sprintf(m_interface, g_interfaceIniPathFormat, lang);
}

void MAP_PATH::ResolveTemplate(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *marker = MapFindToken(source, g_templateStartToken);
    if (marker)
    {
        do
        {
            strncat(destination, segment, (size_t)(marker - segment - 1));
            segment = marker;
            int len = (int)strlen(segment) + 1;
            char *dst = keyName;
            int remaining = len - 2;
            if (len != 1)
            {
                char delim = g_templateDelimiter[0];
                do
                {
                    if (*segment == delim)
                        break;
                    *dst++ = *segment++;
                } while (remaining--);
            }
            *dst = 0;
            if (remaining > 0)
                ++segment;
            returned[0] = 0;
            GetPrivateProfileStringA(g_interfaceIniSection, keyName, Default, returned, 0x400, m_interface);
            strcat(destination, returned);
            marker = MapFindToken(segment, g_templateEndToken);
        } while (marker);
        if (segment)
            strcat(destination, segment);
        size_t result = strlen(destination) + 1;
        memcpy(source, destination, result);
    }
}

void MAP_PATH::ResolveApp(const char *app, char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    char expanded[1024];
    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *marker = MapFindToken(source, g_appTokenStart);
    const char *next = 0;
    if (!marker)
        return;

    while (1)
    {
        strncat(destination, segment, (size_t)(marker - segment - 1));
        const char *keyPos = marker;
        if (marker)
        {
            int len = (int)strlen(marker) + 1;
            char *dst = keyName;
            int remaining = len - 2;
            if (len != 1)
            {
                char delim = g_appDelimiter[0];
                do
                {
                    if (*keyPos == delim)
                        break;
                    *dst++ = *keyPos++;
                } while (remaining--);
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
        unsigned int outIndex = 0;
        unsigned int inIndex = 0;
        if (strlen(returned) != (unsigned int)-1)
        {
            do
            {
                char ch = returned[inIndex];
                if (ch == '$')
                {
                    strcat(expanded, m_language);
                    outIndex = (unsigned int)strlen(expanded);
                }
                else
                {
                    expanded[outIndex++] = ch;
                }
                expanded[outIndex] = 0;
                ++inIndex;
            } while (inIndex <= strlen(returned));
        }
        strcpy(returned, expanded);
        strcat(destination, returned);
        marker = MapFindToken(next, g_appTokenEnd);
        if (!marker)
            break;
        segment = next;
    }
    if (segment)
        strcat(destination, segment);
    strcpy(source, destination);
}

static __inline void ExpandLanguage(MAP_PATH *path, char *dest, const char *src)
{
    char expanded[0x400];
    expanded[0] = 0;
    unsigned int outIndex = 0;
    if (!src)
        return;
    unsigned int inIndex = 0;
    if (strlen(src) + 1 != 0)
    {
        do
        {
            char ch = src[inIndex];
            if (ch == '$')
            {
                strcat(expanded, path->m_language);
                outIndex = (unsigned int)strlen(expanded);
                expanded[outIndex] = 0;
            }
            else
            {
                expanded[outIndex++] = ch;
                expanded[outIndex] = 0;
            }
            ++inIndex;
        } while (inIndex < (unsigned int)strlen(src) + 1);
    }
    strcpy(dest, expanded);
}

void MAP_PATH::GetLocalized(char *buffer, char *key)
{
    if (buffer && key)
    {
        sprintf(buffer, g_localizedKeyFormat, key);
        ResolveTemplate(buffer);
    }
}

void MAP_PATH::GetKey(const char *app, const char *key, char *out)
{
    GetPrivateProfileStringA(app, key, g_empty1, out, 0x400, m_path);
    ResolveTemplate(out);
    ResolveApp(app, out);
    ExpandLanguage(this, out, out);
}

char *MAP_PATH::GetKey(const char *app, const char *key)
{
    char *out = m_value;
    GetPrivateProfileStringA(app, key, g_empty2, out, 0x400, m_path);
    ResolveTemplate(out);
    ResolveApp(app, out);
    ExpandLanguage(this, out, out);
    return out;
}

void MAP_PATH::GetText(char *text)
{
    if (text)
    {
        ResolveTemplate(text);
        strcpy(m_value, text);
        text[0] = 0;
        unsigned int writePos = 0;
        unsigned int readPos = 0;
        do
        {
            if (m_value[readPos] == '\\' && m_value[readPos + 1] == 'n')
            {
                text[writePos++] = '\n';
                readPos += 2;
            }
            else
            {
                text[writePos++] = m_value[readPos];
                readPos += 1;
            }
        } while (readPos < strlen(m_value));
        text[writePos] = 0;
    }
}

void MAP_PATH::WriteKey(const char *app, const char *key, const char *value)
{
    WritePrivateProfileStringA(app, key, value, m_path);
    WritePrivateProfileStringA(0, 0, 0, m_path);
}

void MAP_PATH::GetRectKey(const char *app, const char *key, int *out, float scaleX, float scaleY)
{
    char *value = GetKey(app, key);
    sscanf(value, g_rectKeyFormat, &out[0], &out[1], &out[2], &out[3]);
    out[0] = (int)((float)out[0] * scaleX);
    out[1] = (int)((float)out[1] * scaleY);
    out[2] = (int)((float)out[2] * scaleX);
    out[3] = (int)((float)out[3] * scaleY);
}

void MAP_PATH::GetPointKey(const char *app, const char *key, int *out, float scaleX, float scaleY)
{
    char *value = GetKey(app, key);
    sscanf(value, g_pointKeyFormat, &out[0], &out[1]);
    out[0] = (int)((float)out[0] * scaleX);
    out[1] = (int)((float)out[1] * scaleX);
}

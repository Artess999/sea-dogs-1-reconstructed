// Path/localized INI helper (0x700 bytes at 0x100559DC).
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "MAP.h"

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

static __inline char *SplitTemplateToken(const char *source, char *out, const char *delim)
{
    if (!source || !out || !delim)
        return 0;
    char *dst = out;
    int remaining = (int)strlen(source);
    while (remaining-- != 0)
    {
        if (*source == *delim)
            break;
        *dst++ = *source++;
    }
    *dst = 0;
    return remaining > 0 ? (char *)(source + 1) : (char *)source;
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *file, const char *dir, const char *lang)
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
        sprintf(m_ini, g_interfaceIniPathFormat, lang);
}

void LOCALIZED_PATH::ResolveTemplate(char *source)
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
            const char *next = SplitTemplateToken(marker, keyName, g_templateDelimiter);
            segment = next;
            returned[0] = 0;
            GetPrivateProfileStringA(g_interfaceIniSection, keyName, Default, returned, 0x400, m_ini);
            strcat(destination, returned);
            marker = MapFindToken(segment, g_templateEndToken);
        } while (marker);
        if (segment)
            strcat(destination, segment);
        strcpy(source, destination);
    }
}

void LOCALIZED_PATH::ResolveApp(const char *app, char *source)
{
    char returned[1024];
    char destination[1024];
    char expanded[1024];
    char keyName[1024];
    memset(destination, 0, sizeof(destination));
    const char *segment = source;
    const char *p = MapFindToken(source, g_appTokenStart);
    if (!p)
        return;
    do
    {
        strncat(destination, segment, (size_t)(p - segment - 1));
        const char *next = SplitTemplateToken(p, keyName, g_appDelimiter);
        segment = next;
        GetPrivateProfileStringA(app, keyName, g_empty1, returned, 0x400, m_dir);
        ResolveTemplate(returned);
        ResolveApp(app, returned);
        unsigned int out = 0;
        expanded[0] = 0;
        if (returned)
        {
            for (unsigned int in = 0; in < strlen(returned) + 1; ++in)
            {
                // Keep the token cursor anchored to the current segment while expanding.
                next = segment;
                char c = returned[in];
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
            strcpy(returned, expanded);
        }
        strcat(destination, returned);
        p = MapFindToken(next, g_appTokenEnd);
    } while (p);
    if (segment)
        strcat(destination, segment);
    strcpy(source, destination);
}

static __inline void ExpandLanguage(LOCALIZED_PATH *path, char *dest, const char *src)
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

void LOCALIZED_PATH::ResolveKey(char *buffer, const char *key)
{
    if (buffer && key)
    {
        sprintf(buffer, g_localizedKeyFormat, key);
        ResolveTemplate(buffer);
    }
}

void LOCALIZED_PATH::GetKey(const char *app, const char *key, char *out)
{
    GetPrivateProfileStringA(app, key, g_empty1, out, 0x400, m_dir);
    ResolveTemplate(out);
    ResolveApp(app, out);
    ExpandLanguage(this, out, out);
}

char *LOCALIZED_PATH::GetKey(const char *app, const char *key)
{
    char *out = m_key;
    GetPrivateProfileStringA(app, key, g_empty2, out, 0x400, m_dir);
    ResolveTemplate(out);
    ResolveApp(app, out);
    ExpandLanguage(this, out, out);
    return out;
}

void LOCALIZED_PATH::GetText(char *text)
{
    if (text)
    {
        ResolveTemplate(text);
        strcpy(m_key, text);
        text[0] = 0;
        unsigned int writePos = 0;
        unsigned int readPos = 0;
        do
        {
            if (m_key[readPos] == '\\' && m_key[readPos + 1] == 'n')
            {
                text[writePos++] = '\n';
                readPos += 2;
            }
            else
            {
                text[writePos++] = m_key[readPos];
                readPos += 1;
            }
        } while (readPos < strlen(m_key));
        text[writePos] = 0;
    }
}

void LOCALIZED_PATH::WriteKey(const char *app, const char *key, const char *value)
{
    WritePrivateProfileStringA(app, key, value, m_dir);
    WritePrivateProfileStringA(0, 0, 0, m_dir);
}

void LOCALIZED_PATH::GetRectKey(const char *app, const char *key, int *out, float scaleX, float scaleY)
{
    char *value = GetKey(app, key);
    sscanf(value, g_rectKeyFormat, &out[0], &out[1], &out[2], &out[3]);
    out[0] = (int)((float)out[0] * scaleX);
    out[1] = (int)((float)out[1] * scaleY);
    out[2] = (int)((float)out[2] * scaleX);
    out[3] = (int)((float)out[3] * scaleY);
}

void LOCALIZED_PATH::GetPoint(const char *app, const char *key, int *out, float scaleX, float scaleY)
{
    char *value = GetKey(app, key);
    sscanf(value, g_pointKeyFormat, &out[0], &out[1]);
    out[0] = (int)((float)out[0] * scaleX);
    out[1] = (int)((float)out[1] * scaleX);
}

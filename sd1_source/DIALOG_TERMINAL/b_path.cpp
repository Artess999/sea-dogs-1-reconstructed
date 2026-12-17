#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "DIALOG_TERMINAL.h"

static char g_slash[2] = "\\";
static char g_interfaceFormat[] =
    "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
static char g_hashA[4] = "#";
static char g_hashB[4] = "#";
static char g_appName[8] = "main";
static char g_hashC[4] = "#";
static char g_keyFormatDead[5] = "#%s#";
static char g_keyFormat[5] = "#%s#";
static char g_atA[4] = "@";
static char g_atB[4] = "@";
static char g_atC[4] = "@";
static char g_deadFormat1[12] = "%d,%d,%d,%d";
static char g_deadFormat2[15] = "%d,%d,%d,%d,%s";
static char g_deadFormat3[12] = "%d,%d,%d,%d";
static char g_deadFormat4[15] = "%d,%d,%d,%d,%s";
static char g_deadFormat5[6] = "%d,%d";
char g_default[28];

static const char * __fastcall FindMarker(const char * a1, const char * a2)
{
    const char * p = a1;
    const char * saved;
    int len;
    int mlen;
    int pos;
    int n;
    if (!a1 || !a2)
        goto fail;
    saved = a2;
    if (!strlen(a1))
        goto fail;
    len = (int)strlen(a1);
    mlen = (int)strlen(a2);
    pos = 0;
    if (len > 0)
    {
        n = len;
        do
        {
            const char * start = p;
            if (*p == *a2)
            {
                int j = 0;
                if (mlen <= 0)
                    goto found;
                while (1)
                {
                    if (*p++ != *a2++)
                        break;
                    if (++j >= mlen)
                        goto found;
                }
                a2 = saved;
                p = start;
            }
            ++p;
            ++pos;
        } while (pos < len);
        goto fail;
    }
    if (n == 0)
        goto fail;
found:
    while (*p == ' ')
        ++p;
    return p;
fail:
    return 0;
}

static const char * __fastcall ExtractToken(const char * src, char * dst,
                                            const char * delim)
{
    if (!src || !dst || !delim)
        return 0;

    int len = (int)strlen(src);
    int remaining = len - 1;

    if (len != 0)
    {
        char d = *delim;
        do
        {
            if (*src == d)
                break;
            *dst++ = *src++;
        }
        while (remaining--);
    }

    *dst = 0;

    if (remaining > 0)
        return src + 1;
    return src;
}

DT_PATH::~DT_PATH()
{
}

DT_PATH::DT_PATH(const char * file, const char * dir, const char * lang)
{
    GetCurrentDirectoryA(0xFF, m_dir);
    memcpy(&m_dir[strlen(m_dir)], g_slash, 2);

    if (dir)
        strcat(m_dir, dir);
    if (file)
        strcat(m_dir, file);

    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);

    m_ini[0] = 0;
    if (lang)
        sprintf(m_ini, g_interfaceFormat, lang);
}

const char * DT_PATH::ResolveIni(char * source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char * result = FindMarker(source, g_hashA);
    const char * p = source;
    const char * marker = result;
    if (result)
    {
        do
        {
            strncat(destination, p, marker - p - 1);
            p = ExtractToken(marker, keyName, g_hashB);
            returned[0] = 0;
            GetPrivateProfileStringA(g_appName, keyName, g_default, returned,
                                     0x400, m_ini);
            strcat(destination, returned);
            marker = FindMarker(p, g_hashC);
        }
        while (marker);
        if (p)
            strcat(destination, p);
        result = (const char *)(strlen(destination) + 1);
        memcpy(source, destination, (size_t)result);
    }
    return result;
}

void DT_PATH::GetKey(char * buffer, const char * key)
{
    if (buffer && key)
    {
        sprintf(buffer, g_keyFormat, key);
        ResolveIni(buffer);
    }
}

const char * DT_PATH::ResolveAt(const char * app, char * source)
{
    char ReturnedString[1024];
    char v20[1024];
    char Destination[1024];
    char KeyName[1024];
    memset(Destination, 0, sizeof(Destination));
    const char * v4 = source;
    const char * result = FindMarker(source, g_atA);
    const char * v6 = result;
    const char * v17 = 0;
    const char * v18 = 0;
    if (result)
    {
        while (1)
        {
            strncat(Destination, v4, v6 - v4 - 1);
            v17 = ExtractToken(v6, KeyName, g_atB);
            v18 = v17;
            GetPrivateProfileStringA(app, KeyName, &g_default[4], ReturnedString,
                                     0x400, m_ini);
            ResolveIni(ReturnedString);
            ResolveAt(app, ReturnedString);
            unsigned int v13 = 0;
            v20[0] = 0;
            unsigned int v14 = 0;
            if (strlen(ReturnedString) != (unsigned int)-1)
            {
                do
                {
                    char v15 = ReturnedString[v14];
                    if (v15 == 36)
                    {
                        strcat(v20, m_language);
                        v13 = (unsigned int)strlen(v20);
                    }
                    else
                    {
                        v20[v13++] = v15;
                    }
                    ++v14;
                    v20[v13] = 0;
                }
                while (v14 < strlen(ReturnedString) + 1);
            }
            strcpy(ReturnedString, v20);
            strcat(Destination, ReturnedString);
            v6 = FindMarker(v17, g_atC);
            if (!v6)
                break;
            v4 = v18;
        }
        if (v18)
            strcat(Destination, v18);
        result = (const char *)(strlen(Destination) + 1);
        memcpy(source, Destination, (size_t)result);
    }
    return result;
}

char * DT_PATH::GetString(const char * app, const char * key)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, &g_default[8], m_key, 0x400, m_dir);
    ResolveIni(m_key);
    ResolveAt(app, m_key);
    expanded[0] = 0;
    unsigned int out = 0;
    for (unsigned int i = 0; i < strlen(m_key) + 1; ++i)
    {
        char c = m_key[i];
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
    }
    strcpy(m_key, expanded);
    return m_key;
}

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
    const char * result;
    const char * p;
    const char * start;
    const char * saved;

    result = 0;
    p = a1;
    if (a1 && a2 && strlen(a1))
    {
        int len = (int)strlen(a1);
        int mlen = (int)strlen(a2);
        saved = a2;
        if (len > 0)
        {
            int pos = 0;
            do
            {
                start = p;
                if (*p == *a2)
                {
                    int j = 0;
                    if (mlen <= 0)
                    {
                        result = p;
                        break;
                    }
                    while (1)
                    {
                        char mc = *a2;
                        char pc = *p;
                        ++a2;
                        ++p;
                        if (pc != mc)
                            break;
                        if (++j >= mlen)
                        {
                            result = p;
                            break;
                        }
                    }
                    if (result)
                        break;
                    a2 = saved;
                    p = start;
                }
                ++p;
                ++pos;
            }
            while (pos < len);
        }
    }
    if (result)
    {
        while (*result == 32)
            ++result;
    }
    return result;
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

int DT_PATH::ResolveIni(char * source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    const char * p;
    const char * marker;

    memset(destination, 0, sizeof(destination));
    p = source;
    marker = FindMarker(source, g_hashA);
    if (!marker)
        return 0;

    do
    {
        strncat(destination, p, marker - p - 1);
        p = marker;
        if (p && g_hashB && g_hashB[0])
        {
            int len = (int)strlen(p);
            char * dst = keyName;
            int remaining = len - 1;
            if (len != 0)
            {
                char delim = g_hashB[0];
                do
                {
                    if (*p == delim)
                        break;
                    *dst++ = *p++;
                }
                while (remaining--);
            }
            *dst = 0;
            if (remaining > 0)
                ++p;
        }
        else
        {
            p = 0;
        }

        returned[0] = 0;
        GetPrivateProfileStringA(g_appName, keyName, g_default, returned,
                                 0x400, m_ini);
        strcat(destination, returned);
        marker = FindMarker(p, g_hashC);
    }
    while (marker);

    if (p)
        strcat(destination, p);
    int result = (int)strlen(destination) + 1;
    memcpy(source, destination, (size_t)result);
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

int DT_PATH::ResolveAt(const char * app, char * source)
{
    char ReturnedString[1024];
    char v20[1024];
    char Destination[1024];
    char KeyName[1024];
    memset(Destination, 0, sizeof(Destination));
    const char * v4 = source;
    const char * v6 = FindMarker(source, g_atA);
    if (!v6)
        return 0;
    const char * v17 = 0;
    const char * v18 = 0;
    while (1)
    {
        strncat(Destination, v4, v6 - v4 - 1);
        const char * v7 = v6;
        if (v6 && g_atB)
        {
            unsigned int v8 = (unsigned int)strlen(v6) + 1;
            char * v9 = KeyName;
            int v10 = (int)v8 - 2;
            if (v8 != 1)
            {
                char v11 = g_atB[0];
                do
                {
                    if (*v7 == v11)
                        break;
                    *v9++ = *v7++;
                }
                while (v10--);
            }
            *v9 = 0;
            if (v10 > 0)
                ++v7;
            v17 = v7;
        }
        else
        {
            v17 = 0;
        }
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
    int result = (int)strlen(Destination) + 1;
    memcpy(source, Destination, (size_t)result);
    return result;
}

char * DT_PATH::GetString(const char * app, const char * key)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, &g_default[8], m_key, 0x400, m_dir);
    ResolveIni(m_key);
    ResolveAt(app, m_key);
    expanded[0] = 0;
    int out = 0;
    for (int i = 0; i < (int)strlen(m_key) + 1; ++i)
    {
        char c = m_key[i];
        if (c == '$')
        {
            strcat(expanded, m_language);
            out = (int)strlen(expanded);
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

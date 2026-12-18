#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "TARGET.h"

char g_slash[2] = "\\";
char g_interfaceFormat[] =
    "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
char g_hashA[4] = "#";
char g_hashB[4] = "#";
char g_appName[8] = "main";
char g_hashC[4] = "#";
char g_keyFormat[5] = "#%s#";
char g_keyFormatDead[5] = "#%s#";
int g_dead40a = 0x40;
int g_dead40b = 0x40;
int g_dead40c = 0x40;
char g_deadFormat1[12] = "%d,%d,%d,%d";
char g_deadFormat2[15] = "%d,%d,%d,%d,%s";
char g_deadFormat3[12] = "%d,%d,%d,%d";
char g_deadFormat4[15] = "%d,%d,%d,%d,%s";
char g_deadFormat5[6] = "%d,%d";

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

TARGET_PATH::~TARGET_PATH()
{
}

TARGET_PATH::TARGET_PATH(const char * a2, const char * a3,
                         const char * a4)
{
    GetCurrentDirectoryA(0xFF, m_dir);
    memcpy(&m_dir[strlen(m_dir)], g_slash, 2);

    if (a3)
        strcat(m_dir, a3);
    if (a2)
        strcat(m_dir, a2);

    m_language[0] = 0;
    if (a4)
        strcpy(m_language, a4);

    m_ini[0] = 0;
    if (a4)
        sprintf(m_ini, g_interfaceFormat, a4);
}

void TARGET_PATH::ResolveIni(char * source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    const char * p;

    memset(destination, 0, sizeof(destination));
    p = source;
    const char * marker = FindMarker(source, g_hashA);
    if (marker)
    {
        do
        {
            strncat(destination, p, marker - p - 1);
            p = ExtractToken(marker, keyName, g_hashB);
            returned[0] = 0;
            GetPrivateProfileStringA(g_appName, keyName, Default.m_iniDefault,
                                     returned, 0x400, m_ini);
            strcat(destination, returned);
            marker = FindMarker(p, g_hashC);
        }
        while (marker);

        if (p)
            strcat(destination, p);

        strcpy(source, destination);
    }
}

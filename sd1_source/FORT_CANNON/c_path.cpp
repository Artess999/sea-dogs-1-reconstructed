#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "FORT_CANNON.h"

static char g_slash[2] = "\\";
static char g_interfaceFormat[] =
    "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
static char g_hashA[4] = "#";
static char g_hashB[4] = "#";
static char g_appName[8] = "main";
static char g_hashC[4] = "#";
static char g_keyFormat[5] = "#%s#";
static char g_keyFormatDead[5] = "#%s#";
static int g_dead40a = 0x40;
static int g_dead40b = 0x40;
static int g_dead40c = 0x40;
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

FORT_CANNON_PATH::~FORT_CANNON_PATH()
{
}

FORT_CANNON_PATH::FORT_CANNON_PATH(const char * a2, const char * a3,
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

int FORT_CANNON_PATH::ResolveIni(char * source)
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
        GetPrivateProfileStringA(g_appName, keyName, &g_default[12],
                                 returned, 0x400, m_ini);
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

char * FORT_CANNON_PATH::GetKey(const char * key)
{
    char * buf = m_key;
    *buf = 0;
    if (key)
    {
        sprintf(buf, g_keyFormat, key);
        ResolveIni(buf);
    }
    return buf;
}

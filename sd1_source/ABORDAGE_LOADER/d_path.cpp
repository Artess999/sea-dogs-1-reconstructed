#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "ABORDAGE_LOADER.h"

static char g_slash[2] = "\\";
static char g_interfaceFormat[] =
    "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";
static char g_hashA[4] = "#";
static char g_hashB[4] = "#";
static char g_appName[8] = "main";
static char g_hashC[4] = "#";

char g_default[28];
char g_iniDefault[28];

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

ABORDAGE_LOADER_PATH::~ABORDAGE_LOADER_PATH()
{
}

ABORDAGE_LOADER_PATH::ABORDAGE_LOADER_PATH(const char * a2, const char * a3,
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

dword ABORDAGE_LOADER_PATH::GetIniString(const char * app, const char * key,
                                         char * out)
{
    out[0] = 0;
    return GetPrivateProfileStringA(app, key, g_iniDefault, out, 0x400, m_ini);
}

int ABORDAGE_LOADER_PATH::ResolveIni(char * source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    const char * p;
    const char * marker;
    int result = 0;

    memset(destination, 0, sizeof(destination));
    p = source;
    marker = FindMarker(source, g_hashA);
    if (marker)
    {
        do
        {
            strncat(destination, p, marker - p - 1);
            p = ExtractToken(marker, keyName, g_hashB);
            GetIniString(g_appName, keyName, returned);
            strcat(destination, returned);
            marker = FindMarker(p, g_hashC);
        }
        while (marker);

        if (p)
            strcat(destination, p);

        strcpy(source, destination);
        result = (int)strlen(destination) + 1;
    }
    return result;
}

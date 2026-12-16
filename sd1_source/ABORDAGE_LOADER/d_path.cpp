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
    const char * p = a1;
    const char * saved;
    int len;
    int mlen;
    int pos;
    /*
     * Mirrors the reference's spilled-length tail test: n is assigned the
     * same non-empty length inside the loop guard and is only read on the
     * unreachable len <= 0 path (the earlier strlen guard already rejected
     * empty strings). VC6 emits C4700 for that dead path, but this is the
     * exact source shape that produces the reference 177-byte code.
     */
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

void ABORDAGE_LOADER_PATH::ResolveIni(char * source)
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
            GetIniString(g_appName, keyName, returned);
            strcat(destination, returned);
            marker = FindMarker(p, g_hashC);
        }
        while (marker);

        if (p)
            strcat(destination, p);

        strcpy(source, destination);
    }
}

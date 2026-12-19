#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"

const char * __fastcall FindMarker(const char * a1, const char * a2)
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

INTRO_PATH::~INTRO_PATH()
{
}

extern "C" void __fastcall NullSub1(void *, dword)
{
}

INTRO_PATH::INTRO_PATH(const char * file, const char * dir, const char * lang)
{
    GetCurrentDirectoryA(0xFF, m_dir);
    strcat(m_dir, g_slash);

    if (dir)
        strcat(m_dir, dir);
    if (file)
        strcat(m_dir, file);

    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);

    m_ini[0] = 0;
    if (lang)
        sprintf(m_ini, aResourceTextsS, lang);
}

const char * INTRO_PATH::ResolveIni(char * source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char * v2 = source;
    const char * result = FindMarker(source, g_hashA);
    const char * v4 = result;
    if (result)
    {
        do
        {
            strncat(destination, v2, v4 - v2 - 1);
            v2 = v4;
            if (v4 && g_hashB)
            {
                int len = (int)strlen(v4) + 1;
                char *dst = keyName;
                int remaining = len - 2;
                if (len != 1)
                {
                    char delim = g_hashB[0];
                    do
                    {
                        if (*v2 == delim)
                            break;
                        *dst++ = *v2++;
                    }
                    while (remaining--);
                }
                *dst = 0;
                if (remaining > 0)
                    ++v2;
            }
            else
            {
                v2 = 0;
            }
            returned[0] = 0;
            GetPrivateProfileStringA(AppName, keyName, g_defaultStrings, returned,
                                     0x400, m_ini);
            strcat(destination, returned);
            v4 = FindMarker(v2, g_hashC);
        }
        while (v4);
        if (v2)
            strcat(destination, v2);
        result = (const char *)(strlen(destination) + 1);
        memcpy(source, destination, (size_t)result);
    }
    return result;
}

const char * INTRO_PATH::ResolveAt(const char * app, char * source)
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
            v17 = v6;
            if (v6 && g_atB)
            {
                unsigned int len = (unsigned int)strlen(v6) + 1;
                char * dst = KeyName;
                int remaining = (int)len - 2;
                if (len != 1)
                {
                    char delim = g_atB[0];
                    do
                    {
                        if (*v17 == delim)
                            break;
                        *dst++ = *v17++;
                    }
                    while (remaining--);
                }
                *dst = 0;
                if (remaining > 0)
                    ++v17;
            }
            else
            {
                v17 = 0;
            }
            v18 = v17;
            GetPrivateProfileStringA(app, KeyName, &g_defaultStrings[4], ReturnedString,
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

char * INTRO_PATH::GetString(const char * app, const char * key)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, &g_defaultStrings[8], m_key, 0x400, m_dir);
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

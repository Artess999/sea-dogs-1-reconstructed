#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "STATUS.h"

// 0x1000FEF0
const char * __fastcall FindMarker(const char * text, const char * marker)
{
    if (!text || !marker)
        return 0;
    const char * savedMarker = marker;
    int len = (int)strlen(text);
    if (!len)
        return 0;
    int mlen = (int)strlen(marker);
    const char * p = text;
    for (int pos = 0; pos < len; ++pos)
    {
        const char * start = p;
        if (*p == *marker)
        {
            int j = 0;
            if (mlen <= 0)
            {
                while (*p == ' ')
                    ++p;
                return p;
            }
            while (1)
            {
                if (*p++ != *marker++)
                    break;
                if (++j >= mlen)
                {
                    while (*p == ' ')
                        ++p;
                    return p;
                }
            }
            marker = savedMarker;
            p = start;
        }
        ++p;
    }
    return 0;
}

STATUS_PATH::~STATUS_PATH()
{
}

// 0x1000FFB0
STATUS_PATH::STATUS_PATH(const char * file, const char * dir, const char * lang)
{
    GetCurrentDirectoryA(0xFF, m_dir);
    size_t len = strlen(m_dir);
    m_dir[len] = g_backslash[0];
    m_dir[len + 1] = 0;
    if (dir)
        strcat(m_dir, dir);
    if (file)
        strcat(m_dir, file);
    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);
    m_ini[0] = 0;
    if (lang)
        sprintf(m_ini, aResourceTextsS_9, lang);
}

// 0x10010090
const char * STATUS_PATH::ResolveIni(char * source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char * p = source;
    const char * mark = FindMarker(source, g_hash_23398);
    if (!mark)
        return 0;
    do
    {
        strncat(destination, p, mark - p - 1);
        p = mark;
        if (p && g_hash_2339c[0])
        {
            int len = (int)strlen(p) + 1;
            char * dst = keyName;
            int remaining = len - 2;
            if (len != 1)
            {
                char delim = g_hash_2339c[0];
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
        GetPrivateProfileStringA(AppName, keyName, g_defaultStrings, returned, 0x400,
                                  m_ini);
        strcat(destination, returned);
        mark = FindMarker(p, g_hash_233a8);
    }
    while (mark);
    if (p)
        strcat(destination, p);
    size_t n = strlen(destination) + 1;
    memcpy(source, destination, n);
    return (const char *)n;
}

// 0x10010210
const char * STATUS_PATH::ResolveHashString(char * buffer, const char * text)
{
    if (!buffer)
        return 0;
    if (!text)
        return text;
    sprintf(buffer, aS_20, text);
    return ResolveIni(buffer);
}

// 0x10010240
const char * STATUS_PATH::ResolveAt(const char * app, char * source)
{
    char returned[1024];
    char expanded[1024];
    char destination[1024];
    char keyName[1024];
    memset(destination, 0, sizeof(destination));
    const char * p = source;
    const char * mark = FindMarker(source, g_at_233bc);
    const char * saved = 0;
    if (!mark)
        return 0;
    while (1)
    {
        strncat(destination, p, mark - p - 1);
        const char * k = mark;
        if (k && g_at_233c0[0])
        {
            unsigned int len = (unsigned int)strlen(k) + 1;
            char * dst = keyName;
            int remaining = (int)len - 2;
            if (len != 1)
            {
                char delim = g_at_233c0[0];
                do
                {
                    if (*k == delim)
                        break;
                    *dst++ = *k++;
                }
                while (remaining--);
            }
            *dst = 0;
            if (remaining > 0)
                ++k;
        }
        else
        {
            k = 0;
        }
        const char * next = k;
        GetPrivateProfileStringA(app, keyName, g_defaultStrings + 4, returned, 0x400,
                                  m_ini);
        ResolveIni(returned);
        ResolveAt(app, returned);
        expanded[0] = 0;
        unsigned int out = 0;
        for (unsigned int i = 0; i < strlen(returned) + 1; ++i)
        {
            char c = returned[i];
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
        strcpy(returned, expanded);
        strcat(destination, returned);
        mark = FindMarker(next, g_at_233c4);
        if (!mark)
            break;
        p = next;
        saved = next;
    }
    if (saved)
        strcat(destination, saved);
    size_t n = strlen(destination) + 1;
    memcpy(source, destination, n);
    return (const char *)n;
}

// 0x100104B0
const char * STATUS_PATH::GetValue(const char * app, const char * key, char * out)
{
    GetPrivateProfileStringA(app, key, g_defaultStrings + 4, out, 0x400, m_dir);
    ResolveIni(out);
    ResolveAt(app, out);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    for (unsigned int i = 0; i < strlen(out) + 1; ++i)
    {
        char c = out[i];
        if (c == '$')
        {
            strcat(expanded, m_language);
            outPos = (unsigned int)strlen(expanded);
        }
        else
        {
            expanded[outPos++] = c;
        }
        expanded[outPos] = 0;
    }
    memcpy(out, expanded, strlen(expanded) + 1);
    return out;
}

// 0x100105C0
char * STATUS_PATH::GetString(const char * app, const char * key)
{
    char * out = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, m_key, 0x400, m_dir);
    ResolveIni(out);
    ResolveAt(app, out);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    for (unsigned int i = 0; i < strlen(out) + 1; ++i)
    {
        char c = out[i];
        if (c == '$')
        {
            strcat(expanded, m_language);
            outPos = (unsigned int)strlen(expanded);
        }
        else
        {
            expanded[outPos++] = c;
        }
        expanded[outPos] = 0;
    }
    strcpy(out, expanded);
    return out;
}

// 0x100106E0
const char * STATUS_PATH::GetText(const char * app, const char * key, char * source)
{
    char * tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
    {
        char c = tmp[i];
        if (c == '$')
        {
            strcat(expanded, m_language);
            outPos = (unsigned int)strlen(expanded);
        }
        else
        {
            expanded[outPos++] = c;
        }
        expanded[outPos] = 0;
    }
    strcpy(tmp, expanded);

    int n = 0;
    source[0] = 0;
    for (unsigned int k = 0; k < strlen(tmp); )
    {
        if (tmp[k] == '\\' && tmp[k + 1] == 'n')
        {
            source[n++] = '\n';
            k += 2;
        }
        else
        {
            source[n++] = tmp[k++];
        }
    }
    source[n] = 0;
    return ResolveIni(source);
}

// 0x10010840
void STATUS_PATH::ExpandText(char * source)
{
    if (!source)
        return;
    ResolveIni(source);
    char * tmp = m_key;
    strcpy(tmp, source);
    int n = 0;
    source[0] = 0;
    for (unsigned int k = 0; k < strlen(tmp); )
    {
        if (tmp[k] == '\\' && tmp[k + 1] == 'n')
        {
            source[n++] = '\n';
            k += 2;
        }
        else
        {
            source[n++] = tmp[k++];
        }
    }
    source[n] = 0;
}

// 0x100108D0
void STATUS_PATH::GetRectScaled(const char * app, const char * key, int * out,
                                float sx, float sy)
{
    char * tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
    {
        char c = tmp[i];
        if (c == '$')
        {
            strcat(expanded, m_language);
            outPos = (unsigned int)strlen(expanded);
        }
        else
        {
            expanded[outPos++] = c;
        }
        expanded[outPos] = 0;
    }
    strcpy(tmp, expanded);

    sscanf(tmp, "%d,%d,%d,%d", out, out + 1, out + 2, out + 3);
    out[0] = (int)((double)out[0] * sx);
    out[1] = (int)((double)out[1] * sy);
    out[2] = (int)((double)out[2] * sx);
    out[3] = (int)((double)out[3] * sy);
}

// 0x10010A40
void STATUS_PATH::GetRect(const char * app, const char * key, int * out)
{
    char * tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
    {
        char c = tmp[i];
        if (c == '$')
        {
            strcat(expanded, m_language);
            outPos = (unsigned int)strlen(expanded);
        }
        else
        {
            expanded[outPos++] = c;
        }
        expanded[outPos] = 0;
    }
    strcpy(tmp, expanded);

    int x, y, w, h;
    sscanf(tmp, aDDDD, &x, &y, &w, &h);
    out[0] = x;
    out[1] = y;
    out[2] = w + x;
    out[3] = h + y;
}

// 0x10010B90
void STATUS_PATH::GetRectEx(const char * app, const char * key, int * out,
                            float sx, float sy)
{
    char * tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
    {
        char c = tmp[i];
        if (c == '$')
        {
            strcat(expanded, m_language);
            outPos = (unsigned int)strlen(expanded);
        }
        else
        {
            expanded[outPos++] = c;
        }
        expanded[outPos] = 0;
    }
    strcpy(tmp, expanded);

    int x, y, w, h;
    sscanf(tmp, aDDDD_0, &x, &y, &w, &h);
    out[0] = (int)((double)x * sx);
    out[1] = (int)((double)y * sy);
    out[2] = (int)((double)(w + x) * sx);
    out[3] = (int)((double)(h + y) * sy);
}

// 0x10010D30
void STATUS_PATH::GetRectWithText(const char * app, const char * key, int * out,
                                  char * extra)
{
    char * tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
    {
        char c = tmp[i];
        if (c == '$')
        {
            strcat(expanded, m_language);
            outPos = (unsigned int)strlen(expanded);
        }
        else
        {
            expanded[outPos++] = c;
        }
        expanded[outPos] = 0;
    }
    strcpy(tmp, expanded);

    int x, y, w, h;
    sscanf(tmp, aDDDDS, &x, &y, &w, &h, extra);
    out[0] = x;
    out[1] = y;
    out[2] = w + x;
    out[3] = h + y;
}

// 0x10010E90
int STATUS_PATH::GetPair(const char * app, const char * key, int * out)
{
    char * tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
    {
        char c = tmp[i];
        if (c == '$')
        {
            strcat(expanded, m_language);
            outPos = (unsigned int)strlen(expanded);
        }
        else
        {
            expanded[outPos++] = c;
        }
        expanded[outPos] = 0;
    }
    strcpy(tmp, expanded);
    return sscanf(tmp, aDD_5, out, out + 1);
}

// 0x10010FB0
void STATUS_PATH::GetPairScaled(const char * app, const char * key, int * out,
                                float scale)
{
    char * tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
    {
        char c = tmp[i];
        if (c == '$')
        {
            strcat(expanded, m_language);
            outPos = (unsigned int)strlen(expanded);
        }
        else
        {
            expanded[outPos++] = c;
        }
        expanded[outPos] = 0;
    }
    strcpy(tmp, expanded);
    sscanf(tmp, aDD_5, out, out + 1);
    out[0] = (int)((double)out[0] * scale);
    out[1] = (int)((double)out[1] * scale);
}

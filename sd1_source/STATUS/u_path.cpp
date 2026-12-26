#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "STATUS.h"

// 0x1000FEF0
const char *__fastcall FindMarker(const char *text, const char *marker)
{
    const char *cursor = text;
    const char *markerStart;
    int textLength;
    int markerLength;
    int scanPos;
    int scanLength;
    if (!text || !marker)
        goto fail;
    markerStart = marker;
    if (!strlen(text))
        goto fail;
    textLength = (int)strlen(text);
    markerLength = (int)strlen(marker);
    scanPos = 0;
    if (textLength > 0)
    {
        scanLength = textLength;
        do
        {
            const char *matchStart = cursor;
            if (*cursor == *marker)
            {
                int matchedLength = 0;
                if (markerLength <= 0)
                    goto found;
                while (1)
                {
                    if (*cursor++ != *marker++)
                        break;
                    if (++matchedLength >= markerLength)
                        goto found;
                }
                marker = markerStart;
                cursor = matchStart;
            }
            ++cursor;
            ++scanPos;
        } while (scanPos < textLength);
        goto fail;
    }
    if (scanLength == 0)
        goto fail;
found:
    while (*cursor == ' ')
        ++cursor;
    return cursor;
fail:
    return 0;
}

STATUS_PATH::~STATUS_PATH()
{
}

// 0x1000FFB0
STATUS_PATH::STATUS_PATH(const char *file, const char *dir, const char *lang)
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
        sprintf(m_ini, g_strResourceTextsIniInterfaceIni, lang);
}

// 0x10010090
#pragma warning(push)
#pragma warning(disable : 4716)
const char *STATUS_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char *mark = FindMarker(source, g_iniHashMarker);
    if (mark)
    {
        const char *cursor = source;
        do
        {
            strncat(destination, cursor, mark - cursor - 1);
            cursor = mark;
            if (cursor && keyName && g_iniKeyDelim)
            {
                int len = (int)strlen(cursor);
                char *dst = keyName;
                while (len--)
                {
                    if (*cursor == g_iniKeyDelim[0])
                        break;
                    *dst++ = *cursor++;
                }
                *dst = 0;
                if (len > 0)
                    ++cursor;
            }
            else
            {
                cursor = 0;
            }
            returned[0] = 0;
            GetPrivateProfileStringA(g_strIniMainSection, keyName, g_defaultStrings, returned, 0x400, m_ini);
            strcat(destination, returned);
            mark = FindMarker(cursor, g_iniNextMarker);
        } while (mark);
        if (cursor)
            strcat(destination, cursor);
        strcpy(source, destination);
    }
}

#pragma warning(pop)

// 0x10010210
const char *STATUS_PATH::ResolveHashString(char *buffer, const char *text)
{
    if (buffer && text)
    {
        sprintf(buffer, g_strFormatHashTag_13, text);
        return ResolveIni(buffer);
    }
}

// 0x10010240
const char *STATUS_PATH::ResolveAt(const char *app, char *source)
{
    char returned[1024];
    char expanded[1024];
    char destination[1024];
    char keyName[1024];
    memset(destination, 0, sizeof(destination));
    const char *segmentStart = source;
    const char *marker = FindMarker(source, g_atMarker);
    if (!marker)
        return 0;
    const char *afterKey;
    const char *segmentResume;
    while (1)
    {
        strncat(destination, segmentStart, marker - segmentStart - 1);
        const char *keyCursor = marker;
        if (keyCursor && keyName && g_atKeyDelim)
        {
            int remaining = (int)strlen(marker);
            int len = remaining;
            char *dst = keyName;
            --remaining;
            if (len != 0)
            {
                char delim = g_atKeyDelim[0];
                while (1)
                {
                    if (*keyCursor == delim)
                        break;
                    *dst++ = *keyCursor++;
                    if (!remaining--)
                        break;
                }
            }
            *dst = 0;
            if (remaining > 0)
                ++keyCursor;
            afterKey = keyCursor;
            segmentResume = afterKey;
        }
        else
        {
            afterKey = 0;
            segmentResume = afterKey;
        }
        GetPrivateProfileStringA(app, keyName, g_defaultStrings + 4, returned, 0x400, m_dir);
        ResolveIni(returned);
        ResolveAt(app, returned);
        unsigned int expandedLength = 0;
        expanded[0] = 0;
        if (returned)
        {
            for (unsigned int charIndex = 0; charIndex < strlen(returned) + 1; ++charIndex)
            {
                char ch = returned[charIndex];
                if (ch == 36)
                {
                    strcat(expanded, m_language);
                    expandedLength = (unsigned int)strlen(expanded);
                }
                else
                {
                    expanded[expandedLength++] = ch;
                }
                expanded[expandedLength] = 0;
            }
            strcpy(returned, expanded);
        }
        strcat(destination, returned);
        marker = FindMarker(afterKey, g_atNextMarker);
        if (!marker)
            break;
        segmentStart = afterKey;
    }
    if (segmentResume)
        strcat(destination, segmentResume);
    strcpy(source, destination);
}

// 0x100104B0
void STATUS_PATH::GetValue(const char *app, const char *key, char *out)
{
    char expanded[1024];
    GetPrivateProfileStringA(app, key, g_defaultStrings + 4, out, 0x400, m_dir);
    ResolveIni(out);
    ResolveAt(app, out);
    unsigned int outCount = 0;
    expanded[0] = 0;
    if (out)
    {
        unsigned int in = 0;
        if (strlen(out) + 1 != 0)
        {
            do
            {
                char c = out[in];
                if (c == '$')
                {
                    strcat(expanded, m_language);
                    outCount = (unsigned int)strlen(expanded);
                    expanded[outCount] = 0;
                }
                else
                {
                    expanded[outCount++] = c;
                    expanded[outCount] = 0;
                }
                ++in;
            } while (in < strlen(out) + 1);
        }
        strcpy(out, expanded);
    }
}

// 0x100105C0
char *STATUS_PATH::GetString(const char *app, const char *key)
{
    char *out = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, m_key, 0x400, m_dir);
    ResolveIni(out);
    ResolveAt(app, out);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    if (out != NULL)
    {
        for (unsigned int i = 0; i < strlen(out) + 1; ++i)
        {
            char ch = out[i];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outPos = (unsigned int)strlen(expanded);
                expanded[outPos] = 0;
            }
            else
            {
                expanded[outPos++] = ch;
                expanded[outPos] = 0;
            }
        }
        strcpy(out, expanded);
    }
    return out;
}

// 0x100106E0
const char *STATUS_PATH::GetText(const char *app, const char *key, char *source)
{
    char *tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    if (tmp != NULL)
    {
        for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
        {
            char ch = tmp[i];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outPos = (unsigned int)strlen(expanded);
                expanded[outPos] = 0;
            }
            else
            {
                expanded[outPos++] = ch;
                expanded[outPos] = 0;
            }
        }
        strcpy(tmp, expanded);
    }

    int outIndex = 0;
    unsigned int sourceIndex = 0;
    source[0] = 0;
    do
    {
        char ch = m_key[sourceIndex];
        if (ch == '\\' && m_key[sourceIndex + 1] == 'n')
        {
            source[outIndex++] = '\n';
            sourceIndex += 2;
        }
        else
        {
            source[outIndex++] = ch;
            sourceIndex++;
        }
    } while (sourceIndex < strlen(tmp));
    source[outIndex] = 0;
    return ResolveIni(source);
}

// 0x10010840
void STATUS_PATH::ExpandText(char *source)
{
    if (!source)
        return;
    ResolveIni(source);
    char *tmp = m_key;
    strcpy(tmp, source);
    int outIndex = 0;
    source[0] = 0;
    unsigned int sourceIndex = 0;
    do
    {
        char ch = m_key[sourceIndex];
        if (ch == '\\' && m_key[sourceIndex + 1] == 'n')
        {
            source[outIndex++] = '\n';
            sourceIndex += 2;
        }
        else
        {
            source[outIndex++] = ch;
            sourceIndex++;
        }
    } while (sourceIndex < strlen(tmp));
    source[outIndex] = 0;
}

// 0x100108D0
void STATUS_PATH::GetRectScaled(const char *app, const char *key, int *out, float sx, float sy)
{
    char *tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    if (tmp != NULL)
    {
        for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
        {
            char ch = tmp[i];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outPos = (unsigned int)strlen(expanded);
                expanded[outPos] = 0;
            }
            else
            {
                expanded[outPos++] = ch;
                expanded[outPos] = 0;
            }
        }
        strcpy(tmp, expanded);
    }

    sscanf(tmp, g_strFormatInt4, out, out + 1, out + 2, out + 3);
    out[0] = (int)(out[0] * sx);
    out[1] = (int)(out[1] * sy);
    out[2] = (int)(out[2] * sx);
    out[3] = (int)(out[3] * sy);
}

// 0x10010A40
void STATUS_PATH::GetRect(const char *app, const char *key, int *out)
{
    char *tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    if (tmp != NULL)
    {
        for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
        {
            char ch = tmp[i];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outPos = (unsigned int)strlen(expanded);
                expanded[outPos] = 0;
            }
            else
            {
                expanded[outPos++] = ch;
                expanded[outPos] = 0;
            }
        }
        strcpy(tmp, expanded);
    }

    int left, top, width, height;
    sscanf(tmp, g_strFormatInt4_0, &left, &top, &width, &height);
    out[0] = left;
    out[1] = top;
    out[2] = width + left;
    out[3] = height + top;
}

// 0x10010B90
void STATUS_PATH::GetRectEx(const char *app, const char *key, int *out, float sx, float sy)
{
    char *tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    if (tmp != NULL)
    {
        for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
        {
            char ch = tmp[i];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outPos = (unsigned int)strlen(expanded);
                expanded[outPos] = 0;
            }
            else
            {
                expanded[outPos++] = ch;
                expanded[outPos] = 0;
            }
        }
        strcpy(tmp, expanded);
    }

    int left, top, width, height;
    sscanf(tmp, g_strFormatInt4_0, &left, &top, &width, &height);
    out[0] = (int)((double)left * sx);
    out[1] = (int)((double)top * sy);
    out[2] = (int)((double)(width + left) * sx);
    out[3] = (int)((double)(height + top) * sy);
}

// 0x10010D30
void STATUS_PATH::GetRectWithText(const char *app, const char *key, int *out, char *extra)
{
    char *tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    if (tmp != NULL)
    {
        for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
        {
            char ch = tmp[i];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outPos = (unsigned int)strlen(expanded);
                expanded[outPos] = 0;
            }
            else
            {
                expanded[outPos++] = ch;
                expanded[outPos] = 0;
            }
        }
        strcpy(tmp, expanded);
    }

    int left, top, width, height;
    sscanf(tmp, g_strFormatInt4Str, &left, &top, &width, &height, extra);
    out[0] = left;
    out[1] = top;
    out[2] = width + left;
    out[3] = height + top;
}

// 0x10010E90
int STATUS_PATH::GetPair(const char *app, const char *key, int *out)
{
    char *tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    if (tmp != NULL)
    {
        for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
        {
            char ch = tmp[i];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outPos = (unsigned int)strlen(expanded);
                expanded[outPos] = 0;
            }
            else
            {
                expanded[outPos++] = ch;
                expanded[outPos] = 0;
            }
        }
        strcpy(tmp, expanded);
    }
    return sscanf(tmp, g_strFormatInt2_5, out, out + 1);
}

// 0x10010FB0
void STATUS_PATH::GetPairScaled(const char *app, const char *key, int *out, float sx, float sy)
{
    char *tmp = m_key;
    GetPrivateProfileStringA(app, key, g_defaultStrings + 8, tmp, 0x400, m_dir);
    ResolveIni(tmp);
    ResolveAt(app, tmp);
    char expanded[1024];
    expanded[0] = 0;
    unsigned int outPos = 0;
    if (tmp != NULL)
    {
        for (unsigned int i = 0; i < strlen(tmp) + 1; ++i)
        {
            char ch = tmp[i];
            if (ch == '$')
            {
                strcat(expanded, m_language);
                outPos = (unsigned int)strlen(expanded);
                expanded[outPos] = 0;
            }
            else
            {
                expanded[outPos++] = ch;
                expanded[outPos] = 0;
            }
        }
        strcpy(tmp, expanded);
    }
    sscanf(tmp, g_strFormatInt2_5, out, out + 1);
    // Reference bug: the shipped function takes sy but scales both axes by sx.
    // Keep this behavior to match the original binary.
    out[0] = (int)((double)out[0] * sx);
    out[1] = (int)((double)out[1] * sx);
}

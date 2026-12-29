#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "STATUS.h"

extern char g_strFormatInt4_0[12];
extern char g_strFormatInt2_5[6];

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

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

// 0x1000FFB0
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
        sprintf(m_ini, "RESOURCE\\TEXTS\\%s\\INI\\interface.ini", lang);
}

// 0x10010090
#pragma warning(push)
#pragma warning(disable : 4716)

void LOCALIZED_PATH::ResolveIni(char *source)
{
    char destination[1024];
    char keyName[1024];
    char returned[1024];
    memset(destination, 0, sizeof(destination));
    const char *mark = FindMarker(source, "#");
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
            GetPrivateProfileStringA("main", keyName, g_defaultStrings, returned, 0x400, m_ini);
            strcat(destination, returned);
            mark = FindMarker(cursor, "#");
        } while (mark);
        if (cursor)
            strcat(destination, cursor);
        strcpy(source, destination);
    }
}

#pragma warning(pop)

// 0x10010210
void LOCALIZED_PATH::ResolveHashString(char *buffer, const char *text)
{
    if (buffer && text)
    {
        sprintf(buffer, "#%s#", text);
        ResolveIni(buffer);
    }
}

// 0x10010240
#pragma warning(push)
#pragma warning(disable : 4716)

void LOCALIZED_PATH::ResolveAt(const char *app, char *source)
{
    char returned[1024];
    char expanded[1024];
    char destination[1024];
    char keyName[1024];
    memset(destination, 0, sizeof(destination));
    const char *segmentResume = source;
    const char *marker = FindMarker(segmentResume, "@");
    if (marker)
    {
        do
        {
            strncat(destination, segmentResume, marker - segmentResume - 1);
            const char *keyCursor = marker;
            if (marker && keyName && g_atKeyDelim)
            {
                int len = (int)strlen(marker);
                char *dst = keyName;
                while (len--)
                {
                    if (*keyCursor == g_atKeyDelim[0])
                        break;
                    *dst++ = *keyCursor++;
                }
                *dst = 0;
                if (len > 0)
                    ++keyCursor;
                marker = keyCursor;
            }
            else
            {
                marker = 0;
            }
            segmentResume = marker;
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
            marker = FindMarker(marker, "@");
        } while (marker);
        if (segmentResume)
            strcat(destination, segmentResume);
        strcpy(source, destination);
    }
}

#pragma warning(pop)

// 0x100104B0
void LOCALIZED_PATH::GetKey(const char *app, const char *key, char *out)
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
char *LOCALIZED_PATH::GetString(const char *app, const char *key)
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
void LOCALIZED_PATH::GetText(const char *app, const char *key, char *source)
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
    ResolveIni(source);
}

// 0x10010840
void LOCALIZED_PATH::GetText(char *source)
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
void LOCALIZED_PATH::GetRectKey(const char *app, const char *key, int *out, float sx, float sy)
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

    sscanf(tmp, "%d,%d,%d,%d", out, out + 1, out + 2, out + 3);
    out[0] = (int)(out[0] * sx);
    out[1] = (int)(out[1] * sy);
    out[2] = (int)(out[2] * sx);
    out[3] = (int)(out[3] * sy);
}

// 0x10010A40
void LOCALIZED_PATH::GetRect(const char *app, const char *key, int *out)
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
void LOCALIZED_PATH::GetRectEx(const char *app, const char *key, int *out, float sx, float sy)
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
void LOCALIZED_PATH::GetRectWithText(const char *app, const char *key, int *out, char *extra)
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
    sscanf(tmp, "%d,%d,%d,%d,%s", &left, &top, &width, &height, extra);
    out[0] = left;
    out[1] = top;
    out[2] = width + left;
    out[3] = height + top;
}

// 0x10010E90
int LOCALIZED_PATH::GetPair(const char *app, const char *key, int *out)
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
void LOCALIZED_PATH::GetPairScaled(const char *app, const char *key, int *out, float sx, float sy)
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

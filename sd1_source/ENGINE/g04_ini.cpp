#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g04_common.h"

static bool G04_ReadOneByte(HANDLE hFile, char &value)
{
    DWORD read = 0;
    if (!ReadFile(hFile, &value, 1, &read, 0))
        return false;
    return read == 1;
}

int G04_INI_FILE::Parse(G04_INI_CONFIG *config)
{
    if (config == 0)
        return 0;

    config->m_sleepTime = 0;
    config->m_ddrawDevice = 0;
    config->m_antialiasMode = 0;
    config->m_systemMonitor = 0;
    config->m_windowMode = 0;
    config->m_bpp = 16;
    config->m_gamma = 1.0f;
    config->m_windowWidth = 640;
    config->m_windowHeight = 480;
    config->m_textureDetail = 1;
    strcpy(config->m_moduleName, g_strIniValueCore);
    strcpy(config->m_language, g_strIniValueEnglish);

    HANDLE hFile = CreateFileA(m_fileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    bool ok = true;
    for (int line = 0; line < 17 && ok; ++line)
    {
        char text[260];
        memset(text, 0, sizeof(text));
        int len = 0;
        char ch;
        do
        {
            if (!G04_ReadOneByte(hFile, ch))
            {
                ok = false;
                break;
            }
            text[len++] = ch;
        } while (ch != 9 && ch != 32);

        if (!ok || len <= 0)
        {
            ok = false;
            break;
        }
        text[len - 1] = 0;

        int keyIndex = -1;
        for (int k = 0; k < 17; ++k)
        {
            if (lstrcmpiA(text, g04_iniKeys[k]) == 0)
            {
                keyIndex = k;
                break;
            }
        }

        do
        {
            if (!G04_ReadOneByte(hFile, ch))
            {
                ok = false;
                break;
            }
        } while (ch == 9 || ch == 32);
        if (!ok)
            break;

        SetFilePointer(hFile, -1, 0, FILE_CURRENT);

        memset(text, 0, sizeof(text));
        len = 0;
        do
        {
            if (!G04_ReadOneByte(hFile, ch))
            {
                ok = false;
                break;
            }
            text[len++] = ch;
        } while (ch != 9 && ch != 32 && ch != 10 && ch != 13);

        if (!ok || len <= 0)
        {
            ok = false;
            break;
        }
        text[len - 1] = 0;

        switch (keyIndex)
        {
            case 0:
                strcpy(config->m_moduleName, text);
                break;
            case 1:
                config->m_windowWidth = atol(text);
                break;
            case 2:
                config->m_windowHeight = atol(text);
                break;
            case 3:
                config->m_windowMode = atol(text);
                break;
            case 4:
                config->m_ddrawDevice = atol(text);
                break;
            case 5:
                config->m_antialiasMode = atol(text);
                break;
            case 6:
            {
                int soundOnValue = atol(text);
                config->m_soundOnRaw = soundOnValue;
                config->m_soundOff = (soundOnValue == 0) ? 1 : 0;
                break;
            }
            case 7:
                config->m_musicOff = (atol(text) == 0) ? 1 : 0;
                break;
            case 8:
                config->m_bpp = atol(text);
                break;
            case 9:
                config->m_gamma = (float)atof(text);
                break;
            case 10:
                config->m_soundVolume = (float)atof(text);
                break;
            case 11:
                config->m_musicVolume = (float)atof(text);
                break;
            case 12:
                config->m_textureDetail = atol(text);
                break;
            case 13:
                config->m_systemMonitor = (atol(text) != 0) ? 1 : 0;
                break;
            case 14:
                config->m_sleepTime = atol(text);
                break;
            case 15:
                config->m_eaxSetting = atol(text);
                break;
            case 16:
                strcpy(config->m_language, text);
                break;
            default:
                break;
        }

        if (line < 16)
        {
            for (;;)
            {
                if (!G04_ReadOneByte(hFile, ch))
                {
                    ok = false;
                    break;
                }
                if (ch != 9 && ch != 32 && ch != 10 && ch != 13)
                {
                    SetFilePointer(hFile, -1, 0, FILE_CURRENT);
                    break;
                }
            }
        }
    }

    CloseHandle(hFile);
    return ok ? 1 : 0;
}

int G04_INI_FILE::Save(G04_INI_CONFIG *config)
{
    if (config == 0)
        return 0;

    HANDLE hFile = CreateFileA(m_fileName, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    char buffer[260];
    for (int i = 0; i < 17; ++i)
    {
        DWORD written = 0;
        const char *key = g04_iniKeys[i];
        buffer[0] = ' ';
        WriteFile(hFile, (void *)key, strlen(key), &written, 0);
        WriteFile(hFile, buffer, 1, &written, 0);

        switch (i)
        {
            case 0:
                strcpy(buffer, config->m_moduleName);
                break;
            case 1:
                _ltoa(config->m_windowWidth, buffer, 10);
                break;
            case 2:
                _ltoa(config->m_windowHeight, buffer, 10);
                break;
            case 3:
                _ltoa(config->m_windowMode, buffer, 10);
                break;
            case 4:
                _ltoa(config->m_ddrawDevice, buffer, 10);
                break;
            case 5:
                _ltoa(config->m_antialiasMode, buffer, 10);
                break;
            case 6:
                if (config->m_soundOff != 0)
                    config->m_soundOnRaw = 0;
                else
                    config->m_soundOnRaw = 1;
                _ltoa(config->m_soundOnRaw, buffer, 10);
                break;
            case 7:
                _ltoa(config->m_musicOff != 0 ? 0 : 1, buffer, 10);
                break;
            case 8:
                _ltoa(config->m_bpp, buffer, 10);
                break;
            case 9:
                _gcvt(config->m_gamma, 2, buffer);
                break;
            case 10:
                _gcvt(config->m_soundVolume, 2, buffer);
                break;
            case 11:
                _gcvt(config->m_musicVolume, 2, buffer);
                break;
            case 12:
                _ltoa(config->m_textureDetail, buffer, 10);
                break;
            case 13:
                _ltoa(config->m_systemMonitor != 0 ? 1 : 0, buffer, 10);
                break;
            case 14:
                _ltoa(config->m_sleepTime, buffer, 10);
                break;
            case 15:
                _ltoa(config->m_eaxSetting, buffer, 10);
                break;
            case 16:
                strcpy(buffer, config->m_language);
                break;
            default:
                break;
        }

        WriteFile(hFile, buffer, strlen(buffer), &written, 0);
        buffer[0] = 13;
        buffer[1] = 10;
        WriteFile(hFile, buffer, 2, &written, 0);
    }

    CloseHandle(hFile);
    return 1;
}

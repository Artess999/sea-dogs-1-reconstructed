#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g04_common.h"

#define ENGINE_INI_TEXT_CAPACITY 260

int ENGINE_INI_NAME::Parse(ENGINE_CONFIG *config)
{
    if (config == 0)
        return 0;

    config->sleepTime = 0;
    config->ddrawDevice = 0;
    config->antialiasMode = 0;
    config->systemMonitor = 0;
    config->windowMode = 0;
    config->bpp = 16;
    config->gamma = 1.0f;
    config->windowWidth = 640;
    config->windowHeight = 480;
    config->textureDetail = 1;
    strcpy(config->moduleName, "core");
    strcpy(config->language, "ENGLISH");

    HANDLE hFile = CreateFileA(m_fileName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    DWORD read;

    for (int line = 0; line < 17; ++line)
    {
        char text[ENGINE_INI_TEXT_CAPACITY];
        memset(text, 0, sizeof(text));
        int length = 0;
        char ch;
        do
        {
            if (!ReadFile(hFile, &ch, sizeof(ch), &read, 0))
            {
                CloseHandle(hFile);
                return 0;
            }
            if (read != 1)
            {
                CloseHandle(hFile);
                return 0;
            }
            text[length++] = ch;
        } while (ch != 9 && ch != 32);

        if (length <= 0)
        {
            CloseHandle(hFile);
            return 0;
        }
        text[length - 1] = 0;

        int keyIndex = -1;
        for (int k = 0; k < (int)(sizeof(g_iniKeyNames) / sizeof(g_iniKeyNames[0])); ++k)
        {
            if (lstrcmpiA(text, g_iniKeyNames[k]) == 0)
            {
                keyIndex = k;
                break;
            }
        }

        do
        {
            if (!ReadFile(hFile, &ch, sizeof(ch), &read, 0))
            {
                CloseHandle(hFile);
                return 0;
            }
            if (read != 1)
            {
                CloseHandle(hFile);
                return 0;
            }
        } while (ch == 9 || ch == 32);

        SetFilePointer(hFile, -1, 0, FILE_CURRENT);

        memset(text, 0, sizeof(text));
        length = 0;
        do
        {
            if (!ReadFile(hFile, &ch, sizeof(ch), &read, 0))
            {
                CloseHandle(hFile);
                return 0;
            }
            if (read != 1)
            {
                CloseHandle(hFile);
                return 0;
            }
            text[length++] = ch;
        } while (ch != 9 && ch != 32 && ch != 10 && ch != 13);

        if (length <= 0)
        {
            CloseHandle(hFile);
            return 0;
        }
        text[length - 1] = 0;

        switch (keyIndex)
        {
            case 1:
                config->windowWidth = atol(text);
                break;
            case 2:
                config->windowHeight = atol(text);
                break;
            case 3:
                config->windowMode = atol(text);
                break;
            case 4:
                config->ddrawDevice = atol(text);
                break;
            case 5:
                config->antialiasMode = atol(text);
                break;
            case 6:
            {
                int soundOnValue = atol(text);
                config->soundOnRaw = soundOnValue;
                if (soundOnValue)
                    config->soundOff = 0;
                else
                    config->soundOff = 1;
                break;
            }
            case 7:
                if (atol(text))
                    config->musicOff = 0;
                else
                    config->musicOff = 1;
                break;
            case 8:
                config->bpp = atol(text);
                break;
            case 0:
                strcpy(config->moduleName, text);
                break;
            case 16:
                strcpy(config->language, text);
                break;
            case 9:
                config->gamma = (float)atof(text);
                break;
            case 10:
                config->soundVolume = (float)atof(text);
                break;
            case 11:
                config->musicVolume = (float)atof(text);
                break;
            case 12:
                config->textureDetail = atol(text);
                break;
            case 13:
                config->systemMonitor = (atol(text) != 0) ? 1 : 0;
                break;
            case 14:
                config->sleepTime = atol(text);
                break;
            case 15:
                config->eaxSetting = atol(text);
                break;
            default:
                break;
        }

        if (line < 16)
        {
            for (;;)
            {
                if (!ReadFile(hFile, &ch, sizeof(ch), &read, 0))
                {
                    CloseHandle(hFile);
                    return 0;
                }
                if (read != 1)
                {
                    CloseHandle(hFile);
                    return 0;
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
    return 1;
}

int ENGINE_INI_NAME::Save(ENGINE_CONFIG *config)
{
    if (config == 0)
        return 0;

    HANDLE hFile = CreateFileA(m_fileName, GENERIC_WRITE, FILE_SHARE_READ, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;

    char buffer[ENGINE_INI_TEXT_CAPACITY];
    for (int i = 0; i < (int)(sizeof(g_iniKeyNames) / sizeof(g_iniKeyNames[0])); ++i)
    {
        DWORD written;
        const char *key = g_iniKeyNames[i];
        buffer[0] = ' ';
        WriteFile(hFile, (void *)key, strlen(key), &written, 0);
        WriteFile(hFile, buffer, sizeof(buffer[0]), &written, 0);

        switch (i)
        {
            case 1:
                _ltoa(config->windowWidth, buffer, 10);
                break;
            case 2:
                _ltoa(config->windowHeight, buffer, 10);
                break;
            case 3:
                _ltoa(config->windowMode, buffer, 10);
                break;
            case 4:
                _ltoa(config->ddrawDevice, buffer, 10);
                break;
            case 5:
                _ltoa(config->antialiasMode, buffer, 10);
                break;
            case 6:
                if (config->soundOff != 0)
                    config->soundOnRaw = 0;
                else
                    config->soundOnRaw = 1;
                _ltoa(config->soundOnRaw, buffer, 10);
                break;
            case 7:
                if (config->musicOff != 0)
                    _ltoa(0, buffer, 10);
                else
                    _ltoa(1, buffer, 10);
                break;
            case 0:
                strcpy(buffer, config->moduleName);
                break;
            case 16:
                strcpy(buffer, config->language);
                break;
            case 8:
                _ltoa(config->bpp, buffer, 10);
                break;
            case 9:
                _gcvt(config->gamma, 2, buffer);
                break;
            case 10:
                _gcvt(config->soundVolume, 2, buffer);
                break;
            case 11:
                _gcvt(config->musicVolume, 2, buffer);
                break;
            case 12:
                _ltoa(config->textureDetail, buffer, 10);
                break;
            case 13:
                if (config->systemMonitor != 0)
                    _ltoa(1, buffer, 10);
                else
                    _ltoa(0, buffer, 10);
                break;
            case 14:
                _ltoa(config->sleepTime, buffer, 10);
                break;
            case 15:
                _ltoa(config->eaxSetting, buffer, 10);
                break;
            default:
                break;
        }

        WriteFile(hFile, buffer, strlen(buffer), &written, 0);
        buffer[0] = 13;
        buffer[1] = 10;
        WriteFile(hFile, buffer, sizeof(buffer[0]) * 2, &written, 0);
    }

    CloseHandle(hFile);
    return 1;
}

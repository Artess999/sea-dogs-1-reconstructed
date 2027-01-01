#ifndef _ENGINE_CONFIG_H_
#define _ENGINE_CONFIG_H_

#include "d_types.h"

#define ENGINE_CONFIG_MODULE_NAME_CAPACITY 64
#define ENGINE_CONFIG_LANGUAGE_CAPACITY 32
#define ENGINE_CONFIG_ANTIALIAS_MODE_BYTE_COUNT 4

struct ENGINE_CONFIG
{
    dword windowMode;
    dword windowWidth;
    dword windowHeight;
    dword bpp;
    dword ddrawDevice;

    union
    {
        dword antialiasMode;
        byte antialiasModeBytes[ENGINE_CONFIG_ANTIALIAS_MODE_BYTE_COUNT];
    };

    dword soundOnRaw;
    dword soundOff;
    dword musicOff;
    float soundVolume;
    float musicVolume;
    char moduleName[ENGINE_CONFIG_MODULE_NAME_CAPACITY];
    dword changeFlags;
    float gamma;
    char language[ENGINE_CONFIG_LANGUAGE_CAPACITY];
    dword unk_94;
    dword textureDetail;
    dword systemMonitor;
    dword clearScreen;
    dword eaxSetting;
    dword languageMask;
    dword sleepTime;
    byte unk_B0[0xE4 - 0xB0];
};

#endif

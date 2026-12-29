#ifndef _ENGINE_CONFIG_H_
#define _ENGINE_CONFIG_H_

#include "d_types.h"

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
        byte antialiasModeBytes[4];
    };

    dword soundOnRaw;
    dword soundOff;
    dword musicOff;
    float soundVolume;
    float musicVolume;
    char moduleName[0x40];
    dword changeFlags;
    float gamma;
    char language[0x20];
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

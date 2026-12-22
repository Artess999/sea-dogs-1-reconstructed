#ifndef _ENGINE_CONFIG_H_
#define _ENGINE_CONFIG_H_

#include "d_types.h"

// 0xE4-byte engine settings block returned by VAPI::GetGameConfig and copied
// by VAPI::ChangeMode.  Shared by CORE, ENGINE, MENU and the G04 ini file.
struct ENGINE_CONFIG
{
    dword windowMode;          // +0x00 (WINDOW_MODE; bit0 = windowed)
    dword windowWidth;         // +0x04 (WINDOW_WIDTH)
    dword windowHeight;        // +0x08 (WINDOW_HEIGHT)
    dword bpp;                 // +0x0C (BPP)
    dword ddrawDevice;         // +0x10 (DDRAW_DEVICE / adapter index)

    union
    {
        dword antialiasMode;         // +0x14 (ANTIALIAS_MODE)
        byte antialiasModeBytes[4];  // +0x14 byte view
    };
    dword soundOnRaw;          // +0x18 (SOUND_ON)
    dword soundOff;            // +0x1C (inverse of SOUND_ON)
    dword musicOff;            // +0x20 (inverse of MUSIC_ON)
    float soundVolume;         // +0x24 (SOUND_VOL, 0..1)
    float musicVolume;         // +0x28 (MUSIC_VOL, 0..1)
    char moduleName[0x40];     // +0x2C .. +0x6B (CORE_MODULE)
    dword changeFlags;         // +0x6C (ChangeMode flags)
    float gamma;               // +0x70 (GAMMA)
    char language[0x20];       // +0x74 .. +0x93 (LANGUAGE)
    dword unk_94;              // +0x94 .. +0x97 (zeroed by SERVER ctor)
    dword textureDetail;       // +0x98 .. +0x9B (TEXTURE_DETAIL)
    dword systemMonitor;       // +0x9C .. +0x9F (SYSTEM_MONITOR; abort on error)
    dword clearScreen;         // +0xA0 .. +0xA3 (clear render surface each frame)
    dword eaxSetting;          // +0xA4 .. +0xA7 (EAX)
    dword languageMask;        // +0xA8 .. +0xAB (language mask)
    dword sleepTime;           // +0xAC .. +0xAF (SLEEP_TIME)
    byte unk_B0[0xE4 - 0xB0];  // +0xB0 .. +0xE3
};

#endif

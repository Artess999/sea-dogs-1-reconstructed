#ifndef _SOUND_API_H_
#define _SOUND_API_H_

#include "d_types.h"

// The engine sound/music interface returned by VAPI::v59(VAPI::v50(), 3).
// Slot layout matches the engine's ISoundApi; modules only call a subset.
class SOUND_API
{
public:
    virtual ~SOUND_API();                           // +0x00
    virtual long v01(const char * name, dword a, dword b); // +0x04 play sound
    virtual long v02(dword a, dword b, dword c);     // +0x08
    virtual void v03(dword a, void * b);             // +0x0C stop sound
    virtual void v04(char * name, dword flag);       // +0x10 load music
    virtual void v05(dword a, dword b, dword c, dword d, dword e, dword f);
    virtual void v06(dword a);                       // +0x18
    virtual float v07(dword a);                      // +0x1C
    virtual void v08(dword a);                       // +0x20
    virtual void v09(float volume);                  // +0x24
    virtual dword v10();                             // +0x28
    virtual dword v11();                             // +0x2C
    virtual dword v12(dword a);                      // +0x30
    virtual dword v13(char * name);                  // +0x34
};

#endif

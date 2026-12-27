#ifndef _DEMOLOGIC_H_
#define _DEMOLOGIC_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// The 0x64-byte view descriptor passed to v68 in Init.
struct DEMOLOGIC_VIEW
{
    dword mode;      // +0x00 0x0D
    dword unk_04;    // +0x04
    dword handle;    // +0x08 camera_follow
    dword unk_0C;    // +0x0C -1
    float scale;     // +0x10 1.2f
    dword pad_014[7];  // +0x14 .. +0x2F
    dword left;      // +0x30
    dword top;       // +0x34
    dword right;     // +0x38
    dword bottom;    // +0x3C
    dword pad_040[9];  // +0x40 .. +0x63
};

// One 0x70-byte record in a .dem file.
struct DEMOLOGIC_RECORD
{
    dword type;        // +0x00 0=model, 1=ship, 2=camera, 3=island
    char name[0x40];   // +0x04
    float values[6];   // +0x44 .. +0x5B
    byte pad_05C[0x0C];  // +0x5C .. +0x67
    byte flag;         // +0x68
    byte pad_069[7];   // +0x69 .. +0x6F
};

// Ship/clock objects use the shared 0xA60 PLAYER layout and GAME_DATE.

class DEMOLOGIC : public Entity
{
public:
    virtual ~DEMOLOGIC();

    virtual BOOL Init(void *api);

    virtual dword f2(dword delta)
    {
        return 1;
    }

    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    dword Load(const char *name);
    void Cleanup();

    dword m_id;                   // +0x004
    dword unk_08;                 // +0x008
    dword unk_0C;                 // +0x00C
    byte pad_010[0x74];           // +0x010 .. +0x083
    VAPI *m_api;                  // +0x084
    SERVICE *m_renderService;     // +0x088
    dword m_camera;               // +0x08C
    dword unk_90;                 // +0x090
    void *unk_94;                 // +0x094
    dword m_viewHandle;           // +0x098
    long m_shipCount;             // +0x09C
    PLAYER *m_ships[32];          // +0x0A0 .. +0x11F
    long m_shipIds[32];           // +0x120 .. +0x19F
    long m_islandCount;           // +0x1A0
    long m_islandIds[16];         // +0x1A4 .. +0x1E3
    long m_modelCount;            // +0x1E4
    long m_modelIds[32];          // +0x1E8 .. +0x267
    long m_touchPending;          // +0x268
    long m_elapsed;               // +0x26C
    long m_duration;              // +0x270
    long m_titleId;               // +0x274
};

#endif

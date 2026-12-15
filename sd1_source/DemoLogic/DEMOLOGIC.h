#ifndef _DEMOLOGIC_H_
#define _DEMOLOGIC_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);

#define API_EVENT_OF(iface) (((API_EVENT *)*(void ***)(iface))[0xB8 / 4])

// The 0x64-byte view descriptor passed to v68 in Init.
struct DEMOLOGIC_VIEW
{
    dword mode;          // +0x00 0x0D
    dword f04;           // +0x04
    dword handle;        // +0x08 camera_follow
    dword f0C;           // +0x0C -1
    float scale;         // +0x10 1.2f
    dword pad14[7];      // +0x14 .. +0x2F
    dword left;          // +0x30
    dword top;           // +0x34
    dword right;         // +0x38
    dword bottom;        // +0x3C
    dword pad40[9];      // +0x40 .. +0x63
};

// One 0x70-byte record in a .dem file.
struct DEMOLOGIC_RECORD
{
    dword type;          // +0x00 0=model, 1=ship, 2=camera, 3=island
    char  name[0x40];    // +0x04
    float f[6];          // +0x44 .. +0x5B
    byte  pad5C[0x0C];   // +0x5C .. +0x67
    byte  flag;          // +0x68
    byte  pad69[7];      // +0x69 .. +0x6F
};

// The 0xA60-byte ship logic object attached to a ship entity at +0x50.
class DEMOLOGIC_INNER
{
public:
    DEMOLOGIC_INNER();
    virtual ~DEMOLOGIC_INNER() {}

    dword m_04[6];       // +0x04 .. +0x1B
    dword m_1C[6];       // +0x1C .. +0x33
    dword m_34[6];       // +0x34 .. +0x4B
    float m_4C;          // +0x4C 1.0f
    dword m_50;          // +0x50 -1
    dword m_54;          // +0x54
    dword m_58;          // +0x58
    byte  m_pad5C[0x1C]; // +0x5C .. +0x77
};

// The cleared block at object +0x178 (0x338 bytes): the ship id at +0x1BC and
// the active flag at +0x1CC.
struct DEMOLOGIC_SHIP_BODY
{
    char  pad0[0x44];        // +0x000 .. +0x043 (object +0x178 .. +0x1BB)
    dword m_1BC;             // +0x044 (object +0x1BC)
    char  pad1[0x0C];        // +0x048 .. +0x053 (object +0x1C0 .. +0x1CB)
    dword m_1CC;             // +0x054 (object +0x1CC)
    char  pad2[0x338 - 0x58];// +0x058 .. +0x337 (object +0x1D0 .. +0x4AF)
};

// The cleared block at object +0x4D4 (0x2F0 bytes): ship name and the three
// state values at +0x518/+0x51C/+0x520.
struct DEMOLOGIC_SHIP_TAIL
{
    char  pad0[0x24];        // +0x000 .. +0x023 (object +0x4D4 .. +0x4F7)
    char  name[0x20];        // +0x024 .. +0x043 (object +0x4F8 .. +0x517)
    dword m_518;             // +0x044 (object +0x518)
    dword m_51C;             // +0x048 (object +0x51C)
    float m_520;             // +0x04C (object +0x520)
    char  pad1[0x2F0 - 0x50];// +0x050 .. +0x2EF (object +0x524 .. +0x7C3)
};

// The cleared 0x1C-byte state block at object +0xA3C.
struct DEMOLOGIC_SHIP_STATE
{
    dword m_A3C;             // +0x000 (object +0xA3C)
    char  pad[0x18];         // +0x004 .. +0x01B
};

class DEMOLOGIC_SHIP : public Entity
{
public:
    DEMOLOGIC_SHIP();

    byte  m_pad04[0x80];     // +0x04 .. +0x83
    dword m_84;              // +0x84 3000
    dword m_88;              // +0x88
    byte  m_8C[0x20];        // +0x8C .. +0xAB
    byte  m_padAC[4];        // +0xAC .. +0xAF
    DEMOLOGIC_INNER m_inner; // +0xB0 .. +0x127
    dword m_128;             // +0x128
    byte  m_12C[0x20];       // +0x12C .. +0x14B
    byte  m_pad14C[0x2C];    // +0x14C .. +0x177
    DEMOLOGIC_SHIP_BODY m_body;   // +0x178 .. +0x4AF
    byte  m_4B0[0x24];       // +0x4B0 .. +0x4D3
    DEMOLOGIC_SHIP_TAIL m_tail;   // +0x4D4 .. +0x7C3
    byte  m_pad7C4[0x28];    // +0x7C4 .. +0x7EB
    byte  m_7EC[0x50];       // +0x7EC .. +0x83B
    byte  m_83C[0x200];      // +0x83C .. +0xA3B
    DEMOLOGIC_SHIP_STATE m_state; // +0xA3C .. +0xA57
    dword m_A58;             // +0xA58
    dword m_A5C;             // +0xA5C
};

class DEMOLOGIC : public Entity
{
public:
    virtual ~DEMOLOGIC();

    virtual dword Init(void * api);
    virtual dword Execute(dword delta) { (void)delta; return 1; }
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    dword Load(const char * name);
    void  Cleanup();

    dword m_04;            // +0x004
    dword m_08;            // +0x008
    dword m_0C;            // +0x00C
    byte  m_pad10[0x74];   // +0x010 .. +0x083
    VAPI *m_api;           // +0x084
    SERVICE *m_service2;   // +0x088
    dword m_camera;        // +0x08C
    dword m_90;            // +0x090
    void *m_94;            // +0x094
    dword m_98;            // +0x098
    long m_shipCount;      // +0x09C
    DEMOLOGIC_SHIP *m_ships[32];   // +0x0A0 .. +0x11F
    long m_shipIds[32];            // +0x120 .. +0x19F
    long m_islandCount;            // +0x1A0
    long m_islandIds[16];          // +0x1A4 .. +0x1E3
    long m_modelCount;             // +0x1E4
    long m_modelIds[32];           // +0x1E8 .. +0x267
    long m_268;            // +0x268
    long m_26C;            // +0x26C
    long m_270;            // +0x270
    long m_titleId;        // +0x274
};

#endif

#ifndef _FALL_H_
#define _FALL_H_

#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

// FALL.dll: sea-current / falling-water physics entity. The 0x18C-byte
// object owns a 4x4 transform matrix, a 3-axis extent, position and velocity
// pairs, and a few simulation vectors driven by message 0x0E.

struct FALL_VEC3
{
    union
    {
        struct { float x; float y; float z; };
        float f[3];
        dword bits[3];
    };
};

// Result of the neighborhood query (VAPI slot 0x154): count is the first
// dword and the returned pointer is the id array.
struct FALL_SCAN_OUT
{
    dword count;            // +0x00
    dword unk_04;           // +0x04
    dword unk_08;           // +0x08
    dword unk_0C;           // +0x0C
};

// The engine API interface (same layout as VAPI). Only the slots this module
// calls carry real signatures; the rest keep the vtable spacing.
class FALL_API
{
public:
    virtual ~FALL_API();                            // +0x000
    virtual void s01();                             // +0x004
    virtual void s02();                             // +0x008
    virtual void s03();                             // +0x00C
    virtual void s04();                             // +0x010
    virtual dword s05(char * name, dword a);        // +0x014
    virtual void s06();                             // +0x018
    virtual void s07();                             // +0x01C
    virtual void s08();                             // +0x020
    virtual void s09();                             // +0x024
    virtual void s10();                             // +0x028
    virtual void s11();                             // +0x02C
    virtual void s12();                             // +0x030
    virtual void s13();                             // +0x034
    virtual void s14();                             // +0x038
    virtual void s15();                             // +0x03C
    virtual void s16();                             // +0x040
    virtual void s17();                             // +0x044
    virtual void s18();                             // +0x048
    virtual void s19();                             // +0x04C
    virtual void s20();                             // +0x050
    virtual void s21();                             // +0x054
    virtual void s22();                             // +0x058
    virtual void s23();                             // +0x05C
    virtual void s24();                             // +0x060
    virtual void s25();                             // +0x064
    virtual void s26();                             // +0x068
    virtual void s27();                             // +0x06C
    virtual void s28();                             // +0x070
    virtual void s29();                             // +0x074
    virtual void s30();                             // +0x078
    virtual void s31();                             // +0x07C
    virtual void s32();                             // +0x080
    virtual void s33();                             // +0x084
    virtual void s34();                             // +0x088
    virtual void s35();                             // +0x08C
    virtual void s36();                             // +0x090
    virtual void s37(dword id);                     // +0x094
    virtual void s38();                             // +0x098
    virtual void s39();                             // +0x09C
    virtual void *s40(dword id);                    // +0x0A0
    virtual void s41();                             // +0x0A4
    virtual dword s42(char * name, char * a);       // +0x0A8
    virtual void s43();                             // +0x0AC
    virtual void s44();                             // +0x0B0
    virtual void s45();                             // +0x0B4
    virtual void s46();                             // +0x0B8
    virtual void s47();                             // +0x0BC
    virtual void s48();                             // +0x0C0
    virtual void s49();                             // +0x0C4
    virtual void *s50(dword kind);                  // +0x0C8
    virtual void s51();                             // +0x0CC
    virtual void s52();                             // +0x0D0
    virtual void s53();                             // +0x0D4
    virtual void s54();                             // +0x0D8
    virtual void s55();                             // +0x0DC
    virtual void s56();                             // +0x0E0
    virtual void s57();                             // +0x0E4
    virtual void s58();                             // +0x0E8
    virtual void *s59(void * source);               // +0x0EC
    virtual void s60();                             // +0x0F0
    virtual void s61();                             // +0x0F4
    virtual void s62();                             // +0x0F8
    virtual void s63();                             // +0x0FC
    virtual void s64();                             // +0x100
    virtual void s65();                             // +0x104
    virtual void s66();                             // +0x108
    virtual void s67();                             // +0x10C
    virtual void s68();                             // +0x110
    virtual void s69();                             // +0x114
    virtual void s70();                             // +0x118
    virtual void s71();                             // +0x11C
    virtual void s72();                             // +0x120
    virtual void s73();                             // +0x124
    virtual void s74();                             // +0x128
    virtual void s75();                             // +0x12C
    virtual void s76();                             // +0x130
    virtual void s77();                             // +0x134
    virtual void s78();                             // +0x138
    virtual void s79();                             // +0x13C
    virtual void s80();                             // +0x140
    virtual void s81();                             // +0x144
    virtual void s82();                             // +0x148
    virtual void s83();                             // +0x14C
    virtual void s84();                             // +0x150
    virtual dword *s85(dword id, FALL_SCAN_OUT * out); // +0x154
};

// Context service interface (VAPI v59(v50(2))). Only called slots carry real
// signatures; the rest keep the vtable spacing.
class FALL_SERVICE
{
public:
    virtual ~FALL_SERVICE();                        // +0x00
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual long s20(dword handle);                 // +0x50
    virtual void *s21(void * points, void * other, dword handle,
                      dword index);                 // +0x54
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual dword s31(FALL_VEC3 * pos, FALL_VEC3 * velocity,
                      FALL_VEC3 * extent, void * out, dword count,
                      dword * targets);              // +0x7C
    virtual float s32(float * a, float * b, void * c, void * d, void * e,
                      float * f, dword g, void * h); // +0x80
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37(dword id);                     // +0x94
};

// The "sea" object reached through VAPI s40(s42("sea", 0)). Slot 0x2C
// returns the water height at (x, z).
class FALL_SEA
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual float GetHeight(float x, float z);      // +0x2C
};

// Target object returned by VAPI s40(id): flags at +0x0C, handle at +0x10,
// 4x4 transform matrix at +0x84.
struct FALL_OBJECT
{
    byte  pad0[0x0C];       // +0x00 .. +0x0B
    dword flags;            // +0x0C
    dword m_10;             // +0x10
    byte  pad14[0x70];      // +0x14 .. +0x83
    float matrix[16];       // +0x84 .. +0xC3
};

// Group descriptor returned by FALL_SERVICE::s21; point count is at +0x08.
struct FALL_GROUP
{
    dword unk_00;           // +0x00
    dword unk_04;           // +0x04
    int   count;            // +0x08
};

// One group point (stride 0x28). Only x/y/z are read.
struct FALL_POINT
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    byte  unk_0C[0x1C];     // +0x0C .. +0x27
};

// The 0x158 base prefix shared with the other effect entities.
class FALL_BASE : public Entity
{
public:
    FALL_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(dword a, dword b, dword c, dword d, dword e, dword f);

    dword m_04;             // +0x004
    dword m_08;             // +0x008
    dword m_flags;          // +0x00C
    long  m_10;             // +0x010 (ctor -1)
    dword m_14;             // +0x014
    dword m_18;             // +0x018 (ctor 1)
    char  pad1C[0x68];      // +0x01C .. +0x083
    float m_matrix[16];     // +0x084 .. +0x0C3
    char  padC4[0x40];      // +0x0C4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    char  pad110[0x0C];     // +0x110 .. +0x11B
    float m_11C;            // +0x11C
    float m_120;            // +0x120
    float m_124;            // +0x124
    char  pad128[0x18];     // +0x128 .. +0x13F
    union
    {
        float f[6];
        dword u[6];
        struct
        {
            FALL_VEC3 pos;  // +0x140 .. +0x14B
            FALL_VEC3 vel;  // +0x14C .. +0x157
        };
    } m_values;             // +0x140 .. +0x157
};

class FALL : public FALL_BASE
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_state;          // +0x158
    float m_15C;            // +0x15C
    FALL_VEC3 m_vec1;       // +0x160
    FALL_VEC3 m_vec2;       // +0x16C
    FALL_VEC3 m_vec3;       // +0x178
    FALL_API *m_api;        // +0x184
    FALL_SERVICE *m_service; // +0x188
};

#endif

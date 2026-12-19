#ifndef _RANSACK_ENTITY_H_
#define _RANSACK_ENTITY_H_

#include "RANSACK.h"

// ---------------------------------------------------------------------------
// Views of the engine interfaces whose slot signatures in RANSACK.h differ
// from the shipped binaries:
//   * the sound interface has v04(char *, dword) at slot 4 (+0x10) and
//     v09(float) at slot 9 (+0x24);
//   * RANSACK_API::v73 takes a single dword argument at slot 73 (+0x124).
// ---------------------------------------------------------------------------
class RANSACK_SOUND_API_VIEW
{
public:
    virtual void s00();                        // slot 0
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void v04(char * name, dword flag); // slot 4 (+0x10)
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void v09(float volume);            // slot 9 (+0x24)
};

class RANSACK_API_V73_VIEW
{
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63();
    virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67();
    virtual void s68(); virtual void s69(); virtual void s70(); virtual void s71();
    virtual void s72();
    virtual dword v73(dword a);                // slot 73 (+0x124)
};

// ---------------------------------------------------------------------------
// Game player/ship object reached through the entity's +0x50 field
// (reference layout matches the shared CORE_PLAYER object).
// ---------------------------------------------------------------------------
struct RANSACK_PLAYER_PROFILE
{
    char  title[0x20];          // +0x000 (object +0x178)
    char  name[0x20];           // +0x020 (object +0x198)
    dword unk_040;              // +0x040 (object +0x1B8)
    int   nodeHandle;           // +0x044 (object +0x1BC)
    dword unk_048;              // +0x048 (object +0x1C0)
    int   isPlayer;             // +0x04C (object +0x1C4)
    int   field_1C8;            // +0x050 (object +0x1C8)
    int   monthCount;           // +0x054 (object +0x1CC)
    int   timeAccum;            // +0x058 (object +0x1D0)
    int   items[128];           // +0x05C .. +0x25B (object +0x1D4 .. +0x3D3)
    byte  pad_25C[0x338 - 0x25C]; // +0x25C .. +0x337 (object +0x3D4 .. +0x4AF)
};

struct RANSACK_SHIP_DATA
{
    byte  pad_000[0x24];        // +0x000 .. +0x023 (object +0x4D4 .. +0x4F7)
    char  filename[0x20];       // +0x024 .. +0x043 (object +0x4F8 .. +0x517)
    int   hullMax;              // +0x044 (object +0x518)
    int   hullCur;              // +0x048 (object +0x51C)
    float hullRatio;            // +0x04C (object +0x520)
    int   crewMax;              // +0x050 (object +0x524)
    int   unk_054;              // +0x054 (object +0x528)
    int   crewCur;              // +0x058 (object +0x52C)
    float crewRatio;            // +0x05C (object +0x530)
    byte  pad_060[0x8C - 0x60]; // +0x060 .. +0x08B (object +0x534 .. +0x55F)
    int   goods[128];           // +0x08C .. +0x28B (object +0x560 .. +0x75F)
    byte  pad_28C[0x2F0 - 0x28C]; // +0x28C .. +0x2EF (object +0x760 .. +0x7C3)
};

struct RANSACK_PLAYER
{
    byte   pad_000[0xAC];       // +0x000 .. +0x0AB
    dword  m_state;             // +0x0AC
    byte   pad_0B0[0xC8];       // +0x0B0 .. +0x177
    RANSACK_PLAYER_PROFILE m_profile; // +0x178 .. +0x4AF
    byte   pad_4B0[0x24];       // +0x4B0 .. +0x4D3
    RANSACK_SHIP_DATA m_ship;   // +0x4D4 .. +0x7C3
};

// RansackTransfer flag touched by ProcessMessage type 23 (+0xE890).
struct RANSACK_TRANSFER_OVERLAY
{
    byte  pad_0000[0xE890];     // +0x0000 .. +0xE88F
    dword m_flagE890;           // +0xE890
};

// ---------------------------------------------------------------------------
// Ransack screen entity (0x8C bytes, vtable 0x10017164).
// ---------------------------------------------------------------------------
class RansackEntity : public Entity
{
public:
    virtual ~RansackEntity();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    dword  m_id;                // +0x04
    dword  m_08;                // +0x08
    dword  m_flags;             // +0x0C
    byte   pad_010[0x40];       // +0x10 .. +0x4F
    RANSACK_PLAYER * m_ship;    // +0x50 game player/ship object
    byte   pad_054[0x30];       // +0x54 .. +0x83
    dword  m_cursorImage;       // +0x84
    dword  m_88;                // +0x88 passed to API v69 on destruction
};

// 0x10002B70: switch the active UI screen.
int __fastcall RansackSwitchScreen(int index);

#endif

#ifndef _ENGINE_VIEWS_H_
#define _ENGINE_VIEWS_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "cvector.h"

// Full SEA entity view (15 slots), matching sea.dll SEA : GAME_ENTITY.
// Slots 0..8 are Entity, 9 SetValue, 10 SetAllValues, 11 WaveHeight,
// 12 SetSaved, 13 f9, 14 GetSaved.  Fields cover the +0x10 mesh pointer read
// by WaterTrail; the GAME_ENTITY fields at +0x04..+0x0F are opaque here.
class SEA_API : public Entity
{
public:
    virtual dword SetValue(dword index, float value);  // slot 9  +0x24
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4,
                               float value5);                      // slot 10 +0x28
    virtual float WaveHeight(float x, float z);                    // slot 11 +0x2C
    virtual dword SetSaved(dword value);                           // slot 12 +0x30
    virtual void f9(dword a, dword b, dword c, dword d, dword e);  // slot 13 +0x34
    virtual dword GetSaved();                                      // slot 14 +0x38

    byte pad_04[0x0C];  // +0x04 .. +0x0F
    void *m_mesh;       // +0x10 active mesh descriptor pointer
};

// Render node returned by the context-2 service of CANNON/FORT_CANNON.
struct RENDER_NODE
{
    byte unk_00[0x08];
    dword kind;
    CVECTOR pos;
    byte unk_18[0x0C];
    CVECTOR color;
    float m_scale;
    float m_exponent;
};

// 0x40-byte live camera record returned by VAPI::GetCamera and passed to
// VAPI::UpdateCamera; this is the shared prefix of ENGINE_CAMERA_RECORD
// (ENGINE/g09_layer.h) used by ABORDAGE_LOADER and SKIP_TIME.
struct CAMERA_NODE
{
    dword m_flags;    // +0x00 camera update flags
    int m_slot;       // +0x04 camera slot index
    int m_entityA;    // +0x08 attached entity A
    int m_entityB;    // +0x0C attached entity B
    float m_fov;      // +0x10 field of view in radians
    dword unk_14;     // +0x14 copied by UpdateCamera flag 0x10, not consumed
    float m_vecA[3];  // +0x18 .. +0x23 camera position x/y/z
    float m_vecB[3];  // +0x24 .. +0x2F camera angles (pitch/yaw/roll)

    union
    {
        int m_rect[4];  // +0x30 .. +0x3F viewport rect left/top/right/bottom

        struct
        {
            int left;    // +0x30
            int top;     // +0x34
            int right;   // +0x38
            int bottom;  // +0x3C
        };
    };
};

// View/camera state descriptor shared by MODULE_LOADER and SEA_SECTOR.
struct VIEW_STATE
{
    dword mode;
    dword pad0;
    dword handle;
    dword flag;
    float scale;
    dword pad1[7];
    long left;
    long top;
    long right;
    long bottom;
    dword pad2[9];
};

// Key table returned by the dispatch event 3028 (0x104 prefix plus 96
// 0x14-byte entries).  CORE also uses the prefix as the controls.ini path.
class KEY_TABLE
{
public:
    KEY_TABLE();
    int Load();
    dword Find(dword type, dword code);

    char m_fileName[0x104];

    struct KEY_ENTRY
    {
        dword m_type;
        dword unk_04;
        dword unk_08;
        dword code1;
        dword code2;
    } m_entries[96];
};

#endif

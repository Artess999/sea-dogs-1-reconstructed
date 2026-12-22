#ifndef _GAME_VIEWS_H_
#define _GAME_VIEWS_H_

#include <windows.h>
#include "d_types.h"
#include "cvector.h"
#include "entity.h"

// Shared declaration-only views of game entities and helper objects.
// They mirror the reference vtable slots and field offsets but do not carry
// implementations; modules keep their local definitions until migrated.

struct ALPHABLENDER_RECORD_DATA;
struct ALPHABLENDER_MATRIX;
struct ALPHABLENDER_RECORD;
class PLAYER;

// 12-slot view of AlphaBlender's ALPHABLENDER_ITEM (owner header
// AlphaBlender.h, reference vtable 0x10008114).  Slots 0..10 are the item
// operations and slot 11 (+0x2C) is the scalar deleting destructor, declared
// last to reproduce the reference vtable order.
class ALPHABLENDER_ITEM_API
{
public:
    virtual int Load(dword geoID);                                               // slot 0  +0x00
    virtual int Add(dword geoID, dword index);                                   // slot 1  +0x04
    virtual int AddFrom(ALPHABLENDER_RECORD_DATA *data, dword count, dword id);  // slot 2  +0x08
    virtual void Remove(dword index);                                            // slot 3  +0x0C
    virtual void Clear();                                                        // slot 4  +0x10
    virtual int GetCount();                                                      // slot 5  +0x14
    virtual void *GetRecord(dword index);                                        // slot 6  +0x18
    virtual void SetMatrix(ALPHABLENDER_MATRIX *matrix);                         // slot 7  +0x1C
    virtual void ComputeBounds();                                                // slot 8  +0x20
    virtual void Invalidate();                                                   // slot 9  +0x24
    virtual dword GetId();                                                       // slot 10 +0x28
    virtual ~ALPHABLENDER_ITEM_API();                                            // slot 11 +0x2C

    ALPHABLENDER_MATRIX *m_matrix;   // +0x04
    dword m_count;                   // +0x08
    ALPHABLENDER_RECORD *m_records;  // +0x0C
    dword m_id;                      // +0x10
    dword m_geoId;                   // +0x14
    byte m_boundsValid;              // +0x18
    byte unk_19[3];                  // +0x19 .. +0x1B
    float m_centerX;                 // +0x1C
    float m_centerY;                 // +0x20
    float m_centerZ;                 // +0x24
    float m_radius;                  // +0x28
};

// Field view of the common 0x158-byte world-entity base (Entity's nine
// virtual slots followed by the shared entity fields).  The +0x140..+0x157
// words are the position/rotation value block (also the SetValue storage).
class GAME_ENTITY_VIEW : public Entity
{
public:
    dword m_id;                 // +0x004
    dword unk_08;               // +0x008
    dword m_flags;              // +0x00C
    long m_handle;              // +0x010
    dword unk_14;               // +0x014
    dword unk_18;               // +0x018
    byte pad_01C[0x50 - 0x1C];  // +0x01C .. +0x04F
    void *m_owner;              // +0x050 owning game object pointer
    byte pad_054[0x84 - 0x54];  // +0x054 .. +0x083
    float m_matrix[16];         // +0x084 .. +0x0C3 row-vector 4x4
    byte pad_0C4[0x40];         // +0x0C4 .. +0x103
    dword unk_104[3];           // +0x104 .. +0x10F
    float m_boundsA[3];         // +0x110 .. +0x11B
    float m_boundsB[3];         // +0x11C .. +0x127
    float unk_128[3];           // +0x128 .. +0x133
    float m_radius;             // +0x134
    byte pad_138[0x08];         // +0x138 .. +0x13F
    float m_position[3];        // +0x140 .. +0x14B
    float m_rotation[3];        // +0x14C .. +0x157
};

// Shared view of the SHIP.dll SHIP entity, matching SHIP_BASE and SHIP_STATE
// (sd1_source/SHIP/SHIP.h, notes/ship.md).  The 16 slots are the nine Entity
// slots, SHIP_BASE SetValue/SetAllValues (slots 9/10), SHIP_MID OnWave
// (slot 11), then SHIP's Move/PointMove/WaveMotion/Sink (slots 12..15).
// Fields below +0x158 flatten SHIP_STATE: m_stateFlags is SHIP_STATE::m_flags
// renamed to avoid colliding with SHIP_BASE::m_flags at +0x00C.  m_matrix's
// translation row is m_matrix[12..14] at +0xB4/+0xB8/+0xBC (SHIP_MATRIX
// m30/m31/m32); m_pos/m_ang are SHIP_STATE::m_pos/m_ang at +0x17C/+0x188.
class SHIP_API : public Entity
{
public:
    virtual dword SetValue(dword index, float value);  // slot 9  +0x24
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4,
                               float value5);  // slot 10 +0x28
    virtual void OnWave(float value);          // slot 11 +0x2C
    virtual void Move(float ftime);            // slot 12 +0x30
    virtual void PointMove();                  // slot 13 +0x34
    virtual void WaveMotion(float ftime);      // slot 14 +0x38
    virtual int Sink(PLAYER *player);          // slot 15 +0x3C

    dword m_id;                  // +0x004
    dword m_serviceId;           // +0x008
    dword m_flags;               // +0x00C
    void *m_handle;              // +0x010
    dword unk_14;                // +0x014
    dword unk_18;                // +0x018
    byte pad_01C[0x28 - 0x1C];   // +0x01C .. +0x027
    dword m_levelOffset;         // +0x028
    byte pad_02C[0x40 - 0x2C];   // +0x02C .. +0x03F
    dword unk_40;                // +0x040
    byte pad_044[0x50 - 0x44];   // +0x044 .. +0x04F
    PLAYER *m_player;            // +0x050
    byte pad_054[0x84 - 0x54];   // +0x054 .. +0x083
    float m_matrix[16];          // +0x084 .. +0x0C3 (translation +0xB4/+0xB8/+0xBC)
    byte pad_0C4[0x104 - 0xC4];  // +0x0C4 .. +0x103
    float unk_104[3];            // +0x104 .. +0x10F
    float m_meshOffsetX;         // +0x110
    float m_meshOffsetY;         // +0x114
    float m_meshOffsetZ;         // +0x118
    float m_boxX;                // +0x11C
    float m_boxY;                // +0x120
    float m_boxZ;                // +0x124
    float unk_128;               // +0x128
    float unk_12C;               // +0x12C
    float unk_130;               // +0x130
    float m_radius;              // +0x134
    byte unk_138[0x08];          // +0x138 .. +0x13F
    float m_value[6];            // +0x140 .. +0x157

    // Flattened SHIP_STATE block (+0x158 .. +0x22F).
    dword m_stateFlags;           // +0x158 (SHIP_STATE::m_flags)
    dword m_enemyId;              // +0x15C
    float m_forwardDrag;          // +0x160
    float m_secondaryDrag;        // +0x164
    float m_turnDrag;             // +0x168
    float m_mass;                 // +0x16C
    float m_windForceScale;       // +0x170
    float unk_174;                // +0x174 (SHIP_STATE::unk_1C)
    float m_timeAccum;            // +0x178
    CVECTOR m_pos;                // +0x17C
    CVECTOR m_ang;                // +0x188
    CVECTOR m_speed;              // +0x194
    CVECTOR m_angSpeed;           // +0x1A0
    float m_sailState;            // +0x1AC
    float m_steer;                // +0x1B0
    float unk_1B4;                // +0x1B4
    double m_hullRepairFraction;  // +0x1B8
    double m_plankCredit;         // +0x1C0
    int m_sailLevel;              // +0x1C8
    int m_cargoCapacity;          // +0x1CC
    int unk_1D0;                  // +0x1D0
    float m_sinkAngVelX;          // +0x1D4
    float m_sinkAngVelY;          // +0x1D8
    float m_sinkAngVelZ;          // +0x1DC
    float m_navTargetX;           // +0x1E0
    float m_navTargetY;           // +0x1E4
    float m_navTargetZ;           // +0x1E8
    dword m_entityId;             // +0x1EC
    char m_enemyName[0x20];       // +0x1F0 .. +0x20F
    char m_entityName[0x20];      // +0x210 .. +0x22F
    byte m_extraState[0x4ADC - 0x230];    // +0x230 .. +0x4ADB remaining SHIP fields
    int m_cannonId;                       // +0x4ADC linked cannon entity id
    byte m_idfStorage[0x26E1C - 0x4AE0];  // +0x4AE0 .. +0x26E1B embedded SHIP_IDF and tail fields
    int m_modelId;                        // +0x26E1C ship model entity id
};

#endif

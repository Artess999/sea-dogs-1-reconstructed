#ifndef _FISH_H_
#define _FISH_H_

#include <windows.h>
#include <stdlib.h>
#include <math.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Fish.dll: a school of sharks that spawns near the camera when the
// coordinator reports shallow water. The module has three classes: the
// 44-byte unit (one shark), the 52-byte group (a school of at most one unit),
// and the main FISH entity (0x6A4 bytes) holding 16 groups and 16 units.

// The "sea" interface reached through VAPI v40(v42("sea", 0)): slot 0x2C
// returns the water height at (x, z).
class FISH_SEA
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
    virtual float GetHeight(float x, float z);
};

// The "coordinator" interface reached through VAPI v40(v42("coordinator", 0)):
// slot 0x2C returns a parameter float by index.
class FISH_COORD
{
public:
    virtual void c00();
    virtual void c01();
    virtual void c02();
    virtual void c03();
    virtual void c04();
    virtual void c05();
    virtual void c06();
    virtual void c07();
    virtual void c08();
    virtual void c09();
    virtual void c10();
    virtual float GetFloat(int index);
};

// The view/camera descriptor returned by VAPI v75(0): camera position at +0x18.
struct FISH_VIEW
{
    char  pad[0x18];
    float x;                // +0x18
    float y;                // +0x1C
    float z;                // +0x20
};

class FISH_UNIT
{
public:
    FISH_UNIT();
    virtual ~FISH_UNIT();

    void Update(float delta);
    void MakeMatrix(float * matrix);

    byte  m_04;             // +0x04
    char  pad[3];           // +0x05 .. +0x07
    float m_x;              // +0x08
    float m_y;              // +0x0C
    float m_z;              // +0x10
    float m_roll;           // +0x14
    float m_yaw;            // +0x18
    float m_pitch;          // +0x1C
    float m_yawVel;         // +0x20
    float m_pitchVel;       // +0x24
    float m_speed;          // +0x28
};

class FISH_GROUP
{
public:
    FISH_GROUP();
    virtual ~FISH_GROUP();

    void Add(FISH_UNIT * unit);
    void Init(float x, float z);
    void Clear();
    void AddForce(FISH_GROUP * other);
    void Update(float x, float z, float delta);

    int m_count;            // +0x04
    FISH_UNIT * m_units[1]; // +0x08
    float m_x;              // +0x0C
    float m_y;              // +0x10
    float m_z;              // +0x14
    float m_vx;             // +0x18
    float m_vz;             // +0x1C
    float m_20;             // +0x20
    float m_24;             // +0x24
    float m_28;             // +0x28
    float m_forceX;         // +0x2C
    float m_forceZ;         // +0x30
};

class FISH : public Entity
{
public:
    FISH();
    virtual ~FISH();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);

    bool Spawn();

    dword m_04;                 // +0x004
    dword m_08;                 // +0x008
    dword m_0C;                 // +0x00C
    char  m_pad10[0x74];        // +0x010 .. +0x083
    VAPI * m_api;               // +0x084
    SERVICE * m_renderer;       // +0x088
    FISH_SEA * m_sea;           // +0x08C
    long  m_handle;             // +0x090
    dword m_94;                 // +0x094
    byte  m_98;                 // +0x098
    char  m_pad99[3];           // +0x099 .. +0x09B
    FISH_GROUP m_groups[16];    // +0x09C .. +0x3DB
    FISH_UNIT m_units[16];      // +0x3DC .. +0x69B
    dword m_69C;                // +0x69C
    dword m_6A0;                // +0x6A0
};

#endif

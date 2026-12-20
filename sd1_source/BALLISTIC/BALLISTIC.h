#ifndef _BALLISTIC_H_
#define _BALLISTIC_H_

#include "d_types.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Typed cursor over the 0x0E payload starting at message->reserved.
union BALLISTIC_MESSAGE_CURSOR
{
    dword *words;
    float *floats;
};

// Local view of the "coordinator" object (VAPI v42/v40). Only GetFloat (+0x2C)
// and GetInt (+0x34) are called; the cNN slots are unnamed vtable placeholders.
class BALLISTIC_COORD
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
    virtual float GetFloat(dword index);  // +0x2C
    virtual void c12();
    virtual dword GetInt(dword index);  // +0x34
};

// BALLISTIC.dll: cannonball projectile entity. The object is 0x2B8 bytes:
// the standard 0x158 base, the projectile fields, an embedded 0x58 trail
// object and a 0xC0 four-record cloud block.
class BALLISTIC_BASE : public Entity
{
public:
    BALLISTIC_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;           // +0x004 entity id
    dword unk_08;         // +0x008 unused
    dword m_flags;        // +0x00C object flags
    long m_handle;        // +0x010 model handle
    dword unk_14;         // +0x014 unused
    dword m_active;       // +0x018 active flag
    char pad_01C[0x18];   // +0x01C .. +0x033
    dword m_traceFilter;  // +0x034 payload word 0, trace filter list head
    char pad_038[0x18];   // +0x038 .. +0x04F
    void *m_ship;         // +0x050 cached ship logic pointer
    char pad_054[0x30];   // +0x054 .. +0x083
    dword m_matrix[16];   // +0x084 .. +0x0C3
    char pad_0C4[0x40];   // +0x0C4 .. +0x103
    dword unk_104[3];     // +0x104 .. +0x10F zeroed by the constructor
    float m_boundsA[3];   // +0x110 .. +0x11B
    float m_boundsB[3];   // +0x11C .. +0x127
    float unk_128[3];     // +0x128 .. +0x133 unused
    float m_radius;       // +0x134 model scale
    dword unk_138;        // +0x138 unused
    dword unk_13C;        // +0x13C unused
    float m_value[6];     // +0x140 .. +0x157
};

class BALLISTIC_TRAIL
{
public:
    BALLISTIC_TRAIL();
    virtual ~BALLISTIC_TRAIL();

    void Add(int delta, float x, float y, float z);

    int m_accum;             // +0x04
    int m_total;             // +0x08
    float m_prevX;           // +0x0C
    float m_prevY;           // +0x10
    float m_prevZ;           // +0x14
    float m_dx;              // +0x18
    float m_dy;              // +0x1C
    float m_dz;              // +0x20
    VEC3_UNION m_points[4];  // +0x24 .. +0x53
    int m_frameParity;       // +0x54
};

struct BALLISTIC_CLOUD_RECORD
{
    float pos[3];     // +0x00 .. +0x0B
    float matrix[9];  // +0x0C .. +0x2F
};

class BALLISTIC_CLOUD
{
public:
    BALLISTIC_CLOUD();

    BALLISTIC_CLOUD_RECORD m_records[4];  // +0x00 .. +0xBF
};

struct BALLISTIC_SHIP
{
    char pad_000[0x1C4];   // +0x000 .. +0x1C3
    dword m_shipCategory;  // +0x1C4 ship category
    char pad_1C8[0x36C];   // +0x1C8 .. +0x533
    dword m_cannonType;    // +0x534 first four chars of the loaded ammo type
};

struct BALLISTIC_ENTITY
{
    char pad_000[0x0C];      // +0x00 .. +0x0B
    byte m_flags;            // +0x0C entity flags
    char pad_00D[0x43];      // +0x0D .. +0x4F
    BALLISTIC_SHIP *m_ship;  // +0x50 ship logic pointer
};

class BALLISTIC : public BALLISTIC_BASE
{
public:
    BALLISTIC()
    {
        m_drawSprite = 0;
        m_drawKnippel = 0;
        m_drawTrail = 0;
        m_drawCloud = 0;
        m_specialShot = 0;
    }

    virtual ~BALLISTIC();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    VAPI *m_api;              // +0x158
    SERVICE *m_service;       // +0x15C
    long m_effectTexture;     // +0x160 trail/shrapnel/cloud texture
    long m_spriteTexture;     // +0x164 base sprite texture
    byte m_drawSprite;        // +0x168 draw the base sprite
    byte m_drawKnippel;       // +0x169 call SERVICE::RenderCoreItem(m_id)
    byte m_drawCloud;         // +0x16A draw the four cloud records
    byte m_drawTrail;         // +0x16B draw the trail and advance it
    dword m_projectileKind;   // +0x16C projectile kind 0..3 (or 0xBABA raw)
    float m_horizontalSpeed;  // +0x170 power * cos(pitch)
    float m_verticalSpeed;    // +0x174 power * sin(pitch)
    float m_yawCos;           // +0x178 cos(yaw)
    float m_yawSin;           // +0x17C sin(yaw)
    float m_flightTime;       // +0x180 elapsed flight time
    float m_halfGravity;      // +0x184 half gravity (-4.9 default)
    float m_startX;           // +0x188 initial position x
    float m_startY;           // +0x18C initial position y
    float m_startZ;           // +0x190 initial position z
    float m_maxRange;         // +0x194 maximum horizontal flight range
    float m_damage;           // +0x198 payload damage
    BALLISTIC_TRAIL m_trail;  // +0x19C .. +0x1F3
    BALLISTIC_CLOUD m_cloud;  // +0x1F4 .. +0x2B3
    byte m_specialShot;       // +0x2B4 alternate shot texture/damage flag
};

#endif

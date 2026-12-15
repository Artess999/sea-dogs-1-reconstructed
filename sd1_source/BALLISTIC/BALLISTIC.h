#ifndef _BALLISTIC_H_
#define _BALLISTIC_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// Type 0x0E payload (message +0x10): node id, five floats, power, lifetime.
struct BALLISTIC_MESSAGE_0E
{
    dword m_34;             // +0x00 (= message +0x10)
    float value[5];         // +0x04 .. +0x17
    float power;            // +0x18 (= message +0x28)
    float m_198;            // +0x1C (= message +0x2C)
};

// BALLISTIC.dll: cannonball projectile entity. The object is 0x2B8 bytes:
// the standard 0x158 base, the projectile fields, an embedded 0x58 trail
// object and a 0xC0 four-record cloud block.


struct BALLISTIC_VEC3
{
    union
    {
        struct { float x; float y; float z; };
        float f[3];
        dword bits[3];
    };
};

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
    virtual float GetFloat(dword index);        // +0x2C
    virtual void c12();
    virtual dword GetInt(dword index);          // +0x34
};

class BALLISTIC_BASE : public Entity
{
public:
    BALLISTIC_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_id;             // +0x004
    dword m_8;              // +0x008
    dword m_flags;          // +0x00C
    long  m_handle;         // +0x010
    dword m_14;             // +0x014
    dword m_18;             // +0x018
    char  pad0[0x18];       // +0x01C .. +0x033
    dword m_34;             // +0x034
    char  pad1[0x18];       // +0x038 .. +0x04F
    void *m_50;             // +0x050
    char  pad2[0x30];       // +0x054 .. +0x083
    dword m_quad[16];       // +0x084 .. +0x0C3
    char  pad3[0x40];       // +0x0C4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    float m_110[3];         // +0x110 .. +0x11B
    float m_11C[3];         // +0x11C .. +0x127
    float m_128[3];         // +0x128 .. +0x133
    float m_134;            // +0x134
    dword m_138;            // +0x138
    dword m_13C;            // +0x13C
    float m_value[6];       // +0x140 .. +0x157
};

class BALLISTIC_TRAIL
{
public:
    BALLISTIC_TRAIL();
    virtual ~BALLISTIC_TRAIL();

    void Add(int delta, float x, float y, float z);

    int m_accum;            // +0x04
    int m_total;            // +0x08
    float m_prevX;          // +0x0C
    float m_prevY;          // +0x10
    float m_prevZ;          // +0x14
    float m_dx;             // +0x18
    float m_dy;             // +0x1C
    float m_dz;             // +0x20
    BALLISTIC_VEC3 m_points[4]; // +0x24 .. +0x53
    int m_frameParity;      // +0x54
};

struct BALLISTIC_CLOUD_RECORD
{
    float pos[3];           // +0x00 .. +0x0B
    float matrix[9];        // +0x0C .. +0x2F
};

class BALLISTIC_CLOUD
{
public:
    BALLISTIC_CLOUD();

    BALLISTIC_CLOUD_RECORD m_rec[4]; // +0x00 .. +0xBF
};

struct BALLISTIC_SHIP
{
    char  pad0[0x1C4];      // +0x000 .. +0x1C3
    dword m_1C4;            // +0x1C4
    char  pad1[0x36C];      // +0x1C8 .. +0x533
    dword m_534;            // +0x534
};

struct BALLISTIC_ENTITY
{
    char  pad0[0x0C];       // +0x00 .. +0x0B
    byte  m_0C;             // +0x0C
    char  pad0D[0x43];      // +0x0D .. +0x4F
    BALLISTIC_SHIP *m_50;   // +0x50
};

class BALLISTIC : public BALLISTIC_BASE
{
public:
    BALLISTIC()
    {
        m_168 = 0;
        m_169 = 0;
        m_16B = 0;
        m_16A = 0;
        m_2B4 = 0;
    }
    virtual ~BALLISTIC();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    VAPI *m_api;            // +0x158
    SERVICE *m_service;     // +0x15C
    long m_160;             // +0x160
    long m_164;             // +0x164
    byte m_168;             // +0x168
    byte m_169;             // +0x169
    byte m_16A;             // +0x16A
    byte m_16B;             // +0x16B
    dword m_16C;            // +0x16C
    float m_170;            // +0x170
    float m_174;            // +0x174
    float m_178;            // +0x178
    float m_17C;            // +0x17C
    float m_180;            // +0x180
    float m_184;            // +0x184
    float m_188;            // +0x188
    float m_18C;            // +0x18C
    float m_190;            // +0x190
    float m_194;            // +0x194
    float m_198;            // +0x198
    BALLISTIC_TRAIL m_trail; // +0x19C .. +0x1F3
    BALLISTIC_CLOUD m_cloud; // +0x1F4 .. +0x2B3
    byte m_2B4;              // +0x2B4
};

#endif

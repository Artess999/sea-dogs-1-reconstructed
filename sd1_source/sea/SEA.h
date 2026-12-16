#ifndef _SEA_H_
#define _SEA_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "service.h"
#include "vapi.h"

// Three-float vector helper matching the engine CVECTOR value type.
struct SEA_VEC3
{
    union
    {
        struct { float x, y, z; };
        float v[3];
    };

    SEA_VEC3() {}
    SEA_VEC3(float a) { x = a; y = a; z = a; }
    SEA_VEC3(float _x, float _y, float _z) { x = _x; y = _y; z = _z; }

    SEA_VEC3 operator + (const SEA_VEC3 & o) const
    {
        return SEA_VEC3(x + o.x, y + o.y, z + o.z);
    }

    SEA_VEC3 operator - (const SEA_VEC3 & o) const
    {
        return SEA_VEC3(x - o.x, y - o.y, z - o.z);
    }

    SEA_VEC3 operator * (float f) const
    {
        return SEA_VEC3(x * f, y * f, z * f);
    }

    SEA_VEC3 & operator *= (float f)
    {
        x *= f;
        y *= f;
        z *= f;
        return *this;
    }
};

// Output block for SERVICE::v32 (slot 0x80) ray/trace service.
// The three 32-bit outputs are hit descriptors (entity handle, flags and
// material parameter, matching the other modules' trace calls); the float
// block is the six-float surface output with the normal in [0..2] and the
// surface material/value in [3].
struct SEA_TRACE_HIT
{
    dword hitHandle;        // +0x00 hit entity handle (VAPI::v40)
    dword hitFlags;         // +0x04 hit flags
    dword hitParam;         // +0x08 hit material/event parameter
    float surface[6];       // +0x0C normal [0..2], surface value [3], pad [4..5]
};

// The object behind the 0x12C view slot (v75(v73(vp))): a camera view with
// its fov scale at +0x10, world position at +0x18 and euler angles at +0x24.
struct SEA_VIEW
{
    byte  pad_00[0x10];   // +0x00 .. +0x0F
    float m_10;           // +0x10
    float pad_14;         // +0x14
    SEA_VEC3 pos;         // +0x18 .. +0x23
    SEA_VEC3 ang;         // +0x24 .. +0x2F
};

// The island entity returned by v40(handle): its map rectangle at +0xB4/+0xBC,
// half extents at +0x11C/+0x124.
struct SEA_ISLAND
{
    byte  pad_00[0xB4];   // +0x000 .. +0x0B3
    float m_B4;           // +0x0B4 origin x
    byte  pad_B8[0x04];   // +0x0B8 .. +0x0BB
    float m_BC;           // +0x0BC origin z
    byte  pad_C0[0x5C];   // +0x0C0 .. +0x11B
    float m_11C;          // +0x11C width
    float pad_120;        // +0x120
    float m_124;          // +0x124 height
};

// The coordinator service object. Only slots +0x2C, +0x34, +0x38 and +0x3C
// are called by this module.
class SEA_COORDINATOR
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
    virtual float GetFloat(dword id);                // +0x2C
    virtual void c12();                              // +0x30
    virtual int GetInt(dword id);                    // +0x34
    virtual void SetInt(dword id, dword value);      // +0x38
    virtual void GetVector(dword id, float * out);   // +0x3C
};

// One output triangle record (16 bytes) in the quad block array at +0x180.
struct SEA_BLOCK
{
    dword m_a;            // +0x00
    dword m_b;            // +0x04
    dword m_c;            // +0x08
    dword m_d;            // +0x0C saved +0x10 value
};

// One flexible vertex (40 bytes) in the vertex array at +0x10180.
struct SEA_VERTEX
{
    float x;              // +0x00
    float y;              // +0x04
    float z;              // +0x08
    float pad_0C;         // +0x0C
    float pad_10;         // +0x10
    float pad_14;         // +0x14
    float texU;           // +0x18
    float texV;           // +0x1C
    dword diffuse;        // +0x20
    dword specular;       // +0x24
};

// The wave coefficient row stored at 0x1000BB20: only the two middle fields
// are written and read.
struct SEA_WAVE_COEF
{
    float pad_00;         // +0x00
    float m_a;            // +0x04
    float m_b;            // +0x08
    float pad_0C;         // +0x0C
};

// Message type 0x0E payload.
struct SEA_MESSAGE_14
{
    MESSAGE_HEAD head;    // +0x00 .. +0x0F
    float m_10;           // +0x10
    float m_14;           // +0x14
    float m_18;           // +0x18
    float m_1C;           // +0x1C
    dword m_20;           // +0x20 config id
    dword m_24;           // +0x24 island handle
    float m_28;           // +0x28
    float m_2C;           // +0x2C
    float m_30;           // +0x30
    float m_34;           // +0x34
};

// Message type 0x9F payload.
struct SEA_MESSAGE_9F
{
    MESSAGE_HEAD head;    // +0x00 .. +0x0F
    dword m_10;           // +0x10
    dword m_14;           // +0x14
    dword m_18;           // +0x18
};

// One dword of the sequential message payload cursor.
union SEA_MESSAGE_VALUE
{
    dword d;
    float f;
};

// The transform builder at 0x100032F0: a thiscall that fills a 4x4 matrix at
// ECX from three integer translation values and three float angles.
struct SEA_MATRIX
{
    float m[16];

    void Build(float tx, float ty, float tz, float ax, float ay, float az,
               float unused);
};

class SEA;

class SEA_BASE : public Entity
{
public:
    SEA_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_04;                 // +0x004
    dword m_08;                 // +0x008
    dword m_0C;                 // +0x00C
    dword m_10;                 // +0x010
    dword m_14;                 // +0x014
    dword m_18;                 // +0x018
    byte  pad_1C[0x68];         // +0x01C .. +0x083
    dword unk_84[16];           // +0x084 .. +0x0C3
    byte  pad_C4[0x40];         // +0x0C4 .. +0x103
    dword unk_104[3];           // +0x104 .. +0x10F
    SEA_VEC3 unk_110;           // +0x110 .. +0x11B
    SEA_VEC3 unk_11C;           // +0x11C .. +0x127
    SEA_VEC3 unk_128;           // +0x128 .. +0x133
    float unk_134;              // +0x134
    byte  pad_138[0x08];        // +0x138 .. +0x13F
    float m_value[6];           // +0x140 .. +0x157
};

class SEA : public SEA_BASE
{
public:
    virtual ~SEA()
    {
        if (m_pMap)
            delete [] m_pMap;
        delete [] m_pPhaseOffsets;
        delete [] m_pSteps;
        delete [] m_pCounts;
        delete [] m_pRadial;
        delete [] m_pRingCounts;
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual float WaveHeight(float x, float z);
    virtual dword SetSaved(dword value);
    virtual void f9(dword a, dword b, dword c, dword d, dword e);
    virtual dword GetSaved();

    inline float CalcWaveHeight(float x, float z);
    void GenerateCosTable();
    void BuildWaveTables();

    SEA_VEC3 m_158;             // +0x158 .. +0x163
    SEA_VEC3 m_color2;          // +0x164 .. +0x16F (v34(5) rgb)
    SEA_VEC3 m_color1;          // +0x170 .. +0x17B (v34(4) rgb)
    float m_17C;                // +0x17C

    SEA_BLOCK m_blocks[4096];   // +0x00180 .. +0x1017F
    SEA_VERTEX m_vertices[4096];// +0x10180 .. +0x3817F

    dword m_38180;              // +0x38180
    SEA_VERTEX *m_pVertices;    // +0x38184
    SEA_BLOCK *m_pBlocks;       // +0x38188
    dword m_3818C;              // +0x3818C
    dword m_38190;              // +0x38190
    dword m_unk38194;           // +0x38194
    dword m_unk38198;           // +0x38198
    dword m_saved10;            // +0x3819C
    dword m_381A0;              // +0x381A0
    dword m_381A4;              // +0x381A4
    dword m_381A8;              // +0x381A8
    dword m_381AC;              // +0x381AC
    float m_381B0;              // +0x381B0
    byte  pad_381B4[0x0C];      // +0x381B4 .. +0x381BF

    VAPI *m_api;                // +0x381C0
    SERVICE *m_service;         // +0x381C4
    dword m_vertexCount;        // +0x381C8
    dword m_blockCount;         // +0x381CC
    float m_381D0;              // +0x381D0
    float m_381D4;              // +0x381D4
    float m_381D8;              // +0x381D8
    dword m_time;               // +0x381DC
    dword m_381E0;              // +0x381E0
    float m_381E4;              // +0x381E4
    dword m_381E8;              // +0x381E8
    dword m_381EC;              // +0x381EC
    float m_381F0;              // +0x381F0
    float m_381F4;              // +0x381F4
    float m_381F8;              // +0x381F8
    float m_381FC;              // +0x381FC
    float m_38200;              // +0x38200
    dword m_38204;              // +0x38204
    float m_38208;              // +0x38208
    float m_3820C;              // +0x3820C
    float m_38210;              // +0x38210
    float m_38214;              // +0x38214
    dword pad_38218[4];         // +0x38218 .. +0x38227
    dword m_38228;              // +0x38228
    dword m_3822C;              // +0x3822C
    dword pad_38230;            // +0x38230
    dword m_38234;              // +0x38234
    dword pad_38238[2];         // +0x38238 .. +0x3823F
    float m_38240;              // +0x38240
    byte  pad_38244[0x0C];      // +0x38244 .. +0x3824F
    dword m_islandHandle;       // +0x38250
    dword m_islandRow;          // +0x38254
    int   m_mapWidth;           // +0x38258
    int   m_mapHeight;          // +0x3825C
    char *m_pMap;               // +0x38260
    dword pad_38264;            // +0x38264
    float m_originX;            // +0x38268
    float m_originZ;            // +0x3826C
    float m_gridStep;           // +0x38270
    float m_density;            // +0x38274
    SEA_VEC3 m_vec;             // +0x38278 .. +0x38283
    float m_angles[7];          // +0x38284 .. +0x3829F
    float m_382A0;              // +0x382A0
    dword m_382A4;              // +0x382A4
    float m_382A8;              // +0x382A8
    dword pad_382AC;            // +0x382AC
    dword m_382B0;              // +0x382B0
    byte  pad_382B4[0x0C];      // +0x382B4 .. +0x382BF
    dword m_382C0;              // +0x382C0
    float m_382C4;              // +0x382C4
    float m_382C8;              // +0x382C8
    float m_382CC;              // +0x382CC
    dword m_382D0;              // +0x382D0
    float m_382D4;              // +0x382D4
    float m_382D8;              // +0x382D8
    float *m_pPhaseOffsets;     // +0x382DC
    float *m_pSteps;            // +0x382E0
    dword *m_pCounts;           // +0x382E4
    dword m_382E8;              // +0x382E8
    dword m_382EC;              // +0x382EC
    dword m_382F0;              // +0x382F0
    float *m_pRadial;           // +0x382F4
    dword *m_pRingCounts;       // +0x382F8
};

#endif

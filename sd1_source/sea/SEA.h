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
        struct
        {
            float x, y, z;
        };

        float v[3];
    };

    SEA_VEC3()
    {
    }

    SEA_VEC3(float value)
    {
        x = value;
        y = value;
        z = value;
    }

    SEA_VEC3(float xValue, float yValue, float zValue)
    {
        x = xValue;
        y = yValue;
        z = zValue;
    }

    SEA_VEC3 operator+(const SEA_VEC3 &other) const
    {
        return SEA_VEC3(x + other.x, y + other.y, z + other.z);
    }

    SEA_VEC3 operator-(const SEA_VEC3 &other) const
    {
        return SEA_VEC3(x - other.x, y - other.y, z - other.z);
    }

    SEA_VEC3 operator*(float scale) const
    {
        return SEA_VEC3(x * scale, y * scale, z * scale);
    }

    SEA_VEC3 &operator-=(const SEA_VEC3 &other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    SEA_VEC3 &operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }
};

// The object behind the 0x12C view slot (v75(v73(viewIndex))): a camera view
// with its fov scale at +0x10, world position at +0x18 and euler angles at
// +0x24.
struct SEA_VIEW
{
    byte pad_00[0x10];  // +0x00 .. +0x0F
    float m_fovScale;   // +0x10
    float pad_14;       // +0x14
    SEA_VEC3 pos;       // +0x18 .. +0x23
    SEA_VEC3 ang;       // +0x24 .. +0x2F
};

// The island entity returned by v40(handle): its map rectangle at +0xB4/+0xBC,
// half extents at +0x11C/+0x124.
struct SEA_ISLAND
{
    byte pad_00[0xB4];   // +0x000 .. +0x0B3
    float m_originX;     // +0x0B4 origin x
    byte pad_B8[0x04];   // +0x0B8 .. +0x0BB
    float m_originZ;     // +0x0BC origin z
    byte pad_C0[0x5C];   // +0x0C0 .. +0x11B
    float m_halfWidth;   // +0x11C half width
    float pad_120;       // +0x120
    float m_halfHeight;  // +0x124 half height
};

// The coordinator service object. Only slots +0x2C, +0x34, +0x38 and +0x3C
// are called by this module.
class SEA_COORDINATOR
{
public:
    virtual void unkSlot00();
    virtual void unkSlot04();
    virtual void unkSlot08();
    virtual void unkSlot0C();
    virtual void unkSlot10();
    virtual void unkSlot14();
    virtual void unkSlot18();
    virtual void unkSlot1C();
    virtual void unkSlot20();
    virtual void unkSlot24();
    virtual void unkSlot28();
    virtual float GetFloat(dword id);              // +0x2C
    virtual void unkSlot30();                      // +0x30
    virtual int GetInt(dword id);                  // +0x34
    virtual void SetInt(dword id, dword value);    // +0x38
    virtual void GetVector(dword id, float *out);  // +0x3C
};

// One output triangle record (16 bytes) in the quad block array at +0x180.
struct SEA_BLOCK
{
    dword i0;       // +0x00 vertex index
    dword i1;       // +0x04 vertex index
    dword i2;       // +0x08 vertex index
    dword texture;  // +0x0C texture handle saved by SetSaved
};

// One flexible vertex (40 bytes) in the vertex array at +0x10180.
struct SEA_VERTEX
{
    float x;         // +0x00
    float y;         // +0x04
    float z;         // +0x08
    float pad_0C;    // +0x0C
    float pad_10;    // +0x10
    float pad_14;    // +0x14
    float texU;      // +0x18
    float texV;      // +0x1C
    dword diffuse;   // +0x20
    dword specular;  // +0x24
};

// The wave coefficient row stored at 0x1000BB20: only the two middle fields
// are written and read.
struct SEA_WAVE_COEF
{
    float pad_00;  // +0x00
    float unk_04;  // +0x04
    float unk_08;  // +0x08
    float pad_0C;  // +0x0C
};

// Message type 0x0E payload.
struct SEA_MESSAGE_14
{
    MESSAGE_HEAD head;          // +0x00 .. +0x0F
    float m_seaSpeed;           // +0x10
    float m_seaAmplitude;       // +0x14
    float m_textureScale;       // +0x18
    float m_waterTransparency;  // +0x1C
    dword m_configId;           // +0x20 config id
    dword m_islandHandle;       // +0x24 island handle
    float m_sunDirX;            // +0x28
    float m_sunDirY;            // +0x2C
    float m_sunDirZ;            // +0x30
    float unk_34;               // +0x34
};

// Message type 0x9F payload.
struct SEA_MESSAGE_9F
{
    MESSAGE_HEAD head;  // +0x00 .. +0x0F
    dword unk_10;       // +0x10
    dword unk_14;       // +0x14
    dword unk_18;       // +0x18
};

// One dword of the sequential message payload cursor.
union SEA_MESSAGE_VALUE
{
    dword dwordValue;
    float floatValue;
};

// The transform builder at 0x100032F0: a thiscall that fills a 4x4 matrix at
// ECX from three integer translation values and three float angles.
struct SEA_MATRIX
{
    float m[16];

    void Build(float tx, float ty, float tz, float ax, float ay, float az, float);
};

class SEA;

class SEA_BASE : public Entity
{
public:
    SEA_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword unk_04;        // +0x004
    dword unk_08;        // +0x008
    dword m_flags;       // +0x00C
    dword m_mesh;        // +0x010 active mesh descriptor pointer
    dword unk_14;        // +0x014
    dword unk_18;        // +0x018
    byte pad_1C[0x68];   // +0x01C .. +0x083
    dword unk_84[16];    // +0x084 .. +0x0C3
    byte pad_C4[0x40];   // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F
    SEA_VEC3 unk_110;    // +0x110 .. +0x11B
    SEA_VEC3 unk_11C;    // +0x11C .. +0x127
    SEA_VEC3 unk_128;    // +0x128 .. +0x133
    float unk_134;       // +0x134
    byte pad_138[0x08];  // +0x138 .. +0x13F
    float m_value[6];    // +0x140 .. +0x157
};

class SEA : public SEA_BASE
{
public:
    virtual ~SEA()
    {
        if (m_pMap)
            delete[] m_pMap;
        delete[] m_pPhaseOffsets;
        delete[] m_pSteps;
        delete[] m_pCounts;
        delete[] m_pRadial;
        delete[] m_pRingCounts;
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword viewIndex);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual float WaveHeight(float x, float z);
    virtual dword SetSaved(dword value);
    // Slot 13 (+0x34): empty five-dword virtual hook.  The reference body is
    // a bare return with no observable state change and no semantic name
    // evidence, so it stays the f9 placeholder.
    virtual void f9(dword, dword, dword, dword, dword);
    virtual dword GetSaved();

    inline float CalcWaveHeight(float x, float z);
    void GenerateCosTable();
    void BuildWaveTables();

    SEA_VEC3 m_directColor;  // +0x158 .. +0x163 (coordinator vector 0)
    SEA_VEC3 m_skySpecular;  // +0x164 .. +0x16F (v34(5) rgb)
    SEA_VEC3 m_skyColor;     // +0x170 .. +0x17B (v34(4) rgb)
    float m_skyBrightArea;   // +0x17C

    SEA_BLOCK m_blocks[4096];     // +0x00180 .. +0x1017F
    SEA_VERTEX m_vertices[4096];  // +0x10180 .. +0x3817F

    dword unk_38180;          // +0x38180 mesh descriptor header
    SEA_VERTEX *m_pVertices;  // +0x38184
    SEA_BLOCK *m_pBlocks;     // +0x38188
    dword m_meshVertexCount;  // +0x3818C
    dword m_meshBlockCount;   // +0x38190
    dword unk_38194;          // +0x38194
    dword unk_38198;          // +0x38198
    dword m_textureHandle;    // +0x3819C saved texture handle
    dword unk_381A0;          // +0x381A0
    dword unk_381A4;          // +0x381A4
    dword unk_381A8;          // +0x381A8
    dword unk_381AC;          // +0x381AC
    float unk_381B0;          // +0x381B0
    byte pad_381B4[0x0C];     // +0x381B4 .. +0x381BF

    VAPI *m_api;                 // +0x381C0
    SERVICE *m_service;          // +0x381C4
    dword m_vertexCount;         // +0x381C8
    dword m_blockCount;          // +0x381CC
    float m_textureScale;        // +0x381D0
    float m_waterTransparency;   // +0x381D4
    float unk_381D8;             // +0x381D8
    dword m_time;                // +0x381DC
    dword unk_381E0;             // +0x381E0
    float unk_381E4;             // +0x381E4
    dword m_waveDirectionCount;  // +0x381E8
    dword m_waveLayerCount;      // +0x381EC
    float m_spectrumScale;       // +0x381F0
    float unk_381F4;             // +0x381F4
    float unk_381F8;             // +0x381F8
    float m_amplitudeExponent;   // +0x381FC
    float m_decayExponent;       // +0x38200
    dword unk_38204;             // +0x38204
    float m_waveFrequency;       // +0x38208
    float unk_3820C;             // +0x3820C
    float m_waveAmplitude;       // +0x38210
    float unk_38214;             // +0x38214
    dword pad_38218[4];          // +0x38218 .. +0x38227
    dword unk_38228;             // +0x38228
    dword unk_3822C;             // +0x3822C
    dword pad_38230;             // +0x38230
    dword unk_38234;             // +0x38234
    dword pad_38238[2];          // +0x38238 .. +0x3823F
    float unk_38240;             // +0x38240
    byte pad_38244[0x0C];        // +0x38244 .. +0x3824F
    dword m_islandHandle;        // +0x38250
    dword m_islandRow;           // +0x38254
    int m_mapWidth;              // +0x38258
    int m_mapHeight;             // +0x3825C
    char *m_pMap;                // +0x38260
    dword pad_38264;             // +0x38264
    float m_originX;             // +0x38268
    float m_originZ;             // +0x3826C
    float m_gridStep;            // +0x38270
    float m_density;             // +0x38274
    SEA_VEC3 m_sunDir;           // +0x38278 .. +0x38283
    float m_angles[7];           // +0x38284 .. +0x3829F
    float m_seaSpeed;            // +0x382A0
    dword m_seaFrequency;        // +0x382A4
    float m_seaAmplitude;        // +0x382A8
    dword pad_382AC;             // +0x382AC
    dword unk_382B0;             // +0x382B0
    byte pad_382B4[0x0C];        // +0x382B4 .. +0x382BF
    dword m_ringCount;           // +0x382C0
    float m_baseStep;            // +0x382C4
    float m_startOffset;         // +0x382C8
    float m_angleStep;           // +0x382CC
    dword m_sliceCount;          // +0x382D0
    float m_lastPosX;            // +0x382D4
    float m_lastPosZ;            // +0x382D8
    float *m_pPhaseOffsets;      // +0x382DC
    float *m_pSteps;             // +0x382E0
    dword *m_pCounts;            // +0x382E4
    dword m_radialCount;         // +0x382E8
    dword m_firstSlice;          // +0x382EC
    dword m_lastSlice;           // +0x382F0
    float *m_pRadial;            // +0x382F4
    dword *m_pRingCounts;        // +0x382F8
};

#endif

#ifndef _SAIL_H_
#define _SAIL_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fstream.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

// ---------------------------------------------------------------------------
// Engine interfaces used by the module. Slot numbers follow the vtable
// offsets read by the reference code.
// ---------------------------------------------------------------------------

class SAIL_SERVICE
{
public:
    virtual void s00();
    virtual void s01(char *name, void *data, dword flag);  // +0x04
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual dword s06(void *record);  // +0x18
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
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26(dword id);                  // +0x68
    virtual void s27(dword state, dword value);  // +0x6C
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37(dword id);  // +0x94
};

class SAIL_COORDINATOR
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
    virtual float GetFloat(dword id);  // +0x2C
    virtual void c12();
    virtual int GetInt(dword id);  // +0x34
    virtual void c14();
    virtual void GetVector(dword id, float *out);  // +0x3C
};

struct SAIL_TIME_OBJECT
{
    byte pad_00[0xE8];      // +0x000 .. +0x0E7
    unsigned int m_minute;  // +0x0E8
    unsigned int m_hour;    // +0x0EC
    unsigned int m_day;     // +0x0F0
    unsigned int m_month;   // +0x0F4
    unsigned int m_year;    // +0x0F8
};

struct SAIL_TARGET
{
    byte pad_00[0x18];          // +0x000 .. +0x017
    float x;                    // +0x018 view x
    byte pad_1C[0x04];          // +0x01C
    float z;                    // +0x020 view z
    byte pad_24[0x20];          // +0x024 .. +0x043
    float projectionScale;      // +0x044 view projection scale
    byte pad_48[0x0C];          // +0x048 .. +0x053
    int viewportHeight;         // +0x054 view viewport height
    byte pad_58[0x108 - 0x58];  // +0x058 .. +0x107
    float yaw;                  // +0x108 entity heading angle
};

struct SAIL_ITEM_NAME
{
    char name[32];
};

class SAIL_PLAYER
{
public:
    int GetStat(int index);
    int FindItem(char *name);
    int ConsumeItem(char *name, int count);

    byte pad_000[0x530];          // +0x000 .. +0x52F
    float m_crewRatio;            // +0x530
    byte pad_534[0x560 - 0x534];  // +0x534 .. +0x55F
    int m_goods[128];             // +0x560 .. +0x75F
    byte pad_760[0x7F0 - 0x760];  // +0x760 .. +0x7EF
    int m_maxRig;                 // +0x7F0
    float m_curRig;               // +0x7F4
    float m_rigRatio;             // +0x7F8
    dword m_clothMasks[16];       // +0x7FC .. +0x83B
    int m_stats[9];               // +0x83C .. +0x85F
    int m_statPenalty;            // +0x860
    int m_flags;                  // +0x864
    byte pad_868[0xA40 - 0x868];  // +0x868 .. +0xA3F
    SAIL_PLAYER *m_officers[6];   // +0xA40 .. +0xA57
    SAIL_ITEM_NAME *m_goodsNames;  // +0xA58
};

struct SAIL_SECTION
{
    dword unk_00;     // +0x00
    void *m_verts;    // +0x04
    void *m_faces;    // +0x08
    int m_vertCount;  // +0x0C
    int m_faceCount;  // +0x10
    dword unk_14;     // +0x14
    int unk_18;       // +0x18
};

struct SAIL_DESC
{
    dword m_key;         // +0x00
    dword m_type;        // +0x04
    float m_scale;       // +0x08
    float m_cornerA[3];  // +0x0C .. +0x17
    float m_cornerB[3];  // +0x18 .. +0x23
    float m_cornerC[3];  // +0x24 .. +0x2F
    float m_cornerD[3];  // +0x30 .. +0x3B
    int m_sectionCount;  // +0x3C
};

struct SAIL_DESC_VERTEX
{
    SAIL_DESC_VERTEX()
    {
    }

    dword x;         // +0x00
    dword y;         // +0x04
    dword z;         // +0x08
    dword unk_0C;    // +0x0C
    dword unk_10;    // +0x10
    dword unk_14;    // +0x14
    float u;         // +0x18
    float v;         // +0x1C
    dword color;     // +0x20
    dword specular;  // +0x24
};

struct SAIL_FILE_SECTION
{
    char m_name[32];  // +0x00 .. +0x1F
    int m_vertCount;  // +0x20
    int m_faceCount;  // +0x24
};

struct SAIL_FILE_VERTEX
{
    dword x;       // +0x00
    dword y;       // +0x04
    dword z;       // +0x08
    dword unk_0C;  // +0x0C
    dword unk_10;  // +0x10
    dword unk_14;  // +0x14
    dword color;   // +0x18
};

struct SAIL_FILE_FACE
{
    unsigned short m_i0;   // +0x00
    unsigned short m_i1;   // +0x02
    unsigned short m_i2;   // +0x04
    unsigned short m_pad;  // +0x06
    float m_uv[6];         // +0x08 .. +0x1F
};

struct SAIL_DESC_FACE
{
    dword m_i0;   // +0x00
    dword m_i1;   // +0x04
    dword m_i2;   // +0x08
    dword m_tex;  // +0x0C
};

#pragma pack(push, 1)

struct SAIL_TRI
{
    dword i0;     // +0x00
    dword i1;     // +0x04
    dword i2;     // +0x08
    dword color;  // +0x0C
};

struct SAIL_VERTEX
{
    float x;         // +0x00
    float y;         // +0x04
    float z;         // +0x08
    float unk_0C;    // +0x0C
    float unk_10;    // +0x10
    float unk_14;    // +0x14
    float u;         // +0x18
    float v;         // +0x1C
    dword color;     // +0x20
    dword specular;  // +0x24
};

struct SAIL_RENDER_VERTEX
{
    float pos;     // +0x00
    float vel;     // +0x04
    float force;   // +0x08
    float minPos;  // +0x0C
    dword index;   // +0x10
    float baseX;   // +0x14
    float baseY;   // +0x18
    float baseZ;   // +0x1C
};

struct SAIL_ACTIVE
{
    dword unk_00;        // +0x00
    SAIL_VERTEX *verts;  // +0x04
    SAIL_TRI *faces;     // +0x08
    int vertCount;       // +0x0C
    int triCount;        // +0x10
    dword unk_14;        // +0x14
    int unk_18;          // +0x18
};

// ---------------------------------------------------------------------------
// Sailcloth simulation meshes.
// ---------------------------------------------------------------------------

class SAIL_CLOTH
{
public:
    SAIL_CLOTH(SAIL_DESC *desc, int normalColor, int blockedColor);

    virtual void UpdateLod() = 0;                                      // slot 0
    virtual void Reset();                                              // slot 1
    virtual void ApplyColors(float *color, float *);                   // slot 2
    virtual void Advance(int delta) = 0;                               // slot 3
    virtual void TransitionForward() = 0;                              // slot 4
    virtual void TransitionBackward() = 0;                             // slot 5
    virtual void Block(unsigned int index) = 0;                        // slot 6
    virtual void ChangeColors(int blockedColor, int normalColor) = 0;  // slot 7
    virtual byte GetWindAngleEnabled() = 0;                            // slot 8
    virtual void SetWindAngleEnabled(byte value);                      // slot 9
    virtual void Release() = 0;                                        // slot 10
    virtual byte IsFurled() = 0;                                       // slot 11

    void UpdateLevel(unsigned int level);
    void RandomWind();
    void UpdateWind(float, float);
    double GetAngle();

    SAIL_ACTIVE m_active;          // +0x04
    SAIL_ACTIVE m_next;            // +0x20
    SAIL_VERTEX *m_verts;          // +0x3C
    SAIL_TRI *m_faces32;           // +0x40
    SAIL_TRI *m_faces8;            // +0x44
    SAIL_TRI *m_faces2;            // +0x48
    int m_level;                   // +0x4C
    SAIL_RENDER_VERTEX *m_render;  // +0x50
    float m_windMaxSpeed;          // +0x54
    float m_windForceBias;         // +0x58
    float m_windScale;             // +0x5C
    float m_turbulence;            // +0x60
    float m_normalX;               // +0x64
    float m_normalY;               // +0x68
    float m_normalZ;               // +0x6C
    float m_normalOffset;          // +0x70
    dword m_normalColor;           // +0x74
    dword m_blockedColor;          // +0x78
    dword m_mask;                  // +0x7C
    float m_scale;                 // +0x80
};

class SAIL_MESH : public SAIL_CLOTH
{
public:
    SAIL_MESH(SAIL_DESC *desc, int normalColor, int blockedColor);

    virtual void UpdateLod();                                      // 0x10003AA0
    virtual void ApplyColors(float *color, float *);               // 0x10003C80
    virtual void Block(unsigned int index);                        // 0x10003AF0
    virtual void ChangeColors(int blockedColor, int normalColor);  // 0x10003D10
    virtual byte GetWindAngleEnabled();                            // 0x10003860
    virtual void SetWindAngleEnabled(byte value);                  // 0x10003D00
    virtual void Release();                                        // 0x10003C30

    void BuildVertex(unsigned int gx, unsigned int gy, int index, SAIL_DESC *desc);  // 0x10003870
    void UpdateNeighbors(int index);                                                 // 0x10003B30

    SAIL_RENDER_VERTEX m_renderStorage[25];  // +0x84 .. +0x3A3
    byte m_renderStoragePad[15];             // +0x3A4 .. +0x3B2 layout gap matching reference object
    SAIL_VERTEX m_vertices[25];              // +0x3B3 .. +0x79A
    SAIL_TRI m_faces32Data[32];              // +0x79B .. +0x99A
    SAIL_TRI m_faces8Data[8];                // +0x99B .. +0xA1A
    SAIL_TRI m_faces2Data[2];                // +0xA1B .. +0xA3A
    byte m_windAngleEnabled;                 // +0xA3B
    float m_invLengthAB;                     // +0xA3C
    float m_invLengthAC;                     // +0xA40
};

class SAIL_MESH_LOD0 : public SAIL_MESH
{
public:
    SAIL_MESH_LOD0(SAIL_DESC *desc, int normalColor, int blockedColor, char startExpanded);

    virtual void UpdateLod();           // 0x10006480
    virtual void Advance(int delta);    // 0x10003EB0
    virtual void TransitionForward();   // 0x100064A0
    virtual void TransitionBackward();  // 0x100064C0
    virtual byte IsFurled();            // 0x10003EA0

    // helpers used by Advance
    void UpdateVertexInterior(int index);                         // 0x100059B0
    void UpdateVertexLeftEdge(int index);                         // 0x10005AD0
    void UpdateVertexRightEdge(int index);                        // 0x10005C10
    void UpdateVertexBottomEdge(int index);                       // 0x10005D50
    void UpdateVertexInteriorScaled(int index, float scale);      // 0x10005E80
    void UpdateVertexLeftEdgeScaled(int index, float scale);      // 0x10005FD0
    void UpdateVertexRightEdgeScaled(int index, float scale);     // 0x10006110
    void UpdateVertexBottomEdgeScaled(int index, float scale);    // 0x10006250
    void MoveVertexToward(int target, int source, float factor);  // 0x10006380
    void AddVertexPosition(int target, int source);               // 0x100063E0
    void CommitVertex(int index, float scale);                    // 0x10006430

    float m_rowBlend1;          // +0xA44 row 1 -> 0 blend
    float m_rowBlend2;          // +0xA48 row 2 -> 1 blend
    float m_rowBlend3;          // +0xA4C row 3 -> 2 blend
    float m_rowBlend4;          // +0xA50 row 4 -> 3 blend
    byte m_transitionForward;   // +0xA54
    byte m_transitionBackward;  // +0xA55
    byte m_furled;              // +0xA56
    byte m_transitionDirty;     // +0xA57
    int m_savedLevel;           // +0xA58
    int m_noiseTimer;           // +0xA5C
    int m_stepTimer;            // +0xA60
};

class SAIL_MESH_LOD1 : public SAIL_CLOTH
{
public:
    SAIL_MESH_LOD1(SAIL_DESC *desc, int normalColor, int blockedColor);

    virtual void UpdateLod();                                      // 0x10006D80
    virtual void ApplyColors(float *color, float *);               // 0x10006F20
    virtual void Block(unsigned int index);                        // 0x10006DD0
    virtual void ChangeColors(int blockedColor, int normalColor);  // 0x10006FA0
    virtual byte GetWindAngleEnabled();                            // 0x10006A00
    virtual void Release();                                        // 0x10006ED0

    void BuildVertex(unsigned int gx, unsigned int gy, int renderIndex, int clothIndex, SAIL_DESC *desc);  // 0x10006A10
    void CalcTargetPos(unsigned int gx, unsigned int gy, int index, SAIL_DESC *desc);                      // 0x10006C90
    void UpdateNeighbors(int index);                                                                       // 0x10006E10

    SAIL_RENDER_VERTEX m_renderStorage[15];  // +0x84 .. +0x263
    byte m_renderStoragePad[15];             // +0x264 .. +0x272 layout gap matching reference object
    SAIL_VERTEX m_vertices[15];              // +0x273 .. +0x4CA
    SAIL_TRI m_faces16Data[16];              // +0x4CB .. +0x5CA
    SAIL_TRI m_faces4Data[4];                // +0x5CB .. +0x60A
    SAIL_TRI m_faces1Data[1];                // +0x60B .. +0x61A
    byte pad_61B;                            // +0x61B
    float m_invLengthCB;                     // +0x61C
    float m_invLengthAB;                     // +0x620
    float m_target[15][3];                   // +0x624 .. +0x6D7
};

class SAIL_MESH_LOD1_LOW : public SAIL_MESH_LOD1
{
public:
    SAIL_MESH_LOD1_LOW(SAIL_DESC *desc, int normalColor, int blockedColor, char startExpanded);

    virtual void UpdateLod();           // 0x10007E40
    virtual void Advance(int delta);    // 0x100070F0
    virtual void TransitionForward();   // 0x10007E60
    virtual void TransitionBackward();  // 0x10007E80
    virtual byte IsFurled();            // 0x100070E0

    void UpdateVertexFourNeighbors(int index, int neighborA, int neighborB);   // 0x10007A20
    void UpdateVertexThreeNeighbors(int index, int neighborA, int neighborB);  // 0x10007B40
    void UpdateVertexThreeNeighborsSmoothed(int index, int neighborA);         // 0x10007C60
    void BlendTarget(int index);                                               // 0x10007D90
    void CommitVertex(int index);                                              // 0x10007E00

    float m_blendFactor;        // +0x6D8
    byte m_transitionForward;   // +0x6DC
    byte m_transitionBackward;  // +0x6DD
    byte m_furled;              // +0x6DE
    byte m_transitionDirty;     // +0x6DF
    int m_savedLevel;           // +0x6E0
    int m_noiseTimer;           // +0x6E4
    int m_stepTimer;            // +0x6E8
};

#pragma pack(pop)

// ---------------------------------------------------------------------------
// Entity hierarchy.
// ---------------------------------------------------------------------------

class SAIL_BASE : public Entity
{
public:
    SAIL_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta, dword viewIndex);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;                // +0x04
    dword unk_08;              // +0x08
    dword m_flags;             // +0x0C
    void *m_context;           // +0x10 active context pointer
    dword unk_14;              // +0x14
    dword unk_18;              // +0x18
    byte pad_1C[0x50 - 0x1C];  // +0x1C .. +0x4F
    SAIL_PLAYER *m_player;     // +0x50
    byte pad_54[0x84 - 0x54];  // +0x54 .. +0x83
    float m_matrix[16];        // +0x84 .. +0xC3
    byte pad_C4[0x40];         // +0xC4 .. +0x103
    dword unk_104[3];          // +0x104 .. +0x10F zeroed by the constructor
    float m_minX;              // +0x110
    float m_minY;              // +0x114
    float m_minZ;              // +0x118
    float m_maxX;              // +0x11C
    float m_maxY;              // +0x120
    float m_maxZ;              // +0x124
    float unk_128;             // +0x128
    float unk_12C;             // +0x12C
    float unk_130;             // +0x130
    float m_radius;            // +0x134
    byte pad_138[8];           // +0x138 .. +0x13F
    float m_value[6];          // +0x140 .. +0x157
};

struct SAIL_PAYLOAD14
{
    char *m_name;  // +0x00 (= message +0x10)
    int m_key;     // +0x04
    dword colorA;  // +0x08
    dword colorB;  // +0x0C
    dword flags;   // +0x10
    dword slotIndex;  // +0x14
};

struct SAIL_PAYLOAD21
{
    int subCommand;  // +0x00 (= message +0x10)
};

struct SAIL_PAYLOAD21_2000
{
    dword subCommand;  // +0x00
    dword colorA;      // +0x04
    dword colorB;      // +0x08
};

struct SAIL_PAYLOAD21_4101
{
    dword subCommand;  // +0x00
    dword byteCount;   // +0x04
    dword dateLow;     // +0x08
    dword dateHigh;    // +0x0C
};

struct SAIL_PAYLOAD21_4102
{
    dword subCommand;  // +0x00
    float amount;      // +0x04
};

struct SAIL_PAYLOAD25
{
    dword reserved;   // +0x00 (= message +0x10)
    float vec[3];     // +0x04 .. +0x0F
    int index;        // +0x10
    dword pad_14[5];  // +0x14 .. +0x27
    int key;          // +0x28
    dword pad_2C;     // +0x2C
    float scale;      // +0x30
};

union SAIL_PAYLOAD
{
    SAIL_PAYLOAD14 m14;
    SAIL_PAYLOAD21 m21;
    SAIL_PAYLOAD21_2000 m2000;
    SAIL_PAYLOAD21_4101 m4101;
    SAIL_PAYLOAD21_4102 m4102;
    SAIL_PAYLOAD25 m25;
};

#pragma pack(push, 1)

class SAIL : public SAIL_BASE
{
public:
    SAIL();
    virtual ~SAIL();

    virtual dword Init(void *api);                   // 0x10001430
    virtual dword Execute(dword delta);              // 0x10001CE0
    virtual dword Realize(dword delta, dword viewIndex);  // 0x10001AC0
    virtual dword ProcessMessage(LPBYTE pData);           // 0x10001510

    char LoadResource(const char *name, int key);              // 0x10002520
    SAIL_CLOTH *CreateCloth(char create, char startExpanded);  // 0x100029C0
    void ReleaseCloth();                                       // 0x10002A70
    float BlockRandom(int index);                              // 0x10002B40

    SAIL_DESC m_desc;                  // +0x158 .. +0x197
    dword m_colorA;                    // +0x198
    dword m_colorB;                    // +0x19C
    SAIL_CLOTH *m_cloth;               // +0x1A0
    int m_sectionCount;                // +0x1A4
    SAIL_SECTION *m_sections;          // +0x1A8
    int m_lastCoordinatorState;        // +0x1AC cached coordinator GetInt(1)
    float m_sailAngle;                 // +0x1B0 cloth initial angle
    int m_ownerHandle;                 // +0x1B4 root entity handle
    int m_slotIndex;                   // +0x1B8 player cloth slot
    float m_clothValueBias;            // +0x1BC
    float m_clothValueScale;           // +0x1C0
    float m_furlTimer;                 // +0x1C4
    double m_wearAccum;                // +0x1C8
    double m_lastDate;                 // +0x1D0
    dword unk_1D8;                     // +0x1D8
    unsigned int m_lodTimer;           // +0x1DC
    unsigned int m_colorRefreshTimer;  // +0x1E0
    unsigned int m_windTimer;          // +0x1E4
    VAPI *m_api;                       // +0x1E8
    SAIL_SERVICE *m_service2;          // +0x1EC
    SAIL_SERVICE *m_service3;          // +0x1F0
    SAIL_COORDINATOR *m_coordinator;   // +0x1F4
    SAIL_TIME_OBJECT *m_timeObj;       // +0x1F8
    byte m_clothReleased;              // +0x1FC
    byte m_advanceRequested;           // +0x1FD
    byte pad_1FE[2];                   // +0x1FE .. +0x1FF
};

#pragma pack(pop)

// ---------------------------------------------------------------------------
// Globals in .data / .bss.
// ---------------------------------------------------------------------------

extern signed char g_noise[0x4000];
extern dword g_noiseIndex;
extern float g_colorScale[25];
extern byte g_scaleReady;
extern float g_colorScaleLod1[15];
extern byte g_scaleReadyLod1;

extern char g_coordinatorInit[];
extern char g_coordinator[];
extern char g_sailInit[];
extern char g_sail[];
extern char g_sailclothInit[];
extern char g_sailcloth[];
extern char g_resourceDesc[];

void InitNoise();

#endif

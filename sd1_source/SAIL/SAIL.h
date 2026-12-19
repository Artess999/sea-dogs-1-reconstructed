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

// ---------------------------------------------------------------------------
// Engine interfaces used by the module. Slot numbers follow the vtable
// offsets read by the reference code.
// ---------------------------------------------------------------------------

class SAIL_API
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
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void *s40(dword id);              // +0xA0
    virtual void s41();
    virtual dword s42(char *name, char *kind);// +0xA8
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void *s50(dword kind);            // +0xC8
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void *s59(void *source);          // +0xEC
    virtual void *s60(dword flag);            // +0xF0
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual dword s73(dword a);               // +0x124
    virtual void s74();
    virtual void *s75(dword a);               // +0x12C
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual dword s86(dword a);               // +0x158
};

class SAIL_SERVICE
{
public:
    virtual void s00();
    virtual void s01(char *name, void *data, dword flag); // +0x04
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual dword s06(void *record);          // +0x18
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
    virtual void s26(dword id);               // +0x68
    virtual void s27(dword a, dword b);       // +0x6C
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37(dword id);               // +0x94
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
    virtual float GetFloat(dword id);         // +0x2C
    virtual void c12();
    virtual int GetInt(dword id);             // +0x34
    virtual void c14();
    virtual void GetVector(dword id, float *out); // +0x3C
};

struct SAIL_TIME_OBJECT
{
    byte  pad_00[0xE8];                       // +0x000 .. +0x0E7
    unsigned int m_00E8;                      // +0x0E8
    unsigned int m_00EC;                      // +0x0EC
    unsigned int m_00F0;                      // +0x0F0
    unsigned int m_00F4;                      // +0x0F4
    unsigned int m_00F8;                      // +0x0F8
};

struct SAIL_TARGET
{
    byte  pad_00[0x18];                       // +0x000 .. +0x017
    float m_18;                               // +0x018
    byte  pad_1C[0x04];                       // +0x01C
    float m_20;                               // +0x020
    byte  pad_24[0x20];                       // +0x024 .. +0x043
    float m_44;                               // +0x044
    byte  pad_48[0x0C];                       // +0x048 .. +0x053
    int   m_54;                               // +0x054
    byte  pad_58[0x108 - 0x58];               // +0x058 .. +0x107
    float m_108;                              // +0x108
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

    byte  pad_000[0x530];                     // +0x000 .. +0x52F
    float m_530;                              // +0x530
    byte  pad_534[0x560 - 0x534];             // +0x534 .. +0x55F
    int   m_values[128];                      // +0x560 .. +0x75F
    byte  pad_760[0x7F0 - 0x760];             // +0x760 .. +0x7EF
    int   m_7F0;                              // +0x7F0
    float m_7F4;                              // +0x7F4
    float m_7F8;                              // +0x7F8
    dword m_7FC[16];                          // +0x7FC .. +0x83B
    int   m_stats[9];                         // +0x83C .. +0x85F
    int   m_statPenalty;                      // +0x860
    int   m_864;                              // +0x864
    byte  pad_868[0xA40 - 0x868];             // +0x868 .. +0xA3F
    SAIL_PLAYER *m_officers[6];               // +0xA40 .. +0xA57
    SAIL_ITEM_NAME *m_names;                  // +0xA58
};

struct SAIL_SECTION
{
    dword m_00;                               // +0x00
    void *m_verts;                            // +0x04
    void *m_faces;                            // +0x08
    int   m_vertCount;                        // +0x0C
    int   m_faceCount;                        // +0x10
    dword m_14;                               // +0x14
    int   m_18;                               // +0x18
};

struct SAIL_DESC
{
    dword m_key;                              // +0x00
    dword m_type;                             // +0x04
    float m_scale;                            // +0x08
    float m_a[3];                             // +0x0C .. +0x17
    float m_b[3];                             // +0x18 .. +0x23
    float m_c[3];                             // +0x24 .. +0x2F
    float m_d[3];                             // +0x30 .. +0x3B
    int   m_sectionCount;                     // +0x3C
};

struct SAIL_DESC_VERTEX
{
    SAIL_DESC_VERTEX() {}
    dword m_00;                               // +0x00
    dword m_04;                               // +0x04
    dword m_08;                               // +0x08
    dword m_0C;                               // +0x0C
    dword m_10;                               // +0x10
    dword m_14;                               // +0x14
    float m_18;                               // +0x18
    float m_1C;                               // +0x1C
    dword m_20;                               // +0x20
    dword m_24;                               // +0x24
};


struct SAIL_FILE_SECTION
{
    char m_name[32];                          // +0x00 .. +0x1F
    int  m_vertCount;                         // +0x20
    int  m_faceCount;                         // +0x24
};

struct SAIL_FILE_VERTEX
{
    dword m_00;                               // +0x00
    dword m_04;                               // +0x04
    dword m_08;                               // +0x08
    dword m_0C;                               // +0x0C
    dword m_10;                               // +0x10
    dword m_14;                               // +0x14
    dword m_20;                               // +0x18
};

struct SAIL_FILE_FACE
{
    unsigned short m_i0;                      // +0x00
    unsigned short m_i1;                      // +0x02
    unsigned short m_i2;                      // +0x04
    unsigned short m_pad;                     // +0x06
    float m_uv[6];                            // +0x08 .. +0x1F
};

struct SAIL_DESC_FACE
{
    dword m_i0;                               // +0x00
    dword m_i1;                               // +0x04
    dword m_i2;                               // +0x08
    dword m_tex;                              // +0x0C
};

#pragma pack(push, 1)

struct SAIL_TRI
{
    dword a;                                  // +0x00
    dword b;                                  // +0x04
    dword c;                                  // +0x08
    dword color;                              // +0x0C
};

struct SAIL_VERTEX
{
    float x;                                  // +0x00
    float y;                                  // +0x04
    float z;                                  // +0x08
    float unk_0C;                             // +0x0C
    float unk_10;                             // +0x10
    float unk_14;                             // +0x14
    float u;                                  // +0x18
    float v;                                  // +0x1C
    dword color;                              // +0x20
    dword unk_24;                             // +0x24
};

struct SAIL_RENDER_VERTEX
{
    float pos;                                // +0x00
    float vel;                                // +0x04
    float force;                              // +0x08
    float minPos;                             // +0x0C
    dword index;                              // +0x10
    float baseX;                              // +0x14
    float baseY;                              // +0x18
    float baseZ;                              // +0x1C
};

struct SAIL_ACTIVE
{
    dword unk_00;                             // +0x00
    SAIL_VERTEX *verts;                       // +0x04
    SAIL_TRI *faces;                          // +0x08
    int vertCount;                            // +0x0C
    int triCount;                             // +0x10
    dword unk_14;                             // +0x14
    int unk_18;                               // +0x18
};

// ---------------------------------------------------------------------------
// Sailcloth simulation meshes.
// ---------------------------------------------------------------------------

class SAIL_CLOTH
{
public:
    SAIL_CLOTH(SAIL_DESC *desc, int a3, int a4);

    virtual void UpdateLod() = 0;             // slot 0
    virtual void Reset();                     // slot 1
    virtual void ApplyColors(float *color, float *unused); // slot 2
    virtual void Advance(int delta) = 0;      // slot 3
    virtual void TransitionForward() = 0;     // slot 4
    virtual void TransitionBackward() = 0;    // slot 5
    virtual void Block(unsigned int index) = 0; // slot 6
    virtual void ChangeColors(int a, int b) = 0; // slot 7
    virtual byte GetFlagA() = 0;              // slot 8
    virtual void SetFlagA(byte value);        // slot 9
    virtual void Release() = 0;               // slot 10
    virtual byte GetFlagB() = 0;              // slot 11

    void UpdateLevel(unsigned int level);
    void RandomWind();
    void UpdateWind(float unused1, float unused2);
    double GetAngle();

    SAIL_ACTIVE m_active;                     // +0x04
    SAIL_ACTIVE m_next;                       // +0x20
    SAIL_VERTEX *m_verts;                     // +0x3C
    SAIL_TRI *m_faces32;                      // +0x40
    SAIL_TRI *m_faces8;                       // +0x44
    SAIL_TRI *m_faces2;                       // +0x48
    int m_level;                              // +0x4C
    SAIL_RENDER_VERTEX *m_render;             // +0x50
    float m_windA;                            // +0x54
    float m_windB;                            // +0x58
    float m_windScale;                        // +0x5C
    float m_turb;                             // +0x60
    float m_nx;                               // +0x64
    float m_ny;                               // +0x68
    float m_nz;                               // +0x6C
    float m_offset;                           // +0x70
    dword m_color1;                           // +0x74
    dword m_color2;                           // +0x78
    dword m_mask;                             // +0x7C
    float m_scale;                            // +0x80
};

class SAIL_MESH : public SAIL_CLOTH
{
public:
    SAIL_MESH(SAIL_DESC *desc, int a3, int a4);

    virtual void UpdateLod();                 // 0x10003AA0
    virtual void ApplyColors(float *color, float *unused); // 0x10003C80
    virtual void Block(unsigned int index);     // 0x10003AF0
    virtual void ChangeColors(int a, int b);  // 0x10003D10
    virtual byte GetFlagA();                  // 0x10003860
    virtual void SetFlagA(byte value);        // 0x10003D00
    virtual void Release();                   // 0x10003C30

    void BuildVertex(unsigned int gx, unsigned int gy, int index, SAIL_DESC *desc); // 0x10003870
    void UpdateNeighbors(int index);          // 0x10003B30

    SAIL_RENDER_VERTEX m_renderStorage[25];   // +0x84 .. +0x3A3
    byte  m_alignSlack[15];                   // +0x3A4 .. +0x3B2
    SAIL_VERTEX m_vertices[25];               // +0x3B3 .. +0x79A
    SAIL_TRI m_faces32Data[32];               // +0x79B .. +0x99A
    SAIL_TRI m_faces8Data[8];                 // +0x99B .. +0xA1A
    SAIL_TRI m_faces2Data[2];                 // +0xA1B .. +0xA3A
    byte  m_flagA;                            // +0xA3B
    float m_scaleA;                           // +0xA3C
    float m_scaleB;                           // +0xA40
};

class SAIL_MESH_LOD0 : public SAIL_MESH
{
public:
    SAIL_MESH_LOD0(SAIL_DESC *desc, int a3, int a4, char a5);

    virtual void UpdateLod();                 // 0x10006480
    virtual void Advance(int delta);          // 0x10003EB0
    virtual void TransitionForward();         // 0x100064A0
    virtual void TransitionBackward();        // 0x100064C0
    virtual byte GetFlagB();                  // 0x10003EA0

    // helpers used by Advance
    void UpdateVertexA(int index);            // 0x100059B0
    void UpdateVertexB(int index);            // 0x10005AD0
    void UpdateVertexC(int index);            // 0x10005C10
    void UpdateVertexD(int index);            // 0x10005D50
    void UpdateVertexE(int index, float scale); // 0x10005E80
    void UpdateVertexF(int index, float scale); // 0x10005FD0
    void UpdateVertexG(int index, float scale); // 0x10006110
    void UpdateVertexH(int index, float scale); // 0x10006250
    void MoveVertexToward(int target, int source, float t); // 0x10006380
    void AddVertexPosition(int target, int source);         // 0x100063E0
    void CommitVertex(int index, float scale);              // 0x10006430

    float m_0A44;                             // +0xA44
    float m_0A48;                             // +0xA48
    float m_0A4C;                             // +0xA4C
    float m_0A50;                             // +0xA50
    byte  m_0A54;                             // +0xA54
    byte  m_0A55;                             // +0xA55
    byte  m_0A56;                             // +0xA56
    byte  m_0A57;                             // +0xA57
    int   m_0A58;                             // +0xA58
    int   m_0A5C;                             // +0xA5C
    int   m_0A60;                             // +0xA60
};

class SAIL_MESH_LOD1 : public SAIL_CLOTH
{
public:
    SAIL_MESH_LOD1(SAIL_DESC *desc, int a3, int a4);

    virtual void UpdateLod();                 // 0x10006D80
    virtual void ApplyColors(float *color, float *unused); // 0x10006F20
    virtual void Block(unsigned int index);     // 0x10006DD0
    virtual void ChangeColors(int a, int b);  // 0x10006FA0
    virtual byte GetFlagA();                  // 0x10006A00
    virtual void Release();                   // 0x10006ED0

    void BuildVertex(unsigned int gx, unsigned int gy, int renderIndex, int clothIndex, SAIL_DESC *desc); // 0x10006A10
    void CalcTargetPos(unsigned int gx, unsigned int gy, int index, SAIL_DESC *desc); // 0x10006C90
    void UpdateNeighbors(int index);          // 0x10006E10

    SAIL_RENDER_VERTEX m_renderStorage[15];   // +0x84 .. +0x263
    byte  m_alignSlack[15];                   // +0x264 .. +0x272
    SAIL_VERTEX m_vertices[15];               // +0x273 .. +0x4CA
    SAIL_TRI m_faces16Data[16];               // +0x4CB .. +0x5CA
    SAIL_TRI m_faces4Data[4];                 // +0x5CB .. +0x60A
    SAIL_TRI m_faces1Data[1];                 // +0x60B .. +0x61A
    byte  m_pad61B;                           // +0x61B
    float m_61C;                              // +0x61C
    float m_620;                              // +0x620
    float m_target[15][3];                    // +0x624 .. +0x6D7
};

class SAIL_MESH_LOD1_LOW : public SAIL_MESH_LOD1
{
public:
    SAIL_MESH_LOD1_LOW(SAIL_DESC *desc, int a3, int a4, char a5);

    virtual void UpdateLod();                 // 0x10007E40
    virtual void Advance(int delta);          // 0x100070F0
    virtual void TransitionForward();         // 0x10007E60
    virtual void TransitionBackward();        // 0x10007E80
    virtual byte GetFlagB();                  // 0x100070E0

    void UpdateA(int i, int a, int b); // 0x10007A20
    void UpdateB(int i, int a, int b); // 0x10007B40
    void UpdateC(int i, int a);               // 0x10007C60
    void BlendTarget(int index);              // 0x10007D90
    void CommitVertex(int index);             // 0x10007E00

    float m_6D8;                              // +0x6D8
    byte  m_6DC;                              // +0x6DC
    byte  m_6DD;                              // +0x6DD
    byte  m_6DE;                              // +0x6DE
    byte  m_6DF;                              // +0x6DF
    int   m_6E0;                              // +0x6E0
    int   m_6E4;                              // +0x6E4
    int   m_6E8;                              // +0x6E8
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
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE *message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4, float v5);

    dword m_04;                               // +0x04
    dword m_08;                               // +0x08
    dword m_0C;                               // +0x0C
    void *m_10;                               // +0x10 active context pointer
    dword m_14;                               // +0x14
    dword m_18;                               // +0x18
    byte  pad_1C[0x50 - 0x1C];                // +0x1C .. +0x4F
    SAIL_PLAYER *m_player;                    // +0x50
    byte  pad_54[0x84 - 0x54];                // +0x54 .. +0x83
    float m_matrix[16];                       // +0x84 .. +0xC3
    byte  pad_C4[0x40];                       // +0xC4 .. +0x103
    dword m_104[3];                           // +0x104 .. +0x10F
    float m_110;                              // +0x110
    float m_114;                              // +0x114
    float m_118;                              // +0x118
    float m_11C;                              // +0x11C
    float m_120;                              // +0x120
    float m_124;                              // +0x124
    float m_128;                              // +0x128
    float m_12C;                              // +0x12C
    float m_130;                              // +0x130
    float m_134;                              // +0x134
    byte  pad_138[8];                         // +0x138 .. +0x13F
    float m_value[6];                         // +0x140 .. +0x157
};

struct SAIL_PAYLOAD14
{
    char *m_name;                             // +0x00 (= message +0x10)
    int   m_key;                              // +0x04
    dword m198;                               // +0x08
    dword m19c;                               // +0x0C
    dword flags;                              // +0x10
    dword m1b8;                               // +0x14
};

struct SAIL_PAYLOAD21
{
    int   sub;                                // +0x00 (= message +0x10)
};

struct SAIL_PAYLOAD21_2000
{
    dword sub;                                // +0x00
    dword a;                                  // +0x04
    dword b;                                  // +0x08
};

struct SAIL_PAYLOAD21_4101
{
    dword sub;                                // +0x00
    dword magic;                              // +0x04
    dword a;                                  // +0x08
    dword b;                                  // +0x0C
};

struct SAIL_PAYLOAD21_4102
{
    dword sub;                                // +0x00
    float value;                              // +0x04
};

struct SAIL_PAYLOAD25
{
    dword reserved;                           // +0x00 (= message +0x10)
    float vec[3];                             // +0x04 .. +0x0F
    int   idx;                                // +0x10
    dword pad_14[5];                          // +0x14 .. +0x27
    int   key;                                // +0x28
    dword pad_2C;                             // +0x2C
    float scale;                              // +0x30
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

    virtual dword Init(void *api);            // 0x10001430
    virtual dword Realize(dword delta);       // 0x10001CE0
    virtual dword f4(dword a, dword b);       // 0x10001AC0
    virtual dword ProcessMessage(MESSAGE *message); // 0x10001510

    char LoadResource(const char *name, int key); // 0x10002520
    SAIL_CLOTH *CreateCloth(char a2, char a3);   // 0x100029C0
    void ReleaseCloth();                      // 0x10002A70
    float BlockRandom(int index);             // 0x10002B40

    SAIL_DESC m_desc;                         // +0x158 .. +0x197
    dword m_198;                              // +0x198
    dword m_19C;                              // +0x19C
    SAIL_CLOTH *m_cloth;                      // +0x1A0
    int m_sectionCount;                       // +0x1A4
    SAIL_SECTION *m_sections;                 // +0x1A8
    int m_1AC;                                // +0x1AC
    float m_1B0;                              // +0x1B0
    int m_1B4;                                // +0x1B4
    int m_1B8;                                // +0x1B8
    float m_1BC;                              // +0x1BC
    float m_1C0;                              // +0x1C0
    float m_1C4;                              // +0x1C4
    double m_1C8;                             // +0x1C8
    double m_1D0;                             // +0x1D0
    dword m_1D8;                              // +0x1D8
    unsigned int m_1DC;                       // +0x1DC
    unsigned int m_1E0;                       // +0x1E0
    unsigned int m_1E4;                       // +0x1E4
    SAIL_API *m_api;                          // +0x1E8
    SAIL_SERVICE *m_service2;                 // +0x1EC
    SAIL_SERVICE *m_service3;                 // +0x1F0
    SAIL_COORDINATOR *m_coordinator;          // +0x1F4
    SAIL_TIME_OBJECT *m_timeObj;              // +0x1F8
    byte m_1FC;                               // +0x1FC
    byte m_1FD;                               // +0x1FD
    byte pad_1FE[2];                          // +0x1FE .. +0x1FF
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

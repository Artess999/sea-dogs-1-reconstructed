#ifndef _TOOLS_TACTIC_H_
#define _TOOLS_TACTIC_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "TOOLS_TACTIC_strings.h"

// ---------------------------------------------------------------------------
// Engine interfaces used by this module.
// ---------------------------------------------------------------------------
class TACTIC_API
{
public:
    virtual ~TACTIC_API();                                  // +0x000
    virtual void v01();                                     // +0x004
    virtual void v02();                                     // +0x008
    virtual void v03();                                     // +0x00C
    virtual void v04();                                     // +0x010
    virtual void v05();                                     // +0x014
    virtual void v06();                                     // +0x018
    virtual void v07();                                     // +0x01C
    virtual void v08();                                     // +0x020
    virtual void v09();                                     // +0x024
    virtual void v10();                                     // +0x028
    virtual void v11();                                     // +0x02C
    virtual void v12();                                     // +0x030
    virtual void v13();                                     // +0x034
    virtual void v14();                                     // +0x038
    virtual void v15();                                     // +0x03C
    virtual void v16();                                     // +0x040
    virtual void v17();                                     // +0x044
    virtual void v18();                                     // +0x048
    virtual void v19();                                     // +0x04C
    virtual void v20();                                     // +0x050
    virtual void v21();                                     // +0x054
    virtual void v22();                                     // +0x058
    virtual void v23();                                     // +0x05C
    virtual void v24();                                     // +0x060
    virtual void v25();                                     // +0x064
    virtual void v26();                                     // +0x068
    virtual void v27();                                     // +0x06C
    virtual void v28();                                     // +0x070
    virtual void v29(void * size);                          // +0x074
    virtual void v30();                                     // +0x078
    virtual void v31();                                     // +0x07C
    virtual void v32();                                     // +0x080
    virtual void v33();                                     // +0x084
    virtual void v34();                                     // +0x088
    virtual dword v35(char * name, dword id, dword flag);   // +0x08C
    virtual void v36();                                     // +0x090
    virtual void v37();                                     // +0x094
    virtual void v38();                                     // +0x098
    virtual void v39();                                     // +0x09C
    virtual void v40();                                     // +0x0A0
    virtual void v41();                                     // +0x0A4
    virtual void v42();                                     // +0x0A8
    virtual void v43();                                     // +0x0AC
    virtual void v44();                                     // +0x0B0
    virtual void v45();                                     // +0x0B4
    virtual void v46();                                     // +0x0B8 (event dispatch)
    virtual void v47();                                     // +0x0BC
    virtual void v48();                                     // +0x0C0
    virtual void v49(dword a, dword b);                     // +0x0C4
    virtual void * v50(dword kind);                         // +0x0C8
    virtual dword v51(dword a);                             // +0x0CC
    virtual void v52(dword a);                              // +0x0D0
    virtual void v53();                                     // +0x0D4
    virtual void v54();                                     // +0x0D8
    virtual void v55();                                     // +0x0DC
    virtual void v56();                                     // +0x0E0
    virtual void v57();                                     // +0x0E4
    virtual void v58();                                     // +0x0E8
    virtual void * v59(void * source);                      // +0x0EC
    virtual TACTIC_API * v60(void * a);                     // +0x0F0
    virtual void v61();                                     // +0x0F4
    virtual dword v62(dword a, dword b, dword c);           // +0x0F8
    virtual void v63();                                     // +0x0FC
    virtual void v64();                                     // +0x100
    virtual void v65();                                     // +0x104
    virtual void v66();                                     // +0x108
    virtual void v67();                                     // +0x10C
    virtual void v68();                                     // +0x110
    virtual void v69();                                     // +0x114
    virtual void v70();                                     // +0x118
    virtual void v71();                                     // +0x11C
    virtual void v72();                                     // +0x120
    virtual void v73();                                     // +0x124
    virtual void v74();                                     // +0x128
    virtual void v75();                                     // +0x12C
    virtual void v76();                                     // +0x130
    virtual void v77(dword a, void * b);                    // +0x134
};

struct TACTIC_VERTEX;

class TACTIC_SERVICE
{
public:
    virtual ~TACTIC_SERVICE();                              // +0x000
    virtual dword s01(char * name, dword * out);            // +0x004
    virtual void s02();                                     // +0x008
    virtual void * s03(dword handle, dword * a, dword * b,
                       dword * c);                          // +0x00C
    virtual void s04(dword handle);                         // +0x010
    virtual void s05(dword oldHandle, dword newHandle);     // +0x014
    virtual dword s06(char * name);                         // +0x018
    virtual void s07();                                     // +0x01C
    virtual void s08();                                     // +0x020
    virtual void s09();                                     // +0x024
    virtual void s10();                                     // +0x028
    virtual void s11();                                     // +0x02C
    virtual dword s12(TACTIC_VERTEX * face, dword texture); // +0x030
    virtual void s13();                                     // +0x034
    virtual void s14();                                     // +0x038
    virtual void s15();                                     // +0x03C
    virtual void s16();                                     // +0x040
    virtual void s17();                                     // +0x044
    virtual void s18();                                     // +0x048
    virtual void s19();                                     // +0x04C
    virtual void s20();                                     // +0x050
    virtual void s21();                                     // +0x054
    virtual void s22();                                     // +0x058
    virtual void s23();                                     // +0x05C
    virtual void s24();                                     // +0x060
    virtual void s25();                                     // +0x064
    virtual void s26();                                     // +0x068
    virtual dword s27(dword state, dword value);            // +0x06C
    virtual dword s28(dword state, dword * out);            // +0x070
};

// ---------------------------------------------------------------------------
// Binary IDF reader (0x222C0 bytes, same format as the other tools).
// ---------------------------------------------------------------------------
struct TACTIC_IDF_FIELD
{
    dword id;               // +0x00
    char  name[0x40];       // +0x04 .. +0x43
    char  value[0x40];      // +0x44 .. +0x83
};

struct TACTIC_IDF_CACHE
{
    dword fieldCount;                 // +0x00
    TACTIC_IDF_FIELD fields[32];      // +0x04 .. +0x1083
};

class TACTIC_IDF
{
public:
    TACTIC_IDF();
    virtual ~TACTIC_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;                  // +0x0004
    int   m_recordCount;              // +0x0008
    dword m_header2;                  // +0x000C
    dword m_fieldCount;               // +0x0010
    TACTIC_IDF_FIELD m_fields[32];    // +0x0014 .. +0x1093
    dword m_cacheEnabled;             // +0x1094
    int   m_cacheCount;               // +0x1098
    int   m_cacheNext;                // +0x109C
    dword m_cacheIds[32];             // +0x10A0 .. +0x111F
    TACTIC_IDF_CACHE m_cache[32];     // +0x1120 .. +0x2219F
    HANDLE m_hFile;                   // +0x221A0
    dword m_currentRecord;            // +0x221A4
    dword unk_221A8;                  // +0x221A8
    char  m_filename[MAX_PATH];       // +0x221AC .. +0x222AF
    dword * m_offsets;                // +0x222B0
    dword * m_keys;                   // +0x222B4
    dword unk_222B8;                  // +0x222B8
    int   m_lastFieldIndex;           // +0x222BC
};

// ---------------------------------------------------------------------------
// TACTIC data structures.
// ---------------------------------------------------------------------------
// One textured vertex (0x20 bytes), three per drawn face/sector.
struct TACTIC_VERTEX
{
    float x;        // +0x00
    float y;        // +0x04
    float u;        // +0x08
    float v;        // +0x0C
    dword color;    // +0x10
    dword back;     // +0x14
    float a;        // +0x18
    float b;        // +0x1C
};

// One island record loaded from islands.idf (132 bytes).
struct TACTIC_FORT
{
    char name[0x40];      // +0x00 .. +0x3F
    char className[0x40]; // +0x40 .. +0x7F
    int  nation;          // +0x80
};

// The 0x550-byte tactic file block stored at TACTIC +0x488C.
struct TACTIC_SAVE_BLOCK
{
    dword fog;                    // +0x000
    dword wind;                   // +0x004
    dword time;                   // +0x008
    dword weather;                // +0x00C
    char  islandClass[0x100];     // +0x010
    dword fortNation;             // +0x110
    float ourX;                   // +0x114
    float ourY;                   // +0x118
    float enemyX;                 // +0x11C
    float enemyY;                 // +0x120
    float compassAngle;           // +0x124 (stored as angle + pi)
    float ourAngle;               // +0x128
    float enemyAngle;             // +0x12C
    dword ourFlags;               // +0x130
    dword enemyFlags;             // +0x134
    dword ourCount;               // +0x138
    dword enemyCount;             // +0x13C
    dword task;                   // +0x140
    dword rain;                   // +0x144
    dword tornado;                // +0x148
    dword lensflare;              // +0x14C
    char  ourNames[8][0x40];      // +0x150 .. +0x34F
    char  enemyNames[8][0x40];    // +0x350 .. +0x54F
};

// Cursor over the MESSAGE payload starting at message->reserved (+0x10).
union TACTIC_MESSAGE_CURSOR
{
    dword * words;
    char * text;
};

// The exported tactic editor entity (0x85BC bytes).
class TACTIC : public Entity
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    int  LoadIslands();
    int  BuildUI();
    void SaveTactic();
    void LoadTactic(const char * name);
    void BuildSaveBlock();
    void DrawShips();
    int  LoadMap(const char * name);
    void RefreshShipMenus();
    void OnMouseMove(float x, float y);

    dword m_04;                         // +0x0004
    byte  unk_08[4];                    // +0x0008 .. +0x000B
    dword m_visible;                    // +0x000C
    byte  unk_10[0x78];                 // +0x0010 .. +0x0087
    TACTIC_SERVICE * m_service;         // +0x0088
    TACTIC_VERTEX m_sectors[192];       // +0x008C .. +0x188B
    byte  unk_188C[0x1800];             // +0x188C .. +0x308B
    TACTIC_VERTEX m_screen[192];        // +0x308C .. +0x488B
    TACTIC_SAVE_BLOCK m_save;           // +0x488C .. +0x4DDB
    char  m_ourShipNames[8][0x100];     // +0x4DDC .. +0x55DB
    char  m_enemyShipNames[8][0x100];   // +0x55DC .. +0x5DDB
    dword m_taskId;                     // +0x5DDC
    TACTIC_API * m_taskApi;             // +0x5DE0
    dword unk_5DE4;                     // +0x5DE4
    dword unk_5DE8;                     // +0x5DE8
    int   m_selectedMode;               // +0x5DEC
    int   m_mouseState;                 // +0x5DF0
    float m_compassAngle;               // +0x5DF4
    dword m_windTexture;                // +0x5DF8
    dword m_enemyTexture;               // +0x5DFC
    dword m_ourTexture;                 // +0x5E00
    dword m_mapTexture;                 // +0x5E04
    float m_ourX;                       // +0x5E08
    float m_ourY;                       // +0x5E0C
    float m_enemyX;                     // +0x5E10
    float m_enemyY;                     // +0x5E14
    float m_ourAngle;                   // +0x5E18
    float m_enemyAngle;                 // +0x5E1C
    long  m_profileEdit;                // +0x5E20
    long  m_saveButton;                 // +0x5E24
    long  m_menu;                       // +0x5E28
    long  m_shipList;                   // +0x5E2C
    long  m_fileList;                   // +0x5E30
    long  m_weatherSlider;              // +0x5E34
    long  m_fogSlider;                  // +0x5E38
    long  m_windSlider;                 // +0x5E3C
    long  m_timeSlider;                 // +0x5E40
    long  m_weatherLabel;               // +0x5E44
    long  m_fogLabel;                   // +0x5E48
    long  m_windLabel;                  // +0x5E4C
    long  m_timeLabel;                  // +0x5E50
    long  m_mapRadio;                   // +0x5E54
    long  m_fortSpin;                   // +0x5E58
    long  m_nationSpin1;                // +0x5E5C
    long  m_nationSpin2;                // +0x5E60
    long  m_nationSpin3;                // +0x5E64
    long  m_ourCountSpin;               // +0x5E68
    long  m_enemyCountSpin;             // +0x5E6C
    long  m_ourMenu;                    // +0x5E70
    long  m_enemyMenu;                  // +0x5E74
    long  m_windButton;                 // +0x5E78
    long  m_ourButton;                  // +0x5E7C
    long  m_enemyButton;                // +0x5E80
    long  m_taskRadio;                  // +0x5E84
    long  m_startButton;                // +0x5E88
    long  m_rainCheck;                  // +0x5E8C
    long  m_tornadoCheck;               // +0x5E90
    long  m_lensflareCheck;             // +0x5E94
    int   m_fortCount;                  // +0x5E98
    int   m_nationCount;                // +0x5E9C
    int   m_selectedShipIndex;          // +0x5EA0
    char  m_selectedName[0x100];        // +0x5EA4 .. +0x5FA3
    TACTIC_FORT m_forts[64];            // +0x5FA4 .. +0x80A3
    char  m_nations[16][0x40];          // +0x80A4 .. +0x84A3
    char  m_tacticName[0x104];          // +0x84A4 .. +0x85A7
    byte  unk_85A8[0x14];               // +0x85A8 .. +0x85BB
};

// ---------------------------------------------------------------------------
// Global state (reference BSS at 0x1000FBB0..0x1000FC1B).
// ---------------------------------------------------------------------------
extern const float g_inv600;
extern const float g_inv800;

extern TACTIC_API * g_widgetApi;    // 0x1000FBB0
extern dword g_unused_fbb4;         // 0x1000FBB4
extern TACTIC_API * g_api;          // 0x1000FBB8
extern TACTIC_API * g_extraApi;     // 0x1000FBBC
extern int g_started;               // 0x1000FBC0
extern dword g_unused_fbc4;         // 0x1000FBC4
extern RECT_F g_mapRect;            // 0x1000FBC8 .. 0x1000FBD7
extern int g_screenWidth;           // 0x1000FBD8
extern int g_screenHeight;          // 0x1000FBDC
extern dword g_state_fbe0;          // 0x1000FBE0
extern dword g_state_fbe4;          // 0x1000FBE4
extern dword g_state_fbe8;          // 0x1000FBE8
extern dword g_state_fbec;          // 0x1000FBEC
extern float g_drawScale;           // 0x1000FBF0
extern dword g_tornadoEnabled;      // 0x1000FBF4
extern dword g_rainEnabled;         // 0x1000FBF8
extern dword g_lensflareEnabled;    // 0x1000FBFC
extern char g_emptyText0[4];        // 0x1000FC00
extern char g_emptyText1[4];        // 0x1000FC04
extern char g_emptyText2[4];        // 0x1000FC08
extern char g_emptyText3[4];        // 0x1000FC0C
extern char g_emptyText4[4];        // 0x1000FC10
extern char g_emptyText5[4];        // 0x1000FC14
extern char g_emptyText6[4];        // 0x1000FC18

extern int g_compassTexture;
extern float g_mapScale;
extern int g_formation2[6][2];
extern int g_formation3[6][3];
extern int g_formation4[6][4];
extern int g_formation5[6][5];
extern int g_formation6[6][6];
extern int g_formation7[6][7];
extern int g_formation8[6][8];

// Widget builders.
void __fastcall SetWidgetContext(TACTIC_API * api, dword owner);
int __fastcall CreateRadioControl(int id, int style, float x, float y,
                                  float w, float h);
int __fastcall CreateButtonControl(int id, const char * text, float x, float y,
                                   float w, float h, int param);
int __fastcall CreateCheckControl(int id, int param, float x, float y,
                                  float w, float h);
int __fastcall CreateEditControl(int id, const char * text, float x, float y,
                                 float w, float h, int param);
int __fastcall CreateBackgroundControl(int id, int style, float x, float y,
                                       float w, float h);
int __fastcall CreateSpinControl(dword * out, int value, int low, int high,
                                 int id, float x, float y, float w, float h,
                                 int param);
int __fastcall CreateVMenuControl(dword * out, int id, float x, float y,
                                  float w, float h, int param);
int __fastcall CreateHMenuControl(dword * out, int id, float x, float y,
                                  float w, float h, int param);
int __fastcall CreateSliderControl(dword * out, int value, int low, int high,
                                   int id, float x, float y, float w, float h,
                                   int param);
int __fastcall CreateListControl(dword * out, int id, float x, float y,
                                 float w, float h, const char * text, int rows);
void __fastcall InitQuad(TACTIC_VERTEX * faces, float x0, float x1,
                         float y0, float y1);

#endif

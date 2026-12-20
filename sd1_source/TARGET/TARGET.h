#ifndef _TARGET_H_
#define _TARGET_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "game_data.h"
#include "face.h"
#include "idf.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "TARGET_strings.h"

// ---------------------------------------------------------------------------
// Engine interfaces used by this module.
// ---------------------------------------------------------------------------

struct TARGET_VIEW
{
    byte unk_00[0x30];  // +0x00 .. +0x2F
    int left;           // +0x30
    int top;            // +0x34
    int right;          // +0x38
    int bottom;         // +0x3C
};

class TARGET_SERVICE
{
public:
    virtual ~TARGET_SERVICE();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual dword v06(char *name);
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual dword v12(void *face, dword texture);
    virtual void v13();
    virtual void v14(dword handle);
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual double v19(dword handle, float *boundsA, float *boundsB);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual double v23(dword handle, float value);
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27(dword stateId, dword value);
    virtual dword v28(dword stateId, dword *outState);
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual float v32(float *start, float *end, dword *hitId, dword *hitFlag, dword *hitParam, float *hitPoint,
                      dword flags, dword *filterList);
    virtual void v33();
    virtual void v34();
    virtual void v35(void *matrix);
};

// ---------------------------------------------------------------------------
// Faces, quads and the 0xF8 panel helper.
// ---------------------------------------------------------------------------
struct TARGET_QUAD
{
    TEXTURED_FACE face[6];  // +0x00 .. +0xBF

    void Setup(float left, float right, float bottom, float top);
};

void __fastcall SetupFace(TEXTURED_FACE *face, int color, float x, float y, float u, float v, float a, float b,
                          int back);

// The textured panel: owner, six faces, texture handle and three rects.
class TARGET_PANEL
{
public:
    TARGET_PANEL();

    dword Setup(long texture, RECT rect, TARGET_SERVICE *owner);
    dword SetupTextured(long texture, RECT destRect, TARGET_SERVICE *owner, RECT textureRect, RECT sourceRect);
    void Draw();

    TARGET_SERVICE *m_owner;  // +0x000
    TEXTURED_FACE m_face[6];  // +0x004 .. +0x0C3
    long m_handle;            // +0x0C4
    RECT m_destRect;          // +0x0C8
    RECT m_textureRect;       // +0x0D8
    RECT m_sourceRect;        // +0x0E8
};

struct TARGET_MATRIX
{
    float m[16];  // +0x00 .. +0x3F

    void Build(float posX, float posY, float posZ, float rotX, float rotY, float rotZ, float scale);
};

// ---------------------------------------------------------------------------
// Engine-owned player/system state at entity +0x50.
// ---------------------------------------------------------------------------

class TARGET_SYSTEMDATA
{
public:
    dword GetItemCount(dword itemIndex);
    int FindGoodsType(char *name);
    int FindItemType(char *name);

    byte unk_000[0x1BC];             // +0x000 .. +0x1BB
    dword m_entityId;                // +0x1BC
    dword unk_1C0;                   // +0x1C0
    dword unk_1C4;                   // +0x1C4
    int m_nation;                    // +0x1C8
    dword unk_1CC;                   // +0x1CC
    dword unk_1D0;                   // +0x1D0
    dword m_itemCounts[0x80];        // +0x1D4 .. +0x3D3
    byte unk_3D4[0x94];              // +0x3D4 .. +0x467
    char m_islandName[0x48];         // +0x468 .. +0x4AF
    byte unk_4B0[0x28];              // +0x4B0 .. +0x4D7
    char m_shipName[0x20];           // +0x4D8 .. +0x4F7 display ship name
    char m_modelName[0x20];          // +0x4F8 .. +0x517 ship class/model name ("fort" for a fort)
    dword m_hullMax;                 // +0x518
    dword m_hullCur;                 // +0x51C
    float m_hullRatio;               // +0x520
    dword m_crewMax;                 // +0x524
    dword unk_528;                   // +0x528
    dword m_crewCur;                 // +0x52C crew count (garrison for a fort)
    dword m_crewRatio;               // +0x530
    char m_weaponType[0x40];         // +0x534 .. +0x573
    byte unk_574[0x24C];             // +0x574 .. +0x7BF
    int m_shipClass;                 // +0x7C0 ship class (7 = boat)
    int m_fortCannonCount;           // +0x7C4 cannon count shown for a fort
    byte unk_7C8[0x30];              // +0x7C8 .. +0x7F7
    float m_rigRatio;                // +0x7F8 rig integrity fraction
    byte unk_7FC[0x40];              // +0x7FC .. +0x83B
    int unk_83C;                     // +0x83C ship skill value
    int unk_840;                     // +0x840
    int unk_844;                     // +0x844
    int unk_848;                     // +0x848 ship skill value
    int unk_84C;                     // +0x84C ship skill value
    byte unk_850[0x208];             // +0x850 .. +0xA57
    char (*m_goodsTypeNames)[0x20];  // +0xA58 goods name table
    char (*m_itemTypeNames)[0x20];   // +0xA5C item name table
    byte unk_A60[0x04];              // +0xA60 .. +0xA63
};

// Engine entity returned by v40(): fields read by the target logic.
struct TARGET_ENTITY
{
    byte unk_00[0x50];                // +0x00 .. +0x4F
    TARGET_SYSTEMDATA *m_systemData;  // +0x50
    byte unk_54[0x60];                // +0x54 .. +0xB3
    float m_posX;                     // +0xB4
    float m_posY;                     // +0xB8
    float m_posZ;                     // +0xBC
    byte unk_C0[0x44];                // +0xC0 .. +0x103
    float m_rotX;                     // +0x104
    float m_rotY;                     // +0x108
    float m_rotZ;                     // +0x10C
    byte unk_110[0x8C];               // +0x110 .. +0x19B
    float unk_19C;                    // +0x19C
};

// ---------------------------------------------------------------------------
// Entity bases and the 0xF8/0x700 helpers.
// ---------------------------------------------------------------------------

class TARGET_BASE : public Entity
{
public:
    TARGET_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta, dword viewIndex);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;                       // +0x004
    dword unk_08;                     // +0x008
    dword m_flags;                    // +0x00C
    long m_handle;                    // +0x010
    dword unk_14;                     // +0x014
    dword unk_18;                     // +0x018 set to 1 by the constructor
    dword unk_1C;                     // +0x01C
    dword m_cameraFollowId;           // +0x020 "camera_follow" entity id
    byte unk_024[0x2C];               // +0x024 .. +0x04F
    TARGET_SYSTEMDATA *m_systemData;  // +0x050
    byte unk_054[0x30];               // +0x054 .. +0x083
    TARGET_MATRIX m_matrix;           // +0x084 .. +0x0C3
    byte unk_0C4[0x40];               // +0x0C4 .. +0x103
    dword unk_104[3];                 // +0x104 .. +0x10F zeroed by the constructor
    float m_boundsA[3];               // +0x110 .. +0x11B mesh bounds filled by v19
    float m_boundsB[3];               // +0x11C .. +0x127 mesh bounds filled by v19
    dword unk_128;                    // +0x128
    dword unk_12C;                    // +0x12C
    dword unk_130;                    // +0x130
    dword unk_134;                    // +0x134
    byte unk_138[0x08];               // +0x138 .. +0x13F
    float m_value[6];                 // +0x140 .. +0x157
};

// The localized INI path helper (0x700 bytes).
class TARGET_PATH
{
public:
    TARGET_PATH(const char *sub, const char *logic, const char *lang);
    ~TARGET_PATH();

    void ResolveIni(char *source);

    char m_dir[0x100];       // +0x000 .. +0x0FF
    char m_key[0x400];       // +0x100 .. +0x4FF
    char m_ini[0x100];       // +0x500 .. +0x5FF
    char m_language[0x100];  // +0x600 .. +0x6FF
};

// Binary IDF reader, identical to the ISLAND-family layout (0x222C0 bytes).
class TARGET_IDF
{
public:
    TARGET_IDF();
    virtual ~TARGET_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int recordIndex);
    const char *FindField(int recordIndex, const char *fieldName);

    dword unk_04;                 // +0x0004
    int m_recordCount;            // +0x0008
    dword unk_0C;                 // +0x000C
    dword m_fieldCount;           // +0x0010
    IDF_FIELD m_fields[32];       // +0x0014 .. +0x1093
    dword m_cacheEnabled;         // +0x1094
    int m_cacheCount;             // +0x1098
    int m_cacheNext;              // +0x109C
    dword m_cacheIds[32];         // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32];  // +0x1120 .. +0x2219F
    HANDLE m_hFile;               // +0x221A0
    dword m_currentRecord;        // +0x221A4
    dword unk_221A8;              // +0x221A8
    char m_filename[MAX_PATH];    // +0x221AC .. +0x222AF
    dword *m_offsets;             // +0x222B0
    dword *m_keys;                // +0x222B4
    dword unk_222B8;              // +0x222B8
    int m_lastFieldIndex;         // +0x222BC
};

// ---------------------------------------------------------------------------
// The module data tables (global object at 0x1000F870).
// ---------------------------------------------------------------------------

struct TARGET_SHIP
{
    int m_class;            // +0x000
    char m_name[0x40];      // +0x004 (type, later the loaded .nme string)
    int m_capacity;         // +0x044
    int m_maxcrew;          // +0x048
    int m_mincrew;          // +0x04C
    int m_length;           // +0x050
    float m_speedrate;      // +0x054
    float m_turnrate;       // +0x058
    int m_hitpoint;         // +0x05C
    int m_draft[2];         // +0x060
    int m_damagemin;        // +0x068
    int m_cannonforward;    // +0x06C
    int m_cannonback[3];    // +0x070
    int m_deckcannons[3];   // +0x07C
    int m_cannons;          // +0x088
    int m_cannonstotal;     // +0x08C
    int m_buyprice;         // +0x090
    int m_sellprice;        // +0x094
    char m_filename[0x40];  // +0x098 .. +0x0D7
    int m_nameId;           // +0x0D8
    int m_weaponType;       // +0x0DC
};

class TARGET_DATA
{
public:
    TARGET_DATA();
    ~TARGET_DATA();

    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    void CheckAll();
    int FindShipClass(const char *name);
    int FindIsland(const char *name);

    const char *GetField(int recordIndex, const char *fieldName)
    {
        strcpy(m_scratch, g_strDefaultFieldValue);
        const char *value = m_idf.FindField(recordIndex, fieldName);
        if (!value)
            return m_scratch;
        return value;
    }

    TARGET_IDF m_idf;                // +0x00000 .. +0x222BF
    TARGET_SHIP m_ships[64];         // +0x222C0 .. +0x25ABF
    int m_shipCount;                 // +0x25AC0
    int m_maxShipClass;              // +0x25AC4
    byte unk_25AC8[0x5C];            // +0x25AC8 .. +0x25B23
    dword unk_25B24;                 // +0x25B24
    GAME_CANNON m_cannons[32];       // +0x25B28 .. +0x270A7
    int m_cannonCount;               // +0x270A8
    GAME_NATION m_nations[5];        // +0x270AC .. +0x275E7
    int m_nationCount;               // +0x275E8
    GAME_ISLAND_VIEW m_islands[48];  // +0x275EC .. +0x2AB2B
    int m_islandCount;               // +0x2AB2C
    dword unk_2AB30;                 // +0x2AB30
    dword unk_2AB34;                 // +0x2AB34
    GAME_OFFICER m_officers[16];     // +0x2AB38 .. +0x2BCB7
    int m_officerCount;              // +0x2BCB8
    GAME_ITEM m_items[128];          // +0x2BCBC .. +0x31EBB
    int m_itemCount;                 // +0x31EBC
    GAME_SKILL m_skills[32];         // +0x31EC0 .. +0x3383F
    int m_skillCount;                // +0x33840
    char m_scratch[0x44];            // +0x33844 .. +0x33887
};

// The 0x330-byte global UI layout block at 0x1000F540.
struct TARGET_DEFAULT
{
    char m_iniDefault[0xD0];    // +0x000 .. +0x0CF
    TEXTURED_FACE m_faces[16];  // +0x0D0 .. +0x2CF
    byte m_tail[0x60];          // +0x2D0 .. +0x32F
};

extern TARGET_DEFAULT Default;
extern TARGET_DATA g_targetData;

extern dword g_textureFill;  // 0x100430F8
extern float g_scaleX;       // 0x100430FC
extern dword g_textureTube;  // 0x10043100
extern float g_scaleY;       // 0x10043104
extern char g_emptyLogic[4];   // 0x1004310C
extern char g_emptySub[4];     // 0x10043110
extern char g_emptySuffix[8];  // 0x10043114

// ---------------------------------------------------------------------------
// The target panel entity (0x1F9C bytes).
// ---------------------------------------------------------------------------

class TARGET : public TARGET_BASE
{
public:
    TARGET()
    {
        m_font = -1;
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta, dword viewIndex);
    virtual dword ProcessMessage(dword msg, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual ~TARGET();

    void UpdateGeometry();

    VAPI *m_api;                    // +0x158
    TARGET_SERVICE *m_service;      // +0x15C
    char m_textBuffers[5][0x200];   // +0x160 .. +0xB5F
    char m_goodsNames[32][0x40];    // +0xB60 .. +0x135F
    int m_goodsCount;               // +0x1360
    long m_cameraEntityId;          // +0x1364
    int m_scrollMax;                // +0x1368
    float m_scroll;                 // +0x136C
    char m_fmtFortGarrison[0x100];  // +0x1370
    char m_fmtFortCannons[0x100];   // +0x1470
    char m_fmtFortDestruct[0x100];  // +0x1570
    char m_fmtFortLocation[0x100];  // +0x1670
    char m_fmtShipSkills[0x100];    // +0x1770
    char m_fmtShipDamage[0x100];    // +0x1870
    char m_fmtShipCrew[0x100];      // +0x1970
    char m_fmtShipRealShip[0x100];  // +0x1A70
    char m_fmtShipBoat[0x100];      // +0x1B70
    TARGET_PATH *m_path;            // +0x1C70
    int m_superiorIdx;              // +0x1C74
    int m_fineIdx;                  // +0x1C78
    int m_goodIdx;                  // +0x1C7C
    int m_ordinaryIdx;              // +0x1C80
    TARGET_SYSTEMDATA *m_items;     // +0x1C84
    dword m_showFlag;               // +0x1C88
    float m_scrollSpeed;            // +0x1C8C
    dword m_stateA;                 // +0x1C90
    dword m_stateB;                 // +0x1C94
    dword unk_1C98;                 // +0x1C98
    byte unk_1C9C[0x10];            // +0x1C9C .. +0x1CAB
    TARGET_PANEL m_leftPanel;       // +0x1CAC .. +0x1DA3
    TARGET_PANEL m_rightPanel;      // +0x1DA4 .. +0x1E9B
    TARGET_PANEL m_centerPanel;     // +0x1E9C .. +0x1F93
    int m_panelTimer;               // +0x1F94
    long m_font;                    // +0x1F98
};

extern "C" FILE *TARGET_FopenWrapper(const char *name, const char *mode);

#endif

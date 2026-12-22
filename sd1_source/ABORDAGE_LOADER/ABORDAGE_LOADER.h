#ifndef _ABORDAGE_LOADER_H_
#define _ABORDAGE_LOADER_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "game_data.h"
#include "face.h"
#include "idf.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "api2d.h"
#include "service.h"
#include "sound_api.h"

// ---------------------------------------------------------------------------
// Module-local floating constants, in reference .rdata order.
// ---------------------------------------------------------------------------
extern const float g_zeroF;
extern const double g_pi;
extern const double g_inv2Pi;
extern const double g_twoPi;
extern const double g_threePiHalf;
extern const double g_piHalf;
extern const float g_three;
extern const float g_inv600;
extern const float g_inv800;
extern const float g_fadeTime;
extern const float g_0p2;
extern const float g_150;
extern const float g_one;
extern const float g_0p15;
extern const float g_255;
extern const float g_105;
extern const float g_inv1500;
extern const float g_3000;
extern const double g_zeroD;
extern const float g_0p1;

// ---------------------------------------------------------------------------
// Strings and zero-initialised module globals shared between translation units.
// ---------------------------------------------------------------------------
extern char g_defaultPath[28];
extern char g_iniDefaultValue[28];

// The engine game-info block returned by VAPI::v31(); Init keeps two copies.
struct ABORDAGE_GAMEINFO
{
    byte unk_00[0x6C];  // +0x00 .. +0x6B
    dword unk_6C;       // +0x6C
    byte unk_70[0x04];  // +0x70 .. +0x73
    char m_name[1];     // +0x74 language name
    byte unk_75[0x2B];  // +0x75 .. +0x9F
    dword clearScreen;  // +0xA0
    byte unk_A4[0x40];  // +0xA4 .. +0xE3
};  // 0xE4 bytes

// One 0x20-byte textured face/vertex passed to SERVICE::DrawProjectedTriangles.
struct ABORDAGE_NODE
{
    dword kind;         // +0x00
    dword unk_04;       // +0x04
    dword id;           // +0x08
    dword unk_0C;       // +0x0C
    float x;            // +0x10
    float unk_14;       // +0x14
    float y;            // +0x18
    float unk_1C;       // +0x1C
    float z;            // +0x20
    float unk_24;       // +0x24
    float angle;        // +0x28
    dword unk_2C;       // +0x2C
    byte unk_30[0x04];  // +0x30 .. +0x33
    int m_alpha2;       // +0x34
    byte unk_38[0x04];  // +0x38 .. +0x3B
    int m_alpha1;       // +0x3C
};

// The node descriptor filled in Init and passed to CreateNode.
struct ABORDAGE_NODE_DESC
{
    dword unk_00;  // +0x00
    dword unk_04;  // +0x04
    int width;     // +0x08
    int height;    // +0x0C
};

// The ship / entity returned by VAPI::v40(id). Only touched fields are named.
struct ABORDAGE_ENTITY
{
    byte unk_00[0x50];   // +0x00 .. +0x4F
    void *m_shipData;    // +0x50 ship data pointer
    byte unk_54[0xC8];   // +0x54 .. +0x11B
    float m_radius;      // +0x11C
    byte unk_120[0x20];  // +0x120 .. +0x13F
    float m_x;           // +0x140
    dword unk_144;       // +0x144
    float m_z;           // +0x148
    dword unk_14C;       // +0x14C
    float m_angle;       // +0x150
};

// The ship data block at entity->m_shipData; fields used by the boarding transition.
struct ABORDAGE_SHIP_DATA
{
    byte unk_000[0x518];  // +0x000 .. +0x517
    int m_hullMax;        // +0x518 hull hit points
    byte unk_51C[0x10];   // +0x51C .. +0x52B
    int unk_52C;          // +0x52C
    byte unk_530[0x324];  // +0x530 .. +0x853
    int unk_854;          // +0x854
};

// ---------------------------------------------------------------------------
// Path / INI helper (0x700 bytes).
// ---------------------------------------------------------------------------
class ABORDAGE_LOADER_PATH
{
public:
    ABORDAGE_LOADER_PATH(const char *pathSuffix, const char *pathPrefix, const char *languageName);
    ~ABORDAGE_LOADER_PATH();

    dword GetIniString(const char *appName, const char *keyName, char *output);
    void ResolveIni(char *source);

    char m_dir[0x100];       // +0x000 .. +0x0FF
    char m_key[0x400];       // +0x100 .. +0x4FF
    char m_ini[0x100];       // +0x500 .. +0x5FF
    char m_language[0x100];  // +0x600 .. +0x6FF
};

// ---------------------------------------------------------------------------
// Binary IDF reader (0x222C0 bytes).
// ---------------------------------------------------------------------------

class ABORDAGE_LOADER_IDF
{
public:
    ABORDAGE_LOADER_IDF();
    virtual ~ABORDAGE_LOADER_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL ReadHeader();
    BOOL LoadIndex();
    BOOL LoadRecord(int recordIndex);
    const char *FindField(int recordIndex, const char *fieldName);

    dword unk_04;                 // +0x004
    int m_count;                  // +0x008
    dword unk_0C;                 // +0x00C
    dword m_fieldCount;           // +0x010
    IDF_FIELD m_fields[32];       // +0x014 .. +0x1093
    dword m_cacheEnabled;         // +0x1094
    int m_cacheCount;             // +0x1098
    int m_cacheNext;              // +0x109C
    dword m_cacheIndex[32];       // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32];  // +0x1120 .. +0x2219F
    HANDLE m_file;                // +0x221A0
    long m_currentRecord;         // +0x221A4
    dword unk_221A8;              // +0x221A8
    char m_filename[0x104];       // +0x221AC .. +0x222AF
    dword *m_offsets;             // +0x222B0
    dword *m_keys;                // +0x222B4
    dword unk_222B8;              // +0x222B8
    int m_fieldIndex;             // +0x222BC
};

// ---------------------------------------------------------------------------
// World data loader (0x34C8C bytes): an IDF reader followed by the loaded
// ship/cannon/nation/officer/item/skill/island tables and UI state.
// ---------------------------------------------------------------------------
// 0xE0 bytes

// 0xAC bytes

// 0x10C bytes

// 0x118 bytes

// 0xC4 bytes

// 0xCC bytes

// 0x11C bytes

class ABORDAGE_LOADER_WORLD
{
public:
    ABORDAGE_LOADER_WORLD();
    ~ABORDAGE_LOADER_WORLD();

    int LoadShips();
    int LoadCannons();
    int LoadNations();
    int LoadOfficers();
    int LoadItems();
    int LoadSkills();
    int LoadIslands();
    void LoadAll();
    const char *GetField(int recordIndex, const char *fieldName);

    ABORDAGE_LOADER_IDF m_idf;         // +0x000 .. +0x222BF
    GAME_EDITOR_SHIP ships[64];        // +0x222C0 .. +0x25ABF
    int shipCount;                     // +0x25AC0
    int shipMaxClass;                  // +0x25AC4
    byte unk_25AC8[0x5C];              // +0x25AC8 .. +0x25B23
    dword unk_25B24;                   // +0x25B24
    GAME_EDITOR_CANNON cannons[32];    // +0x25B28 .. +0x270A7
    int cannonCount;                   // +0x270A8
    GAME_EDITOR_NATION nations[5];     // +0x270AC .. +0x275E7
    int nationCount;                   // +0x275E8
    GAME_EDITOR_ISLAND islands[48];    // +0x275EC .. +0x2AB2B
    int islandCount;                   // +0x2AB2C
    byte unk_2AB30[0x04];              // +0x2AB30 .. +0x2AB33
    dword unk_2AB34;                   // +0x2AB34
    GAME_EDITOR_OFFICER officers[16];  // +0x2AB38 .. +0x2BCB7
    int officerCount;                  // +0x2BCB8
    GAME_EDITOR_ITEM items[128];       // +0x2BCBC .. +0x31EBB
    int itemCount;                     // +0x31EBC
    GAME_SKILL skills[32];             // +0x31EC0 .. +0x3383F
    int skillCount;                    // +0x33840
    char defaultField[0x40];           // +0x33844 .. +0x33883
    int screenW;                       // +0x33884
    int screenH;                       // +0x33888
    ABORDAGE_ENTITY *entity1;          // +0x3388C
    ABORDAGE_ENTITY *entity2;          // +0x33890
    dword entity1Id;                   // +0x33894
    dword entity2Id;                   // +0x33898
    float entity1X;                    // +0x3389C
    dword unk_338A0;                   // +0x338A0
    float entity1Y;                    // +0x338A4
    float entity2X;                    // +0x338A8
    float unk_338AC;                   // +0x338AC
    float entity2Y;                    // +0x338B0
    float posX;                        // +0x338B4
    float posY;                        // +0x338B8
    float posZ;                        // +0x338BC
    float distance;                    // +0x338C0
    float stopDistance;                // +0x338C4
    float deltaX;                      // +0x338C8
    float deltaY;                      // +0x338CC
    float travelDuration;              // +0x338D0
    VAPI *api;                         // +0x338D4
    VAPI *extra;                       // +0x338D8
    API2D *nodeApi;                    // +0x338DC
    SERVICE *service;                  // +0x338E0
    SOUND_API *m_soundService;         // +0x338E4
    byte unk_338E8[0x10];              // +0x338E8 .. +0x338F7
    dword active;                      // +0x338F8
    ABORDAGE_LOADER_PATH *path;        // +0x338FC
    ABORDAGE_NODE_DESC nodeDesc;       // +0x33900 .. +0x3390F
    dword lastTick;                    // +0x33910
    dword unk_33914;                   // +0x33914
    dword unk_33918;                   // +0x33918
    float scaleX;                      // +0x3391C
    float scaleY;                      // +0x33920
    dword unk_33924;                   // +0x33924
    byte unk_33928[0x1030];            // +0x33928 .. +0x34957
    void *shipData1;                   // +0x34958
    void *shipData2;                   // +0x3495C
    byte unk_34960[0x104];             // +0x34960 .. +0x34A63
    dword tickDelta;                   // +0x34A64
    dword tickNow;                     // +0x34A68
    dword shadeLevel;                  // +0x34A6C
    TEXTURED_SPRITE_FACE faces[5];     // +0x34A70 .. +0x34B0F
    byte unk_34B10[0x20];              // +0x34B10 .. +0x34B2F
    float unk_34B30;                   // +0x34B30
    float m_offset;                    // +0x34B34
    float m_baseOffset;                // +0x34B38
    float unk_34B3C;                   // +0x34B3C
    dword fadeState;                   // +0x34B40
    dword texture;                     // +0x34B44
    float fadeTimer;                   // +0x34B48
    byte unk_34DA8[0x10];              // +0x34B4C .. +0x34B5B
    dword unk_34DB8;                   // +0x34B5C
    float screenWf;                    // +0x34B60
    float alpha1;                      // +0x34B64
    float alpha2;                      // +0x34B68
    byte unk_34DC8[0x10C];             // +0x34B6C .. +0x34C77
    int width3;                        // +0x34C78
    int height3;                       // +0x34C7C
    float angleOffset;                 // +0x34C80
    dword navigatorId;                 // +0x34C84
    dword navigatorEvent;              // +0x34C88
};  // 0x34C8C bytes

// ---------------------------------------------------------------------------
// The exported entity (0x34EE8 bytes).
// ---------------------------------------------------------------------------
class ABORDAGE_LOADER : public Entity
{
public:
    virtual ~ABORDAGE_LOADER();
    virtual dword Init(void *api);
    virtual dword Execute(dword);
    virtual long Realize(dword, long eventId);
    virtual dword ProcessMessage(dword, dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    dword m_ownShipId;              // +0x004
    dword unk_08;                   // +0x008
    dword m_flags;                  // +0x00C
    byte unk_010[0x78];             // +0x010 .. +0x087
    ABORDAGE_GAMEINFO *m_gameInfo;  // +0x088
    ABORDAGE_GAMEINFO m_gameInfo1;  // +0x08C .. +0x16F
    ABORDAGE_GAMEINFO m_gameInfo2;  // +0x170 .. +0x253
    long m_handle1;                 // +0x254
    long m_handle2;                 // +0x258
    ABORDAGE_LOADER_WORLD m_world;  // +0x25C .. +0x34EE7
};

// ---------------------------------------------------------------------------
// Module helpers in e_util.cpp.
// ---------------------------------------------------------------------------
int __fastcall InitNodes(API2D *nodeApi);
void __fastcall SetCurrentNode(long handle);
void __stdcall SetScale(float scaleX, float scaleY);
BOOL __fastcall GetCursorPoint(LPPOINT cursorPoint);
void ReleaseNodes();
long __fastcall AllocateNode(void *nodeDesc);

#endif

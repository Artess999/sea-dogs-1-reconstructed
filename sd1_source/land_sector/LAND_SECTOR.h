#ifndef _LAND_SECTOR_H_
#define _LAND_SECTOR_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "idf.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "log.h"
#include "LAND_SECTOR_strings.h"

class LAND_SECTOR_PATH;
class LAND_SECTOR_IDF;
class LAND_MODEL;
class LAND_SECTOR;

// ---------------------------------------------------------------------------
// Engine interfaces used by this module.  Slot N is at vtable offset N*4.
// ---------------------------------------------------------------------------

class LAND_SERVICE
{
public:
    virtual ~LAND_SERVICE();
    virtual void v01(char *name, void *arg, dword loopFlag);
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15(float value);
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual double v19(dword handle, float *boundsA, float *boundsB);
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void *v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual dword v38();
    virtual void v39(dword handle);
    virtual void *v40(dword handle);
};

struct LAND_VECTOR3
{
    float x;
    float y;
    float z;
};

// The object returned by VAPI::v40 (a scene model/entity).
class LAND_MODEL
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04(dword mode, dword flag);
    virtual void v05(dword command, dword id, dword value);

    dword m_id;    // +0x004 id
    dword unk_08;  // +0x008

    union
    {
        LAND_VECTOR3 m_color;  // +0x00c

        struct
        {
            dword m_flags;      // +0x00c
            dword m_texHandle;  // +0x010
            dword unk_14;       // +0x014
        } m_head;
    };

    byte pad_018[0x0C];    // +0x018 .. +0x023
    LAND_VECTOR3 m_scale;  // +0x024
    float unk_30;          // +0x030
    float unk_34;          // +0x034
    byte pad_038[0x18];    // +0x038 .. +0x04F
    dword m_owner;         // +0x050
    byte pad_054[0x30];    // +0x054 .. +0x083
    float m_matrix[16];    // +0x084 .. +0x0C3
    byte pad_0C4[0x4C];    // +0x0C4 .. +0x10F
    float unk_110[3];      // +0x110 .. +0x11B
    float unk_11C[3];      // +0x11C .. +0x127
    dword unk_128[3];      // +0x128 .. +0x133
    float unk_134;         // +0x134
    byte pad_138[0x08];    // +0x138 .. +0x13F
    float m_x;             // +0x140 x
    float m_y;             // +0x144
    float m_z;             // +0x148 z
    byte pad_14C[4];       // +0x14C
    float m_angle;         // +0x150 angle
};

// The small object returned by VAPI::v46(0x10001, ...).
class LAND_ALPHA
{
public:
    virtual void v00(dword texture);
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual dword v05();
    virtual void v06();
    virtual void v07(void *data);
};

struct LAND_PLAYER
{
    byte pad_000[0xEC];   // +0x000 .. +0x0EB
    unsigned int m_hour;  // +0x0EC
    byte pad_0F0[0x88];   // +0x0F0 .. +0x177
    char m_title[0x4C];   // +0x178 .. +0x1C3 title/name string
    int m_isPlayer;       // +0x1C4
    byte pad_1C8[0x220];  // +0x1C8 .. +0x3E7
    char m_modelName[0x110];  // +0x3E8 .. +0x4F7 model name buffer
    char m_shipFile[0x68];    // +0x4F8 .. +0x55F ship file
    int m_goods[128];         // +0x560 .. +0x75F goods counts
};

struct LAND_LOCATION
{
    int type;             // +0x000
    float x;              // +0x004
    float y;              // +0x008
    float z;              // +0x00C
    float angle;          // +0x010
    float minX;           // +0x014
    float minY;           // +0x018
    float minZ;           // +0x01C
    float sizeX;          // +0x020
    float sizeY;          // +0x024
    float sizeZ;          // +0x028
    int entityId;         // +0x02C
    LAND_PLAYER *player;  // +0x030
    char name[0x4C];      // +0x034 .. +0x07F
};

struct LAND_SOUND
{
    char soundNameA[0x50];       // +0x4DBC
    char soundNameB[0x50];       // +0x4E0C
    char soundNameC[0x50];       // +0x4E5C
    char soundNameD[0x50];       // +0x4EAC
    char soundNameE[0x50];       // +0x4EFC
    char soundNameF[0x50];       // +0x4F4C
    char soundNameG[0x50];       // +0x4F9C
    char soundNameH[0x50];       // +0x4FEC
    char soundNameI[0x50];       // +0x503C
    int soundIntervalDefault;    // +0x508C
    char soundNameJ[0x50];       // +0x5090
    int soundIntervalMakeLight;  // +0x50E0
    char soundNameK[0x50];       // +0x50E4
    char soundNameL[0x50];       // +0x5134
};

struct LAND_LOCMSG
{
    char name[0x40];  // +0x00 .. +0x3F
    int type;         // +0x40
    dword unk_44;     // +0x44
};

struct LAND_VIEW
{
    int mode;            // +0x000
    byte pad_004[4];     // +0x004
    dword handle;        // +0x008
    int flag;            // +0x00C
    float scale;         // +0x010
    byte pad_014[0x1C];  // +0x014 .. +0x02F
    RECT rect;           // +0x030
    byte pad_040[0x24];  // +0x040 .. +0x063
};

struct LAND_EFFECT_STATE
{
    dword unk_00;          // +0x00
    dword unk_04;          // +0x04
    dword unk_08;          // +0x08
    float unk_0C;          // +0x0C
    LAND_VECTOR3 m_scale;  // +0x10
};

// The localized INI path helper. 0x700 bytes.
class LAND_SECTOR_PATH
{
public:
    LAND_SECTOR_PATH(const char *file, const char *dir, const char *lang);
    ~LAND_SECTOR_PATH();

    int ResolveIni(char *source);
    char *GetKey(const char *key);
    void GetKey(char *buffer, const char *key);

    char m_dir[0x100];       // +0x000
    char m_key[0x400];       // +0x100
    char m_ini[0x100];       // +0x500
    char m_language[0x100];  // +0x600
};

// One field of a binary IDF record (132 bytes).
class LAND_SECTOR_IDF
{
public:
    LAND_SECTOR_IDF();
    virtual ~LAND_SECTOR_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    int FindRecord(const char *fieldName, const char *value);
    const char *FindField(int record, const char *fieldName);

    dword m_header0;              // +0x0004
    int m_recordCount;            // +0x0008
    dword m_header2;              // +0x000C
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
    dword m_foundRecord;          // +0x222B8
    int m_lastFieldIndex;         // +0x222BC
};

// The land sector entity. 0x581C bytes.
class LAND_SECTOR : public Entity
{
public:
    LAND_SECTOR();

    virtual ~LAND_SECTOR();
    virtual dword Init(void *api);
    virtual dword f2(dword apiValue);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword a, dword b);
    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE pData);

    int Check_dlg(float x, float z, float yaw);
    int Check_exit(float x, float z, float yaw, int mode);
    void setfantom();
    int setzombie(long entityIdArg, LAND_PLAYER *player);
    int LoadLocation();
    void loadpoint(FILE *file, int locationIndex);
    int LoadLocatinFile(char *name);
    void LoadLocSound(char *filename);
    int CheckModelType(char *name);
    void LoadGoodsWeight();
    long CalculateVirtualWeight(LAND_PLAYER *player);

    dword m_id;                     // +0x004
    byte pad_008[4];                // +0x008
    dword m_flags;                  // +0x00C
    byte pad_010[0x40];             // +0x010 .. +0x04F
    LAND_PLAYER *m_player;          // +0x050
    byte pad_054[0x30];             // +0x054 .. +0x083
    VAPI *m_api;                    // +0x084
    LAND_SERVICE *m_service1;       // +0x088
    LAND_SERVICE *m_service2;       // +0x08C
    LAND_SERVICE *m_service3;       // +0x090
    dword unk_094;                  // +0x094
    LAND_SECTOR_PATH *m_path;       // +0x098
    dword unk_09C;                  // +0x09C
    byte pad_0A0[0x3F0];            // +0x0A0 .. +0x48F
    dword unk_490;                  // +0x490
    byte pad_494[0xCD4];            // +0x494 .. +0x1167
    dword unk_1168;                 // +0x1168
    byte pad_116C[0x162C];          // +0x116C .. +0x2797
    char m_primaryModelName[0x50];  // +0x2798
    char m_secondaryModelName[0x50];  // +0x27E8
    byte pad_2838[0xA0];            // +0x2838 .. +0x28D7
    char m_viewName[0x50];          // +0x28D8
    char m_locationTypeName[0x50];  // +0x2928
    char m_tavernTemplate[0x50];    // +0x2978
    char m_storeTemplate[0x50];     // +0x29C8
    char m_shipyardTemplate[0x50];  // +0x2A18
    char m_townhallTemplate[0x50];  // +0x2A68
    LAND_LOCATION m_locations[70];  // +0x2AB8 .. +0x4DB7
    int m_locationCount;            // +0x4DB8
    LAND_SOUND m_sound;             // +0x4DBC .. +0x5183
    int m_lastExitId;               // +0x5184
    dword unk_5188;                 // +0x5188
    int m_locationLoaded;           // +0x518C
    byte pad_5190[8];               // +0x5190 .. +0x5197
    dword unk_5198;                 // +0x5198
    byte pad_519c[4];               // +0x519C .. +0x519F
    LAND_MODEL *m_playerModel;      // +0x51A0
    LAND_MODEL *m_secondaryModel;   // +0x51A4
    LAND_VIEW m_view;               // +0x51A8 .. +0x520B
    RECT m_rect;                    // +0x520C .. +0x521B
    int m_screenW;                  // +0x521C
    int m_screenH;                  // +0x5220
    dword m_activeModelId;          // +0x5224
    dword m_primaryModelId;         // +0x5228
    int m_playerSpawned;            // +0x522C
    int m_exitPopupActive;          // +0x5230
    int m_targetEntityId;           // +0x5234
    char m_locationName[0x32];      // +0x5238 .. +0x5269
    char m_selectedName[0x1E];      // +0x526A .. +0x5287
    int m_displayedTargetId;        // +0x5288
    int unk_528C;                   // +0x528C
    int unk_5290;                   // +0x5290
    byte pad_5294[0x50];            // +0x5294 .. +0x52E3
    int m_type2LocationCount;       // +0x52E4
    int m_type5to7LocationCount;    // +0x52E8
    int m_type3LocationCount;       // +0x52EC
    int m_soundTimer;               // +0x52F0
    int m_makeLightActive;          // +0x52F4
    LAND_LOCMSG m_msgA;             // +0x52F8 .. +0x533F
    LAND_LOCMSG m_msgB;             // +0x5340 .. +0x5387
    LAND_LOCMSG m_msgC;             // +0x5388 .. +0x53CF
    float m_targetX;                // +0x53D0
    float m_targetY;                // +0x53D4
    float m_targetZ;                // +0x53D8
    int m_nationIndex;              // +0x53DC
    int unk_53E0;                   // +0x53E0
    byte pad_53e4[4];               // +0x53E4
    int m_createEffects;            // +0x53E8
    int m_effectIdA;                // +0x53EC
    int m_effectIdB;                // +0x53F0
    int m_effectsPending;           // +0x53F4
    float m_exitAngle;              // +0x53F8
    int m_soundStarted;             // +0x53FC
    int m_spawnedCharacterCount;    // +0x5400
    int unk_5404;                   // +0x5404
    int unk_5408;                   // +0x5408
    int m_alphaBlenderId;           // +0x540C
    int m_weights[128];             // +0x5410 .. +0x560F
    int m_types[128];               // +0x5610 .. +0x580F
    int m_shipCapacity;             // +0x5810
    int unk_5814;                   // +0x5814
    int m_realizePaused;            // +0x5818
};

// Module state in .bss.
extern char g_defaultStrings[16];
extern float g_popupParams[4];
extern void *g_logger;
extern int g_popupId;
extern char g_popupText[260];
extern char g_pathSubdir[4];
extern char g_pathFile[16];

extern const char g_funcInit[];
extern const char g_funcExecute[];
extern const char g_funcProcDword[];
extern const char g_funcProcDword2[];
extern const char g_funcCheckDlg[];
extern const char g_funcCheckExit[];
extern const char g_funcSetFantom[];
extern const char g_funcSetZombie[];
extern const char g_funcLoadLocation[];
extern const char g_funcLoadPoint[];
extern const char g_funcLoadLocFile[];
extern const char g_funcLoadLocSound[];
extern const char g_funcCheckModelType[];
extern const char g_funcLoadGoodsWeight[];
extern const char g_funcCalcVirtualWeight[];

inline LAND_SECTOR::LAND_SECTOR()
{
    m_path = 0;
    g_popupId = -1;
    memset(g_popupParams, 0, sizeof(g_popupParams));
    g_popupParams[1] = 1.0f;
    g_popupParams[0] = 0.6f;
    g_popupParams[2] = 0.01f;
}

#endif

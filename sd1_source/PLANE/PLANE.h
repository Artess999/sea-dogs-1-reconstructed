#ifndef _PLANE_H_
#define _PLANE_H_

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// PLANE.dll: fleet/ship AI controller. The object (0x34A4 bytes) owns a
// 48-entry ship record table, three cannon descriptors and four ammunition
// descriptors read from Cannons.idf and goods.idf, plus the fleet command
// state and the two local IDF reader objects.

struct PLANE_GAME_OBJ
{
    dword pad_000;          // +0x000 .. +0x003
    dword m_id;             // +0x004 entity id
    byte  pad_008[0x38];    // +0x008 .. +0x03F
    byte  m_flags40;        // +0x040 creation flag (bit 2)
};

struct PLANE_SHIP;

struct PLANE_ENTITY
{
    byte  pad_000[0x50];    // +0x000 .. +0x04F
    PLANE_SHIP *m_ship;     // +0x050 ship state pointer
    byte  pad_054[0x50];    // +0x054 .. +0x0A3
    float m_0A4;            // +0x0A4 forward velocity scale
    byte  pad_0A8[4];       // +0x0A8 .. +0x0AB
    float m_0AC;            // +0x0AC side velocity scale
    byte  pad_0B0[0x90];    // +0x0B0 .. +0x13F
    float m_x;              // +0x140 position x
    byte  pad_144[4];       // +0x144 .. +0x147
    float m_z;              // +0x148 position z
    byte  pad_14C[0x0C];    // +0x14C .. +0x157
    dword m_flags;          // +0x158 ai result flags
    dword m_data15C;        // +0x15C result value
    byte  pad_160[0x80];    // +0x160 .. +0x1DF
    dword m_data1E0;        // +0x1E0 result value
};

struct PLANE_SHIP
{
    byte  pad_000[0x90];    // +0x000 .. +0x08F
    int  *m_sideFlagsPtr;   // +0x090 side relation table pointer
    byte  pad_094[0x18];    // +0x094 .. +0x0AB
    byte  m_flagsAC;        // +0x0AC ship flags (bit 1)
    byte  pad_0AD[0x83];    // +0x0AD .. +0x12F
    PLANE_SHIP *m_group[7]; // +0x130 .. +0x14B
    byte  pad_14C[0x70];    // +0x14C .. +0x1BB
    dword m_1BC;            // +0x1BC current player id
    byte  pad_1C0[4];       // +0x1C0 .. +0x1C3
    dword m_1C4;            // +0x1C4 ship order state (2 = ready)
    dword m_side;           // +0x1C8 faction id
    byte  pad_1CC[0x20C];   // +0x1CC .. +0x3D7
    dword m_3D8;            // +0x3D8 ship order/target score
    byte  pad_3DC[0x140];   // +0x3DC .. +0x51B
    int   m_51C;            // +0x51C ship strength / crew value
    byte  pad_520[0x0C];    // +0x520 .. +0x52B
    int   m_52C;            // +0x52C ship speed/weight value
    float m_530;            // +0x530 projectile stock (Grapes)
    char  m_534[0x2C];      // +0x534 .. +0x55F loaded ammo name
    int   m_slots[0x80];    // +0x560 .. +0x75F per-ammo cooldown values
    byte  pad_760[0x60];    // +0x760 .. +0x7BF
    dword m_7C0;            // +0x7C0 ship class (7 = special)
    byte  pad_7C4[8];       // +0x7C4 .. +0x7CB
    int   m_7CC;            // +0x7CC
    float m_7D0;            // +0x7D0
    byte  pad_7D4[4];       // +0x7D4 .. +0x7D7
    float m_7D8;            // +0x7D8
    int   m_7DC;            // +0x7DC
    float m_7E0;            // +0x7E0
    byte  pad_7E4[0x14];    // +0x7E4 .. +0x7F7
    float m_7F8;            // +0x7F8

    int GetSlot(int index); // +0x10003930
};

// The engine API interface (same slot layout as VAPI). Only the slots this
// module calls carry real signatures; the rest keep the vtable spacing.
class PLANE_API
{
public:
    virtual ~PLANE_API();                           // +0x000 slot 0
    virtual void v01();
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual dword v38();                            // +0x098 active entity count
    virtual PLANE_GAME_OBJ *v39(dword index);       // +0x09C active entity by index
    virtual PLANE_ENTITY *v40(dword id);            // +0x0A0 entity by id
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual dword v46(dword cmd, dword a, dword b,
                      char * fmt, ...);             // +0x0B8 event
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual dword v50(dword kind);                  // +0x0C8 context lookup
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void *v59(void * source);               // +0x0EC context service
    virtual void v60();
    virtual void v61();
    virtual dword v62(dword a, dword b, dword c);   // +0x0F8
    virtual void v63();
    virtual dword v64(dword a, dword b, dword c, dword d, dword e); // +0x100
};

struct PLANE_CANNON
{
    int   m_id;             // +0x00 index from Cannons.idf (-1 none)
    char  m_name[64];       // +0x04
    int   m_reloadTime;     // +0x44
    float m_fireRange;      // +0x48
    int   m_damage;         // +0x4C
};

struct PLANE_AMMO
{
    int   m_id;             // +0x00 index from goods.idf (-1 none)
    char  m_name[64];       // +0x04
    float m_rangeMod;       // +0x44
    float m_damageMod;      // +0x48
    float m_maxRange;       // +0x4C computed trajectory range
};

struct PLANE_RECORD
{
    int    m_id;            // +0x00 entity id (-1 empty)
    PLANE_SHIP *m_ship;     // +0x04 ship state
    dword  unk_08;          // +0x08
    dword  m_flags;         // +0x0C
    int    m_issued;        // +0x10 order issued this tick
    int    m_extCmd;        // +0x14 external command type
    int    m_extArg;        // +0x18 external command argument
    dword  unk_1C;          // +0x1C
    dword  unk_20;          // +0x20
    dword  unk_24;          // +0x24
    int    m_order;         // +0x28 current order type
    int    m_orderArg;      // +0x2C current order argument
    dword  m_payload[3];    // +0x30 order payload
    int    m_timer;         // +0x3C fire/tick timer
    int    m_targets[48];   // +0x40 linked group ids, terminated by <= 0
};

struct PLANE_COMMAND_BLOCK
{
    int   m_mode;           // +0x00 mode switched in UpdateTactics
    dword m_target;         // +0x04 faction/filter value
    byte  unk_08[0xE0];     // +0x08 .. +0xE7
};

struct PLANE_IDF_RECORD
{
    dword m_key;            // +0x00 group key/hash
    char  m_name[64];       // +0x04
    char  m_value[64];      // +0x44
};

struct PLANE_IDF_CACHE_SLOT
{
    dword m_count;          // +0x00
    PLANE_IDF_RECORD m_records[32]; // +0x04
};

// IDF reader for the cannon and goods definition files. The object is
// 0x222C0 bytes.
class PLANE_IDF
{
public:
    PLANE_IDF();
    virtual ~PLANE_IDF();
    virtual dword Open(const char * fileName);

    void Close();
    dword LoadGroups();
    dword LoadGroup(int index);
    int HashLookup(const char * name);
    char * GetValue(int index, const char * key);

    dword m_header0;        // +0x004 first header dword
    dword m_groupCount;     // +0x008 group count from file header
    dword m_header2;        // +0x00C third header dword
    dword m_recordCount;    // +0x010 loaded group record count (max 32)
    PLANE_IDF_RECORD m_records[32]; // +0x014 .. +0x1093
    dword m_cacheEnabled;   // +0x1094
    int   m_cacheCount;     // +0x1098
    int   m_cacheCursor;    // +0x109C
    dword m_cacheKeys[32];  // +0x10A0 .. +0x111F
    PLANE_IDF_CACHE_SLOT m_cacheSlots[32]; // +0x1120 .. +0x2219F
    HANDLE m_fileHandle;    // +0x221A0
    int   m_lastGroup;      // +0x221A4
    dword unk_221A8;        // +0x221A8
    char  m_filename[260];  // +0x221AC .. +0x222AF
    dword *m_groupOffsets;  // +0x222B0
    dword *m_groupKeys;     // +0x222B4
    dword unk_222B8;        // +0x222B8
    int   m_foundIndex;     // +0x222BC
};

// The base v1 entity class: Entity's nine slots plus SetValue/Set6.
class PLANE_BASE : public Entity
{
public:
    PLANE_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(dword a, dword b, dword c, dword d, dword e, dword f);

    dword m_04;             // +0x004
    dword m_08;             // +0x008
    dword m_flags;          // +0x00C
    long  m_10;             // +0x010 (ctor -1)
    dword m_14;             // +0x014
    dword m_18;             // +0x018 (ctor 1)
    char  pad_01C[0x68];    // +0x01C .. +0x083
    float m_matrix[16];     // +0x084 .. +0x0C3
    char  pad_0C4[0x40];    // +0x0C4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    char  pad_110[0x30];    // +0x110 .. +0x13F
    union
    {
        float f[6];
        dword u[6];
    } m_value;              // +0x140 .. +0x157
};

class PLANE : public PLANE_BASE
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    PLANE_API *m_api;       // +0x158
    SERVICE *m_15C_service3;// +0x15C
    SERVICE *m_160_service2;// +0x160
    int    m_164_mode;      // +0x164
    int    m_168_cursor;    // +0x168
    PLANE_SHIP *m_16C_ship; // +0x16C current ship state
    int   *m_170_sideFlags;// +0x170 current ship side flags array
    PLANE_CANNON m_cannons[3]; // +0x174 .. +0x263
    PLANE_AMMO   m_ammo[4];    // +0x264 .. +0x3A3
    PLANE_RECORD m_records[48];// +0x3A4 .. +0x33A3
    int    m_count;         // +0x33A4
    PLANE_COMMAND_BLOCK m_command; // +0x33A8 .. +0x348F
    dword  unk_3490;        // +0x3490
    dword  unk_3494;        // +0x3494
    dword  m_active3498;    // +0x3498
    int    m_currentId;     // +0x349C
    int    m_cursor34A0;    // +0x34A0

    // Non-virtual helpers (listed in reference code order).
    int TickRecords();                       // 0x10001DE0
    int EvaluateOrders();                    // 0x10001EB0
    void UpdateAmmoSelection(int index, float distance); // 0x10002010
    float GetGroupRatio(int id, int * out1, int * out2); // 0x10002200
    int BuildTargeters(int id, int * out);   // 0x100022E0
    void ChooseShipOrder(int index);         // 0x100023D0
    void AdvanceGroupOrder(int index, int delta); // 0x10002650
    int ProcessEngagements();                // 0x100028C0
    void UpdateFleetOrders();                // 0x10002970
    int UpdateShipEffects();                 // 0x10002B30
    void HandleCommand2000(int id, int cmd, dword * arg); // 0x10002D10
    void SetShipOrder(int id, int cmd, dword * arg); // 0x10002DB0
    float GetFleetRatio();                   // 0x10003090
    int UpdateTactics();                     // 0x10003150
    int AddShip(int id);                     // 0x10003700
    int IsOwnShip(int id);                   // 0x100037F0
    int IsHostile(int idA, int idB);         // 0x10003860
};

#endif

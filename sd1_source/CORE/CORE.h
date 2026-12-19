#ifndef _CORE_H_
#define _CORE_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

struct CORE_ENV
{
    byte unk_000[0x74];      // +0x000
    char lang[0x34];         // +0x074
    dword flags;             // +0x0A8
};

typedef dword (__cdecl * CORE_DISPATCH_FN)(void *, ...);

struct CORE_DISPATCH_TABLE
{
    void * unk_00[0xB4 / 4];
    CORE_DISPATCH_FN cmd;
    CORE_DISPATCH_FN event;
    CORE_DISPATCH_FN eventRet;
};

struct CORE_DISPATCH_OBJECT
{
    CORE_DISPATCH_TABLE * table;
};

class CORE_API
{
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void * s12();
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
    virtual void s29(void * rect);
    virtual void s30(int a);
    virtual CORE_ENV * s31();
    virtual void s32(void * rect, int flag);
    virtual void s33(float a, int b);
    virtual void s34();
    virtual int s35(const char * a, int b, int c);
    virtual int s36(char * a, char * b, int c, int d, int e, int f);
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void * s40(int handle);
    virtual void s41();
    virtual int s42(const char * a, int b);
    virtual int s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49(int a, int b, int c);
    virtual void s50();
    virtual int s51(int a);
    virtual void s52(int handle);
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void * s59(int a, int b);
    virtual void * s60(int a);
    virtual void s61();
    virtual void s62();
    virtual int s63(int a);
    virtual void s64();
    virtual void s65(int handle);
    virtual int s66(int a, const char * fmt, ...);
    virtual void s67();
    virtual int s68(void * data);
    virtual void s69();
    virtual void s70(int a, int * b, int * c);
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void * s75(int a);
    virtual void s76();
    virtual void s77(int a, int b);
    virtual int s78(int a);
};

class CORE_PLAYER;
class CORE_FAKE_BASE66
{
public:
    virtual void d00();
    virtual void d01();
    virtual void d02();
    virtual void d03();
    virtual void d04();
    virtual void d05();
    virtual void d06();
    virtual void d07();
    virtual void d08();
    virtual void d09();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual void d60();
    virtual void d61();
    virtual void d62();
    virtual void d63();
    virtual void d64();
    virtual void d65();
};

class CORE_S66_2 : public CORE_FAKE_BASE66
{
public:
    virtual int s66(int a, int b);
};

class CORE_S66_3 : public CORE_FAKE_BASE66
{
public:
    virtual int s66(int a, const char * b, int c);
};

class CORE_S66_3P : public CORE_FAKE_BASE66
{
public:
    virtual int s66(int a, const char * b, CORE_PLAYER * c);
};

class CORE_S66_4 : public CORE_FAKE_BASE66
{
public:
    virtual int s66(int a, const char * b, int c, void * d);
};

class CORE_S66_7 : public CORE_FAKE_BASE66
{
public:
    virtual int s66(int a, const char * b, int c, int d, void * e, int f, void * g);
};

class CORE_FAKE_BASE42
{
public:
    virtual void e00();
    virtual void e01();
    virtual void e02();
    virtual void e03();
    virtual void e04();
    virtual void e05();
    virtual void e06();
    virtual void e07();
    virtual void e08();
    virtual void e09();
    virtual void e10();
    virtual void e11();
    virtual void e12();
    virtual void e13();
    virtual void e14();
    virtual void e15();
    virtual void e16();
    virtual void e17();
    virtual void e18();
    virtual void e19();
    virtual void e20();
    virtual void e21();
    virtual void e22();
    virtual void e23();
    virtual void e24();
    virtual void e25();
    virtual void e26();
    virtual void e27();
    virtual void e28();
    virtual void e29();
    virtual void e30();
    virtual void e31();
    virtual void e32();
    virtual void e33();
    virtual void e34();
    virtual void e35();
    virtual void e36();
    virtual void e37();
    virtual void e38();
    virtual void e39();
    virtual void e40();
    virtual void e41();
};

class CORE_S42_6 : public CORE_FAKE_BASE42
{
public:
    virtual int s42(const char * a, int b, int c, const char * d, int e, const char * f);
};

// Non-virtual thunks used to isolate the variable-argument virtual API calls.
// The real API methods use caller-clean varargs, which VC6 cannot declare for a
// thiscall member; the thunks restore the stack on return.
struct CORE_API_CALL
{
    int S66_2(int a, int b);
    int S66_3(int a, const char * b, int c);
    int S66_3P(int a, const char * b, CORE_PLAYER * c);
    int S66_4(int a, const char * b, int c, void * d);
    int S66_7(int a, const char * b, int c, int d, void * e, int f, void * g);
    int S42_6(const char * a, int b, int c, const char * d, int e, const char * f);
};

class CORE_SERVICE1
{
public:
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3C();
    virtual void f40();
    virtual void f44();
    virtual void f48();
    virtual void f4C();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5C();
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6C(int a, int b);
};

class CORE_RENDER
{
public:
    virtual void r00();
    virtual void r04();
    virtual int r08(RECT * rect);
    virtual int r0C(const char * name);
    virtual void r10();
    virtual void r14(int a, int b, int c, RECT * src, RECT * dst, int flag);
    virtual void r18();
    virtual void r1C(int handle, RECT * out);
    virtual int r20(int handle);
    virtual void r24();
    virtual void r28();
    virtual void r2C();
    virtual void r30();
    virtual void r34();
    virtual void r38();
    virtual void r3C(int id, const char * text);
};

class CORE_AUDIO
{
public:
    virtual void a00();
    virtual void a04(void * data, int a, int b);
    virtual void a08();
    virtual void a0C(int a, int b);
    virtual void a10(const char * name, int a);
    virtual void a14();
    virtual void a18(int a);
    virtual double a1C(char * out);
    virtual void a20();
    virtual void a24(float value);
};

struct CORE_ARG_DESC
{
    char * name;
    char * type;
};

struct CORE_LOCATION
{
    char name[64];
    int type;
    int extra;
};

struct CORE_VIEW
{
    byte unk_00[0x6C];       // +0x00 .. +0x6B
    int  field_6C;           // +0x6C
    byte unk_70[0x30];       // +0x70 .. +0x9F
    int  field_A0;           // +0xA0
};

#include "CORE_data.h"

// ---------------------------------------------------------------------------
// Path / interface-ini helper (0x1000D4E0..0x1000D740).
// ---------------------------------------------------------------------------
class CORE_PATH
{
public:
    CORE_PATH(const char * sub, const char * logic, const char * lang);
    ~CORE_PATH() {}
    const char * ResolveIni(char * source);
    const char * ResolveText(char * buffer, const char * key);

    char m_path[1280];       // +0x000
    char m_iniFile[256];     // +0x500
    char m_lang[256];        // +0x600
};

const char * __fastcall CORE_FindDelimiter(const char * text, const char * delim);
void __cdecl CORE_Trace(void * self, const char * fmt, ...);

// ---------------------------------------------------------------------------
// IDF record reader (0x1000D770..0x1000DD70).
// ---------------------------------------------------------------------------
struct CORE_IDF_FIELD
{
    dword id;                // +0x00
    char  name[64];          // +0x04
    char  value[64];         // +0x44
};

struct CORE_IDF_CACHE_ENTRY
{
    dword count;             // +0x00
    CORE_IDF_FIELD fields[32]; // +0x04
};

class CORE_IDF
{
public:
    CORE_IDF();
    virtual ~CORE_IDF();
    virtual int Open(const char * fileName);

    void Close();
    int LoadIndex();
    int LoadRecord(int index);
    int FindRecord(const char * fieldName, const char * fieldValue);
    int FindKey(const char * key);
    const char * GetField(int index, const char * fieldName);

    dword m_header04;                       // +0x0004
    dword m_recordCount;                    // +0x0008
    dword m_header0C;                       // +0x000C
    dword m_fieldCount;                     // +0x0010
    CORE_IDF_FIELD m_fields[32];            // +0x0014
    int m_cacheEnabled;                     // +0x1094 (0x4244)
    int m_cacheCount;                       // +0x1098
    int m_cacheNext;                        // +0x109C
    dword m_cacheIndices[32];               // +0x10A0
    CORE_IDF_CACHE_ENTRY m_cache[32];       // +0x1120
    HANDLE m_file;                          // +0x221A0 (139680)
    int m_cachedRecord;                     // +0x221A4
    dword m_unk_221A8;                      // +0x221A8
    char m_fileName[260];                   // +0x221AC
    dword * m_recordOffsets;                // +0x222AC
    dword * m_recordKeys;                   // +0x222B0
    dword m_queryRecord;                    // +0x222B8
    dword m_queryField;                     // +0x222BC
};

// ---------------------------------------------------------------------------
// Calendar date (0x1000DDE0..0x1000DEC0).
// ---------------------------------------------------------------------------
class CORE_DATE
{
public:
    CORE_DATE();
    virtual ~CORE_DATE() {}
    void Set(int year, int month, int day, int hour, int minute);
    void Format(char * buffer);

    dword m_unk_04;          // +0x04
    dword m_unk_08;          // +0x08
    dword m_unk_0C;          // +0x0C
    dword m_unk_10;          // +0x10
    dword m_unk_14;          // +0x14
    int m_unk_18;            // +0x18
    dword m_unk_1C[6];       // +0x1C .. +0x33
    dword m_unk_34;          // +0x34
    dword m_minute;          // +0x38
    dword m_hour;            // +0x3C
    dword m_day;             // +0x40
    dword m_month;           // +0x44
    dword m_year;            // +0x48
    dword m_unk_4C;          // +0x4C (1.0f)
    dword m_unk_50;          // +0x50 (-1)
    dword m_unk_54;          // +0x54
    dword m_unk_58;          // +0x58
};

// ---------------------------------------------------------------------------
// Player record (0x1000DF10..0x1000E8E0).
// ---------------------------------------------------------------------------
class CORE_PLAYER;

struct CORE_PLAYER_PROFILE
{
    char title[0x20];        // +0x000 (player+0x178)
    char name[0x20];         // +0x020 (player+0x198)
    int unk_040;             // +0x040 (player+0x1B8)
    int nodeHandle;          // +0x044 (player+0x1BC)
    int unk_048;             // +0x048 (player+0x1C0)
    int isPlayer;            // +0x04C (player+0x1C4)
    int field_1C8;           // +0x050 (player+0x1C8)
    int monthCount;          // +0x054 (player+0x1CC)
    int timeAccum;           // +0x058 (player+0x1D0)
    int items[128];          // +0x05C (player+0x1D4)
    int field_3D4;           // +0x25C (player+0x3D4)
    int field_3D8;           // +0x260 (player+0x3D8)
    int field_3DC;           // +0x264 (player+0x3DC)
    int reputation;          // +0x268 (player+0x3E0)
    int field_3E4;           // +0x26C (player+0x3E4)
    char model[0x20];        // +0x270 (player+0x3E8)
    char shipName[0x20];     // +0x290 (player+0x408)
    char dialog[0x40];       // +0x2B0 (player+0x428)
    CORE_LOCATION location;  // +0x2F0 (player+0x468)
};

struct CORE_SHIP_DATA
{
    byte unk_000[0x44];      // +0x000
    int hullMax;             // +0x044 (player+0x518)
    int hullCur;             // +0x048 (player+0x51C)
    float hullRatio;         // +0x04C (player+0x520)
    int crewMax;             // +0x050 (player+0x524)
    int unk_054;             // +0x054 (player+0x528)
    int crewCur;             // +0x058 (player+0x52C)
    float crewRatio;         // +0x05C (player+0x530)
    byte unk_060[0x2C];      // +0x060 .. +0x08B
    int goods[128];          // +0x08C (player+0x560)
    byte unk_28C[0x60];      // +0x28C .. +0x2EB
    int field_2EC;           // +0x2EC (player+0x7C0)
};

struct CORE_PLAYER_BLOCK
{
    int unk_000[9];          // +0x000
    int level;               // +0x024
    int flags;               // +0x028
    int unk_02C[117];        // +0x02C
};

struct CORE_PLAYER_SAVE
{
    dword size;                     // 0
    int state;                      // 1
    CORE_PLAYER * parent;           // 2
    CORE_PLAYER * children[8];      // 3
    int unk_14C[11];                // 11
    CORE_PLAYER_PROFILE profile;    // 22 (206 dwords)
    int unk_4B0[9];                 // 228
    CORE_SHIP_DATA ship;            // 237 (188 dwords)
    int unk_7C4[10];                // 425
    int unk_7EC[20];                // 435
    dword date[6];                  // 455
    CORE_PLAYER_BLOCK block;        // 461 (128 dwords)
    int slot;                       // 589
    CORE_PLAYER * slots[6];         // 590
};

// ---------------------------------------------------------------------------
// Dialogue file state machine embedded in CORE_ACTION (+0x130).
// ---------------------------------------------------------------------------
struct CORE_DIALOG_LINK
{
    int offset;              // +0x00
    int flags;               // +0x04
    char * name;             // +0x08
    char * value;            // +0x0C
};

class CORE_PATH;
class CORE_DIALOG : public Entity
{
public:
    CORE_DIALOG();
    virtual ~CORE_DIALOG();
    int Load(const char * fileName);
    int Parse(char * nodeName);
    int FindLinkAt(int offset);
    int FindNextAttribute(int start, char ** out);
    int FindTag(int start, char tag, char ** out);
    int SetState(char * pathName, const char * nodeName, int state);

    byte m_unk_004[0x80];           // +0x0004 .. +0x0083
    char m_fileName[260];           // +0x0084
    char * m_origData;              // +0x0188
    char * m_editData;              // +0x018C
    dword m_dataSize;               // +0x0190
    int m_currentOffset;            // +0x0194
    char * m_currentName;           // +0x0198
    char * m_currentValue;          // +0x019C
    int m_linkCount;                // +0x01A0
    CORE_DIALOG_LINK m_links[256];  // +0x01A4 .. +0x11A4
    dword m_unk_11A4[1];            // +0x11A4
};

class CORE_PLAYER : public Entity
{
public:
    CORE_PLAYER();
    virtual ~CORE_PLAYER() {}

    void SetNameTables(char * goodsNames, char * itemNames);
    int GetGoods(const char * name);
    int AddGoods(const char * name, int amount);
    int GetItem(const char * name);
    int AddItem(const char * name, int amount);
    int TakeItem(const char * name, int amount);
    int FindChild(CORE_PLAYER * child);
    int AddChild(CORE_PLAYER * child);
    int RemoveChild(CORE_PLAYER * child);
    void * SaveToBuffer(dword * size);
    int LoadFromBuffer(dword * size);
    void * SaveRecord(dword * size);
    int LoadRecord(dword * buffer);
    int AdvanceTime(int delta);
    int SetChildSlot(CORE_PLAYER * other);
    int RemoveChildSlot(CORE_PLAYER * other);
    int FindChildSlot(CORE_PLAYER * other);

    byte   unk_004[0x80];           // +0x004 .. +0x083
    int    m_time;                  // +0x084
    int    m_flag;                  // +0x088
    dword  m_unk_08C;               // +0x08C
    dword *m_pFlags;                // +0x090
    int    m_stateFlags;            // +0x094
    dword  m_unk_098;               // +0x098
    dword *m_pNationCount;          // +0x09C
    dword  m_unk_0A0;               // +0x0A0
    dword  m_unk_0A4;               // +0x0A4
    dword  m_unk_0A8;               // +0x0A8
    int    m_state;                 // +0x0AC
    CORE_DATE m_date;               // +0x0B0 .. +0x10B
    byte   unk_10C[0x1C];           // +0x10C .. +0x127
    CORE_PLAYER * m_parent;         // +0x128
    CORE_PLAYER * m_children[8];    // +0x12C .. +0x14B
    int    m_unk_14C[11];           // +0x14C .. +0x177
    CORE_PLAYER_PROFILE m_profile;  // +0x178 .. +0x4AF
    int    m_unk_4B0[9];            // +0x4B0 .. +0x4D3
    CORE_SHIP_DATA m_ship;          // +0x4D4 .. +0x7C3
    int    m_unk_7C4[10];           // +0x7C4 .. +0x7EB
    int    m_unk_7EC[20];           // +0x7EC .. +0x83B
    CORE_PLAYER_BLOCK m_block;      // +0x83C .. +0xA3B
    int    m_slot;                  // +0xA3C
    CORE_PLAYER * m_slots[6];       // +0xA40 .. +0xA57
    char * m_goodsNames;            // +0xA58
    char * m_itemNames;             // +0xA5C
};

// ---------------------------------------------------------------------------
// Quest record file (0x1000E900..0x1000ECB0).
// ---------------------------------------------------------------------------
class CORE_SCRIPT
{
public:
    CORE_SCRIPT();
    void FreeBuffer();
    int SetBasePath(const char * path);
    int Open(const char * fileName);
    int LoadRecord(int index);
    BOOL LoadRecordAt(int index);
    int GetCurrentRecord();
    int LoadRecordByName(char * name);

    dword m_unk_00;          // +0x000
    dword m_recordCount;     // +0x004
    dword m_unk_08;          // +0x008
    dword m_recUnk0;         // +0x00C
    dword m_recLength;       // +0x010
    void * m_recData;        // +0x014
    char m_recName[256];     // +0x018 .. +0x117
    int m_currentRecord;     // +0x118
    char m_basePath[260];    // +0x11C
    char m_fileName[260];    // +0x220
    char m_fullPath[260];    // +0x324
    int m_isOpen;            // +0x428
    void * m_buffer;         // +0x42C
    dword m_bufferCap;       // +0x430
};

// ---------------------------------------------------------------------------
// Controls ini table (0x10003970..0x10003A70).
// ---------------------------------------------------------------------------
struct CORE_CONTROL
{
    int key;                 // +0x00
    int v1;                  // +0x04
    int v2;                  // +0x08
    int code1;               // +0x0C
    int code2;               // +0x10
};

class CORE_CONTROLS
{
public:
    CORE_CONTROLS();
    int Load();
    int Find(int key, int code);

    char m_fileName[260];    // +0x000
    CORE_CONTROL m_controls[96]; // +0x104 .. +0x883
};

// ---------------------------------------------------------------------------
// Action script manager (0x10001000..0x100037B0), static at 0x1001E398.
// ---------------------------------------------------------------------------
class CORE_ACTION
{
public:
    CORE_ACTION();
    virtual ~CORE_ACTION() {}
    int SetData(CORE_PLAYER * current, CORE_PLAYER ** players, int count, int fieldC);
    void LogMessage(int unused, const char * text);
    void SetInterface(CORE_API * api, int value);
    int LoadAction(CORE_API * api, const char * name);
    int RunAction(char * text);
    void GetGoodsText(char * name, const char * key, char * out);
    int FindCommand(char * text, dword * outPos);
    int FindArgDesc(char * text, dword * outPos);
    int ParseLocation(CORE_LOCATION * out, char * text);

    CORE_API * m_api;                // +0x004
    CORE_DISPATCH_OBJECT * m_dispatch; // +0x008
    int m_fieldC;                    // +0x00C
    int m_msgTerminal;               // +0x010
    CORE_PLAYER * m_currentPlayer;   // +0x014
    CORE_PLAYER ** m_players;        // +0x018
    int m_playerCount;               // +0x01C
    int m_field20;                   // +0x020
    char m_text[260];                // +0x024 .. +0x127
    int m_window;                    // +0x128
    int m_field12C;                  // +0x12C
    CORE_DIALOG m_dialog;            // +0x130 .. +0x12D7
};

extern CORE_ACTION g_action;
extern CORE_CONTROLS g_controls;

struct SCRIPT_ARG_SLOT
{
    char text[260];
    int type;
};

extern SCRIPT_ARG_SLOT g_scriptArgs[16];
extern char g_eventText[27][128];
extern dword g_flagBlock[5];
#define dword_1001F670 g_flagBlock[0]
#define dword_1001F674 g_flagBlock[1]
#define dword_1001F678 g_flagBlock[2]
#define dword_1001F67C g_flagBlock[3]
#define dword_1001F680 g_flagBlock[4]
extern char g_goodsNames[128][32];
extern char g_itemNames[128][32];
extern dword dword_1002050C;
extern char ExistingFileName[256];
extern char NewFileName[260];
struct CORE_NATION_RECORD
{
    char name[64];           // +0x000
    int  nation;             // +0x040
    byte unk[720];           // +0x044
};
struct CORE_NATION_TABLE
{
    dword count;             // +0x000
    CORE_NATION_RECORD nations[64]; // +0x004
};
extern CORE_NATION_TABLE g_nationTable;
#define dword_10022FA8 g_nationTable.count
#define g_nations g_nationTable.nations

#define CORE_ApiDispatch(api) ((CORE_DISPATCH_OBJECT *)(api))

// ---------------------------------------------------------------------------
// LCORE: main game logic entity (vtable 0x100172F8, size 0x998).
// ---------------------------------------------------------------------------
struct CORE_PACKET
{
    dword field0;            // +0x00
    dword command;           // +0x04
    dword field2;            // +0x08
    dword field3;            // +0x0C
    dword argument;          // +0x10
    byte  data[1];           // +0x14
};

struct CORE_UI_NODE;
struct CORE_NODE_VTABLE
{
    void * slots[17];        // +0x00 .. +0x40
    void * (*getData)(CORE_UI_NODE * node); // +0x44
};

struct CORE_UI_NODE
{
    CORE_NODE_VTABLE * vtable; // +0x000
    int id;                    // +0x004
    byte unk_008[0x24];        // +0x008 .. +0x02B
    int field_2C;              // +0x02C
    byte unk_030[0x20];        // +0x030 .. +0x04F
    CORE_PLAYER * player;      // +0x050
    byte unk_054[0xEC];        // +0x054 .. +0x13F
    int fields[6];             // +0x140 .. +0x157
    int data[54];              // +0x158 .. +0x22F
};

struct CORE_WORLD_STATE
{
    dword field0;              // +0x00
    dword field4;              // +0x04
    int nodeHandle;            // +0x08
    byte rest[0x61 - 0x0C];    // +0x0C
};

struct CORE_CHAR_RECORD
{
    int active;                // +0x00
    int unk_04;                // +0x04
    CORE_PLAYER * player;      // +0x08
    int field_0C;              // +0x0C
    int data[54];              // +0x10 .. +0xE7
};

struct CORE_WORLD_BLOCK
{
    byte unk_00[0x18];         // +0x00 .. +0x17
    int fields[6];             // +0x18 .. +0x2F
    byte unk_30[0x31];         // +0x30 .. +0x60
};

struct CORE_CORE_TABLE
{
    int count;                 // +0x0000
    int unk_04;                // +0x0004
    CORE_CHAR_RECORD chars[32];// +0x0008 .. +0x1D07
    CORE_WORLD_BLOCK world;    // +0x1D08 .. +0x1D68
    byte coordData[0x280];     // +0x1D69 .. +0x1FE8
    byte pad[3];               // +0x1FE9 .. +0x1FEB
    int flag;                  // +0x1FEC
};

struct CORE_TOWN_RECORD
{
    int index;                 // +0x00
    CORE_PLAYER * player;      // +0x04
    int active;                // +0x08
    int data[4];               // +0x0C
};

extern CORE_CORE_TABLE g_coreTable;
extern int dword_1002F4B0;
extern CORE_TOWN_RECORD g_townRecords[32];
extern CORE_WORLD_BLOCK unk_1002F834;
extern int dword_1002F898;
extern int dword_1002F89C;
extern char unk_1002F8A0[4];
extern char unk_1002F8A4[4];
extern char byte_1002F8A8[64];

struct LCORE_SLOT
{
    int handle;              // +0x00
    int window;              // +0x04
    CORE_API * iface;        // +0x08
    char name[64];           // +0x0C
};

class LCORE : public Entity
{
public:
    LCORE();
    virtual ~LCORE();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    dword StepMessage(int delta);        // 0x10004440 helper? actually virtual slot3
    void Tick(int delta);                // 0x10004170
    void SetStatusMessage(char * text, int flags, int time); // 0x10004270
    dword NoCD(int a, int b);            // 0x10006750
    void ClearGameData();                // 0x10006870
    int LoadCharacterFiles();            // 0x10006960
    int SyncLocationToPlayers();         // 0x10006E20
    int LoadWorldTables();               // 0x10006F30
    int LoadInterface(char * logic, char * sub); // 0x10007150
    int LoadMain(char * logic, char * sub); // 0x100078B0
    int LoadSublevel(char * logic, int sub); // 0x10007F00
    int LoadCharacters();                // 0x100083C0
    int OpenDialogTerminal(CORE_PLAYER * player); // 0x10008C00
    int LoadQuest(const char * name, int a); // 0x10008DC0
    int AdvanceStoryLine(int index);     // 0x10008F00
    int SetStoryLineQuest(const char * story, char * quest); // 0x100090F0
    int CheckQuests();                   // 0x100092D0
    int SomeEventA(CORE_PACKET * packet); // 0x10009A30
    int RestoreGameState();              // 0x10009FF0
    int SaveGame(const char * file);     // 0x1000A430
    int LoadGame(const char * file);     // 0x1000B0F0
    int SaveDialogFiles(HANDLE h);       // 0x1000BE30
    CORE_PLAYER * FindPlayerByLocation(CORE_LOCATION * loc); // 0x1000BF90
    dword GetLocationText(CORE_LOCATION * loc, char * out); // 0x1000C420
    int SetPause(int a);                 // 0x1000C690
    int UpdateLoadingScreen();           // 0x1000C810
    int SaveAuto();                      // 0x1000C950
    void CheckMarques();                 // 0x1000CB40
    int ProcessPacket(CORE_PACKET * packet); // 0x10004D40 body
    int ProcessMessage3(dword a2, dword a3, dword a4); // 0x10004680 body
    int UpdateFrame(dword delta);        // 0x10004440 body

    dword m_id;                      // +0x004
    byte unk_08[4];                  // +0x008 .. +0x00B
    int m_ready;                     // +0x00C
    byte unk_10[0x74];               // +0x010 .. +0x083
    CORE_API * m_api;                // +0x084
    CORE_SERVICE1 * m_service1;      // +0x088
    CORE_RENDER * m_renderer;        // +0x08C
    CORE_AUDIO * m_audio;            // +0x090
    void * m_service4;               // +0x094
    CORE_PLAYER ** m_players;        // +0x098
    int m_unk_9C;                    // +0x09C
    int m_playerCount;               // +0x0A0
    int m_unk_A4;                    // +0x0A4
    int m_selectedPlayer;            // +0x0A8
    CORE_LOCATION m_location;        // +0x0AC .. +0x0F3
    CORE_LOCATION m_prevLocation;    // +0x0F4 .. +0x13B
    LCORE_SLOT m_slots[3];           // +0x13C .. +0x21F
    int m_mode;                      // +0x220
    int m_state;                     // +0x224
    char m_menuName[64];             // +0x228
    char m_subName[64];              // +0x268
    char m_musicName[64];            // +0x2A8
    byte m_2E8;                      // +0x2E8
    byte unk_2E9[0x3F];              // +0x2E9 .. +0x327
    int m_field328;                  // +0x328
    int unk_32C;                     // +0x32C
    int unk_330;                     // +0x330
    int unk_334;                     // +0x334
    CORE_SCRIPT * m_scripts[256];    // +0x338 .. +0x737
    int m_scriptCount;               // +0x738
    void * m_buf73C;                 // +0x73C
    int m_bufSize740;                // +0x740
    int m_flag744;                   // +0x744
    int m_startup748;                // +0x748
    int m_texture74C;                // +0x74C
    char m_message[256];             // +0x750 .. +0x84F
    char m_pendingMessage[256];      // +0x850 .. +0x94F
    int m_flag950;                   // +0x950
    int m_flag954;                   // +0x954
    int m_timer958;                  // +0x958
    int m_timer95C;                  // +0x95C
    int m_flag960;                   // +0x960
    int m_flag964;                   // +0x964
    int m_block968;                  // +0x968
    float m_fade96C;                 // +0x96C
    int m_var970;                    // +0x970
    int m_var974;                    // +0x974
    int m_block978;                  // +0x978
    int m_var97C;                    // +0x97C
    int m_var980;                    // +0x980
    int m_var984;                    // +0x984
    int m_var988;                    // +0x988
    int m_flag98C;                   // +0x98C
    int m_timer990;                  // +0x990
    int m_var994;                    // +0x994
};

int __stdcall CORE_WriteChunk(HANDLE hFile, const char * lpFileName); // 0x1000AEB0
int __stdcall CORE_ReadChunk(HANDLE hFile);                          // 0x1000AFD0
int __stdcall CORE_CompressFile(const char * src, const char * dst); // 0x1000C000
int __stdcall CORE_DecompressFile(const char * src, const char * dst); // 0x1000C210

Entity * CreateCoreEntity(char * name);

#endif

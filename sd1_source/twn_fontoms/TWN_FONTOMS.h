#ifndef _TWN_FONTOMS_H_
#define _TWN_FONTOMS_H_

#include <windows.h>
#include <math.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

#define TWN_IDF_MAX_FIELDS   32
#define TWN_IDF_FIELD_SIZE   132
#define TWN_IDF_CACHE_SIZE   32
#define TWN_FONTOMS_ACTIONS  35

// A three-float direction/position helper. The module uses plain CVECTOR
// storage for its trace points and for the effect-service position argument.
struct TWN_VECTOR
{
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
};

// One field of an IDF record (132 bytes): a leading dword, 64-byte name,
// 64-byte value.
struct TWN_IDF_FIELD
{
    dword unk_00;           // +0x00
    char  name[0x40];       // +0x04
    char  value[0x40];      // +0x44
};

// A cached IDF record: field count followed by the raw field array.
struct TWN_IDF_CACHE_ENTRY
{
    dword         fieldCount;                   // +0x00
    TWN_IDF_FIELD fields[TWN_IDF_MAX_FIELDS];   // +0x04 .. +0x1083
};

// The binary IDF record reader embedded at +0x158 of TWN_FONTOMS. 12-byte
// file header, 32-field record buffer, 32-entry cache, offset/size indexes.
class TWN_IDF
{
public:
    TWN_IDF();
    virtual ~TWN_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL ReadHeader();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;        // +0x0004
    int   m_recordCount;    // +0x0008
    dword m_header2;        // +0x000C
    dword m_fieldCount;     // +0x0010
    TWN_IDF_FIELD m_fields[TWN_IDF_MAX_FIELDS];     // +0x0014 .. +0x1093
    dword m_cacheEnabled;   // +0x1094
    int   m_cacheCount;     // +0x1098
    int   m_cacheNext;      // +0x109C
    dword m_cacheIds[TWN_IDF_CACHE_SIZE];           // +0x10A0 .. +0x111F
    TWN_IDF_CACHE_ENTRY m_cache[TWN_IDF_CACHE_SIZE];// +0x1120 .. +0x2219F
    HANDLE m_hFile;         // +0x221A0
    dword m_currentRecord;  // +0x221A4
    dword unk_221A8;        // +0x221A8
    char  m_filename[MAX_PATH];                     // +0x221AC .. +0x222AF
    dword *m_offsets;       // +0x222B0
    dword *m_sizes;         // +0x222B4
    dword unk_222B8;        // +0x222B8
    int   m_lastFieldIndex; // +0x222BC
};

// One entry of the 35-row animation table at +0x22428.
struct TWN_ACTION
{
    char name[24];          // +0x00
    int  start_action;      // +0x18
    int  end_action;        // +0x1C
    int  unk_20;            // +0x20
    int  speed;             // +0x24
};

// The shared 0x158-byte entity prefix (same family as CAM_TWN_BASE /
// DRUNKARD_BASE): nine Entity slots followed by SetValue/Set6.
class TWN_FONTOMS_BASE : public Entity
{
public:
    TWN_FONTOMS_BASE();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);
    virtual dword SetValue(dword index, float value);
    virtual dword Set6(float v0, float v1, float v2, float v3, float v4,
                       float v5);

    dword m_04;             // +0x004
    dword m_08;             // +0x008
    dword m_flags;          // +0x00C
    long  m_handle;         // +0x010
    dword m_14;             // +0x014
    dword m_18;             // +0x018
    byte  pad_01C[0x0C];    // +0x01C .. +0x027
    dword m_28;             // +0x028
    byte  pad_02C[0x08];    // +0x02C .. +0x033
    dword m_34;             // +0x034
    byte  pad_038[0x08];    // +0x038 .. +0x03F
    dword m_40;             // +0x040
    byte  pad_044[0x0C];    // +0x044 .. +0x04F
    void *m_50;             // +0x050
    byte  pad_054[0x30];    // +0x054 .. +0x083
    float m_matrix[16];     // +0x084 .. +0x0C3
    byte  pad_0C4[0x40];    // +0x0C4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    byte  pad_110[0x30];    // +0x110 .. +0x13F
    union
    {
        struct
        {
            float x;        // +0x140
            float y;        // +0x144
            float z;        // +0x148
            float unk_14C;  // +0x14C
            float angle;    // +0x150
            float unk_154;  // +0x154
        } pos;
        float m_value[6];   // +0x140 .. +0x157
    };
};

// Context-2 service object returned through VAPI::v59(VAPI::v50(2)).
class TWN_SERVICE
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
    virtual float v19(dword handle, float * out1, float * out2); // +0x4C
    virtual long v20(dword handle);                             // +0x50
    virtual void *v21(void * a, void * b, dword c, dword d);    // +0x54
    virtual void s22();                                         // +0x58
    virtual float v23(dword handle, float value);               // +0x5C
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual float v32(float * a, float * b, void * c, void * d, void * e,
                      float * f, dword g, void * h);             // +0x80
};

// Context-3 effect service object returned through VAPI::v59(VAPI::v50(3)).
class TWN_SERVICE3
{
public:
    virtual void v00();
    virtual void v01(char * name, float * pos);
};

// The model/entity object returned by VAPI::v40.
struct TWN_TARGET
{
    byte  unk_000[0x0C];    // +0x000 .. +0x00B
    dword flags;            // +0x00C
    dword m_010;            // +0x010
    byte  unk_014[0xD0];    // +0x014 .. +0x0E3
    float m_E4;             // +0x0E4
    byte  unk_0E8[0x28];    // +0x0E8 .. +0x10F
    float m_110[3];         // +0x110 .. +0x11B
    float m_11C[3];         // +0x11C .. +0x127
    float m_128[3];         // +0x128 .. +0x133
    float m_134;            // +0x134
    byte  unk_138[8];       // +0x138 .. +0x13F
    float m_140;            // +0x140
    float m_144;            // +0x144
    float m_148;            // +0x148
    float m_14C;            // +0x14C
    float m_150;            // +0x150
};

class TWN_FONTOMS : public TWN_FONTOMS_BASE
{
public:
    TWN_FONTOMS();
    virtual ~TWN_FONTOMS();

    virtual dword Init(void * api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    int  CheckZombi();
    int  CheckMan();
    int  CheckTrace();
    void UpdateDirection(dword value);
    void SetQueue(int a0, int a1, int a2, int a3);
    void LoadActions(const char * filename);

    TWN_IDF m_file;             // +0x158 .. +0x22417
    VAPI *m_api;                // +0x22418
    TWN_SERVICE *m_service;     // +0x2241C
    TWN_TARGET *m_target;       // +0x22420
    TWN_SERVICE3 *m_service3;   // +0x22424
    TWN_ACTION m_actions[TWN_FONTOMS_ACTIONS]; // +0x22428 .. +0x2299F
    dword m_accum;              // +0x229A0
    dword m_animHandle;         // +0x229A4
    dword m_frame;              // +0x229A8
    dword m_frameEnd;           // +0x229AC
    int   m_queue[15];          // +0x229B0 .. +0x229EB
    int   unk_229EC;            // +0x229EC
    char  m_slot;               // +0x229F0
    byte  pad_229F1[7];         // +0x229F1 .. +0x229F7
    dword m_contextId;          // +0x229F8
    byte  pad_229FC[4];         // +0x229FC .. +0x229FF
    TWN_VECTOR m_tracePoints[6];// +0x22A00 .. +0x22A47
    byte  pad_22A48[0x30];      // +0x22A48 .. +0x22A77
    float m_traceOut[3];        // +0x22A78 .. +0x22A83
    dword m_targetId;           // +0x22A84
    dword m_flag;               // +0x22A88
    byte  pad_22A8C[8];         // +0x22A8C .. +0x22A93
    dword m_active;             // +0x22A94
    dword m_activeAnim;         // +0x22A98
    float m_speed;              // +0x22A9C
    int   m_direction;          // +0x22AA0
    int   m_timer;              // +0x22AA4
};

float __stdcall TwnDist(float x1, float y1, float x2, float y2);

#endif

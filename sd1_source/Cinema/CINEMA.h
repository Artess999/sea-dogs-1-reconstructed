#ifndef _CINEMA_H_
#define _CINEMA_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"

struct CINE_VEC3
{
    float x;
    float y;
    float z;
};

struct CINE_DWORD3
{
    dword unk_00;        // +0x00
    dword unk_04;        // +0x04
    dword unk_08;        // +0x08
};

// Record header used by the cinema/effect timeline files.
struct CINEMA_RECORD
{
    dword type;          // +0x00
    int   time;          // +0x04
    dword size;          // +0x08

    // Stream traversal helpers: a record is followed by exactly `size`
    // payload bytes, so variable-size records are stepped by typed accessors.
    byte * Bytes() const { return (byte *)this; }
    byte * Payload() const { return (byte *)(this + 1); }
    CINEMA_RECORD * AfterHeader() const { return (CINEMA_RECORD *)(this + 1); }
    CINEMA_RECORD * Next() const { return (CINEMA_RECORD *)(Payload() + size); }
    CINEMA_RECORD * AfterPayload(dword payloadSize) const { return (CINEMA_RECORD *)(Payload() + payloadSize); }
    CINEMA_RECORD * Advance(dword bytes) const { return (CINEMA_RECORD *)(Bytes() + bytes); }
};

// 88-byte record payload for type 0 (path plus six placement floats).
struct CINEMA_MODEL_RECORD
{
    char  path[0x40];    // +0x00 .. +0x3F
    float x;             // +0x40
    float y;             // +0x44
    float z;             // +0x48
    float rotX;          // +0x4C
    float rotY;          // +0x50
    float rotZ;          // +0x54
};

// Timeline file header (16 bytes).
struct CINEMA_HEADER
{
    dword unk_00;        // +0x00: 0x10 for the track format, otherwise seek offset
    int   recordCount;   // +0x04
    dword dataEnd;       // +0x08
    int   trackCount;    // +0x0C: number of frames/tracks
};

// Small typed payloads stored after CINEMA_RECORD in the timeline stream.
struct CINEMA_INT_PAYLOAD
{
    int value;           // +0x00
};

struct CINEMA_FLOAT_PAYLOAD
{
    float value;         // +0x00
};

struct CINEMA_ID_PAYLOAD
{
    dword id;            // +0x00
};

struct CINEMA_SPEED_PAYLOAD
{
    int   value;         // +0x00
    dword unk_04;        // +0x04
};

// 36-byte event payload used by types 10, 13 (size 36) and 14.
struct CINEMA_PAYLOAD_36
{
    float unk_00;        // +0x00
    float unk_04;        // +0x04
    float unk_08;        // +0x08
    float unk_0C;        // +0x0C
    float unk_10;        // +0x10
    float unk_14;        // +0x14
    float unk_18;        // +0x18
    float unk_1C;        // +0x1C
    dword unk_20;        // +0x20
};

union CINEMA_FLOAT_DWORD
{
    float f;
    dword d;
};

// Type 6 payload: flag placement, optional link target and its name.
struct CINEMA_EVENT6_PAYLOAD
{
    CINE_VEC3 position;         // +0x00 .. +0x0B
    dword     unk_0C;           // +0x0C
    CINEMA_FLOAT_DWORD unk_10;  // +0x10
    int       unk_14;           // +0x14
    char      name[0x20];       // +0x18
};

// Type 20 payload: six floats.
struct CINEMA_EVENT20_PAYLOAD
{
    float unk_00;        // +0x00
    float unk_04;        // +0x04
    float unk_08;        // +0x08
    float unk_0C;        // +0x0C
    float unk_10;        // +0x10
    float unk_14;        // +0x14
};

// Type 27 payload: two strings, six floats and a model selector.
struct CINEMA_EVENT27_PAYLOAD
{
    char  unk_00[4];     // +0x00 .. +0x03
    char  unk_04[0x30];  // +0x04 .. +0x33
    float unk_34;        // +0x34
    float unk_38;        // +0x38
    float unk_3C;        // +0x3C
    float unk_40;        // +0x40
    float unk_44;        // +0x44
    float unk_48;        // +0x48
    dword unk_4C;        // +0x4C
};

// Timeline event record with the id payload produced for types 10/13.
struct CINEMA_EVENT_RECORD
{
    CINEMA_RECORD record;   // +0x00 .. +0x0B
    dword         eventId;  // +0x0C
};

// The engine service object returned by CINEMA_API::v59.
class CINEMA_SERVICE
{
public:
    virtual ~CINEMA_SERVICE();                          // +0x00
    virtual dword v01(void * data, dword a, dword b);   // +0x04
    virtual void v02();                                 // +0x08
    virtual void v03();                                 // +0x0C
    virtual void v04(void * data, dword a);             // +0x10
    virtual void v05(CINE_VEC3 a, CINE_VEC3 b);         // +0x14
    virtual void v06();                                 // +0x18
    virtual void v07();                                 // +0x1C
    virtual void v08(dword a);                          // +0x20
    virtual void v09();                                 // +0x24
    virtual void v10();                                 // +0x28
    virtual void v11();                                 // +0x2C
    virtual void v12();                                 // +0x30
    virtual void v13();                                 // +0x34
    virtual void v14();                                 // +0x38
    virtual void v15(float value);                      // +0x3C
    virtual void v16();                                 // +0x40
    virtual void v17();                                 // +0x44
    virtual void v18();                                 // +0x48
    virtual double v19(dword handle, float * a, float * b); // +0x4C
    virtual void v20();                                 // +0x50
    virtual void * v21(void * a, void * b, dword c, dword d); // +0x54
    virtual void v22();                                 // +0x58
    virtual float v23(dword handle, float value);       // +0x5C
    virtual void v24();                                 // +0x60
    virtual void v25();                                 // +0x64
    virtual void v26();                                 // +0x68
    virtual void v27(dword a, dword b);                 // +0x6C
    virtual dword v28(dword a, dword * out);            // +0x70
    virtual void * v29();                               // +0x74
    virtual void v30();                                 // +0x78
};

// Result of the cinema event dispatcher (v46).
class CINEMA_EVENT_OBJ
{
public:
    virtual void a00(dword handle);                     // +0x00
    virtual void a01();                                 // +0x04
    virtual void a02();                                 // +0x08
    virtual void a03();                                 // +0x0C
    virtual void a04();                                 // +0x10
    virtual void a05();                                 // +0x14
    virtual void a06();                                 // +0x18
    virtual void a07(void * data);                      // +0x1C

    byte pd04[0xE4];                                    // +0x04 .. +0xE7
    dword m_E8;                                         // +0xE8
    int   m_EC;                                         // +0xEC
};

// The engine interface object. Only the slots this module calls are typed;
// the rest preserve the reference vtable offsets.
class CINEMA_API
{
public:
    virtual void v00();                                 // +0x000
    virtual void v01();                                 // +0x004
    virtual void v02();                                 // +0x008
    virtual void v03();                                 // +0x00C
    virtual void v04();                                 // +0x010
    virtual void v05();                                 // +0x014
    virtual dword v06(dword flag, char * name);         // +0x018
    virtual void v07();                                 // +0x01C
    virtual void v08();                                 // +0x020
    virtual void v09();                                 // +0x024
    virtual void v10();                                 // +0x028
    virtual void v11();                                 // +0x02C
    virtual void v12();                                 // +0x030
    virtual void v13();                                 // +0x034
    virtual void v14();                                 // +0x038
    virtual void v15();                                 // +0x03C
    virtual void v16();                                 // +0x040
    virtual void v17();                                 // +0x044
    virtual void v18();                                 // +0x048
    virtual void v19();                                 // +0x04C
    virtual void v20();                                 // +0x050
    virtual void v21();                                 // +0x054
    virtual void v22();                                 // +0x058
    virtual void v23();                                 // +0x05C
    virtual void v24();                                 // +0x060
    virtual void v25();                                 // +0x064
    virtual void v26();                                 // +0x068
    virtual void v27();                                 // +0x06C
    virtual void v28();                                 // +0x070
    virtual void v29(long * size);                      // +0x074
    virtual void v30();                                 // +0x078
    virtual void v31();                                 // +0x07C
    virtual void v32();                                 // +0x080
    virtual void v33();                                 // +0x084
    virtual void v34();                                 // +0x088
    virtual dword v35(char * name, dword a, dword b);   // +0x08C
    virtual void v36();                                 // +0x090
    virtual dword v37(dword id);                        // +0x094
    virtual void v38();                                 // +0x098
    virtual void v39();                                 // +0x09C
    virtual void * v40(dword id);                       // +0x0A0
    virtual void v41();                                 // +0x0A4
    virtual dword v42(char * name, char * extra);       // +0x0A8
    virtual void v43();                                 // +0x0AC
    virtual void v44();                                 // +0x0B0
    virtual void v45(dword cmd, dword a, dword b, void * data, ...); // +0x0B4
    virtual CINEMA_EVENT_OBJ * v46(dword cmd, dword target, dword id,
                                   char * fmt, ...);    // +0x0B8
    virtual void v47();                                 // +0x0BC
    virtual void v48();                                 // +0x0C0
    virtual void v49();                                 // +0x0C4
    virtual dword v50();                                // +0x0C8
    virtual dword v51(dword a);                         // +0x0CC
    virtual void v52(dword id);                         // +0x0D0
    virtual void v53(dword target, dword a, dword b, dword c); // +0x0D4
    virtual void v54(dword source, dword kind);         // +0x0D8
    virtual void v55();                                 // +0x0DC
    virtual void v56();                                 // +0x0E0
    virtual void v57();                                 // +0x0E4
    virtual void v58();                                 // +0x0E8
    virtual CINEMA_SERVICE * v59(dword source, dword kind); // +0x0EC
    virtual CINEMA_API * v60(dword a);                  // +0x0F0
    virtual void v61();                                 // +0x0F4
    virtual void v62();                                 // +0x0F8
    virtual void v63();                                 // +0x0FC
    virtual void v64();                                 // +0x100
    virtual void v65();                                 // +0x104
    virtual void v66();                                 // +0x108
    virtual dword v67();                                // +0x10C
    virtual dword v68(void * desc);                     // +0x110
    virtual void v69(dword a);                          // +0x114
    virtual void v70();                                 // +0x118
    virtual void v71(dword view, void * desc);          // +0x11C
    virtual void v72();                                 // +0x120
    virtual void v73();                                 // +0x124
    virtual void v74();                                 // +0x128
    virtual void v75();                                 // +0x12C
    virtual void v76();                                 // +0x130
    virtual void v77();                                 // +0x134
    virtual void v78();                                 // +0x138
    virtual void v79();                                 // +0x13C
    virtual void v80();                                 // +0x140
    virtual void v81(dword a, dword b);                 // +0x144
};

// Engine model/entity object returned by CINEMA_API::v40.
class CINEMA_MODEL_OBJ : public Entity
{
public:
    dword pad_04[2];        // +0x04 .. +0x0B
    dword m_flags;          // +0x0C
    dword m_handle;         // +0x10
    byte  pad_14[4];        // +0x14 .. +0x17
    dword m_18;             // +0x18
    byte  pad_1C[0x68];     // +0x1C .. +0x83
    float m_matrix[16];     // +0x84 .. +0xC3
    byte  pad_C4[0x20];     // +0xC4 .. +0xE3
    float m_E4;             // +0xE4
    byte  pad_E8[0x28];     // +0xE8 .. +0x10F
    CINE_VEC3 m_110;        // +0x110 .. +0x11B
    CINE_VEC3 m_11C;        // +0x11C .. +0x127
    CINE_DWORD3 m_128;      // +0x128 .. +0x133
    float m_134;            // +0x134
    byte  pad_138[8];       // +0x138 .. +0x13F
    float x;                // +0x140
    float y;                // +0x144
    float z;                // +0x148
    float m_14C;            // +0x14C
    float m_150;            // +0x150
    float m_154;            // +0x154
};

// Coordinator object reached through v40 (its slot 0x30 is used).
class CINEMA_COORD_OBJ : public Entity
{
public:
    virtual void s09();             // +0x24
    virtual void s10();             // +0x28
    virtual void s11();             // +0x2C
    virtual void s12(dword a, dword b); // +0x30
};

struct CINEMA_RECT
{
    long left;              // +0x00
    long top;               // +0x04
    long right;             // +0x08
    long bottom;            // +0x0C
};

struct CINEMA_VIEW
{
    dword mode;             // +0x00
    dword pad04;            // +0x04
    dword handle;           // +0x08
    dword flag;             // +0x0C
    dword pad10;            // +0x10
    float angle;            // +0x14
    dword pad18[6];         // +0x18 .. +0x2F
    CINEMA_RECT rect;       // +0x30 .. +0x3F
    dword pad40[9];         // +0x40 .. +0x63
};

struct CINEMA_TRACK_FRAME
{
    CINEMA_TRACK_FRAME() {}
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float rotX;             // +0x0C
    float rotY;             // +0x10
    float rotZ;             // +0x14
    float unk_18;           // +0x18
};

class CINEMA;
class CINEMA_FRAME;

class CINEMA_FRAME : public Entity
{
public:
    virtual ~CINEMA_FRAME();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);

    void OpenFile(const char * filename);
    void ParseRecords(void * data, int count);
    dword CreateEvent(CINEMA_RECORD rec, void * data);
    dword Advance(float * time);
    dword ApplyEvent(CINEMA_RECORD rec, void * data);
    void LoadModel(void * data);
    void UpdateModel();
    int GetRatio(float * out);
    void Cleanup();
    float Lerp(float t, float a, float b);
    float LerpAngle(float t, float a, float b);

    byte  pad_04[0x80];     // +0x04 .. +0x83
    CINEMA_API * m_api;     // +0x84
    CINEMA_SERVICE * m_service2; // +0x88
    CINEMA_SERVICE * m_service3; // +0x8C
    dword m_modelId;        // +0x90
    long  m_view;           // +0x94
    int   m_trackCount;     // +0x98
    CINEMA_TRACK_FRAME * m_tracks; // +0x9C
    CINEMA_RECORD * m_records; // +0xA0
    int   m_time;           // +0xA4
    int   m_state;          // +0xA8
    int   m_done;           // +0xAC
    int   m_flagB0;         // +0xB0
    dword m_modelTexA;      // +0xB4
    long  m_modelIdA;       // +0xB8
    dword m_modelTexB;      // +0xBC
    int   m_startTime;      // +0xC0
    int   m_nextTime;       // +0xC4
    CINEMA_RECORD * m_cursor; // +0xC8
    int   m_recordCount;    // +0xCC
    int   m_recordIndex;    // +0xD0
    long  m_unkD4;          // +0xD4
    CINEMA_RECT m_rect;     // +0xD8 .. +0xE7
    float m_E8;             // +0xE8
    float m_offsetY;        // +0xEC
    float m_F0;             // +0xF0
    int   m_flicker;        // +0xF4
    int   m_keepFlag;       // +0xF8
};

class CINEMA : public Entity
{
public:
    virtual ~CINEMA();
    virtual dword Init(void * api);
    virtual dword Execute(dword delta) { (void)delta; return 1; }
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword a, dword b, dword c);
    virtual dword ProcessMessage(MESSAGE * message);

    void Load(const char * name);
    void StartEffect(int state);
    dword Seek(int time);
    dword Next(int time);
    void Dispatch(dword a2, const void * a3);
    void CreateFrameA(const char * filename);
    void CreateFrameB(const char * filename);
    void CreateFrameC(const char * filename);

    dword m_04;             // +0x004
    byte  pad_08[0x7C];     // +0x008 .. +0x083
    CINEMA_API * m_api;     // +0x084
    CINEMA_API * m_viewObj; // +0x088
    CINEMA_SERVICE * m_service2; // +0x08C
    CINEMA_SERVICE * m_service3; // +0x090
    CINEMA_FRAME * m_frames[32]; // +0x094 .. +0x113
    int   m_frameCount;     // +0x114
    CINEMA_RECORD * m_data; // +0x118
    CINEMA_RECORD * m_cursor; // +0x11C
    int   m_120;            // +0x120
    int   m_124;            // +0x124
    int   m_128;            // +0x128
    int   m_recordCount;    // +0x12C
    int   m_recordIndex;    // +0x130
    long  m_firstId;        // +0x134
    long  m_ids[32];        // +0x138 .. +0x1B7
    int   m_1B8;            // +0x1B8
    int   m_currentFrame;   // +0x1BC
    int   m_1C0;            // +0x1C0
    int   m_state;          // +0x1C4
    int   m_1C8;            // +0x1C8
    int   m_1CC;            // +0x1CC
    int   m_1D0;            // +0x1D0
    int   m_1D4;            // +0x1D4
};

#endif

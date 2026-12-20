#ifndef _CINEMA_H_
#define _CINEMA_H_

#include <windows.h>
#include "d_types.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

struct CINE_DWORD3
{
    dword unk_00;  // +0x00
    dword unk_04;  // +0x04
    dword unk_08;  // +0x08
};

// Record header used by the cinema/effect timeline files.
struct CINEMA_RECORD
{
    dword type;  // +0x00
    int time;    // +0x04
    dword size;  // +0x08

    // Stream traversal helpers: a record is followed by exactly `size`
    // payload bytes, so variable-size records are stepped by typed accessors.
    byte *Bytes() const
    {
        return (byte *)this;
    }

    byte *Payload() const
    {
        return (byte *)(this + 1);
    }

    CINEMA_RECORD *AfterHeader() const
    {
        return (CINEMA_RECORD *)(this + 1);
    }

    CINEMA_RECORD *Next() const
    {
        return (CINEMA_RECORD *)(Payload() + size);
    }

    CINEMA_RECORD *AfterPayload(dword payloadSize) const
    {
        return (CINEMA_RECORD *)(Payload() + payloadSize);
    }

    CINEMA_RECORD *Advance(dword bytes) const
    {
        return (CINEMA_RECORD *)(Bytes() + bytes);
    }
};

// 88-byte record payload for type 0 (path plus six placement floats).
struct CINEMA_MODEL_RECORD
{
    char path[0x40];  // +0x00 .. +0x3F
    float x;          // +0x40
    float y;          // +0x44
    float z;          // +0x48
    float rotX;       // +0x4C
    float rotY;       // +0x50
    float rotZ;       // +0x54
};

// Timeline file header (16 bytes).
struct CINEMA_HEADER
{
    dword unk_00;     // +0x00: 0x10 for the track format, otherwise seek offset
    int recordCount;  // +0x04
    dword dataEnd;    // +0x08
    int trackCount;   // +0x0C: number of frames/tracks
};

// Small typed payloads stored after CINEMA_RECORD in the timeline stream.
struct CINEMA_INT_PAYLOAD
{
    int value;  // +0x00
};

struct CINEMA_FLOAT_PAYLOAD
{
    float value;  // +0x00
};

struct CINEMA_ID_PAYLOAD
{
    dword id;  // +0x00
};

struct CINEMA_SPEED_PAYLOAD
{
    int value;     // +0x00
    dword unk_04;  // +0x04
};

// 36-byte event payload used by types 10, 13 (size 36) and 14.
struct CINEMA_PAYLOAD_36
{
    float unk_00;  // +0x00
    float unk_04;  // +0x04
    float unk_08;  // +0x08
    float unk_0C;  // +0x0C
    float unk_10;  // +0x10
    float unk_14;  // +0x14
    float unk_18;  // +0x18
    float unk_1C;  // +0x1C
    dword unk_20;  // +0x20
};

union CINEMA_FLOAT_DWORD
{
    float floatValue;
    dword dwordValue;
};

// Type 6 payload: flag placement, optional link target and its name.
struct CINEMA_EVENT6_PAYLOAD
{
    VEC3 position;              // +0x00 .. +0x0B
    dword unk_0C;               // +0x0C
    CINEMA_FLOAT_DWORD unk_10;  // +0x10
    int linkTargetId;           // +0x14
    char name[0x20];            // +0x18
};

// Type 20 payload: six floats.
struct CINEMA_EVENT20_PAYLOAD
{
    float unk_00;  // +0x00
    float unk_04;  // +0x04
    float unk_08;  // +0x08
    float unk_0C;  // +0x0C
    float unk_10;  // +0x10
    float unk_14;  // +0x14
};

// Type 27 payload: two strings, six floats and a model selector.
struct CINEMA_EVENT27_PAYLOAD
{
    char unk_00[4];     // +0x00 .. +0x03
    char unk_04[0x30];  // +0x04 .. +0x33
    float unk_34;       // +0x34
    float unk_38;       // +0x38
    float unk_3C;       // +0x3C
    float unk_40;       // +0x40
    float unk_44;       // +0x44
    float unk_48;       // +0x48
    dword unk_4C;       // +0x4C
};

// Timeline event record with the id payload produced for types 10/13.
struct CINEMA_EVENT_RECORD
{
    CINEMA_RECORD record;  // +0x00 .. +0x0B
    dword eventId;         // +0x0C
};

// The engine service object returned by VAPI::v59.
class CINEMA_SERVICE
{
public:
    virtual ~CINEMA_SERVICE();                              // +0x00
    virtual dword v01(void *data, dword reserved, dword flags);  // +0x04
    virtual void v02();                                     // +0x08
    virtual void v03();                                     // +0x0C
    virtual void v04(void *data, dword flags);              // +0x10
    virtual void v05(VEC3 vectorA, VEC3 vectorB);           // +0x14
    virtual void v06();                                     // +0x18
    virtual void v07();                                     // +0x1C
    virtual void v08(dword eventId);                        // +0x20
    virtual void v09();                                     // +0x24
    virtual void v10();                                     // +0x28
    virtual void v11();                                     // +0x2C
    virtual void v12();                                     // +0x30
    virtual void v13();                                     // +0x34
    virtual void v14();                                     // +0x38
    virtual void v15(float value);                          // +0x3C
    virtual void v16();                                     // +0x40
    virtual void v17();                                     // +0x44
    virtual void v18();                                     // +0x48
    virtual double v19(dword handle, float *boundsA, float *boundsB);  // +0x4C
    virtual void v20();                                     // +0x50
    virtual void *v21(void *points, void *other, dword handle, dword groupIndex);  // +0x54
    virtual void v22();                                     // +0x58
    virtual float v23(dword handle, float value);           // +0x5C
    virtual void v24();                                     // +0x60
    virtual void v25();                                     // +0x64
    virtual void v26();                                     // +0x68
    virtual void v27(dword state, dword value);             // +0x6C
    virtual dword v28(dword state, dword *outValue);        // +0x70
    virtual void *v29();                                    // +0x74
    virtual void v30();                                     // +0x78
};

// Result of the cinema event dispatcher (v46).
class CINEMA_EVENT_OBJ
{
public:
    virtual void SetTextureHandle(dword handle);  // +0x00
    virtual void unkSlot04();                     // +0x04
    virtual void unkSlot08();                     // +0x08
    virtual void unkSlot0C();                     // +0x0C
    virtual void unkSlot10();                     // +0x10
    virtual void unkSlot14();                     // +0x14
    virtual void unkSlot18();                     // +0x18
    virtual void SetMatrix(void *matrix);         // +0x1C

    byte unk_04[0xE4];  // +0x04 .. +0xE7
    dword m_minute;     // +0xE8
    int m_hour;         // +0xEC
};

// Engine model/entity object returned by VAPI::v40.
class CINEMA_MODEL_OBJ : public Entity
{
public:
    dword pad_04[2];     // +0x04 .. +0x0B
    dword m_flags;       // +0x0C
    dword m_handle;      // +0x10
    byte pad_14[4];      // +0x14 .. +0x17
    dword unk_18;        // +0x18
    byte pad_1C[0x68];   // +0x1C .. +0x83
    float m_matrix[16];  // +0x84 .. +0xC3
    byte pad_C4[0x20];   // +0xC4 .. +0xE3
    float unk_E4;        // +0xE4
    byte pad_E8[0x28];   // +0xE8 .. +0x10F
    VEC3 m_boundsA;      // +0x110 .. +0x11B
    VEC3 m_boundsB;      // +0x11C .. +0x127
    CINE_DWORD3 unk_128;  // +0x128 .. +0x133
    float m_radius;       // +0x134
    byte pad_138[8];     // +0x138 .. +0x13F
    float x;             // +0x140
    float y;             // +0x144
    float z;             // +0x148
    float m_rotX;        // +0x14C
    float m_rotY;        // +0x150
    float m_rotZ;        // +0x154
};

// Coordinator object reached through v40 (its slot 0x30 is used).
class CINEMA_COORD_OBJ : public Entity
{
public:
    virtual void unkSlot24();                         // +0x24
    virtual void unkSlot28();                         // +0x28
    virtual void unkSlot2C();                         // +0x2C
    virtual void SetFloat(dword index, dword value);  // +0x30
};

struct CINEMA_RECT
{
    long left;    // +0x00
    long top;     // +0x04
    long right;   // +0x08
    long bottom;  // +0x0C
};

struct CINEMA_VIEW
{
    dword mode;        // +0x00
    dword pad04;       // +0x04
    dword handle;      // +0x08
    dword flag;        // +0x0C
    float fov;         // +0x10 camera field of view in radians
    dword pad14;       // +0x14
    dword pad18[6];    // +0x18 .. +0x2F
    CINEMA_RECT rect;  // +0x30 .. +0x3F
    dword pad40[9];    // +0x40 .. +0x63
};

struct CINEMA_TRACK_FRAME
{
    CINEMA_TRACK_FRAME()
    {
    }

    float x;       // +0x00
    float y;       // +0x04
    float z;       // +0x08
    float rotX;    // +0x0C
    float rotY;    // +0x10
    float rotZ;    // +0x14
    float unk_18;  // +0x18
};

class CINEMA;
class CINEMA_FRAME;

class CINEMA_FRAME : public Entity
{
public:
    virtual ~CINEMA_FRAME();
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);

    void OpenFile(const char *filename);
    void ParseRecords(void *data, int count);
    dword CreateEvent(CINEMA_RECORD record, void *payload);
    dword Advance(float *time);
    dword ApplyEvent(CINEMA_RECORD record, void *payload);
    void LoadModel(void *payload);
    void UpdateModel();
    int GetRatio(float *out);
    void Cleanup();
    float Lerp(float blend, float start, float end);
    float LerpAngle(float blend, float startAngle, float endAngle);

    byte pad_04[0x80];             // +0x04 .. +0x83
    VAPI *m_api;                   // +0x84
    CINEMA_SERVICE *m_service2;    // +0x88
    CINEMA_SERVICE *m_service3;    // +0x8C
    dword m_modelId;               // +0x90
    long m_view;                   // +0x94
    int m_trackCount;              // +0x98
    CINEMA_TRACK_FRAME *m_tracks;  // +0x9C
    CINEMA_RECORD *m_records;      // +0xA0
    int m_time;                    // +0xA4
    int m_state;                   // +0xA8
    int m_done;                    // +0xAC
    int unk_B0;                    // +0xB0
    dword m_modelTexA;             // +0xB4
    long m_modelIdA;               // +0xB8
    dword m_modelTexB;             // +0xBC
    int m_startTime;               // +0xC0
    int m_nextTime;                // +0xC4
    CINEMA_RECORD *m_cursor;       // +0xC8
    int m_recordCount;             // +0xCC
    int m_recordIndex;             // +0xD0
    long unk_D4;                   // +0xD4
    CINEMA_RECT m_rect;            // +0xD8 .. +0xE7
    float m_fovDegrees;            // +0xE8
    float m_offsetY;               // +0xEC
    float m_timeOfDay;             // +0xF0
    int m_flicker;                 // +0xF4
    int m_keepFlag;                // +0xF8
};

class CINEMA : public Entity
{
public:
    virtual ~CINEMA();
    virtual dword Init(void *api);

    virtual dword f2(dword delta)
    {
        return 1;
    }

    virtual dword Execute(dword delta);
    virtual dword Realize(dword wParam, dword lParam);
    virtual dword ProcessMessage(dword message, dword wParam, dword lParam);
    virtual dword ProcessMessage(LPBYTE pData);

    void Load(const char *name);
    void StartEffect(int state);
    dword Seek(int time);
    dword Next(int time);
    void Dispatch(dword eventType, const void *data);
    void CreateFrameA(const char *filename);
    void CreateFrameB(const char *filename);
    void CreateFrameC(const char *filename);

    dword unk_04;                // +0x004
    byte pad_08[0x7C];           // +0x008 .. +0x083
    VAPI *m_api;                 // +0x084
    VAPI *m_viewObj;             // +0x088
    CINEMA_SERVICE *m_service2;  // +0x08C
    CINEMA_SERVICE *m_service3;  // +0x090
    CINEMA_FRAME *m_frames[32];  // +0x094 .. +0x113
    int m_frameCount;            // +0x114
    CINEMA_RECORD *m_data;       // +0x118
    CINEMA_RECORD *m_cursor;     // +0x11C
    int m_elapsedTime;           // +0x120
    int unk_124;                 // +0x124
    int m_nextRecordTime;        // +0x128
    int m_recordCount;           // +0x12C
    int m_recordIndex;           // +0x130
    long m_firstId;              // +0x134
    long m_ids[32];              // +0x138 .. +0x1B7
    int unk_1B8;                 // +0x1B8
    int m_currentFrame;          // +0x1BC
    int unk_1C0;                 // +0x1C0
    int m_state;                 // +0x1C4
    int unk_1C8;                 // +0x1C8
    int m_seekTime;              // +0x1CC
    int m_keepResources;         // +0x1D0
    int m_effectState;           // +0x1D4
};

#endif

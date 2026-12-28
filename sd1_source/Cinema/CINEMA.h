#ifndef _CINEMA_H_
#define _CINEMA_H_

#include <windows.h>
#include "d_types.h"
#include "camera.h"
#include "cvector.h"
#include "game_vector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "engine_views.h"
#include "game_views.h"
#include "player_types.h"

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
    GAME_VECTOR pos;  // +0x40 .. +0x4B
    GAME_VECTOR rot;  // +0x4C .. +0x57
};

// Timeline file header (16 bytes).
struct CINEMA_HEADER
{
    dword m_dataOffset;  // +0x00: 0x10 for the track format, otherwise seek offset
    int recordCount;     // +0x04
    dword dataEnd;       // +0x08
    int trackCount;      // +0x0C: number of frames/tracks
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
    int value;           // +0x00
    dword m_applyAlpha;  // +0x04
};

// 36-byte event payload used by types 10, 13 (size 36) and 14: the FirePlace2
// placement/fade fields overlap the type 13/14 sound filename and the
// flags/loop dword at the same offsets.
struct CINEMA_PAYLOAD_36
{
    union
    {
        struct
        {
            float m_posX;        // +0x00
            float m_posY;        // +0x04
            float m_posZ;        // +0x08
            float m_dirY;        // +0x0C
            float m_radius;      // +0x10
            float m_height;      // +0x14
            float m_remainingX;  // +0x18
            float m_remainingZ;  // +0x1C
            dword m_fadeFrames;  // +0x20
        };

        struct
        {
            char m_fileName[0x20];  // +0x00 .. +0x1F

            union
            {
                dword m_soundFlags;  // +0x20 PlaySoundByName flags (type 13)
                dword m_musicLoop;   // +0x20 PlayMusic loop flag (type 14)
            };
        };
    };
};

union CINEMA_FLOAT_DWORD
{
    float floatValue;
    dword dwordValue;
};

// Type 6 payload: flag placement, optional link target and its name.
struct CINEMA_EVENT6_PAYLOAD
{
    CVECTOR position;                  // +0x00 .. +0x0B
    dword unk_0C;                      // +0x0C
    CINEMA_FLOAT_DWORD m_angleOffset;  // +0x10
    int linkTargetId;                  // +0x14
    char name[0x20];                   // +0x18
};

// Type 20 payload: six floats.
struct CINEMA_EVENT20_PAYLOAD
{
    float m_offsetX;    // +0x00
    float m_offsetY;    // +0x04
    float m_offsetZ;    // +0x08
    float m_elevation;  // +0x0C
    float m_angle;      // +0x10
    float unk_14;       // +0x14
};

// Type 27 payload: two strings, six floats and a model selector.
struct CINEMA_EVENT27_PAYLOAD
{
    char m_tag[4];             // +0x00 .. +0x03
    char m_textureName[0x30];  // +0x04 .. +0x33
    float m_exponent;          // +0x34
    float m_scale;             // +0x38
    float m_red;               // +0x3C
    float m_green;             // +0x40
    float m_blue;              // +0x44
    float m_verticalOffset;    // +0x48
    dword m_modelSelector;     // +0x4C
};

// Timeline event record with the id payload produced for types 10/13.
struct CINEMA_EVENT_RECORD
{
    CINEMA_RECORD record;  // +0x00 .. +0x0B
    dword eventId;         // +0x0C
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
    float m_frameIndex;  // +0x18
};

class CINEMA;
class CINEMA_FRAME;

class CINEMA_FRAME : public Entity
{
public:
    virtual ~CINEMA_FRAME();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);

    void OpenFile(const char *filename);
    void ParseRecords(CINEMA_RECORD *data, int count);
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
    SERVICE *m_renderService;      // +0x88
    SOUND_API *m_soundService;     // +0x8C
    long m_modelId;                // +0x90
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
    RECT m_rect;                   // +0xD8 .. +0xE7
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
    virtual BOOL Init(void *api);

    virtual dword f2(dword delta)
    {
        return 1;
    }

    virtual long Execute(dword delta);
    virtual long Realize(dword wParam, long lParam);
    virtual long ProcessMessage(dword message, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    void Load(const char *name);
    void StartEffect(int state);
    dword Seek(int time);
    dword Next(int time);
    void Dispatch(dword eventType, const void *data);
    void CreateFrameA(const char *filename);
    void CreateFrameB(const char *filename);
    void CreateFrameC(const char *filename);

    dword m_id;                  // +0x004
    byte pad_08[0x7C];           // +0x008 .. +0x083
    VAPI *m_api;                 // +0x084
    VAPI *m_viewObj;             // +0x088
    SERVICE *m_renderService;    // +0x08C
    SOUND_API *m_soundService;   // +0x090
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

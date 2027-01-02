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
#include "player_types.h"

#define CINEMA_FRAME_COUNT 32

#define CINEMA_MODEL_RECORD_PATH_CAPACITY 64
#define CINEMA_AUDIO_RECORD_FILE_CAPACITY 32
#define CINEMA_CREATE_FLAG_PAYLOAD_NAME_CAPACITY 32
#define CINEMA_FIRE_TAG_BYTES 4
#define CINEMA_FIRE_TEXTURE_NAME_CAPACITY 48
#define CINEMA_MESSAGE_PATH_CAPACITY 128
#define CINEMA_PATH_CAPACITY 256
#define CINEMA_SCREEN_SIZE_COMPONENT_COUNT 2

enum CINEMA_VIEW_MODE
{
    CINEMA_VIEW_MODE_SWITCH_VIEW = 0,
    CINEMA_VIEW_MODE_STATE_ONLY = 1
};

enum CINEMA_VIEW_STATE
{
    CINEMA_VIEW_STATE_SWITCHED = 10,
    CINEMA_VIEW_STATE_STATE_ONLY = 11
};

enum CINEMA_EVENT_TYPE
{
    CINEMA_EVENT_LOAD_MODEL = 0,
    CINEMA_EVENT_SET_FOV = 1,
    CINEMA_EVENT_INIT_SKY = 2,
    CINEMA_EVENT_INIT_SEA = 3,
    CINEMA_EVENT_SHADER_SPEED = 4,
    CINEMA_EVENT_TIME_STEP = 5,
    CINEMA_EVENT_CREATE_FLAG = 6,
    CINEMA_EVENT_SET_TIME_OF_DAY = 7,
    CINEMA_EVENT_CREATE_FRAME_B = 8,
    CINEMA_EVENT_SET_VIEW_MODE = 9,
    CINEMA_EVENT_ACTIVATE_MODEL = 10,
    CINEMA_EVENT_CREATE_FIRE_A = 11,
    CINEMA_EVENT_CREATE_FIRE_B = 12,
    CINEMA_EVENT_PLAY_SOUND = 13,
    CINEMA_EVENT_PLAY_MUSIC = 14,
    CINEMA_EVENT_SET_FRAME_1 = 15,
    CINEMA_EVENT_SET_FRAME_0 = 16,
    CINEMA_EVENT_NEXT_FRAME = 17,
    CINEMA_EVENT_PREV_FRAME = 18,
    CINEMA_EVENT_CREATE_FRAME_C = 19,
    CINEMA_EVENT_CREATE_CLOUDS = 20,
    CINEMA_EVENT_ADVANCE_FRAME = 22,
    CINEMA_EVENT_CLEANUP_FRAMES = 23,
    CINEMA_EVENT_CREATE_EXPLOSION = 25,
    CINEMA_EVENT_SET_SUN_PARAMS = 26,
    CINEMA_EVENT_CREATE_FIRE_CUSTOM = 27,
    CINEMA_EVENT_SET_CAMERA_OFFSET_Y = 28,
    CINEMA_EVENT_SHADER_SPEED_SCALED = 29,
    CINEMA_EVENT_CREATE_BINOCULAR = 30,
    CINEMA_EVENT_SHADER_SPEED_UNSCALED = 31,
    CINEMA_EVENT_SET_TIME_FROM_PLAYER = 32,
    CINEMA_EVENT_SET_SUN_PRESET = 33,
    CINEMA_EVENT_SPAWN_BLOOD = 34,
    CINEMA_EVENT_FINISH = 35,
    CINEMA_EVENT_SET_GAMMA = 36,
    CINEMA_EVENT_ENABLE_FLICKER = 37,
    CINEMA_EVENT_DISABLE_FLICKER = 38,
    CINEMA_EVENT_KEEP_RESOURCES = 39
};

enum CINEMA_STATE
{
    CINEMA_STATE_IDLE = 0,
    CINEMA_STATE_READY = 1,
    CINEMA_STATE_STARTING = 2,
    CINEMA_STATE_PLAYING = 3
};

enum CINEMA_EFFECT_STATE
{
    CINEMA_EFFECT_NONE = 0,
    CINEMA_EFFECT_START = 1,
    CINEMA_EFFECT_ACTIVE = 2
};

enum CINEMA_FRAME_STATE
{
    CINEMA_FRAME_STATE_IDLE = 0,
    CINEMA_FRAME_STATE_START = 1,
    CINEMA_FRAME_STATE_ACTIVE = 2
};

struct CINEMA_RECORD
{
    dword type;
    int time;
    dword size;

    byte *Bytes()
    {
        return reinterpret_cast<byte *>(this);
    }

    byte *Payload()
    {
        return reinterpret_cast<byte *>(this + 1);
    }

    CINEMA_RECORD *AfterHeader()
    {
        return reinterpret_cast<CINEMA_RECORD *>(this + 1);
    }

    CINEMA_RECORD *Next()
    {
        return reinterpret_cast<CINEMA_RECORD *>(Payload() + size);
    }

    CINEMA_RECORD *AfterPayload(dword payloadSize)
    {
        return reinterpret_cast<CINEMA_RECORD *>(Payload() + payloadSize);
    }

    CINEMA_RECORD *Advance(dword bytes)
    {
        return reinterpret_cast<CINEMA_RECORD *>(Bytes() + bytes);
    }
};

struct CINEMA_MODEL_RECORD
{
    char path[CINEMA_MODEL_RECORD_PATH_CAPACITY];
    GAME_VECTOR pos;
    GAME_VECTOR rot;
};

struct CINEMA_HEADER
{
    dword m_dataOffset;
    int eventCount;
    dword dataEnd;
    int trackCount;
};

struct CINEMA_INT_PAYLOAD
{
    int value;
};

struct CINEMA_FLOAT_PAYLOAD
{
    float value;
};

struct CINEMA_ID_PAYLOAD
{
    dword id;
};

struct CINEMA_SPEED_PAYLOAD
{
    int value;
    dword m_applyAlpha;
};

struct CINEMA_SPAWN_EFFECT_PAYLOAD
{
    float m_posX;
    float m_posY;
    float m_posZ;
    float m_dirY;
    float m_radius;
    float m_height;
    float m_remainingX;
    float m_remainingZ;
    dword m_fadeFrames;
};

struct CINEMA_AUDIO_PAYLOAD
{
    char m_fileName[CINEMA_AUDIO_RECORD_FILE_CAPACITY];

    union
    {
        dword m_soundFlags;
        dword m_musicLoop;
    };
};

union CINEMA_FLOAT_DWORD
{
    float floatValue;
    dword dwordValue;
};

struct CINEMA_CREATE_FLAG_PAYLOAD
{
    CVECTOR position;
    dword unk_0C;
    CINEMA_FLOAT_DWORD m_angleOffset;
    int linkTargetId;
    char name[CINEMA_CREATE_FLAG_PAYLOAD_NAME_CAPACITY];
};

struct CINEMA_CREATE_CLOUDS_PAYLOAD
{
    float m_offsetX;
    float m_offsetY;
    float m_offsetZ;
    float m_elevation;
    float m_angle;
    float unk_14;
};

struct CINEMA_CREATE_FIRE_CUSTOM_PAYLOAD
{
    char m_tag[CINEMA_FIRE_TAG_BYTES];
    char m_textureName[CINEMA_FIRE_TEXTURE_NAME_CAPACITY];
    float m_exponent;
    float m_scale;
    float m_red;
    float m_green;
    float m_blue;
    float m_verticalOffset;
    dword m_modelSelector;
};

struct CINEMA_EVENT_RECORD
{
    CINEMA_RECORD record;
    dword eventId;
};

struct CINEMA_TRACK_FRAME
{
    CINEMA_TRACK_FRAME()
    {
    }

    float x;
    float y;
    float z;
    float rotX;
    float rotY;
    float rotZ;
    float m_frameIndex;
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
    void ParseRecords(CINEMA_RECORD *recordCursor, int eventCount, dword dataSize);
    dword CreateEvent(CINEMA_RECORD record, void *payload);
    dword Advance(float *time);
    dword ApplyEvent(CINEMA_RECORD record, void *payload);
    void LoadModel(void *payload);
    void UpdateModel();
    int GetRatio(float *out);
    void Cleanup();
    float Lerp(float blend, float start, float end);
    float LerpAngle(float blend, float startAngle, float endAngle);

    byte pad_04[0x80];
    VAPI *m_api;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
    long m_modelId;
    long m_view;
    int m_trackCount;
    CINEMA_TRACK_FRAME *m_tracks;
    CINEMA_RECORD *m_records;
    int m_time;
    int m_state;
    int m_done;
    int m_holdLastFrame;
    dword m_modelTexA;
    long m_modelIdA;
    dword m_modelTexB;
    int m_startTime;
    int m_nextTime;
    CINEMA_RECORD *m_cursor;
    int m_eventCount;
    int m_recordIndex;
    long unk_D4;
    RECT m_rect;
    float m_fovDegrees;
    float m_offsetY;
    float m_timeOfDay;
    int m_flicker;
    int m_keepFlag;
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
    virtual long Realize(dword DeltaTime, long viewportCode);
    virtual long ProcessMessage(dword message, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    void Load(const char *name);
    void StartEffect(int state);
    dword Seek(int time);
    dword Next(int time);
    void Dispatch(dword eventType, const void *eventData);
    void CreateFrameA(const char *filename);
    void CreateFrameB(const char *filename);
    void CreateFrameC(const char *filename);

    dword m_id;
    byte pad_08[0x7C];
    VAPI *m_api;
    VAPI *m_viewObj;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
    CINEMA_FRAME *m_frames[CINEMA_FRAME_COUNT];
    int m_frameCount;
    CINEMA_RECORD *m_data;
    CINEMA_RECORD *m_cursor;
    int m_elapsedTime;
    int unk_124;
    int m_nextRecordTime;
    int m_eventCount;
    int m_recordIndex;
    long m_firstId;
    long m_ids[CINEMA_FRAME_COUNT];
    int m_viewState;
    int m_currentFrame;
    int m_paused;
    int m_state;
    int unk_1C8;
    int m_seekTime;
    int m_keepResources;
    int m_effectState;
};

#endif

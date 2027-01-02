#ifndef _CAMERA_FOLLOW_H_
#define _CAMERA_FOLLOW_H_

#include "engine_config.h"
#include <math.h>
#include "d_types.h"
#include "g04_track.h"
#include "camera.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "engine_views.h"
#include "coordinator.h"
#include "log.h"
#include "face.h"
#include "ui_globals.h"

#define CAMERA_FOLLOW_TARGET_CAPACITY 16
#define CAMERA_FOLLOW_EVENT_DATA_CAPACITY 4
#define CAMERA_FOLLOW_MESSAGE_HEAD_WORD_COUNT 4
#define CAMERA_FOLLOW_TRIANGLE_VERTEX_COUNT 3
struct CAMERA_MESH_ENTRY
{
    dword entityId;
    dword packedInfo;
};

union CAMERA_FOLLOW_WORD
{
    dword dwordValue;
    float floatValue;
};

struct CAMERA_FOLLOW_MESSAGE
{
    MESSAGE_HEAD head;
    CAMERA_FOLLOW_WORD params[1];
};

extern const char g_funcMoveName[];
extern const char g_funcTraceName[];
class Camera : public GAME_ENTITY
{
public:
    Camera();

    virtual ~Camera()
    {
        if (m_api)
        {
            m_api->SetWatcher(0, m_id, 0);
        }
    }

    virtual BOOL Init(void *apiPtr);
    virtual long Execute(dword time);
    virtual long ProcessMessage(dword Msg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    CVECTOR Move(CVECTOR prev_pos, CVECTOR pos);
    float trace(long geoid, Vertex3DF **_vrt, Triangle3DF **_trg, CVECTOR *pos);

    ENGINE_CONFIG *m_gameInfo;
    float m_mouseSensitivity;
    long m_targetId;
    long m_lastTargetId;
    long m_lookTargetId;
    float m_viewDistance;
    dword m_targetIds[CAMERA_FOLLOW_TARGET_CAPACITY];
    byte m_controlsEnabled;
    byte m_lookMode;
    byte m_yawFollowTarget;
    byte pad_1B3;
    float m_distanceBias;
    CVECTOR m_savedLookPos;
    CVECTOR m_currentPos;
    long m_targetMarkerId;
    float m_heightOffset;
    float m_viewScale;
    byte m_moveForward;
    byte m_moveBackward;
    byte pad_1DE[2];
    dword m_controlFlags;
    byte m_snapToTarget;
    byte pad_1E5[3];
    float m_targetYawOffset;
    float m_pitchOffset;
    COORDINATOR *m_coordinator;
    VAPI *m_api;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
    KEY_TABLE *m_controls;
};

#endif

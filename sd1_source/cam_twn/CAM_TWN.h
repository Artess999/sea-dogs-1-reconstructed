#ifndef _CAM_TWN_H_
#define _CAM_TWN_H_

#include <math.h>
#include "d_types.h"
#include "cvector.h"
#include "cvector4.h"
#include "entity.h"
#include "game_entity.h"
#include "engine_views.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "log.h"
#include "ui_globals.h"

class CAM_TWN : public GAME_ENTITY
{
public:
    CAM_TWN()
    {
        m_api = 0;
        m_renderService = 0;
        m_soundService = 0;
        m_man = 0;
        m_entity = 0;
        m_active = 0;
    }

    virtual ~CAM_TWN()
    {
        m_active = 0;
        if (m_api)
        {
            m_api->SetWatcher(0, m_id, 0);
        }
    }

    virtual BOOL Init(void *_API);
    virtual long Execute(dword time);
    virtual long ProcessMessage(dword Msg, dword wParam, dword lParam);
    virtual long ProcessMessage(BYTE *pData);

    int CheckZombi();
    void xyztoaxay(float x, float y, float z, float x1, float y1, float z1, float *ax, float *ay);
    float chaek_free_pos(int id1, int id2);

    byte pad_158[0x1F4 - 0x158];
    VAPI *m_api;
    byte pad_1F8[0x2B8 - 0x1F8];
    dword unk_2B8;
    byte pad_2BC[0x2CC - 0x2BC];
    dword unk_2CC;
    dword unk_2D0;
    byte pad_2D4[0x2DC - 0x2D4];
    dword unk_2DC;
    byte pad_2E0[0x330 - 0x2E0];
    float m_mouseSensitivity;
    dword unk_334;
    dword unk_338;
    dword m_cursorX;
    dword m_cursorY;
    dword unk_344;
    dword unk_348;
    dword unk_34C;
    dword m_lastCursorX;
    dword m_lastCursorY;
    dword m_freeCursor;
    dword unk_35C;
    dword unk_360;
    dword m_contextId;
    float m_mouseDeltaY;
    float m_mouseDeltaX;
    float unk_370;
    dword unk_374;
    float unk_378;
    dword unk_37C;
    SERVICE *m_renderService;
    dword unk_384;
    dword m_cameraLocked;
    byte pad_38C[0x3A0 - 0x38C];
    float unk_3A0;
    float unk_3A4;
    float unk_3A8;
    dword unk_3AC;
    byte pad_3B0[0x3B8 - 0x3B0];
    GAME_ENTITY *m_man;
    GAME_ENTITY *m_entity;
    float m_cameraTargetX;
    float m_freePosHeight;
    float m_cameraTargetZ;
    byte pad_3CC[0x3D0 - 0x3CC];
    float m_manAngle;
    byte pad_3D4[0x3DC - 0x3D4];
    dword m_entityId;
    dword unk_3E0;
    byte m_active;
    byte pad_3E5[0x02];
    byte unk_3E7;
    float m_freePosAngle;
    float m_cameraHeight;
    dword unk_3F0;
    SOUND_API *m_soundService;
    dword unk_3F8;
    dword unk_3FC;
    dword m_positionInitialized;
    dword unk_404;
    dword m_cameraLockChanged;
    dword m_freePosActive;
    float m_savedFreeX;
    float m_savedFreeZ;
    float m_lookAtX;
    float m_lookAtY;
    float m_lookAtZ;
    dword m_fixedManId;
    byte pad_428[0x4F0 - 0x428];
    dword m_useFixedMan;
    byte pad_4F4[0x04];
    float m_yawOffset;
    dword unk_4FC;
    dword unk_500;
    dword unk_504;
    byte pad_508[0x08];
};

extern KEY_TABLE *g_controls;

#endif

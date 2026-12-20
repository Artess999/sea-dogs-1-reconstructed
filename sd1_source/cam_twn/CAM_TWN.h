#ifndef _CAM_TWN_H_
#define _CAM_TWN_H_

#include <math.h>
#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "log.h"

struct CAM_TWN_ENTITY;
class CAM_TWN_CONTROLS;

// The game's three-float vector. Normalization is the inline operator! built
// on operator/ (the reference inlines both, including their return temporaries).

// The context-3 service object reached through VAPI v59(v50(3)).
class CAM_TWN_VIEW
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05(CVECTOR pos, CVECTOR angles);
};

// An engine entity looked up through VAPI v40; the camera reads its position
// at +0x140..+0x148 and its facing angle at +0x150.
struct CAM_TWN_ENTITY
{
    byte unk_000[0x140];  // +0x000 .. +0x13F
    float x;              // +0x140
    float y;              // +0x144
    float z;              // +0x148
    float unk_14C;        // +0x14C
    float angle;          // +0x150
    float unk_154;        // +0x154
};

// A record of the control table returned by the 0xBD4 event.
struct CAM_TWN_CONTROL_ENTRY
{
    dword type;         // +0x00
    byte pad_04[0x08];  // +0x04 .. +0x0B
    dword code1;        // +0x0C
    dword code2;        // +0x10
};

class CAM_TWN_CONTROLS
{
public:
    int Find(int type, int code);

    byte pad_000[0x104];                    // +0x000 .. +0x103
    CAM_TWN_CONTROL_ENTRY m_entries[0x60];  // +0x104 ..
};

class CAM_TWN_BASE : public Entity
{
public:
    CAM_TWN_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;          // +0x004
    dword unk_08;        // +0x008
    dword m_flags;       // +0x00C
    long m_handle;       // +0x010
    dword unk_14;        // +0x014
    dword unk_18;        // +0x018
    byte pad_01C[0x0C];  // +0x01C .. +0x027
    dword unk_28;        // +0x028
    byte pad_02C[0x08];  // +0x02C .. +0x033
    dword unk_34;        // +0x034
    byte pad_038[0x08];  // +0x038 .. +0x03F
    dword unk_40;        // +0x040
    byte pad_044[0x0C];  // +0x044 .. +0x04F
    void *unk_50;        // +0x050
    byte pad_054[0x30];  // +0x054 .. +0x083
    float m_matrix[16];  // +0x084 .. +0x0C3
    byte pad_0C4[0x40];  // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F
    byte pad_110[0x30];  // +0x110 .. +0x13F
    float m_value[6];    // +0x140 .. +0x157
};

class CAM_TWN : public CAM_TWN_BASE
{
public:
    virtual ~CAM_TWN()
    {
        m_active = 0;
        ((VAPI *)m_api)->SetWatcher(0, m_id, 0);
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword time);
    virtual dword ProcessMessage(dword Msg, dword wParam, dword lParam);
    virtual dword ProcessMessage(BYTE *pData);

    int CheckZombi();
    void xyztoaxay(float posX, float posY, float posZ, float targetX, float targetY, float targetZ, float *outPitch,
                   float *outYaw);
    float chaek_free_pos(int entityId1, int entityId2);

    byte pad_158[0x1F4 - 0x158];  // +0x158 .. +0x1F3
    VAPI *m_api;                  // +0x1F4
    byte pad_1F8[0x2B8 - 0x1F8];  // +0x1F8 .. +0x2B7
    dword unk_2B8;                // +0x2B8
    byte pad_2BC[0x2CC - 0x2BC];  // +0x2BC .. +0x2CB
    dword unk_2CC;                // +0x2CC
    dword unk_2D0;                // +0x2D0
    byte pad_2D4[0x2DC - 0x2D4];  // +0x2D4 .. +0x2DB
    dword unk_2DC;                // +0x2DC
    byte pad_2E0[0x330 - 0x2E0];  // +0x2E0 .. +0x32F
    float unk_330;                // +0x330
    dword unk_334;                // +0x334
    dword unk_338;                // +0x338
    dword m_cursorX;              // +0x33C
    dword m_cursorY;              // +0x340
    dword unk_344;                // +0x344
    dword unk_348;                // +0x348
    dword unk_34C;                // +0x34C
    dword m_lastCursorX;          // +0x350
    dword m_lastCursorY;          // +0x354
    dword m_freeCursor;           // +0x358
    dword unk_35C;                // +0x35C
    dword unk_360;                // +0x360
    dword unk_364;                // +0x364
    float m_mouseDeltaY;          // +0x368
    float m_mouseDeltaX;          // +0x36C
    float unk_370;                // +0x370
    dword unk_374;                // +0x374
    float unk_378;                // +0x378
    dword unk_37C;                // +0x37C
    SERVICE *m_service2;          // +0x380
    dword unk_384;                // +0x384
    dword m_cameraLocked;         // +0x388
    byte pad_38C[0x3A0 - 0x38C];  // +0x38C .. +0x39F
    float unk_3A0;                // +0x3A0
    float unk_3A4;                // +0x3A4
    float unk_3A8;                // +0x3A8
    dword unk_3AC;                // +0x3AC
    byte pad_3B0[0x3B8 - 0x3B0];  // +0x3B0 .. +0x3B7
    CAM_TWN_ENTITY *m_man;        // +0x3B8
    CAM_TWN_ENTITY *m_entity;     // +0x3BC
    float m_cameraTargetX;        // +0x3C0
    float m_freePosHeight;        // +0x3C4
    float m_cameraTargetZ;        // +0x3C8
    byte pad_3CC[0x3D0 - 0x3CC];  // +0x3CC .. +0x3CF
    float m_manAngle;             // +0x3D0
    byte pad_3D4[0x3DC - 0x3D4];  // +0x3D4 .. +0x3DB
    dword m_entityId;             // +0x3DC
    dword unk_3E0;                // +0x3E0
    byte m_active;                // +0x3E4
    byte pad_3E5[0x02];           // +0x3E5 .. +0x3E6
    byte unk_3E7;                 // +0x3E7
    float unk_3E8;                // +0x3E8
    float m_cameraHeight;         // +0x3EC
    dword unk_3F0;                // +0x3F0
    CAM_TWN_VIEW *m_view;         // +0x3F4
    dword unk_3F8;                // +0x3F8
    dword unk_3FC;                // +0x3FC
    dword m_positionInitialized;  // +0x400
    dword unk_404;                // +0x404
    dword unk_408;                // +0x408
    dword m_freePosActive;        // +0x40C
    float m_savedFreeX;           // +0x410
    float m_savedFreeZ;           // +0x414
    float m_lookAtX;              // +0x418
    float m_lookAtY;              // +0x41C
    float m_lookAtZ;              // +0x420
    dword m_fixedManId;           // +0x424
    byte pad_428[0x4F0 - 0x428];  // +0x428 .. +0x4EF
    dword m_useFixedMan;          // +0x4F0
    byte pad_4F4[0x04];           // +0x4F4 .. +0x4F7
    float unk_4F8;                // +0x4F8
    dword unk_4FC;                // +0x4FC
    dword unk_500;                // +0x500
    dword unk_504;                // +0x504
    byte pad_508[0x08];           // +0x508 .. +0x50F
};

extern void *g_log;
extern CAM_TWN_CONTROLS *g_controls;

#endif

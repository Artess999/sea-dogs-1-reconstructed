#ifndef _ABORDAGE_LOADER_H_
#define _ABORDAGE_LOADER_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "path.h"
#include "game_data.h"
#include "engine_config.h"
#include "engine_views.h"
#include "player_types.h"
#include "face.h"
#include "idf_reader.h"
#include "entity.h"
#include "entity_base.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "api2d.h"
#include "service.h"
#include "sound_api.h"
#include "cvector.h"

#define ABORDAGE_LOADER_DEFAULT_PATH_CAPACITY 28
#define ABORDAGE_LOADER_INI_DEFAULT_VALUE_CAPACITY 28

extern char g_defaultPath[ABORDAGE_LOADER_DEFAULT_PATH_CAPACITY];
extern char g_iniDefaultValue[ABORDAGE_LOADER_INI_DEFAULT_VALUE_CAPACITY];

double __stdcall NormalizeAngle(float angle);
double __stdcall CalcAngle(float sourceX, float sourceY, float targetX, float targetY);

#include "world_data.h"
#include "math_constants.h"

#define ABORDAGE_WORLD_FACE_COUNT 5

class ABORDAGE_LOADER_WORLD_DATA : public WORLD_DATA
{
public:
    int screenW;
    int screenH;
    GAME_ENTITY *entity1;
    GAME_ENTITY *entity2;
    dword entity1Id;
    dword entity2Id;
    CVECTOR entity1Pos;
    CVECTOR entity2Pos;
    CVECTOR pos;
    float distance;
    float stopDistance;
    float deltaX;
    float deltaY;
    float travelDuration;
    VAPI *api;
    VAPI *extra;
    API2D *nodeApi;
    SERVICE *service;
    SOUND_API *m_soundService;
    byte unk_338E8[0x10];
    int active;
    LOCALIZED_PATH *path;
    RECT spriteRect;
    dword lastTick;
    dword unk_33914;
    dword unk_33918;
    float scaleX;
    float scaleY;
    dword unk_33924;
    byte unk_33928[0x1030];
    void *shipData1;
    void *shipData2;
    byte unk_34960[0x104];
    dword tickDelta;
    dword tickNow;
    int shadeLevel;
    TEXTURED_SPRITE_FACE faces[ABORDAGE_WORLD_FACE_COUNT];
    TEXTURED_SPRITE_FACE m_extraFace;
    float alpha;
    float fov;
    float baseFov;
    float unk_34B3C;
    int fadeState;
    long texture;
    float fadeTimer;
    byte unk_34DA8[0x10];
    dword unk_34DB8;
    float screenWf;
    float viewportBottom;
    float viewportTop;
    byte unk_34DC8[0x10C];
    int width3;
    int height3;
    float angleOffset;
    dword navigatorId;
    dword navigatorEvent;
};

class ABORDAGE_LOADER : public Entity, public ENTITY_BASE_FIELDS
{
public:
    ABORDAGE_LOADER();
    virtual ~ABORDAGE_LOADER();
    virtual BOOL Init(void *api);
    virtual long Execute(dword);
    virtual long Realize(dword, long eventId);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;
    ENGINE_CONFIG *m_gameInfo;
    ENGINE_CONFIG m_gameInfo1;
    ENGINE_CONFIG m_gameInfo2;
    long m_handle1;
    long m_handle2;
    ABORDAGE_LOADER_WORLD_DATA m_world;
};

int __fastcall InitNodes(API2D *nodeApi);
void __fastcall SetCurrentNode(long handle);
void __stdcall SetScale(float scaleX, float scaleY);
BOOL __fastcall GetCursorPoint(LPPOINT cursorPoint);
void ReleaseNodes();
long __fastcall AllocateNode(void *rect);

#endif

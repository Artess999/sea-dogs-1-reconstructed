#ifndef _BALLISTIC_H_
#define _BALLISTIC_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "engine_views.h"

#define BALLISTIC_TRAIL_POINT_COUNT 4
#define BALLISTIC_CLOUD_RECORD_COUNT 4
#define BALLISTIC_CLOUD_POSITION_AXIS_COUNT 3

#define BALLISTIC_TEXTURE_COUNT 6
enum BALLISTIC_CANNON_TYPE
{
    BALLISTIC_CANNON_TYPE_CANNONBALL = 1852727619,
    BALLISTIC_CANNON_TYPE_GRAPESHOT = 1885434439,
    BALLISTIC_CANNON_TYPE_KNIPPELS = 1885957707,
    BALLISTIC_CANNON_TYPE_BOMB = 1651339074
};

class BALLISTIC_TRAIL
{
public:
    BALLISTIC_TRAIL();
    virtual ~BALLISTIC_TRAIL();

    void Add(int delta, float x, float y, float z);

    int m_accum;
    int m_total;
    float m_prevX;
    float m_prevY;
    float m_prevZ;
    float m_dx;
    float m_dy;
    float m_dz;
    CVECTOR m_points[BALLISTIC_TRAIL_POINT_COUNT];
    int m_frameParity;
};

struct BALLISTIC_CLOUD_RECORD
{
    float pos[BALLISTIC_CLOUD_POSITION_AXIS_COUNT];
    float matrix[9];
};

class BALLISTIC_CLOUD
{
public:
    BALLISTIC_CLOUD();

    BALLISTIC_CLOUD_RECORD m_records[BALLISTIC_CLOUD_RECORD_COUNT];
};

class BALLISTIC : public GAME_ENTITY
{
public:
    BALLISTIC()
    {
        m_drawSprite = 0;
        m_drawKnippel = 0;
        m_drawTrail = 0;
        m_drawCloud = 0;
        m_specialShot = 0;
    }

    virtual ~BALLISTIC();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;
    SERVICE *m_service;
    long m_effectTexture;
    long m_spriteTexture;
    byte m_drawSprite;
    byte m_drawKnippel;
    byte m_drawCloud;
    byte m_drawTrail;
    dword m_projectileKind;
    float m_horizontalSpeed;
    float m_verticalSpeed;
    float m_yawCos;
    float m_yawSin;
    float m_flightTime;
    float m_halfGravity;
    float m_startX;
    float m_startY;
    float m_startZ;
    float m_maxRange;
    float m_damage;
    BALLISTIC_TRAIL m_trail;
    BALLISTIC_CLOUD m_cloud;
    byte m_specialShot;
};

#endif

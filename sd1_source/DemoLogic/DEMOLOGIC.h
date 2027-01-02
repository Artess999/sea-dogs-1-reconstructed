#ifndef _DEMOLOGIC_H_
#define _DEMOLOGIC_H_

#include <windows.h>
#include "d_types.h"
#include "camera.h"
#include "entity.h"
#include "entity_base.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define DEMOLOGIC_SHIP_COUNT 32
#define DEMOLOGIC_ISLAND_ID_COUNT 16
#define DEMOLOGIC_MODEL_ID_COUNT 32

#define DEMOLOGIC_RECORD_NAME_CAPACITY 64

#define DEMOLOGIC_RECORD_VALUE_COUNT 6
enum DEMO_RECORD_TYPE
{
    DEMO_RECORD_MODEL = 0,
    DEMO_RECORD_SHIP = 1,
    DEMO_RECORD_CAMERA = 2,
    DEMO_RECORD_ISLAND = 3
};

struct DEMOLOGIC_RECORD
{
    dword type;
    char name[DEMOLOGIC_RECORD_NAME_CAPACITY];
    float values[DEMOLOGIC_RECORD_VALUE_COUNT];
    byte pad_05C[0x0C];
    byte flag;
    byte pad_069[7];
};

class DEMOLOGIC : public Entity, public ENTITY_BASE_FIELDS
{
public:
    DEMOLOGIC();
    virtual ~DEMOLOGIC();

    virtual BOOL Init(void *api);

    virtual dword f2(dword delta)
    {
        return 1;
    }

    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    dword Load(const char *name);
    void Cleanup();

    VAPI *m_api;
    SERVICE *m_renderService;
    dword m_camera;
    dword unk_90;
    void *unk_94;
    dword m_viewHandle;
    long m_shipCount;
    PLAYER *m_ships[DEMOLOGIC_SHIP_COUNT];
    long m_shipIds[DEMOLOGIC_SHIP_COUNT];
    long m_islandCount;
    long m_islandIds[DEMOLOGIC_ISLAND_ID_COUNT];
    long m_modelCount;
    long m_modelIds[DEMOLOGIC_MODEL_ID_COUNT];
    long m_touchPending;
    long m_elapsed;
    long m_duration;
    long m_titleId;
};

#endif

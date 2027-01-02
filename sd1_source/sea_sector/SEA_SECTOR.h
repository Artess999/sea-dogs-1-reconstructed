#ifndef _SEA_SECTOR_H_
#define _SEA_SECTOR_H_

#include "d_types.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "service.h"
#include "sound_api.h"
#include "vapi.h"

class SEA_SECTOR : public Entity
{
public:
    SEA_SECTOR();
    virtual ~SEA_SECTOR();

    virtual BOOL Init(void *api);
    virtual dword f2(dword delta);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    dword m_id;
    dword m_serviceId;
    dword m_flags;
    char pad_010[0x40];
    dword m_shipData;
    char pad_054[0x30];
    VAPI *m_api;
    void *m_event;
    char pad_08C[4];
    SERVICE *m_renderService;
    SOUND_API *m_secondaryService;
    char pad_098[4];
    dword m_seaReleasePending;
    dword m_timerActive;
    char pad_0A4[4];
    long m_timerElapsed;
    dword m_shelfHandle;
    dword m_viewHandle;
    dword m_navigatorHandle;
    dword m_cameraHandle;
    dword unk_BC;
    dword m_planeHandle;
};

#endif

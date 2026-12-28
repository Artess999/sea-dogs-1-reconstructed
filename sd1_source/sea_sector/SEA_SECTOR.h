#ifndef _SEA_SECTOR_H_
#define _SEA_SECTOR_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "service.h"
#include "sound_api.h"
#include "vapi.h"

// Child object linked through its +0x50 field (navigator, sun, ship).
struct SEA_SECTOR_LINK
{
    char pad_000[0x50];  // +0x00 .. +0x4F
    dword m_shipData;    // +0x50 ship logic pointer
};

// Ship logic object addressed by message->reserved in case 0x7D1.
struct SEA_SECTOR_SHIP
{
    char pad_000[0x1BC];  // +0x000 .. +0x1BB
    dword m_shipHandle;   // +0x1BC
    char pad_1C0[0x04];   // +0x1C0 .. +0x1C3
    dword m_isPlayer;     // +0x1C4
    char pad_1C8[0x330];  // +0x1C8 .. +0x4F7
    char name[0x3C];      // +0x4F8 .. +0x533
    char cargo[0x20];     // +0x534 .. +0x553
};

// sea_sector.dll: the world session entity.  CreateEntity makes the bare
// 0xC4-byte object; Init grabs the event interface, the renderer service
// (context 2) and the second service (context 3), builds the canonical
// ENGINE_CAMERA_RECORD view descriptor for slot 0x110 and creates the whole
// chain of game entities.
// The destructor tears the children down by name; ProcessMessage forwards the
// sea/ship events between the navigator, camera and plane handles.

class SEA_SECTOR : public Entity
{
public:
    virtual ~SEA_SECTOR();

    virtual BOOL Init(void *api);
    virtual dword f2(dword delta);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    dword m_id;                   // +0x004 entity id
    dword m_serviceId;            // +0x008 engine service id
    dword m_flags;                // +0x00C
    char pad_010[0x40];           // +0x010 .. +0x04F
    dword m_shipData;             // +0x050 ship logic pointer passed to children
    char pad_054[0x30];           // +0x054 .. +0x083
    VAPI *m_api;                  // +0x084
    void *m_event;                // +0x088 api->GetCoreInterface(-1)
    char pad_08C[4];              // +0x08C
    SERVICE *m_renderService;     // +0x090 v59(v50(2)), renderer
    SOUND_API *m_secondaryService;  // +0x094 v59(v50(3))
    char pad_098[4];              // +0x098
    dword m_seaReleasePending;    // +0x09C "sea" release pending
    dword m_timerActive;          // +0x0A0 timer active
    char pad_0A4[4];              // +0x0A4
    long m_timerElapsed;          // +0x0A8 timer accumulator
    dword m_shelfHandle;          // +0x0AC "shelf" handle
    dword m_viewHandle;           // +0x0B0 view descriptor result
    dword m_navigatorHandle;      // +0x0B4 "navigator" handle
    dword m_cameraHandle;         // +0x0B8 "camera_follow" handle
    dword unk_BC;                 // +0x0BC
    dword m_planeHandle;          // +0x0C0 "plane" handle
};

#endif

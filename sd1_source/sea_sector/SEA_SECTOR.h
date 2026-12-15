#ifndef _SEA_SECTOR_H_
#define _SEA_SECTOR_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "service.h"
#include "vapi.h"

// Child object linked through its +0x50 field (navigator, sun, ship).
struct SEA_SECTOR_LINK
{
    char  pad0[0x50];       // +0x00 .. +0x4F
    dword m_50;             // +0x50
};

// Ship logic object addressed by message->reserved in case 0x7D1.
struct SEA_SECTOR_SHIP
{
    char  pad0[0x1BC];      // +0x000 .. +0x1BB
    dword m_1BC;            // +0x1BC
    char  pad1[0x04];       // +0x1C0 .. +0x1C3
    dword m_1C4;            // +0x1C4
    char  pad2[0x330];      // +0x1C8 .. +0x4F7
    char  name[0x3C];       // +0x4F8 .. +0x533
    char  cargo[0x20];      // +0x534 .. +0x553
};

// sea_sector.dll: the world session entity.  CreateEntity makes the bare
// 0xC4-byte object; Init grabs the event interface, the renderer service
// (context 2) and the second service (context 3), builds the 0x64-byte view
// descriptor for slot 0x110 and creates the whole chain of game entities.
// The destructor tears the children down by name; ProcessMessage forwards the
// sea/ship events between the navigator, camera and plane handles.

struct SEA_SECTOR_VIEW
{
    dword mode;        // +0x00
    dword pad0;        // +0x04
    dword handle;      // +0x08
    dword flag;        // +0x0C
    float scale;       // +0x10
    dword pad1[7];     // +0x14 .. +0x2F
    long  left;        // +0x30
    long  top;         // +0x34
    long  right;       // +0x38
    long  bottom;      // +0x3C
    dword pad2[9];     // +0x40 .. +0x63
};

class SEA_SECTOR : public Entity
{
public:
    virtual ~SEA_SECTOR();

    virtual dword Init(void * api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_04;            // +0x004 entity id
    dword m_08;            // +0x008
    dword m_0C;            // +0x00C
    char  m_pad10[0x40];   // +0x010 .. +0x04F
    dword m_50;            // +0x050 passed to the navigator child
    char  m_pad54[0x30];   // +0x054 .. +0x083
    VAPI *m_api;           // +0x084
    void *m_extra;         // +0x088 api->v60(-1)
    char  m_pad8C[4];      // +0x08C
    SERVICE *m_service2;   // +0x090 v59(v50(2)), renderer
    SERVICE *m_service3;   // +0x094 v59(v50(3))
    char  m_pad98[4];      // +0x098
    dword m_9C;            // +0x09C "sea" release pending
    dword m_A0;            // +0x0A0 timer active
    char  m_padA4[4];      // +0x0A4
    long  m_A8;            // +0x0A8 timer accumulator
    dword m_AC;            // +0x0AC "shelf" handle
    dword m_B0;            // +0x0B0 view descriptor result
    dword m_B4;            // +0x0B4 "navigator" handle
    dword m_B8;            // +0x0B8 "camera_follow" handle
    dword m_BC;            // +0x0BC
    dword m_C0;            // +0x0C0 "plane" handle
};

#endif

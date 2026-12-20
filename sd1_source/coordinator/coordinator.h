#ifndef _COORDINATOR_H_
#define _COORDINATOR_H_

#include "d_types.h"
#include "vec3.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// COORDINATOR.dll: the weather / world-parameter coordinator entity.
// Object size 0x338.  It owns a 32-entry integer, float and vector
// parameter store, a 64K palette texture buffer and handles for the
// rain / l_flare / tornado / lightning child entities.
union COORDINATOR_FLOAT
{
    float asFloat;
    dword asDword;
};

struct COORDINATOR_STATE
{
    dword unk_00;       // +0x00
    void *m_palette;    // +0x04 palette bytes
    float unk_08;       // +0x08
    float unk_0C;       // +0x0C
    VEC3_UNION unk_10;  // +0x10
    dword unk_1C;       // +0x1C
};

class COORDINATOR : public Entity
{
public:
    COORDINATOR();

    virtual ~COORDINATOR()
    {
        m_service->RemoveLight(m_nodeHandle);
        m_api->SetWatcher(0, m_entityId, 0);
        delete[] m_texbuf;
    }

    virtual dword Init(void *api);
    virtual dword f2(dword delta);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(LPBYTE pData);

    virtual dword GetValue(dword type, int index, dword *out);
    virtual dword SetValue(dword type, int index, dword *in);
    virtual float GetFloat(int index);
    virtual dword SetFloat(int index, float value);
    virtual dword GetInt(int index);
    virtual dword SetInt(int index, dword value);
    virtual dword GetVec3(int index, VEC3_UNION *out);
    virtual dword SetVec3(int index, const VEC3_UNION *in);
    virtual dword *GetData();

    void UpdateWeather();

    dword m_entityId;                // +0x004
    dword unk_08;                    // +0x008
    dword unk_0C;                    // +0x00C
    char pad_010[0x74];              // +0x010 .. +0x083
    byte m_dirty;                    // +0x084
    char pad_085[3];                 // +0x085 .. +0x087
    VAPI *m_api;                     // +0x088
    SERVICE *m_service;              // +0x08C
    dword m_ints[32];                // +0x090 .. +0x10F
    COORDINATOR_FLOAT m_floats[32];  // +0x110 .. +0x18F
    VEC3_UNION m_vecs[32];           // +0x190 .. +0x30F
    byte *m_texbuf;                  // +0x310
    long m_nodeHandle;               // +0x314 node handle
    long m_rainHandle;               // +0x318 rain entity
    long m_flareHandle;              // +0x31C l_flare entity
    long m_tornadoHandle;            // +0x320 tornado entity
    long m_lightningHandle;          // +0x324 lightning entity
    char *m_cheatCursor;             // +0x328 current cheat pointer
    long m_cheatTimeout;             // +0x32C cheat timeout
    long m_cheatIndex;               // +0x330 current cheat index
    dword m_cheatLength;             // +0x334 matched cheat length
};

#endif

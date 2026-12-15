#ifndef _COORDINATOR_H_
#define _COORDINATOR_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// COORDINATOR.dll: the weather / world-parameter coordinator entity.
// Object size 0x338.  It owns a 32-entry integer, float and vector
// parameter store, a 64K palette texture buffer and handles for the
// rain / l_flare / tornado / lightning child entities.

struct COORDINATOR_VEC3
{
    union
    {
        struct { float x; float y; float z; };
        float f[3];
        dword bits[3];
    };
};

union COORDINATOR_FLOAT
{
    float f;
    dword bits;
};

struct COORDINATOR_STATE
{
    dword m_00;            // +0x00
    void *m_04;            // +0x04 palette bytes
    float m_08;            // +0x08
    float m_0C;            // +0x0C
    COORDINATOR_VEC3 m_10; // +0x10
    dword m_1C;            // +0x1C
};

struct COORDINATOR_NODE
{
    char  pad0[0x08];      // +0x00 .. +0x07
    dword m_kind;          // +0x08
    COORDINATOR_VEC3 pos;  // +0x0C .. +0x17
    char  pad1[0x0C];      // +0x18 .. +0x23
    COORDINATOR_VEC3 colour; // +0x24 .. +0x2F
    float m_30;            // +0x30
    float m_34;            // +0x34
};

class COORDINATOR : public Entity
{
public:
    COORDINATOR();
    virtual ~COORDINATOR()
    {
        m_service->v39(m_314);
        m_api->v62(0, m_04, 0);
        delete[] m_texbuf;
    }

    virtual dword Init(void * api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    virtual dword GetValue(dword type, int index, dword * out);
    virtual dword SetValue(dword type, int index, dword * in);
    virtual float GetFloat(int index);
    virtual dword SetFloat(int index, float value);
    virtual dword GetInt(int index);
    virtual dword SetInt(int index, dword value);
    virtual dword GetVec3(int index, COORDINATOR_VEC3 * out);
    virtual dword SetVec3(int index, const COORDINATOR_VEC3 * in);
    virtual dword * GetData();

    void UpdateWeather();

    dword m_04;                // +0x004
    dword m_08;                // +0x008
    dword m_0C;                // +0x00C
    char  m_pad10[0x74];       // +0x010 .. +0x083
    byte  m_dirty;             // +0x084
    char  m_pad85[3];          // +0x085 .. +0x087
    VAPI  *m_api;              // +0x088
    SERVICE *m_service;        // +0x08C
    dword m_ints[32];          // +0x090 .. +0x10F
    COORDINATOR_FLOAT m_floats[32]; // +0x110 .. +0x18F
    COORDINATOR_VEC3 m_vecs[32]; // +0x190 .. +0x30F
    byte  *m_texbuf;           // +0x310
    long  m_314;               // +0x314 node handle
    long  m_318;               // +0x318 rain entity
    long  m_31C;               // +0x31C l_flare entity
    long  m_320;               // +0x320 tornado entity
    long  m_324;               // +0x324 lightning entity
    char  *m_328;              // +0x328 current cheat pointer
    long  m_32C;               // +0x32C cheat timeout
    long  m_330;               // +0x330 current cheat index
    dword m_334;               // +0x334 matched cheat length
};

#endif

#ifndef _COMMON_COORDINATOR_H_
#define _COMMON_COORDINATOR_H_

#include <windows.h>
#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define COORDINATOR_VALUE_COUNT 32

union COORDINATOR_FLOAT
{
    float asFloat;
    dword asDword;
};

class COORDINATOR : public Entity, public ENTITY_BASE_FIELDS
{
public:
    COORDINATOR();

    virtual ~COORDINATOR()
    {
        if (m_service && m_nodeHandle >= 0)
        {
            m_service->RemoveLight(m_nodeHandle);
        }
        if (m_api)
        {
            m_api->SetWatcher(0, m_id, 0);
        }
        delete[] m_texbuf;
        m_texbuf = 0;
    }

    virtual BOOL Init(void *api);
    virtual dword f2(dword delta);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    virtual dword GetValue(dword type, int index, dword *out);
    virtual dword SetValue(dword type, int index, dword *in);
    virtual float GetFloat(int index);
    virtual dword SetFloat(int index, float value);
    virtual dword GetInt(int index);
    virtual dword SetInt(int index, dword value);
    virtual dword GetVec3(int index, CVECTOR *out);
    virtual dword SetVec3(int index, const CVECTOR *in);
    virtual dword *GetData();

    void UpdateWeather();

    byte m_dirty;
    char pad_085[3];
    VAPI *m_api;
    SERVICE *m_service;
    dword m_ints[COORDINATOR_VALUE_COUNT];
    COORDINATOR_FLOAT m_floats[COORDINATOR_VALUE_COUNT];
    CVECTOR m_vecs[COORDINATOR_VALUE_COUNT];
    byte *m_texbuf;
    long m_nodeHandle;
    long m_rainHandle;
    long m_flareHandle;
    long m_tornadoHandle;
    long m_lightningHandle;
    char *m_cheatCursor;
    long m_cheatTimeout;
    long m_cheatIndex;
    dword m_cheatLength;
};

#endif

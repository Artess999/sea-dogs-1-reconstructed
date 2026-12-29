#ifndef _MODULE_LOADER_H_
#define _MODULE_LOADER_H_

#include "d_types.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"

class MODULE_LOADER : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;
    VAPI *m_world;
    dword m_contextIndex;
};

#endif

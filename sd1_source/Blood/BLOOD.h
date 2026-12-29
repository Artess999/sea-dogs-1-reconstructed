#ifndef _BLOOD_H_
#define _BLOOD_H_

#include "d_types.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "BLOOD_ITEM.h"

class BLOOD : public Entity, public ENTITY_BASE_FIELDS
{
public:
    BLOOD();
    virtual ~BLOOD();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;
    SERVICE *m_service;
    BLOOD_ITEM **m_items;
    dword m_count;

private:
    dword Spawn(dword index, dword targetId);
};

#endif

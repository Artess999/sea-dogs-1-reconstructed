#ifndef _MARKER_H_
#define _MARKER_H_

#include "d_types.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "Marker_Element.h"

#define MARKER_ENTRY_CAPACITY 16

class MARKER : public Entity, public ENTITY_BASE_FIELDS
{
public:
    MARKER();
    virtual ~MARKER();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword deltaMs, long mode);
    virtual long ProcessMessage(LPBYTE pData);

    VAPI *m_api;
    SERVICE *m_service;
    MARKER_ELEMENT m_entries[MARKER_ENTRY_CAPACITY];
};

#endif

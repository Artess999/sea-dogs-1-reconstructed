#ifndef _TOUCH_H_
#define _TOUCH_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define TOUCH_ITEM_COUNT 256
class TOUCH : public Entity
{
public:
    TOUCH()
    {
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

private:
    dword m_id;
    char m_pad0[0x7C];
    dword m_items[TOUCH_ITEM_COUNT];
    long m_count;
    VAPI *m_api;
    SERVICE *m_service;
};

#endif

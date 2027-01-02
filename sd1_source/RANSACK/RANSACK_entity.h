#ifndef _RANSACK_ENTITY_H_
#define _RANSACK_ENTITY_H_

#include "RANSACK.h"
#include "entity_base.h"
#include "sound_api.h"

class RansackEntity : public Entity, public ENTITY_BASE_FIELDS
{
public:
    RansackEntity();
    virtual ~RansackEntity();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(dword event, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    int m_cursorImage;
    dword m_viewId;
};

int __fastcall RansackSwitchScreen(int index);

#endif

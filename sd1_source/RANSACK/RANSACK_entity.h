#ifndef _RANSACK_ENTITY_H_
#define _RANSACK_ENTITY_H_

#include "RANSACK.h"
#include "entity_base.h"
#include "sound_api.h"

struct RANSACK_TRANSFER_OVERLAY
{
    byte pad_0000[0xE890];
    dword m_showFoundFlag;
};

class RansackEntity : public Entity, public ENTITY_BASE_FIELDS
{
public:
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

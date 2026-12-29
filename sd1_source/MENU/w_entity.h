#ifndef _MENU_W_ENTITY_H_
#define _MENU_W_ENTITY_H_

#include "MENU.h"
#include "entity_base.h"

class MenuEntity : public Entity, public ENTITY_BASE_FIELDS
{
public:
    MenuEntity()
    {
    }

    virtual ~MenuEntity();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(dword msg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    int m_cursorImage;
};

#endif

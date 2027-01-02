#ifndef _TOOLS_LAUNCHER_H_
#define _TOOLS_LAUNCHER_H_

#include "d_types.h"
#include "camera.h"
#include "engine_config.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"

#define LAUNCHER_SCREEN_COUNT 2

#define LAUNCHER_HANDLE_COUNT 7
struct LAUNCHER_SCREEN
{
    long index;
    void *view;
};

class TOOLS_LAUNCHER : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    dword BuildMenu();
    void *Load(char *name);

    VAPI *m_api;
    LAUNCHER_SCREEN m_screen[LAUNCHER_SCREEN_COUNT];
    dword unk_98;
    long m_page;
    void *m_menu;
    void *m_handles[LAUNCHER_HANDLE_COUNT];
};

#endif

#ifndef _ADDRESS_MAKER_H_
#define _ADDRESS_MAKER_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "idf_reader.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "quest_file.h"

enum ADDRESS_MAKER_LIST_STATE
{
    ADDRESS_MAKER_LIST_ADDRESS_TYPE = 0,
    ADDRESS_MAKER_LIST_ISLAND = 1
};

enum
{
    ADDRESS_MAKER_TYPE_COUNT = 9
};

class ADDRESS_MAKER : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual ~ADDRESS_MAKER()
    {
        if (!m_api)
        {
            return;
        }

        if ((long)m_listHandle >= 0)
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, MSG_XWINDOWS_REMOVE_ITEM, (dword)m_xwindowsHandle, (dword)m_listHandle,
                                          "l", m_listHandle);

        m_api->SetWatcherLimit(-1);
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    void UpdateAddress();
    long CreateList(char *title);
    dword LoadIslands();

    VAPI *m_api;
    void *m_specialApi;
    RECT_F m_rect;
    dword m_listState;
    long m_listHandle;
    dword m_addressType;
    char pad_0A8[4];
    long m_xwindowsHandle;
    dword m_echoEnabled;
    AREA_INFO m_data;
};

#endif

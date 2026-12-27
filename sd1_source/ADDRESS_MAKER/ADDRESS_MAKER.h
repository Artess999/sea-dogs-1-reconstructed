#ifndef _ADDRESS_MAKER_H_
#define _ADDRESS_MAKER_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "idf_reader.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "quest_file.h"

// vapi slot 0xB8: printf-style cdecl event, api as first stack argument.

// vapi slot 0xB4: the five-argument cdecl command entry.

// The 72-byte address blob sent with event 8000 uses the shared AREA_INFO
// layout: a 64-byte place name and two dwords (selected row and spare).

// ADDRESS_MAKER.dll: the teleport/address tool. Init creates a ws_list in an
// xwindows child and fills the nine address types; picking the first row
// updates the address, any other row reloads the list from islands_x.idf, and
// picking an island fills the 72-byte address block and reports it back.
class ADDRESS_MAKER : public Entity
{
public:
    virtual ~ADDRESS_MAKER()
    {
        if ((long)m_listHandle >= 0)
            (VAPI_SEND_MESSAGE_OF(m_api))(m_api, 0x0C, (dword)m_xwindowsHandle, (dword)m_listHandle, "l", m_listHandle);

        m_api->SetWatcherLimit(0xFFFFFFFF);
    }

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual long Realize(dword, long);
    virtual dword ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(LPBYTE pData);

    void UpdateAddress();
    long CreateList(char *title);
    dword LoadIslands();

    dword m_id;                 // +0x004 entity id passed to the API events
    dword unk_08;               // +0x008
    dword m_flags;              // +0x00C set to 1 by Init
    char pad_010[0x74];         // +0x010 .. +0x083
    VAPI *m_api;                // +0x084
    void *m_specialApi;         // +0x088 api->GetCoreInterface(-1), used for address type 5
    RECT_F m_rect;              // +0x08C .. +0x09B
    dword m_listState;          // +0x09C 0 = address types, 1 = islands
    long m_listHandle;          // +0x0A0 ws_list handle
    dword m_addressType;        // +0x0A4 event 0x0E value / target type
    char pad_0A8[4];            // +0x0A8
    long m_xwindowsHandle;      // +0x0AC xwindows handle
    dword m_echoEnabled;        // +0x0B0 echo 3010 flag
    AREA_INFO m_data;           // +0x0B4 .. +0x0FB
};

// One field of an islands_x.idf record: a 32-bit id, a 64-byte name and a
// 64-byte value (132 bytes total).

// The islands_x.idf reader used by LoadIslands: a local 0x222C0-byte object
// with a 32-record read cache and an offset/id index.

#endif

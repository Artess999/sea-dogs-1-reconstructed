#ifndef _ADDRESS_MAKER_H_
#define _ADDRESS_MAKER_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

// vapi slot 0xB8: printf-style cdecl event, api as first stack argument.
typedef dword (__cdecl * API_EVENT)(void * api, dword cmd, dword target,
                                    dword id, char * fmt, ...);

#define API_EVENT_OF(iface) (((API_EVENT *)*(void **)(iface))[0xB8 / 4])

// vapi slot 0xB4: the five-argument cdecl command entry.
typedef dword (__cdecl * API_CMD)(void * api, dword cmd, dword a, dword b,
                                  dword c);

#define API_CMD_OF(iface) (((API_CMD *)*(void **)(iface))[0xB4 / 4])

// The 72-byte address blob sent with event 8000: a 64-byte place name and two
// dwords (the selected list row and a spare field cleared by Init).
struct ADDRESS_MAKER_DATA
{
    char  text[0x40];      // +0x00
    dword index;           // +0x40
    dword spare;           // +0x44
};

// ADDRESS_MAKER.dll: the teleport/address tool. Init creates a ws_list in an
// xwindows child and fills the nine address types; picking the first row
// updates the address, any other row reloads the list from islands_x.idf, and
// picking an island fills the 72-byte address block and reports it back.
class ADDRESS_MAKER : public Entity
{
public:
    virtual ~ADDRESS_MAKER()
    {
        if ((long)m_A0 >= 0)
            (API_EVENT_OF(m_api))(m_api, 0x0C, (dword)m_AC, (dword)m_A0, "l",
                                  m_A0);

        m_api->v63((dword)-1);
    }
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    void   UpdateAddress();
    long   CreateList(char * title);
    dword  LoadIslands();

    dword  m_04;                 // +0x004
    dword  m_08;                 // +0x008
    dword  m_0C;                 // +0x00C
    char   m_pad10[0x74];        // +0x010 .. +0x083
    VAPI * m_api;                // +0x084
    void * m_extra;              // +0x088 api->v60(-1)
    RECT_F m_rect;               // +0x08C .. +0x09B
    dword  m_9C;                 // +0x09C 0 = address types, 1 = islands
    long   m_A0;                 // +0x0A0 ws_list handle
    dword  m_A4;                 // +0x0A4 event 0x0E value / target type
    char   m_padA8[4];           // +0x0A8
    long   m_AC;                 // +0x0AC xwindows handle
    dword  m_B0;                 // +0x0B0 echo 3010 flag
    ADDRESS_MAKER_DATA m_data;   // +0x0B4 .. +0x0FB
};

// One field of an islands_x.idf record: a 32-bit id, a 64-byte name and a
// 64-byte value (132 bytes total).
struct IDF_FIELD
{
    dword id;              // +0x00
    char  name[0x40];      // +0x04
    char  value[0x40];     // +0x44
};

struct IDF_CACHE_ENTRY
{
    dword     count;       // +0x00
    IDF_FIELD fields[32];  // +0x04
};

// The islands_x.idf reader used by LoadIslands: a local 0x222C0-byte object
// with a 32-record read cache and an offset/id index.
class IDF_FILE
{
public:
    IDF_FILE();
    virtual ~IDF_FILE();
    virtual int Load(const char * fileName);

    void         Close();
    dword        ReadIndex();
    BOOL         ReadRecord(int index);
    const char * GetField(int index, char * name);

    dword          m_04;            // +0x004 header dword 0
    int            m_count;         // +0x008 record count
    dword          m_0C;            // +0x00C header dword 2
    dword          m_fieldCount;    // +0x010 current record field count
    IDF_FIELD      m_fields[32];    // +0x014 .. +0x1093 current record
    dword          m_cacheEnabled;  // +0x1094
    long           m_cacheCount;    // +0x1098
    long           m_cacheNext;     // +0x109C
    dword          m_cacheIndex[32];// +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[32];    // +0x1120 .. +0x2219F
    HANDLE         m_file;          // +0x221A0
    long           m_current;       // +0x221A4
    dword          m_221A8;         // +0x221A8 (unused)
    char           m_filename[0x104]; // +0x221AC .. +0x222AF
    dword *        m_offsets;       // +0x222B0
    dword *        m_ids;           // +0x222B4
    dword          m_222B8;         // +0x222B8 (unused)
    dword          m_fieldIndex;    // +0x222BC last GetField match
};

#endif

#ifndef _ENGINE_VIEWS_H_
#define _ENGINE_VIEWS_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "cvector.h"

#define KEY_TABLE_ENTRY_CAPACITY 96

struct RENDER_NODE
{
    byte unk_00[0x08];
    dword kind;
    CVECTOR pos;
    byte unk_18[0x0C];
    CVECTOR color;
    float m_scale;
    float m_exponent;
};

class KEY_TABLE
{
public:
    KEY_TABLE();
    int Load();
    dword Find(dword type, dword code);

    char m_fileName[MAX_PATH];

    struct KEY_ENTRY
    {
        dword m_type;
        dword m_defaultKey;
        dword m_defaultAltKey;
        dword m_primaryKey;
        dword m_secondaryKey;
    } m_entries[KEY_TABLE_ENTRY_CAPACITY];
};

#endif

#ifndef _ENGINE_VIEWS_H_
#define _ENGINE_VIEWS_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "cvector.h"

// Render node returned by the context-2 service of CANNON/FORT_CANNON.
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

// Key table returned by the dispatch event 3028 (0x104 prefix plus 96
// 0x14-byte entries).  CORE also uses the prefix as the controls.ini path.
class KEY_TABLE
{
public:
    KEY_TABLE();
    int Load();
    dword Find(dword type, dword code);

    char m_fileName[0x104];

    struct KEY_ENTRY
    {
        dword m_type;
        dword m_defaultKey;
        dword m_defaultAltKey;
        dword code1;
        dword code2;
    } m_entries[96];
};

#endif

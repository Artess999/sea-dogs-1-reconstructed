#ifndef _ENTITY_BASE_H_
#define _ENTITY_BASE_H_

#include "d_types.h"

class PLAYER;

struct ENTITY_BASE_FIELDS
{
    dword m_id;
    dword m_serviceId;
    dword m_flags;
    long m_handle;
    dword m_configId;
    dword m_active;
    dword unk_1C;
    dword m_refId;
    dword unk_24;
    dword m_level;
    byte pad_02C[0x08];
    long m_linkId;
    byte pad_038[0x08];
    dword m_categoryFlags;
    byte pad_044[0x0C];
    PLAYER *m_owner;
    byte pad_054[0x28];
    dword unk_7C;
    byte pad_080[0x04];
};

#endif

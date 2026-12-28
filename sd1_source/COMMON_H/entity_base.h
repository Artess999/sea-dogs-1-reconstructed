#ifndef _ENTITY_BASE_H_
#define _ENTITY_BASE_H_

#include "d_types.h"

class PLAYER;

// Shared entity base-prefix fields (+0x004..+0x083). The same field sequence
// as the leading prefix of GAME_ENTITY; Entity-derived classes that do not
// derive from GAME_ENTITY inherit this as a second non-polymorphic base so the
// common id/service/flags/handle/owner slots exist once with the same offsets.
struct ENTITY_BASE_FIELDS
{
    dword m_id;             // +0x004 entity id
    dword m_serviceId;      // +0x008 engine service id
    dword m_flags;          // +0x00C object flags
    long m_handle;          // +0x010 model/light/context handle
    dword m_configId;       // +0x014
    dword m_active;         // +0x018 active flag (1 after construction)
    dword unk_1C;           // +0x01C
    dword m_refId;          // +0x020 related entity id (owner/attached/camera target)
    dword unk_24;           // +0x024
    dword m_level;          // +0x028 hierarchy level / level offset
    byte pad_02C[0x08];     // +0x02C .. +0x033
    long m_linkId;          // +0x034 linked entity id (owner/target/trace filter)
    byte pad_038[0x08];     // +0x038 .. +0x03F
    dword m_categoryFlags;  // +0x040 entity category/state word
    byte pad_044[0x0C];     // +0x044 .. +0x04F
    PLAYER *m_owner;        // +0x050 owning game object / player state pointer
    byte pad_054[0x28];     // +0x054 .. +0x07B
    dword unk_7C;           // +0x07C
    byte pad_080[0x04];     // +0x080 .. +0x083
};

#endif

#ifndef _GAME_ENTITY_H_
#define _GAME_ENTITY_H_

#include <windows.h>
#include "d_types.h"
#include "game_vector.h"
#include "cvector.h"
#include "entity.h"

class PLAYER;

// The v1 world-entity base (0x158 bytes): the nine Entity slots followed by
// SetValue (slot 9) and SetAllValues (slot 10), and the shared entity prefix
// fields used by the effect, entity and render modules. Concrete module entity
// classes derive from GAME_ENTITY and append their own fields at +0x158.
class GAME_ENTITY : public Entity
{
public:
    GAME_ENTITY();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;            // +0x004 entity id
    dword m_serviceId;     // +0x008 engine service id
    dword m_flags;         // +0x00C object flags
    long m_handle;         // +0x010 model/light/context handle
    dword m_configId;      // +0x014
    dword m_active;        // +0x018 active flag (1 after construction)
    dword unk_1C;          // +0x01C
    dword m_refId;         // +0x020 related entity id (owner/attached/camera target)
    dword unk_24;          // +0x024
    dword m_level;         // +0x028 hierarchy level / level offset
    byte pad_02C[0x08];    // +0x02C .. +0x033
    long m_linkId;         // +0x034 linked entity id (owner/target/trace filter)
    byte pad_038[0x08];    // +0x038 .. +0x03F
    dword m_categoryFlags;  // +0x040 entity category/state word
    byte pad_044[0x0C];    // +0x044 .. +0x04F
    PLAYER *m_owner;       // +0x050 owning game object / player state pointer
    byte pad_054[0x28];    // +0x054 .. +0x07B
    dword unk_7C;          // +0x07C
    byte pad_080[0x04];    // +0x080 .. +0x083
    GAME_MATRIX m_matrix;  // +0x084 .. +0x0C3 row-vector 4x4 transform
    byte pad_0C4[0x20];    // +0x0C4 .. +0x0E3
    float unk_E4;          // +0x0E4
    byte pad_0E8[0x1C];    // +0x0E8 .. +0x103
    GAME_VECTOR m_angles;  // +0x104 .. +0x10F orientation / view angles
    CVECTOR m_boundsA;     // +0x110 .. +0x11B bounds vector A (min / offset)
    CVECTOR m_boundsB;     // +0x11C .. +0x127 bounds vector B (max / size)
    CVECTOR unk_128;       // +0x128 .. +0x133 bounds vector tail

    union
    {
        float m_radius;     // +0x134 bounds/scale radius
        dword m_syncState;  // +0x134 DAMAGE sync state word
    };

    dword m_secondHandle;  // +0x138 secondary resource handle (ReleaseLoadedResource)
    dword unk_13C;  // +0x13C

    union
    {
        float m_value[6];  // +0x140 .. +0x157 six float value slots
        dword m_bits[6];   // raw bit view used by the dword parameter modules

        struct
        {
            GAME_VECTOR m_pos;  // +0x140 .. +0x14B position
            GAME_VECTOR m_dir;  // +0x14C .. +0x157 direction / Euler angles
        };
    };
};

#endif

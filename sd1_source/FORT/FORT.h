#ifndef _FORT_H_
#define _FORT_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "log.h"

struct FORT_EVENT_DATA;
struct FORT_HANDLE_OBJECT;
struct FORT_TARGET_GROUP;
struct FORT_POINT;

// The object returned by the 0xBC5 event: the game date at +0xF0..+0xF8
// feeds the target key.
struct FORT_EVENT_DATA
{
    byte unk_00[0xF0];  // +0x000 .. +0x0EF
    dword day;          // +0x0F0
    dword month;        // +0x0F4
    dword year;         // +0x0F8
};

// The object returned by v40(handle); +0x20 holds the owning entity id.
struct FORT_HANDLE_OBJECT
{
    byte unk_00[0x20];  // +0x00 .. +0x1F
    dword m_owner;      // +0x20
};

struct FORT_SYSTEMDATA
{
    char pad0[0x4F8];   // +0x000 .. +0x4F7
    char name[0x20];    // +0x4F8 .. +0x517
    dword hullMax;      // +0x518
    dword hullCur;      // +0x51C
    float hullRatio;    // +0x520
    char pad1[0x29C];   // +0x524 .. +0x7BF
    dword unk_7C0;      // +0x7C0 cleared for a fresh fort
    char pad2[0x38];    // +0x7C4 .. +0x7FB
    dword targets[16];  // +0x7FC .. +0x83B
};

struct FORT_HIT
{
    int group;  // +0x00
    int point;  // +0x04
};

struct FORT_RECORD
{
    int id;              // +0x00 (object +0x16C)
    dword key;           // +0x04
    int count;           // +0x08
    FORT_HIT hits[128];  // +0x0C .. +0x40B
};

// One entry of a group's point array (0x28 bytes stride).
struct FORT_POINT
{
    float x;            // +0x00
    float y;            // +0x04
    float z;            // +0x08
    byte unk_0C[0x08];  // +0x0C .. +0x13
    dword unk_14;       // +0x14
    dword unk_18;       // +0x18
    byte unk_1C[0x0C];  // +0x1C .. +0x27
};

// The group object returned by v21; its point count is at +0x08.
struct FORT_TARGET_GROUP
{
    byte unk_00[0x08];  // +0x00 .. +0x07
    int count;          // +0x08
};

// Message layout for hit event type 0x19 (payload starts right after the
// 16-byte head; same field layout as the SHIP hit-event payload).
struct FORT_MESSAGE_19
{
    MESSAGE_HEAD head;  // +0x00
    dword hitParam0;    // +0x10
    float hitX;         // +0x14
    float hitY;         // +0x18
    float hitZ;         // +0x1C
    dword hitParam4;    // +0x20
    float unk_24;       // +0x24
    float unk_28;       // +0x28
    dword dirX;         // +0x2C
    dword dirY;         // +0x30
    dword dirZ;         // +0x34
    dword hitKind;      // +0x38
    dword ownerEntityId;  // +0x3C
    float damageScale;    // +0x40
};

// Message layout for type 0xF0AA (shot position and yaw direction).
struct FORT_MESSAGE_AA
{
    MESSAGE_HEAD head;  // +0x00
    float x;            // +0x10
    float y;            // +0x14
    float z;            // +0x18
    float sinYaw;       // +0x1C
    float cosYaw;       // +0x20
};

class FORT_BASE : public Entity
{
public:
    FORT_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword delta, dword viewIndex);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(float value0, float value1, float value2, float value3, float value4, float value5);

    dword m_id;                     // +0x004
    dword unk_08;                   // +0x008
    dword m_flags;                  // +0x00C
    long m_handle;                  // +0x010
    dword unk_14;                   // +0x014
    dword unk_18;                   // +0x018 set to 1 by the constructor
    char pad0[0x0C];                // +0x01C .. +0x027
    dword m_level;                  // +0x028 level passed when spawning child entities
    char pad1[0x08];                // +0x02C .. +0x033
    dword m_ownerId;                // +0x034 owning/parent entity id
    char pad2[0x08];                // +0x038 .. +0x03F
    dword unk_40;                   // +0x040 set to 8; entity category flag not read here
    char pad3[0x0C];                // +0x044 .. +0x04F
    FORT_SYSTEMDATA *m_systemData;  // +0x050
    char pad4[0x30];                // +0x054 .. +0x083
    float m_matrix[16];             // +0x084 .. +0x0C3
    char pad5[0x40];                // +0x0C4 .. +0x103
    dword unk_104[3];               // +0x104 .. +0x10F zeroed by the constructor
    char pad6[0x30];                // +0x110 .. +0x13F
    float m_value[6];               // +0x140 .. +0x157
};

class FORT : public FORT_BASE
{
public:
    virtual ~FORT()
    {
        if (m_damageHandle != -1)
            m_api->DeleteEntity((dword)m_damageHandle);
        if (m_smokeHandle != -1)
            m_api->DeleteEntity((dword)m_smokeHandle);
    }

    virtual dword Init(void *_API);
    virtual dword Execute(dword Time);
    virtual dword Realize(dword delta, dword viewIndex);
    virtual dword ProcessMessage(LPBYTE pData);

    void FindTarget(float shellPosX, float shellPosY, float shellPosZ, float dirYawSin, float dirYawCosine);
    char UpdateTarget(dword packedTarget, int index);
    void CollectTargets(int index, float x, float y, float z);
    void ReleaseTargets(int index);

    VAPI *m_api;                // +0x158
    SERVICE *m_meshService;     // +0x15C context-2 model/group service
    SOUND_API *m_soundService;  // +0x160 context-3 sound service
    long m_damageHandle;        // +0x164 "damage" entity handle
    long m_smokeHandle;         // +0x168 "smoke" entity handle
    FORT_RECORD m_records[16];  // +0x16C .. +0x422B
};

#endif

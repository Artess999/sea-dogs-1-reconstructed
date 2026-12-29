#ifndef _LINKER_H_
#define _LINKER_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// LINKER.dll: a pivot that keeps one node attached to another node's matrix.
// Two classes, as in MODEL: the default base (the 9 Entity slots plus the two
// value setters, object prefix 0x158) and the instance the factory returns
// (overrides Init, Execute and ProcessMessage, object 0x178).
// 0x10) and the translation at +0x84.
struct LINKER_MATRIX
{
    int m_count;          // +0x00
    int m_unk_04;         // +0x04
    int m_frameBase;      // +0x08
    int m_keyOffset;      // +0x0C
    float m_radius;       // +0x10
    float m_centerX;      // +0x14
    float m_centerY;      // +0x18
    float m_centerZ;      // +0x1C
    dword m_flags;        // +0x20
    byte m_pad24[0x30];   // +0x24 .. +0x53
    float m00, m01, m02;  // +0x54
    char m03[4];
    float m10, m11, m12;  // +0x64
    char m13[4];
    float m20, m21, m22;  // +0x74
    char m23[4];
    float x, y, z;  // +0x84
};

// Typed cursor over the 0x0E payload starting at message->reserved: two dwords
// followed by the three-float local offset.

class LINKER : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(LPBYTE pData);

    void Update();

    long m_nodeId;        // +0x158 node id from the message
    long m_texture;       // +0x15C texture/frame handle from the node
    long m_frameIndex;    // +0x160 frame index from the message
    CVECTOR m_offset;     // +0x164 .. +0x16F local offset
    void *m_api;          // +0x170 api pointer
    SERVICE *m_service;   // +0x174
};

#endif

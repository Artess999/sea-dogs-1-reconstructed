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
    char pad_054[0x54];
    float m00, m01, m02;  // +0x54
    char pad_064[4];
    float m10, m11, m12;  // +0x64
    char pad_074[4];
    float m20, m21, m22;  // +0x74
    char pad_084[4];
    float x, y, z;  // +0x84
};

// The engine node vapi slot 0xA0 resolves: its texture/frame id at +0x10.
struct LINKER_NODE
{
    char pad_000[0x10];  // +0x00 .. +0x0F
    long m_texture;      // +0x10 texture/frame handle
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

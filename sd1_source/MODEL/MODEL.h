#ifndef _MODEL_H_
#define _MODEL_H_

#include "d_types.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// MODEL.dll: a renderable model instance. The module owns two classes: the
// default base (the same 9 Entity slots plus two value setters) and the
// instance the factory returns, which overrides Init, ProcessMessage and
// CreateState. Object size is 0x160.
// reserved word at +0x10, three floats at +0x14, one gap word and three more
// floats at +0x24. Type 0x1A hands the caller the second float (pos.y); type
// 0x1B copies the two three-float blocks.

class MODEL : public GAME_ENTITY
{
public:
    virtual BOOL Init(void *api);
    virtual long ProcessMessage(LPBYTE pData);
    virtual dword CreateState(dword state, dword mode);

    void *m_api;         // +0x158
    SERVICE *m_service;  // +0x15C
};

#endif

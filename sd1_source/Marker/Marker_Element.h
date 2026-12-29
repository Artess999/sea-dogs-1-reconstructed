#ifndef _MARKER_ELEMENT_H_
#define _MARKER_ELEMENT_H_

#include "d_types.h"
#include "game_entity.h"
#include "face.h"
#include "vapi.h"
#include "service.h"

class MARKER_ELEMENT
{
public:
    MARKER_ELEMENT();
    virtual ~MARKER_ELEMENT();

    void Spawn(dword id);
    void Kill();
    void Realize(float delta);
    void UpdatePosition();
    float GetOffset();

    VAPI *m_api;
    SERVICE *m_service;
    char m_dead;
    dword m_target;
    float m_offset;
    float m_angle;
    float m_life;
    float m_speed;
    float m_baseY;
    SPRITE_TRAIL_VERTEX m_vertex;
};

#endif

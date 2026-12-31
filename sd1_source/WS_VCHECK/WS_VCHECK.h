#ifndef _WS_VCHECK_H_
#define _WS_VCHECK_H_

#include "d_types.h"
#include "ui_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

class WS_VCHECK : public Entity
{
public:
    virtual BOOL Init(void *api);
    virtual long Realize(dword deltaTime, long viewportCode);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    void DrawList();
    void Layout(long index);

    dword m_id;
    dword m_unused08;
    dword m_visible;
    char m_pad[0x74];
    VAPI *m_api;
    SERVICE *m_service;
    TEXTURED_FACE m_face[6];
    long m_font;
    long m_fontDim;
    long m_count;
    long m_current;
    byte m_data[64][0x40];
    RECT_F m_pos[64];
    byte m_checked[64];
    RECT_F m_area;
    RECT_F m_clip;
    float m_rowHeight;
    void *m_bg;
    dword m_flags;
    long m_texture;
    float m_lastWidth;
    dword m_target;
    void *m_handle;
};

#endif

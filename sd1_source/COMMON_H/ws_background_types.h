#ifndef _WS_BACKGROUND_TYPES_H_
#define _WS_BACKGROUND_TYPES_H_

#include <windows.h>
#define WS_BACKGROUND_SCREEN_SIZE_COMPONENT_COUNT 2
#include "d_types.h"
#include "ui_types.h"
#include "face.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define BACKGROUND_BAND_COUNT 8

struct ENGINE_FONT_DATA;

class XW_WIDGET : public Entity
{
public:
    dword m_id;
    dword m_unused08;
    dword m_visible;
};

class WS_BACKGROUND : public XW_WIDGET
{
public:
#ifdef WS_BACKGROUND_HAS_CTOR
    WS_BACKGROUND();
#endif
    virtual BOOL Init(void *api);
    virtual long Realize(dword deltaTime, long viewportCode);
    virtual long ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    void DrawBorders();
    void DrawFrame();
    void Faces(dword, float height);
    void QuadInit();
    void QuadBand();
    void DrawQuads();

    char m_pad[0x0C];
    long m_level;
    char m_pad2[0x64];
    VAPI *m_api;
    SERVICE *m_service;
    long m_width;
    long m_height;
    long m_texture0;
    long m_texture1;
    long m_texture2;
    RECT_F m_area;
    TEXTURED_FACE m_face[TEXTURED_QUAD_FACE_COUNT];
    TEXTURED_FACE m_face2[TEXTURED_QUAD_FACE_COUNT];
    TEXTURED_FACE m_face3[TEXTURED_QUAD_FACE_COUNT];
    long m_font;
    char m_text[UI_WIDGET_TEXT_CAPACITY];
    long m_border;
    TEXTURED_FACE m_quad[BACKGROUND_BAND_COUNT][TEXTURED_QUAD_FACE_COUNT];
    float m_k;
    long m_textOn;
    dword m_flags;
    long m_altTexture;
    long m_current;
    long m_enabled;
    ENGINE_FONT_DATA *m_widget;
};

#undef WS_BACKGROUND_HAS_CTOR

#endif

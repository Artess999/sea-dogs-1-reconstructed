#ifndef _WSPOPUP_H_
#define _WSPOPUP_H_

#include <windows.h>
#define WSPOPUP_SCREEN_SIZE_COMPONENT_COUNT 2
#include "d_types.h"
#include "camera.h"
#include "path.h"
#include "face.h"
#include "panel.h"
#include "idf_reader.h"
#include "api2d.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define WSPOPUP_ITEM_COUNT 16
#define WSPOPUP_ITEM_TEXT_CAPACITY 1024
#define WSPOPUP_FONT_NAME_CAPACITY 256

#define WSPOPUP_FONT_ENTRY_COUNT 195
int __fastcall WSPopupFontInit(void *api2d);
void __fastcall WSPopupFontSetMode(int mode);
void __stdcall WSPopupFontSetScale(float sx, float sy);

struct WSPOPUP_FONT_ENTRY
{
    HGDIOBJ handle;
    byte unk_04[0xD08];
};

class WSPOPUP_FONT
{
public:
    WSPOPUP_FONT(VAPI *api, void *api2d);
    ~WSPOPUP_FONT();

    VAPI *m_api;
    API2D *m_api2d;
    int m_surface;
    dword m_dc;
    long unk_10;
    float m_scale;
    long unk_18;
    long unk_1C;
    long unk_20;
    long m_avgR;
    long m_avgG;
    long m_avgB;
    long m_hasAvg;
    LOCALIZED_PATH *m_path;
    byte unk_38[0x108];
    WSPOPUP_FONT_ENTRY m_entries[WSPOPUP_FONT_ENTRY_COUNT];
    byte m_unk_tail[0xC04];
    int m_count;
};

class WSPOPUP : public Entity, public ENTITY_BASE_FIELDS
{
public:
    WSPOPUP();

    virtual ~WSPOPUP()
    {
        unk_4184 = -1;
        if (m_font >= 0 && m_api)
        {
            m_api->ReleaseFontPage(m_font);
        }
        if (m_fontObj)
            delete m_fontObj;
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long);
    virtual long ProcessMessage(LPBYTE pData);

    void Draw();
    int CheckScroll();
    void UpdateScroll(dword delta);
    void SetScroll(int dir);
    dword InitResources();

    VAPI *m_api;
    SERVICE *m_service;
    API2D *m_api2d;
    long unk_90;
    long m_ready;
    long unk_98;
    long m_screenW;
    long m_screenH;
    long unk_A4;
    RECT_F m_rect;
    byte unk_B8[0xC0];
    long unk_178;
    long m_font;
    long m_count;
    char m_items[WSPOPUP_ITEM_COUNT][WSPOPUP_ITEM_TEXT_CAPACITY];
    long unk_4184;
    long unk_4188;
    long m_countdownEnabled;
    long m_countdown;
    long m_enabled;
    long m_windowScale;
    byte unk_419C[0x40];
    dword m_color;
    long m_lineHeight;
    long m_fontHeight;
    char m_fontName[WSPOPUP_FONT_NAME_CAPACITY];
    WSPOPUP_FONT *m_fontObj;
    byte unk_42EC[0x18];
    float m_scrollX;
    float m_scrollY;
    float m_velX;
    float m_velY;
    long m_scrollState;
    long m_scrollMode;
    long m_timeNeg;
    long m_timePos;
    long m_scrollNotify;
    long m_panelTexture;
    PANEL m_panel;
    RECT m_panelRect;
};

class WSPOPUP2 : public WSPOPUP
{
public:
    virtual BOOL Init(void *api);
};

#endif

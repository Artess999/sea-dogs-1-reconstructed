#ifndef _WS_EDITSTRING_H_
#define _WS_EDITSTRING_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

#define WS_EDITSTRING_TEXT_CAPACITY 4096
#define WS_EDITSTRING_VISIBLE_TEXT_CAPACITY 512
#define WS_EDITSTRING_SCREEN_SIZE_COMPONENT_COUNT 2
#define WS_EDITSTRING_TEXT_WIDTH_PADDING 18

class PLAYER;

class WS_EDITSTRING : public Entity
{
public:
    WS_EDITSTRING();
    virtual ~WS_EDITSTRING()
    {
        if (m_bg > 0 && m_api)
        {
            (VAPI_SEND_COMMAND_OF(m_api))(m_api, MSG_ENGINE_DELETE_ENTITY, 0, (dword)m_bg, 0);
        }
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    void Layout();
    void AdjustScroll();
    void InsertChar(dword ch);
    void KeyPress(dword key);

    dword m_id;
    dword unk_08;
    dword m_visible;
    long m_handle;
    dword m_configId;
    dword m_active;
    dword unk_1C;
    dword m_refId;
    dword unk_24;
    dword m_type;
    byte pad_02C[0x08];
    long m_linkId;
    byte pad_038[0x08];
    dword m_categoryFlags;
    byte pad_044[0x0C];
    PLAYER *m_owner;
    byte pad_054[0x28];
    dword unk_7C;
    byte pad_080[0x04];
    VAPI *m_api;
    SERVICE *m_service;
    char m_text[WS_EDITSTRING_TEXT_CAPACITY];
    long m_scroll;
    long m_cursor;
    long m_font;
    long m_inputMode;
    long m_limit;
    long m_caretOn;
    long m_editActive;
    long m_allSelected;
    long m_inside;
    dword m_flags;
    RECT_F m_clip;
    float m_scale;
    long m_enabled;
    long unk_10CC;
    long m_ready;
    long m_size[WS_EDITSTRING_SCREEN_SIZE_COMPONENT_COUNT];
    long unk_10DC;
    RECT_F m_rect;
    long unk_10F0;
    dword m_target;
    long m_bg;
    void *m_notifyHandle;
};

#endif

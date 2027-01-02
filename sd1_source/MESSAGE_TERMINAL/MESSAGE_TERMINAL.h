#ifndef _MESSAGE_TERMINAL_H_
#define _MESSAGE_TERMINAL_H_

#include "d_types.h"
#include "face.h"
#include "panel.h"
#include "entity.h"
#include "engine_views.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "log.h"

class PLAYER;

#define MESSAGE_TERMINAL_TEXT_LINE_COUNT 3
#define MESSAGE_TERMINAL_TEXT_CAPACITY 256

class MESSAGE_TERMINAL : public Entity
{
public:
    MESSAGE_TERMINAL();
    virtual ~MESSAGE_TERMINAL();

    virtual BOOL Init(void *_API);
    virtual long Execute(dword delta);
    virtual long Realize(dword DeltaTime, long viewport_code);
    virtual long ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pMData);

    dword m_id;
    dword m_serviceId;
    dword m_flags;
    long m_handle;
    dword m_configId;
    dword m_active;
    dword unk_1C;
    dword m_refId;
    dword unk_24;
    dword m_level;
    byte pad_02C[0x08];
    long m_linkId;
    byte pad_038[0x08];
    dword m_categoryFlags;
    byte pad_044[0x0C];
    PLAYER *m_player;
    byte pad_054[0x28];
    dword unk_7C;
    byte pad_080[0x04];
    VAPI *m_api;
    void *m_event;
    SERVICE *m_renderService;
    SOUND_API *m_secondaryService;
    long m_font;
    PANEL m_panel0;
    PANEL m_panel1;
    PANEL m_panel2;
    PANEL m_panel3;
    RECT m_mainRect;
    RECT m_extensionRect;
    char m_textLines[MESSAGE_TERMINAL_TEXT_LINE_COUNT][MESSAGE_TERMINAL_TEXT_CAPACITY];
    long m_lineCount;
    long m_visible;
    PLAYER *m_statePlayer;
    long m_keyDown;
    long m_textHeight;
};

#endif

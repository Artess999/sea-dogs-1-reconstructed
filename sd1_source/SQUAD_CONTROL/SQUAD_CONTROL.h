#ifndef _SQUAD_CONTROL_H_
#define _SQUAD_CONTROL_H_

#include "engine_config.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "path.h"
#include "face.h"
#include "idf_reader.h"
#include "log.h"
#include "entity.h"
#include "game_entity.h"
#include "player_types.h"
#include "engine_views.h"
#include "message.h"
#include "service.h"
#include "sound_api.h"
#include "vapi.h"
#include "ui_globals.h"

#define SQUAD_GLASS_COUNT 3
#define SQC_ENTRY_CAPACITY 256

#define SQC_ICON_BAR_COUNT 3
#define SQC_RENDER_STATE_COUNT 4

#define SQUAD_CONTROL_FORMAT_CAPACITY 256
#define SQUAD_CONTROL_TEXT_CAPACITY 32
#define SQUAD_CONTROL_CLASS_CAPACITY 32
#define SQUAD_CONTROL_MESSAGE_CAPACITY 260

#define SQUAD_CONTROL_INI_DEFAULT_VALUE_CAPACITY 12
#define SQUAD_CONTROL_PATH_PREFIX_CAPACITY 4
#define SQUAD_CONTROL_PATH_SUFFIX_CAPACITY 16

#define SQUAD_ICON_FACE_COUNT 12
enum SQUAD_COMMAND
{
    SQUAD_COMMAND_SEA_MAP = 0,
    SQUAD_COMMAND_LAND = 1,
    SQUAD_COMMAND_BOARDING = 2,
    SQUAD_COMMAND_SAIL_TO = 3,
    SQUAD_COMMAND_ASSAULT = 4,
    SQUAD_COMMAND_COUNT = 5
};

enum SQUAD_ACTION
{
    SQUAD_ACTION_FOLLOW_ME = 0,
    SQUAD_ACTION_DESTROY = 1,
    SQUAD_ACTION_CAPTURE = 2,
    SQUAD_ACTION_RUN_AWAY = 3,
    SQUAD_ACTION_COUNT = 4
};

enum SQUAD_CAPACITY
{
    SQUAD_TEXT_CAPACITY = 128
};

struct SQC_ICON_BAR
{
    int m_topOffset;
    int m_bottomOffset;
    float m_uvTop;
    float m_uvBottom;
    float m_value;
};

class SQC_DISPATCH
{
public:
    VAPI_DISPATCH_TABLE *m_table;

    void Cmd(dword cmd, dword destination, dword source, void *fmt)
    {
        m_table->Send_Command(this, cmd, destination, source, (char *)fmt);
    }

    dword Event(dword cmd, dword destination, dword source, char *fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        dword result = (dword)m_table->Send_Message(this, cmd, destination, source, fmt, args);
        va_end(args);
        return result;
    }

    dword EventArgs(dword cmd, dword destination, dword source, ...)
    {
        va_list args;
        va_start(args, source);
        dword result = (dword)((long(__cdecl *)(SQC_DISPATCH *, dword, dword, dword, ...))m_table->Send_Message)(
            this, cmd, destination, source);
        va_end(args);
        return result;
    }
};

class SQC_QUAD
{
public:
    SQC_QUAD();
    void SetColor(dword color);
    int Setup(int texture, RECT rect, SERVICE *service);
    int SetupEx(int texture, RECT rect, SERVICE *service, RECT texRect, RECT srcRect);
    void SetRect(const RECT *rect);
    void Draw();

    SERVICE *m_service;
    TEXTURED_FACE m_faces[TEXTURED_QUAD_FACE_COUNT];
    long m_texture;
    RECT m_rect;
    RECT m_texRect;
    RECT m_srcRect;
};

class ICON_HP
{
public:
    ICON_HP();
    int Setup(int texture, RECT rect, RECT texRect, SERVICE *service);
    int SetupEx(PLAYER *ship, int texture, RECT rect, SERVICE *service, RECT texRect, RECT srcRect);
    void SetRect(const RECT *rect);
    void Realize();
    void Update();
    void SetState(BOOL _state);
    void Flash(BOOL set_new);

    SERVICE *m_service;
    dword m_flashOn;
    dword m_healthChecks;
    dword m_flashTimer;
    TEXTURED_FACE m_faces[SQUAD_ICON_FACE_COUNT];
    long m_texNormal;
    long m_texDisabled;
    RECT m_rect;
    RECT m_texRect;
    RECT m_srcRect;
    PLAYER *m_owner;
    SQC_ICON_BAR m_bars[SQC_ICON_BAR_COUNT];
    dword m_state;
};

class SQC_SHIP_INFO
{
public:
    SQC_SHIP_INFO();
    ~SQC_SHIP_INFO();
    int Init(VAPI *api, SERVICE *service);
    void SetSystem(PLAYER *system);
    void Draw(RECT *rect);
    void SetFormat(const char *text);

    VAPI *m_api;
    SERVICE *m_service;
    char m_format[SQUAD_CONTROL_FORMAT_CAPACITY];
    PLAYER *m_system;
    SQC_QUAD m_quad;
    long m_texture;
    long m_font;
    byte pad_20C[0x18];
};

class SQC_ACTION_ICON
{
public:
    SQC_ACTION_ICON();
    int Setup(VAPI *api, SERVICE *service, const char *name);
    dword SetActive(dword active);
    void Draw(RECT *rect);

    VAPI *m_api;
    SERVICE *m_service;
    dword unk_08;
    SQC_QUAD m_quad;
    dword m_active;
    long m_texNormal;
    long m_texActive;
    byte pad_110[0x10];
};

class SQC_COMMAND
{
public:
    SQC_COMMAND();
    ~SQC_COMMAND();
    int Setup(VAPI *api, SERVICE *service);
    dword SetText(const char *text);
    void Draw(RECT *rect);

    VAPI *m_api;
    SERVICE *m_service;
    dword unk_08;
    SQC_QUAD m_quad;
    dword m_visible;
    long m_texture;
    long m_font;
    byte pad_110[0x14];
    char m_text[SQUAD_CONTROL_TEXT_CAPACITY];
    dword m_textWidth;
};

class SQC_ENTRY;

class SQC_SHIP_DATA
{
public:
    SQC_SHIP_DATA();
    ~SQC_SHIP_DATA();
    int Init(PLAYER *ship, SERVICE *service, VAPI *api);
    int Draw(RECT *rect);
    dword SetSelected(dword selected);

    SERVICE *m_service;
    VAPI *m_api;
    PLAYER *m_ship;
    SQC_QUAD m_quad1;
    SQC_QUAD m_quad2;
    SQC_QUAD m_quad3;
    byte pad_2F4[0x10];
    dword m_selected;
    long m_font;
    dword unk_30C;
    char m_class[SQUAD_CONTROL_CLASS_CAPACITY];
    dword m_redHighlight;
    int m_actionIndex;
    PLAYER *m_target;
};

class SQC_ENTRY
{
public:
    PLAYER *m_ship;
    long m_shipId;
    dword m_active;
    dword unk_00C[3];
    SQC_QUAD m_quad;
    ICON_HP m_icon;
    SQC_SHIP_DATA m_data;
};

class SQUAD_CONTROL : public Entity
{
public:
    ~SQUAD_CONTROL()
    {
    }

    virtual BOOL Init(void *_API);
    virtual long Execute(dword DeltaTime);
    virtual long Realize(dword DeltaTime, long viewport_code);
    virtual long ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pMData);

    void ADD_sco(long engine_id);
    void ADDALL_sco();
    void DELALL_sco();
    int DEL_sco(long engine_id);
    void ActivateSelection();
    int CountInactive();
    int CycleActionNext();
    int CycleActionPrev();
    int CycleCommandNext();
    int CycleCommandPrev();
    int UpdateCommandState();
    int SelectNextShip();
    int SelectOtherPrev();
    int FindPlayerIndex();
    int SetSquadActive(int active);

    dword m_id;
    dword m_serviceId;
    dword m_flags;
    byte pad_10[0x40];
    PLAYER *m_playerShip;
    byte pad_54[0x30];
    VAPI *m_api;
    SQC_DISPATCH *m_dispatch;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
    int m_shipCount;
    SQC_ENTRY m_entries[SQC_ENTRY_CAPACITY];
    int m_uiMode;
    int m_rebuildList;
    int unk_658A0;
    SQC_SHIP_INFO m_shipInfo;
    SQC_ACTION_ICON m_actionIcons[SQUAD_ACTION_COUNT];
    SQC_ACTION_ICON m_commandIcons[SQUAD_COMMAND_COUNT];
    SQC_COMMAND m_command;
    SQC_QUAD m_quadTime;
    SQC_QUAD m_quadInfo;
    dword m_currentShip;
    int m_selectedIndex;
    int m_commandIndex;
    int unk_6682C;
    int m_showCommand;
    int m_hasSpyglass;
    int m_viewMode;
    dword m_markerHandle;
    dword m_hideInterface;
};

extern char g_textBuffer[SQUAD_CONTROL_MESSAGE_CAPACITY];
extern char g_iniDefaultString[SQUAD_CONTROL_INI_DEFAULT_VALUE_CAPACITY];
extern char g_actionText[SQUAD_ACTION_COUNT][SQUAD_TEXT_CAPACITY];
extern char g_commandText[SQUAD_COMMAND_COUNT][SQUAD_TEXT_CAPACITY];
extern char g_pathPrefix[SQUAD_CONTROL_PATH_PREFIX_CAPACITY];
extern char g_pathSuffix[SQUAD_CONTROL_PATH_SUFFIX_CAPACITY];
extern char *g_monthNames[GAME_MONTH_COUNT];
extern char *g_actionNames[SQUAD_ACTION_COUNT];
extern char *g_commandNames[SQUAD_COMMAND_COUNT];
extern char *g_glassNames[SQUAD_GLASS_COUNT];

const char *__fastcall SQC_FindChar(const char *text, const char *substring);
const char *__fastcall SQC_SkipToChar(const char *text, char *out, const char *stop);

__declspec(dllexport) Entity *CreateEntity(char *name);

#endif

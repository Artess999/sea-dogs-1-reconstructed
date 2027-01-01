#ifndef _DIALOG_TERMINAL_H_
#define _DIALOG_TERMINAL_H_

#include <windows.h>
#include "d_types.h"
#include "path.h"
#include "face.h"
#include "idf_reader.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "service.h"
#include "api2d.h"
#include "vapi.h"

#define DIALOG_TERMINAL_TAG_SEPARATOR_COUNT 4

#define DIALOG_TERMINAL_NODE_COUNT 256
#define DIALOG_TERMINAL_CHAR_WIDTH_COUNT 256
#define DIALOG_TERMINAL_TEXTURE_COUNT 4
#define DIALOG_TERMINAL_STATE_COUNT 3

#define DIALOG_TERMINAL_LINE_COUNT 25
#define DIALOG_TERMINAL_LINE_TEXT_CAPACITY 384
#define DIALOG_TERMINAL_LINE_RECORD_COUNT 16
#define DIALOG_TERMINAL_MESSAGE_TEXT_CAPACITY 260
#define DIALOG_TERMINAL_TEXT_CAPACITY 256
#define DIALOG_TERMINAL_EMPTY_STRINGS_CAPACITY 16
#define DIALOG_TERMINAL_INI_DEFAULT_VALUE_CAPACITY 28

#define DIALOG_TERMINAL_FACE_COUNT 12
class DT_QUAD
{
public:
    void Setup(RECT_F rect);

    TEXTURED_FACE m_face[TEXTURED_QUAD_FACE_COUNT];
};

struct DT_LINE_RECORD
{
    int lineCount;
    char lines[DIALOG_TERMINAL_LINE_COUNT][DIALOG_TERMINAL_LINE_TEXT_CAPACITY];
};

struct DT_NODE
{
    byte unk_0000[0x404];
    RECT_F m_rect;
    dword unk_414;
    char *m_text;
    byte unk_41C[8];
    int unk_424;
    int unk_428;
    int m_height;
};

struct DT_LINK
{
    dword m_tag;
    dword unk_04;
    char *m_name;
    char *m_title;
};

class DT_TEXT : public Entity, public ENTITY_BASE_FIELDS
{
public:
    DT_TEXT();
    virtual ~DT_TEXT();

    int LoadFile(char *name);
    int SelectIndex(int index);
    int SelectRecord(char *name);
    int IsLinkOne(int pos);
    int FindTextTag(int start, char **out);
    int FindActionTag(int start, char **out);
    int FindTag(int start, char tag, char **out);
    int GetLink(int index, const char **out);

    char m_filename[MAX_PATH];
    char *m_rawData;
    char *m_textData;
    dword m_fileSize;
    int m_recordIndex;
    char *m_recordName;
    char *m_recordTitle;
    int m_linkCount;
    DT_LINK m_links[DIALOG_TERMINAL_NODE_COUNT];
};

class DIALOG_TERMINAL : public Entity, public ENTITY_BASE_FIELDS
{
public:
    DIALOG_TERMINAL();
    virtual ~DIALOG_TERMINAL();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword, long);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    void Layout(float slide);
    void PushStates();
    dword Render(long, long);
    void UpdateSlide(int delta);
    int LoadDialog(int index, char *name);
    int SelectLink(int, int linkIndex);
    int WrapText(const char *text, int index);

    long m_font;
    long m_fontShadow;
    dword m_charWidths[DIALOG_TERMINAL_CHAR_WIDTH_COUNT];
    long m_fontShadowFlag;
    DT_LINE_RECORD m_lines[DIALOG_TERMINAL_LINE_RECORD_COUNT];

    VAPI *m_api;
    VAPI *m_event;
    SERVICE *m_service;
    API2D *m_api2d;
    dword unk_25CE0;
    long unk_25CE4;
    long unk_25CE8;
    RECT m_btnNext;
    RECT m_btnPrev;
    byte pad_D0C[0x10];
    dword m_showNext;
    dword m_showPrev;
    dword m_hoverNext;
    dword m_hoverPrev;
    long m_scrollAmount;
    long m_scrollRemainder;
    dword unk_25D34;
    dword unk_25D38;
    dword m_oldStates[DIALOG_TERMINAL_STATE_COUNT];
    dword m_stateFlags[DIALOG_TERMINAL_STATE_COUNT];
    dword m_stateIds[DIALOG_TERMINAL_STATE_COUNT];
    dword m_stateStatus[DIALOG_TERMINAL_STATE_COUNT];
    long m_dialogId;
    long unk_25D70;
    char unk_25D74[DIALOG_TERMINAL_MESSAGE_TEXT_CAPACITY];
    char m_dialogName[MAX_PATH];
    char m_messageText[DIALOG_TERMINAL_MESSAGE_TEXT_CAPACITY];
    int m_nodeCount;
    DT_NODE m_header;
    DT_NODE m_nodes[DIALOG_TERMINAL_NODE_COUNT];

    RECT_F m_layout;
    RECT_F m_panelRect;
    RECT_F m_leftPanelRect;
    RECT m_textRect;
    float m_scale;
    RECT_F m_textAreaRect;
    RECT_F m_slideRect;
    long m_scrollUpHeld;
    long m_scrollDownHeld;
    int m_screenW;
    int m_screenH;
    int m_lineHeight;
    int m_fontSize;
    int m_selected;
    int m_recordId;
    char m_fontName[DIALOG_TERMINAL_TEXT_CAPACITY];
    char m_dtPrevText[DIALOG_TERMINAL_TEXT_CAPACITY];
    char m_dtNextText[DIALOG_TERMINAL_TEXT_CAPACITY];
    dword unk_69838;
    dword unk_6983C;
    dword unk_69840;
    long m_popup;
    float m_slide;
    long m_slideState;
    long m_slideDuration;
    long m_textures[DIALOG_TERMINAL_TEXTURE_COUNT];
    long m_buttonTexture;
    TEXTURED_FACE m_faces[DIALOG_TERMINAL_FACE_COUNT];
    char m_bgTextureName[DIALOG_TERMINAL_TEXT_CAPACITY];
    char m_borderTextureName[DIALOG_TERMINAL_TEXT_CAPACITY];
    int m_contentHeight;
    byte unk_69BEC[12];
    float m_scroll;
    DT_TEXT m_text;
    dword m_savedCursorMode;
};

extern char g_linkText[DIALOG_TERMINAL_MESSAGE_TEXT_CAPACITY];
extern char g_tagSeparators[DIALOG_TERMINAL_TAG_SEPARATOR_COUNT];

#endif

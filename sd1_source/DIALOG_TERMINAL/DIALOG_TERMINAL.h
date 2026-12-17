#ifndef _DIALOG_TERMINAL_H_
#define _DIALOG_TERMINAL_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "service.h"
#include "vapi.h"

// The engine interface slots this module calls. Slot N is at offset N*4.
class DT_API
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22(void * rect);
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual dword v29(void * out);
    virtual void v30();
    virtual void *v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual long v42(char * name, dword a);
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual dword v50(dword kind);
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void *v59(void * source);
    virtual void *v60(void * a);
    virtual void v61();
    virtual dword v62(dword a, dword b, dword c);
    virtual dword v63(dword a);
    virtual void v64();
    virtual void v65();
    virtual dword v66(dword id, char * fmt, dword value);
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71(dword a, void * desc);
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void *v75(dword a);
    virtual void v76();
    virtual void v77(dword a, void * b);
    virtual dword v78(dword a);
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual dword v87(char * name, dword height, dword flags);
    virtual void v88(dword font);
    virtual void v89(dword font);
    virtual void v90(dword r, dword g, dword b);
    virtual void v91();
    virtual dword v92();
    virtual dword v93(char * text);
    virtual void v94(dword x, dword y, char * text);
};

struct DT_DISPATCH_TABLE
{
    void * slots[0xB4 / 4];
    dword (__cdecl *cmd)(void * api, dword cmd, ...);
    dword (__cdecl *event)(void * api, dword cmd, ...);
    dword (__cdecl *eventRet)(void * api, dword cmd, ...);
    void * unk_C0[0x48 / 4];
    dword (__cdecl *v66)(dword a, char * fmt, dword b);
};

struct DT_DISPATCH_OBJECT
{
    DT_DISPATCH_TABLE * table;
};

#define DT_CMD_OF(iface) \
    (((DT_DISPATCH_OBJECT *)(iface))->table->cmd)
#define DT_EVENT_OF(iface) \
    (((DT_DISPATCH_OBJECT *)(iface))->table->event)

struct DT_GAMEINFO
{
    byte unk_00[0x74];      // +0x00 .. +0x73
    char name[1];           // +0x74
};

struct DT_FACE
{
    float x;                // +0x00
    float y;                // +0x04
    float u;                // +0x08
    float v;                // +0x0C
    dword color;            // +0x10
    dword back;             // +0x14
    float a;                // +0x18
    float b;                // +0x1C
};

// The stack quad of six faces built by Render. 0xC0 bytes.
class DT_QUAD
{
public:
    void Setup(float left, float right, float bottom, float top);

    DT_FACE m_face[6];      // +0x00 .. +0xBF
};

// One text line block: a 4-byte line count followed by 25 lines of 0x180
// bytes. 0x2584 bytes.
struct DT_LINE_RECORD
{
    int  lineCount;         // +0x00
    char lines[25][0x180];  // +0x04 .. +0x2583
};

// One node/title descriptor. 0x430 bytes.
struct DT_NODE
{
    byte  unk_0000[0x404];  // +0x000 .. +0x403
    RECT_F m_rect;          // +0x404 .. +0x413 (header copy of the text rect)
    dword unk_414;          // +0x414 .. +0x417
    char *m_text;           // +0x418
    byte  unk_41C[8];       // +0x41C .. +0x423
    int   m_424;            // +0x424
    int   m_428;            // +0x428
    int   m_height;         // +0x42C
};

struct DT_LINK
{
    dword m_tag;            // +0x00
    dword unk_04;           // +0x04
    char *m_name;           // +0x08
    char *m_title;          // +0x0C
};

// The dialog text parser embedded at +0x69BFC of DIALOG_TERMINAL.
// 0x11A4 bytes.
class DT_TEXT : public Entity
{
public:
    DT_TEXT();
    virtual ~DT_TEXT();

    int LoadFile(char * name);
    int SelectIndex(int index);
    int SelectRecord(char * name);
    int IsLinkOne(int pos);
    int FindTextTag(int start, char ** out);
    int FindActionTag(int start, char ** out);
    int FindTag(int start, char tag, char ** out);
    int GetLink(int index, const char ** out);

    byte  unk_0004[0x80];   // +0x004 .. +0x083
    char  m_filename[0x104];// +0x084 .. +0x187
    void *m_rawData;        // +0x188
    void *m_textData;       // +0x18C
    dword m_fileSize;       // +0x190
    int   m_recordIndex;    // +0x194
    char *m_recordName;     // +0x198
    char *m_recordTitle;    // +0x19C
    int   m_linkCount;      // +0x1A0
    DT_LINK m_links[256];   // +0x1A4 .. +0x11A3
};

// The localized INI path helper. 0x700 bytes.
class DT_PATH
{
public:
    DT_PATH(const char * file, const char * dir, const char * lang);
    ~DT_PATH();

    const char * ResolveIni(char * source);
    void GetKey(char * buffer, const char * key);
    const char * ResolveAt(const char * app, char * source);
    char * GetString(const char * app, const char * key);

    char m_dir[0x100];      // +0x000 .. +0x0FF
    char m_key[0x400];      // +0x100 .. +0x4FF
    char m_ini[0x100];      // +0x500 .. +0x5FF
    char m_language[0x100]; // +0x600 .. +0x6FF
};

struct DT_FIELD
{
    dword unk_00;           // +0x00
    char  name[0x40];       // +0x04 .. +0x43
    char  value[0x40];      // +0x44 .. +0x83
};

struct DT_CACHE_ENTRY
{
    dword fieldCount;       // +0x00
    DT_FIELD fields[32];    // +0x04 .. +0x1083
};

// The binary IDF record reader. 0x222C0 bytes.
class DT_IDF
{
public:
    DT_IDF();
    virtual ~DT_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    int FindRecord(const char * name);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;        // +0x0004
    int   m_recordCount;    // +0x0008
    dword m_header2;        // +0x000C
    dword m_fieldCount;     // +0x0010
    DT_FIELD m_fields[32];  // +0x0014 .. +0x1093
    dword m_cacheEnabled;   // +0x1094
    int   m_cacheCount;     // +0x1098
    int   m_cacheNext;      // +0x109C
    dword m_cacheIds[32];   // +0x10A0 .. +0x111F
    DT_CACHE_ENTRY m_cache[32]; // +0x1120 .. +0x2219F
    HANDLE m_hFile;         // +0x221A0
    dword m_currentRecord;  // +0x221A4
    dword unk_221A8;        // +0x221A8
    char  m_filename[MAX_PATH]; // +0x221AC .. +0x222AF
    dword *m_offsets;       // +0x222B0
    dword *m_keys;          // +0x222B4
    dword unk_222B8;        // +0x222B8
    int   m_lastFieldIndex; // +0x222BC
};

// Message overlay used by ProcessMessage.  Points at MESSAGE::reserved
// (+0x10); payload starts at +0x04 = message +0x14.
struct DT_MESSAGE_PAYLOAD
{
    dword reserved;         // +0x00 (= message +0x10)
    char payload[1];        // +0x04 (= message +0x14)
};

struct DT_MESSAGE_ITEM
{
    dword length;           // +0x00
    char text[1];           // +0x04
};

// The dialog terminal entity. 0x6ADA4 bytes.
class DIALOG_TERMINAL : public Entity
{
public:
    DIALOG_TERMINAL();
    virtual ~DIALOG_TERMINAL();
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    void Layout(float slide);
    void PushStates();
    dword Render(long a, long b);
    void UpdateSlide(int delta);
    int LoadDialog(int index, char * name);
    int SelectLink(int a, int linkIndex);
    int WrapText(const char * text, int index);

    dword m_04;             // +0x004
    dword m_08;             // +0x008
    dword m_0C;             // +0x00C
    byte  m_pad10[0x74];    // +0x010 .. +0x083
    long  m_font;           // +0x084
    long  m_fontShadow;     // +0x088
    dword m_charWidths[256];// +0x08C .. +0x48B
    long  m_fontShadowFlag; // +0x48C
    DT_LINE_RECORD m_lines[16]; // +0x490 .. +0x25CCF

    DT_API *m_api;          // +0x25CD0
    DT_API *m_event;        // +0x25CD4
    SERVICE *m_service;     // +0x25CD8
    SERVICE *m_service2;    // +0x25CDC
    dword m_25CE0;          // +0x25CE0
    long  m_25CE4;          // +0x25CE4
    long  m_25CE8;          // +0x25CE8
    RECT  m_btnNext;        // +0x25CEC .. +0x25CFB
    RECT  m_btnPrev;        // +0x25CFC .. +0x25D0B
    byte  m_padD0C[0x10];   // +0x25D0C .. +0x25D1B
    dword m_showNext;       // +0x25D1C
    dword m_showPrev;       // +0x25D20
    dword m_hoverNext;      // +0x25D24
    dword m_hoverPrev;      // +0x25D28
    long  m_scrollAmount;   // +0x25D2C
    long  m_scrollRemainder;// +0x25D30
    dword m_25D34;          // +0x25D34
    dword m_25D38;          // +0x25D38
    dword m_oldStates[3];   // +0x25D3C .. +0x25D47
    dword m_stateFlags[3];  // +0x25D48 .. +0x25D53
    dword m_stateIds[3];    // +0x25D54 .. +0x25D5F
    dword m_stateStatus[3]; // +0x25D60 .. +0x25D6B
    long  m_dialogId;       // +0x25D6C
    long  m_25D70;          // +0x25D70
    char  m_bufA[0x104];    // +0x25D74 .. +0x25E77
    char  m_dialogName[0x104]; // +0x25E78 .. +0x25F7B
    char  m_messageText[0x104]; // +0x25F7C .. +0x2607F
    int   m_nodeCount;      // +0x26080
    DT_NODE m_header;       // +0x26084 .. +0x264B3
    DT_NODE m_nodes[256];   // +0x264B4 .. +0x694B3

    RECT_F m_layout;        // +0x694B4 .. +0x694C3
    RECT_F m_rectC4;        // +0x694C4 .. +0x694D3
    RECT_F m_rectD4;        // +0x694D4 .. +0x694E3
    RECT  m_textRect;       // +0x694E4 .. +0x694F3
    float m_scale;          // +0x694F4
    RECT_F m_rectF8;        // +0x694F8 .. +0x69507
    RECT_F m_rect508;       // +0x69508 .. +0x69517
    long  m_69518;          // +0x69518
    long  m_6951C;          // +0x6951C
    int   m_screenW;        // +0x69520
    int   m_screenH;        // +0x69524
    int   m_lineHeight;     // +0x69528
    int   m_fontSize;       // +0x6952C
    int   m_selected;       // +0x69530
    int   m_recordId;       // +0x69534
    char  m_fontName[0x100];// +0x69538 .. +0x69637
    char  m_dtPrevText[0x100]; // +0x69638 .. +0x69737
    char  m_dtNextText[0x100]; // +0x69738 .. +0x69837
    dword m_69838;          // +0x69838
    dword m_6983C;          // +0x6983C
    dword m_69840;          // +0x69840
    long  m_popup;          // +0x69844
    float m_slide;          // +0x69848
    long  m_slideState;     // +0x6984C
    long  m_slideDuration;  // +0x69850
    long  m_textures[4];    // +0x69854 .. +0x69863
    long  m_buttonTexture;  // +0x69864
    DT_FACE m_faces[12];    // +0x69868 .. +0x699E7
    char  m_bgTextureName[0x100]; // +0x699E8 .. +0x69AE7
    char  m_borderTextureName[0x100]; // +0x69AE8 .. +0x69BE7
    int   m_contentHeight;  // +0x69BE8
    byte  m_69BEC[12];      // +0x69BEC .. +0x69BF7
    float m_scroll;         // +0x69BF8
    DT_TEXT m_text;         // +0x69BFC .. +0x6AD9F
    dword m_6ADA0;          // +0x6ADA0
};

extern char g_linkText[0x104];
extern char g_punctuation[];
extern char g_seps[4];
extern char g_exit[];

#endif

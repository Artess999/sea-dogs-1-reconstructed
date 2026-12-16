#ifndef _WSPOPUP_H_
#define _WSPOPUP_H_

#include <windows.h>
#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// The engine's 2D/font interface reached through VAPI::v59(VAPI::v50(1)).
// Slots are spaced at four bytes; only the four calls this module makes need
// real signatures.
struct WSPOPUP_VIEW;

class WSPOPUP_API2D
{
public:
    virtual void v00();
    virtual void v01();
    virtual dword v02(void * rect);
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08(dword handle);
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12(dword handle, dword hdc);
    virtual dword v13(dword handle);
};

// The engine interface as this module reaches it. Slots are at offset slot*4;
// only the ones the popup calls carry a real signature, the rest keep the
// vtable spacing. Slot 0xB4 is the cdecl command entry reached through
// VAPI_CMD_OF in the .cpp.
class WSPOPUP_API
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
    virtual void v31();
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
    virtual dword v42(char * name, char * a);
    virtual dword v43();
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
    virtual void *v59(dword source);
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual WSPOPUP_VIEW *v75(dword a);
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual dword v87(char * name, dword height, dword weight);
    virtual dword v88(dword font);
    virtual void v89(dword font);
    virtual void v90(dword a, dword b, dword c);
    virtual void v91();
    virtual dword v92();
    virtual dword v93(void * text);
    virtual void v94(dword x, dword y, void * text);
};

int  __fastcall WSPopupFontInit(void * api2d);
void __fastcall WSPopupFontSetMode(int mode);
void __stdcall WSPopupFontSetScale(float sx, float sy);

// The camera/view object returned by VAPI::v75(0): its screen rectangle sits
// at +0x30.
struct WSPOPUP_VIEW
{
    byte unk_00[0x30];      // +0x00 .. +0x2F
    long left;              // +0x30
    long top;               // +0x34
    long right;             // +0x38
    long bottom;            // +0x3C
};

// One vertex of the six-vertex panel quads (same shape as the other WS
// controls' WS_FACE).
struct WSPOPUP_FACE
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

// The textured panel: owner service, two triangles (six faces), texture
// handle and three rectangles. 0xF8 bytes.
class WSPOPUP_PANEL
{
public:
    WSPOPUP_PANEL();

    dword Setup(long handle, RECT rc, SERVICE * owner);
    dword SetupTextured(long texture, RECT rcA, SERVICE * owner, RECT rcB,
                        RECT rcC);
    void SetRect(RECT * rc);

    SERVICE * m_owner;      // +0x000
    WSPOPUP_FACE m_face[6]; // +0x004 .. +0x0C3
    long m_handle;          // +0x0C4
    RECT m_rectA;           // +0x0C8 .. +0x0D7
    RECT m_rectB;           // +0x0D8 .. +0x0E7
    RECT m_rectC;           // +0x0E8 .. +0x0F7
};

// The path helper allocated by the font manager: current directory plus the
// INI directory and file name, the localized interface.ini path and the
// language token. 0x700 bytes.
class WSPOPUP_PATH
{
public:
    WSPOPUP_PATH(const char * file, const char * dir, const char * lang);
    ~WSPOPUP_PATH();

    char m_path[0x500];      // +0x000 .. +0x4FF
    char m_interface[0x100]; // +0x500 .. +0x5FF
    char m_language[0x100];  // +0x600 .. +0x6FF
};

// One field of an IDF record (132 bytes).
struct WSPOPUP_FIELD
{
    dword unk_00;            // +0x00
    char  name[64];          // +0x04
    char  value[64];         // +0x44
};

// One cached IDF record: field count followed by the raw field array.
struct WSPOPUP_CACHE_ENTRY
{
    dword fieldCount;        // +0x00
    WSPOPUP_FIELD fields[32];// +0x04 .. +0x1083
};

// The binary IDF record reader. 0x222C0 bytes.
class WSPOPUP_IDF
{
public:
    WSPOPUP_IDF();
    virtual ~WSPOPUP_IDF();
    virtual BOOL Open(const char * filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    int FindRecord(const char * name);
    const char * FindField(int record, const char * fieldName);

    dword m_header0;         // +0x0004
    int   m_recordCount;     // +0x0008
    dword m_header2;         // +0x000C
    dword m_fieldCount;      // +0x0010
    WSPOPUP_FIELD m_fields[32]; // +0x0014 .. +0x1093
    dword m_cacheEnabled;    // +0x1094
    int   m_cacheCount;      // +0x1098
    int   m_cacheNext;       // +0x109C
    dword m_cacheIds[32];    // +0x10A0 .. +0x111F
    WSPOPUP_CACHE_ENTRY m_cache[32]; // +0x1120 .. +0x2219F
    HANDLE m_hFile;          // +0x221A0
    dword m_currentRecord;   // +0x221A4
    dword unk_221A8;         // +0x221A8
    char  m_filename[MAX_PATH]; // +0x221AC .. +0x222AF
    dword *m_offsets;        // +0x222B0
    dword *m_keys;           // +0x222B4
    dword unk_222B8;         // +0x222B8
    int   m_lastFieldIndex;  // +0x222BC
};

// One cached glyph/font entry. The destructor releases the leading GDI
// object and steps by 0xD0C bytes.
struct WSPOPUP_FONT_ENTRY
{
    HGDIOBJ handle;          // +0x0000
    byte    unk_04[0xD08];   // +0x0004 .. +0x0D0B
};

// The font helper allocated by Init. 0x9FD6C bytes.
class WSPOPUP_FONT
{
public:
    WSPOPUP_FONT(WSPOPUP_API * api, void * api2d);
    ~WSPOPUP_FONT();

    WSPOPUP_API * m_api;     // +0x00000
    WSPOPUP_API2D * m_api2d; // +0x00004
    dword m_08;              // +0x00008
    dword m_0C;              // +0x0000C
    long  unk_10;            // +0x00010
    float m_scale;           // +0x00014
    long  unk_18;            // +0x00018
    long  unk_1C;            // +0x0001C
    long  unk_20;            // +0x00020
    long  unk_24;            // +0x00024
    long  unk_28;            // +0x00028
    long  unk_2C;            // +0x0002C
    long  unk_30;            // +0x00030
    WSPOPUP_PATH * m_path;   // +0x00034
    byte  unk_38[0x108];     // +0x00038 .. +0x0013F
    WSPOPUP_FONT_ENTRY m_entries[195]; // +0x00140 .. +0x9F0A3
    byte  m_tail[0xC04];     // +0x9F164 .. +0x9FD67
    int   m_count;           // +0x9FD68
};

// Message views used by ProcessMessage.
struct WSPOPUP_MESSAGE_WORD
{
    MESSAGE_HEAD head;       // +0x00
    long value;              // +0x10
};

struct WSPOPUP_MESSAGE_ITEM
{
    MESSAGE_HEAD head;       // +0x00
    long length;             // +0x10
    char text[1];            // +0x14
};

struct WSPOPUP_MESSAGE_SETUP
{
    MESSAGE_HEAD head;       // +0x00
    dword unk_10;            // +0x10
    RECT_F rect;             // +0x14 .. +0x23
    dword unk_24;            // +0x24
    char key[1];             // +0x28
};

struct WSPOPUP_MESSAGE_SCROLL
{
    MESSAGE_HEAD head;       // +0x00
    long mode;               // +0x10
    long timePos;            // +0x14
    long timeNeg;            // +0x18
};

// Typed cursor over the message payload starting at message->reserved.
union WSPOPUP_MESSAGE_CURSOR
{
    dword *words;
    RECT_F *rect;
    char *bytes;
};

// The popup list entity. 0x4434 bytes.
class WSPOPUP : public Entity
{
public:
    WSPOPUP();

    virtual ~WSPOPUP()
    {
        unk_4184 = -1;
        if (m_font >= 0)
            m_api->v89((dword)m_font);
        if (m_fontObj)
            delete m_fontObj;
    }

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword ProcessMessage(MESSAGE * message);

    void Draw();
    int  CheckScroll();
    void UpdateScroll(dword delta);
    void SetScroll(int dir);
    dword InitResources();

    dword m_id;              // +0x004
    dword m_08;              // +0x008
    dword m_visible;         // +0x00C
    byte  m_pad10[0x74];     // +0x010 .. +0x083
    WSPOPUP_API * m_api;     // +0x084
    SERVICE * m_service;     // +0x088
    WSPOPUP_API2D * m_api2d; // +0x08C
    long  unk_90;            // +0x090
    long  m_ready;           // +0x094
    long  unk_98;            // +0x098
    long  m_screenW;         // +0x09C
    long  m_screenH;         // +0x0A0
    long  unk_A4;            // +0x0A4
    RECT_F m_rect;           // +0x0A8 .. +0x0B7
    byte  unk_B8[0xC0];      // +0x0B8 .. +0x177
    long  unk_178;           // +0x178
    long  m_font;            // +0x17C
    long  m_count;           // +0x180
    char  m_items[16][0x400];// +0x184 .. +0x4183
    long  unk_4184;          // +0x4184
    long  unk_4188;          // +0x4188
    long  m_418C;            // +0x418C
    long  m_4190;            // +0x4190
    long  m_4194;            // +0x4194
    long  m_4198;            // +0x4198
    byte  unk_419C[0x40];    // +0x419C .. +0x41DB
    dword m_color;           // +0x41DC
    long  m_lineHeight;      // +0x41E0
    long  m_fontHeight;      // +0x41E4
    char  m_fontName[0x100]; // +0x41E8 .. +0x42E7
    WSPOPUP_FONT * m_fontObj; // +0x42E8
    byte  unk_42EC[0x18];    // +0x42EC .. +0x4303
    float m_scrollX;         // +0x4304
    float m_scrollY;         // +0x4308
    float m_velX;            // +0x430C
    float m_velY;            // +0x4310
    long  m_scrollState;     // +0x4314
    long  m_scrollMode;      // +0x4318
    long  m_timeNeg;         // +0x431C
    long  m_timePos;         // +0x4320
    long  m_scrollNotify;    // +0x4324
    long  m_panelTexture;    // +0x4328
    WSPOPUP_PANEL m_panel;   // +0x432C .. +0x4423
    RECT  m_panelRect;       // +0x4424 .. +0x4433
};

// The second registered class: same layout and overrides only Init.
class WSPOPUP2 : public WSPOPUP
{
public:
    virtual dword Init(void * api);
};

#endif

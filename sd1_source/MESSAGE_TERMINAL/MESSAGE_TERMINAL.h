#ifndef _MESSAGE_TERMINAL_H_
#define _MESSAGE_TERMINAL_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"

// The v1 engine interface as this module reaches it. Slots are at offset
// slot*4; only the ones the terminal calls carry a real signature, the rest
// keep the vtable spacing. Slot 46 (0xB8) is the cdecl event entry and is
// called through the macro in the .cpp, not as a member.
class MT_API
{
public:
    virtual void v00();
    virtual void * v01(void * a);
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual dword v06(char * name);
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual dword v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual dword v17(dword font, void * text);
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22(void * a);
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual dword v27(dword a, dword b);
    virtual dword v28(dword a, void * out);
    virtual void v29(void * a);
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33(float a, void * out);
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void * v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void * v59(void * a, dword b);
    virtual void * v60(dword a);
    virtual void v61();
    virtual dword v62(dword a, dword b, dword c);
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
    virtual void v75();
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
    virtual dword v88(dword a);
    virtual dword v89(dword a);
    virtual void v90(dword a, dword b, dword c);
    virtual void v91();
    virtual dword v92();
    virtual dword v93(void * text);
    virtual void v94(dword a, dword b, void * text);
};

// The log object the catch blocks write their function names to.
class MT_LOG
{
public:
    virtual void v00();
    virtual void v01(void * text);
};

// One vertex of the six-vertex quads the panels draw from: position, texture
// coordinate, colours and the two gradient factors (same shape as the other
// WS modules' WS_FACE).
struct MT_FACE
{
    float x;         // +0x00
    float y;         // +0x04
    float u;         // +0x08
    float v;         // +0x0C
    dword color;     // +0x10
    dword back;      // +0x14
    float a;         // +0x18
    float b;         // +0x1C
};

// One of the four framed panels the terminal is built from. 0xF8 bytes: the
// owner service, six faces (two triangles), the handle and three rectangles.
struct MT_PANEL
{
    SERVICE * m_owner;     // +0x000
    MT_FACE m_face[6];     // +0x004 .. +0x0C3
    long    m_handle;      // +0x0C4
    RECT    m_rectA;       // +0x0C8
    RECT    m_rectB;       // +0x0D8
    RECT    m_rectC;       // +0x0E8

    MT_PANEL();
    ~MT_PANEL() {}

    dword Setup(long handle, RECT rc, SERVICE * owner);
    dword SetupTextured(long texture, RECT rcA, SERVICE * owner, RECT rcB,
                        RECT rcC);
    void SetRect(RECT * rc);
    void Draw();
};

// The key table the engine hands over with the 0xB8 command 0xBD4: 0x60
// entries of 0x14 bytes, found by one key and one of two codes.
struct MT_KEYENTRY
{
    dword m_0;       // +0x00
    dword m_4;       // +0x04
    dword m_8;       // +0x08
    dword m_C;       // +0x0C
    dword m_10;      // +0x10
};

class MT_KEYTABLE
{
public:
    dword Find(dword a, dword b);

    char m_pad[0x104];
    MT_KEYENTRY m_entries[0x60];
};

// The event interface object kept in m_7A0; only its clip state at +0x94 is
// read by f4.
struct MT_WIDGET_STATE
{
    char  pad0[0x94];        // +0x00 .. +0x93
    dword clipState;         // +0x94
};

// The message terminal: four panels at +0x98, the api at +0x84, and the state
// dwords at the tail. Object 0x7AC.
class MESSAGE_TERMINAL : public Entity
{
public:
    virtual ~MESSAGE_TERMINAL();

    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword delta, dword code);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    dword m_id;              // +0x004
    dword m_08;              // +0x008
    dword m_flags;           // +0x00C
    char  m_pad10[0x40];     // +0x010 .. +0x04F
    dword m_50;              // +0x050
    char  m_pad54[0x30];     // +0x054 .. +0x083
    VAPI * m_api;            // +0x084
    void * m_88;             // +0x088
    void * m_serviceA;       // +0x08C
    void * m_serviceB;       // +0x090
    long  m_94;              // +0x094
    MT_PANEL m_panel0;       // +0x098 .. +0x18F
    MT_PANEL m_panel1;       // +0x190 .. +0x287
    MT_PANEL m_panel2;       // +0x288 .. +0x37F
    MT_PANEL m_panel3;       // +0x380 .. +0x477
    RECT  m_rect;            // +0x478
    RECT  m_rect2;           // +0x488
    char  m_lines[0x300];    // +0x498 .. +0x797  (three 0x100 lines)
    long  m_798;             // +0x798
    long  m_79C;             // +0x79C
    long  m_7A0;             // +0x7A0
    long  m_7A4;             // +0x7A4
    long  m_7A8;             // +0x7A8
};

#endif

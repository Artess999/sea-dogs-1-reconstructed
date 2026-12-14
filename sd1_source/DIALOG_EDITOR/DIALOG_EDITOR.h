#ifndef _DIALOG_EDITOR_H_
#define _DIALOG_EDITOR_H_

#include "d_types.h"
#include "entity.h"
#include "message.h"
#include "service.h"
#include "vapi.h"

// DIALOG_EDITOR.dll: the dialog list editor. Init creates the horizontal menu
// (ws_hmenu) and the dialog list (ws_list), fills five normalized rectangles,
// and listens for list selections (0x38D) and rebuild requests (0x394).
// Object size 0x640.
class DIALOG_EDITOR : public Entity
{
public:
    virtual dword Init(void * api);
    virtual dword Realize(dword delta);
    virtual dword f4(dword a, dword b);
    virtual dword f5(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(MESSAGE * message);

    int  BuildMenu();
    long BuildList(long old, RECT_F rect, char * group, char * filter);

    dword m_04;             // +0x004
    dword m_08;             // +0x008
    dword m_0C;             // +0x00C
    char  m_pad10[0x74];    // +0x010 .. +0x083
    VAPI * m_api;           // +0x084
    void * m_extra;         // +0x088, api->v60(-1)
    long  m_hmenu;          // +0x08C
    long  m_list;           // +0x090
    long  m_94;             // +0x094
    long  m_98;             // +0x098
    long  m_9C;             // +0x09C
    long  m_terminal;       // +0x0A0
    long  m_A4;             // +0x0A4
    long  m_A8;             // +0x0A8
    char  m_padAC[8];       // +0x0AC .. +0x0B3
    char  m_file[0x104];    // +0x0B4 .. +0x1B7
    char  m_pad1B8[0x208];  // +0x1B8 .. +0x3BF
    char  m_name1[0x104];   // +0x3C0 .. +0x4C3
    char  m_name2[0x104];   // +0x4C4 .. +0x5C7
    char  m_pad5C8[8];      // +0x5C8 .. +0x5CF
    long  m_fontHeight;     // +0x5D0
    long  m_5D4;            // +0x5D4
    long  m_5D8;            // +0x5D8
    long  m_5DC;            // +0x5DC
    long  m_5E0;            // +0x5E0
    long  m_5E4;            // +0x5E4
    RECT_F m_rect[5];       // +0x5E8 .. +0x637
    long  m_638;            // +0x638
    long  m_rebuild;        // +0x63C
};

#endif

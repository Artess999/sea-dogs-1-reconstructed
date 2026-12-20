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
    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual dword ProcessMessage(LPBYTE pData);

    int BuildMenu();
    long BuildList(long old, RECT_F rect, char *group, char *filter);

    dword m_id;                  // +0x004 entity id used in events and message routing
    dword unk_08;                // +0x008
    dword m_flags;               // +0x00C set to 1 by Init
    char pad_010[0x74];          // +0x010 .. +0x083
    VAPI *m_api;                 // +0x084
    void *m_eventApi;            // +0x088 api->GetCoreInterface(-1) event interface
    long m_hmenu;                // +0x08C ws_hmenu handle
    long m_list;                 // +0x090 ws_list handle
    long unk_94;                 // +0x094
    long unk_98;                 // +0x098
    long unk_9C;                 // +0x09C
    long m_terminal;             // +0x0A0 dialog_terminal handle
    long unk_A4;                 // +0x0A4
    long unk_A8;                 // +0x0A8
    char pad_0AC[8];             // +0x0AC .. +0x0B3
    char m_file[0x104];          // +0x0B4 .. +0x1B7 current dialog file
    char pad_1B8[0x208];         // +0x1B8 .. +0x3BF
    char m_captainName[0x104];   // +0x3C0 .. +0x4C3 "Capitan Jack"
    char m_overlordName[0x104];  // +0x4C4 .. +0x5C7 "Overlord", first byte cleared
    char pad_5C8[8];             // +0x5C8 .. +0x5CF
    long m_fontHeight;           // +0x5D0
    long unk_5D4;                // +0x5D4
    long unk_5D8;                // +0x5D8
    long unk_5DC;                // +0x5DC
    long unk_5E0;                // +0x5E0
    long unk_5E4;                // +0x5E4
    RECT_F m_rect[5];            // +0x5E8 .. +0x637
    long unk_638;                // +0x638
    long m_rebuild;              // +0x63C
};

#endif

#ifndef _MENU_W_MESSAGEBOX_H_
#define _MENU_W_MESSAGEBOX_H_

#include "MENU.h"
#include "MENU_ui.h"

// Button notification callback stored by MessageBoxWindow::OpenDialog.
typedef void (__fastcall *MENU_BOX_CALLBACK)(dword data, dword button);

// ---------------------------------------------------------------------------
// Message box window (0x9B4 bytes, reference vtable 0x1001A258).
// ---------------------------------------------------------------------------
class MessageBoxWindow : public MenuWindowBase
{
public:
    MessageBoxWindow();                             // 0x10008190
    ~MessageBoxWindow();                            // 0x100081E0

    virtual int Create();                           // slot 0  0x10008220
    virtual void Show();                            // slot 1  0x10008410
    virtual int Update();                           // slot 4  0x10008470
    virtual int MouseMove(int a2);                  // slot 5  0x10008500
    virtual int Input(int a2, int a3, int a4);      // slot 6  0x10008540
    int OpenDialog(int surface, char * source, int a4, int a5, int callback); // 0x10008710

    MENU_UI_SLOT m_slots[5];        // +0x060 .. +0x96F slots 0 Yes,1 No,2 Ok,3 Cancel,4 Retry
    int  m_buttonOrder[5];          // +0x970 .. +0x983 active button ids
    int  m_currentButton;           // +0x984 index into m_buttonOrder
    int  m_buttonCount;             // +0x988 active button count
    Menu2D * m_2d;                  // +0x98C overlay manager
    MenuTextPanel * m_editControl;  // +0x990 dialog text panel
    dword m_994;                    // +0x994 dialog background image handle
    RECT m_frameRect;               // +0x998 .. +0x9A7 "fon_rect" dialog frame
    dword m_callbackData;           // +0x9A8 first callback argument
    dword m_dialogFlags;            // +0x9AC button/flag mask
    MENU_BOX_CALLBACK m_callback;   // +0x9B0 button notification callback
};                                  // size 0x9B4

// 0x10008A20 button notification callback.
int __fastcall MessageBoxButtonNotify(MenuButton * button,
                                      MessageBoxWindow * window);
// 0x10008B40 EditText render callback.
int __fastcall MessageBoxEditNotify(MenuTextPanel * edit,
                                    MessageBoxWindow * window);

#endif

#ifndef _MENU_W_MESSAGEBOX_H_
#define _MENU_W_MESSAGEBOX_H_

#include "MENU.h"
#include "MENU_ui.h"

typedef void(__fastcall *MENU_BOX_CALLBACK)(dword data, dword button);

class MessageBoxWindow : public UI_WINDOW_BASE
{
public:
    MessageBoxWindow();
    ~MessageBoxWindow();

    virtual void Create();
    virtual void Show();
    virtual int Update();
    virtual int MouseMove(int delta);
    virtual int Input(int msg, int wParam, int lParam);
    void OpenDialog(int surface, char *source, int callbackData, int flags, int callback);

    MENU_UI_SLOT m_slots[MENU_DIALOG_SLOT_COUNT];
    int m_buttonOrder[MENU_DIALOG_SLOT_COUNT];
    int m_currentButton;
    int m_buttonCount;
    UI_2D *m_ui2d;
    CEdit *m_editControl;
    int m_backgroundImage;
    RECT m_frameRect;
    dword m_callbackData;
    dword m_dialogFlags;
    MENU_BOX_CALLBACK m_callback;
};

void __fastcall MessageBoxButtonNotify(CButton *button, MessageBoxWindow *window);
void __fastcall MessageBoxEditNotify(CEdit *edit, MessageBoxWindow *window);

#endif

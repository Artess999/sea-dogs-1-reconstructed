#ifndef _RANSACK_WIN_H_
#define _RANSACK_WIN_H_

#include "RANSACK.h"
#include "ui_window.h"

// Fleet/ship objects use the shared 0xA60 PLAYER layout.

int __fastcall RansackWindowButtonNotify(CButton *button, UI_DIALOG_WINDOW *win);
int __fastcall RansackWindowEditNotify(CEdit *edit, UI_DIALOG_WINDOW *win);

#endif

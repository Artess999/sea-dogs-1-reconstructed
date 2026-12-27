#ifndef _MENU_2D_H_
#define _MENU_2D_H_

#include "MENU.h"
#include "MENU_ui.h"

// Empty callback used by AttachEditBoxButtons (reference 0x1000EEF0).  The
// linker folds this one-byte body with the other empty stubs at 0x1000EEF0.
void __fastcall MenuEmptyCallback(void *);

#include "ui_2d.h"

#endif

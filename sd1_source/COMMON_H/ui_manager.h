#ifndef _UI_MANAGER_H_
#define _UI_MANAGER_H_

#include "d_types.h"

class UI_MANAGER
{
public:
    UI_MANAGER();
    ~UI_MANAGER();
    void Add(void *widget);
    int Remove(void *widget);
    int Update();
    int MouseMove(int delta);
    int Notify(void *message);
    void BringToFront(int index);
    int Dispatch(int event, int wParam, int lParam);

    void *m_widgets[16];  // +0x00
    dword m_redrawAll;    // +0x40
    int m_count;          // +0x44
    int m_active;         // +0x48
    int m_pressed;        // +0x4C
};

#endif

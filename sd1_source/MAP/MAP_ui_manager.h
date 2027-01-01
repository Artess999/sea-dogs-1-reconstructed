#ifndef _MAP_UI_MANAGER_H_
#define _MAP_UI_MANAGER_H_

#include "d_types.h"

#define MAP_UI_WIDGET_CAPACITY 16

class UI_PANEL;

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

    UI_PANEL *m_widgets[MAP_UI_WIDGET_CAPACITY];
    dword m_redrawAll;
    int m_count;
    int m_active;
    int m_pressed;
};

#endif

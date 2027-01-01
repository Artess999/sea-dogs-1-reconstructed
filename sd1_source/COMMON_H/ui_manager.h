#ifndef _UI_MANAGER_H_
#define _UI_MANAGER_H_

#include "d_types.h"

#define UI_MANAGER_WIDGET_CAPACITY 16
class UI_WINDOW_BASE;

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

    UI_WINDOW_BASE *m_widgets[UI_MANAGER_WIDGET_CAPACITY];
    dword m_redrawAll;
    int m_count;
    int m_active;
    int m_pressed;
};

#endif

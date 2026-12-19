#include <windows.h>
#include "ui_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "MENU.h"
#include "MENU_path.h"
#include "MENU_2d.h"
#include "MENU_ui.h"
#include "MENU_helpers.h"
#include "w_credits.h"

// 0x10006630 / 0x10006DC0 / 0x100072E0 / 0x100060F0 are implemented by the
// menu helper screen translation units (MENU_menu.h is not present yet).
int __fastcall sub_10006630(const char * app, const char * key, int surface,
                            MENU_UI_SLOT * slot);
int __fastcall sub_10006DC0(MenuPath * path, const char * app,
                            const char * key, int surface,
                            UI_FORMAT * format, int x, int y,
                            int flags, int draw);
int __fastcall sub_100072E0(const char * app, const char * key, int surface,
                            int a4, int a5, int a6, int callback, int owner,
                            MENU_UI_SLOT * slot, Menu2D * menu2d);
int __fastcall sub_100060F0(int a1);

// ---------------------------------------------------------------------------
// Engine key binding table entry accessor (dword_1001DB58).
// ---------------------------------------------------------------------------

// ref 0x10001000
MENU_KEY_LINE * MenuKeyTable::GetLineAt(int index)
{
    if (index < 0 || index >= 0x60)
        return 0;
    return &m_lines[index];
}

// ---------------------------------------------------------------------------
// Credits screen (vtable 0x1001A120, 0x36EB4 bytes).
// ---------------------------------------------------------------------------

// ref 0x10001020
CreditsWindow::CreditsWindow()
{
    m_2d = 0;
}

// ref 0x10001090
CreditsWindow::~CreditsWindow()
{
    Menu2D * d = m_2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
}

// ref 0x100010C0 (slot 0)
int CreditsWindow::Create()
{
    m_2d = new Menu2D(dword_1001F768, 0);
    m_004 = sub_10011AA0(lpFileName->GetKey(aCredits, aBackground),
                         ReturnedString);
    m_018 = 0;
    m_01C = 0;
    m_2d->SetViewport(0, 0);

    m_screenRect = dword_1001DB90;
    m_008 = sub_10011A70(&m_screenRect);
    int backgroundSurface = sub_10011A70(&m_screenRect);
    sub_10012180(backgroundSurface, m_004, &dword_1001DB90, 0);
    dword_1001F770->v08(m_004);
    m_004 = backgroundSurface;

    char Buffer[256];
    int i = 0;
    MENU_UI_SLOT * title = &m_titles[0];
    do
    {
        sprintf(Buffer, aTitleD, i);
        if (!sub_10006630(aCredits_0, Buffer, m_004, title))
            break;
        ++i;
        ++title;
    }
    while (i < 0x40);

    const char * language = ((MENU_GAME_INFO *)dword_1001F4A4)->language;
    sprintf(Buffer, aResourceTextsS, language);
    MenuPath * creditsPath = new MenuPath(Buffer, unk_1001DB54, language);

    lpFileName->GetRect(aCredits_1, aRectCredits, &m_viewRect,
                        flt_1001F2DC, flt_1001F320);
    sscanf(lpFileName->GetKey(aCredits_2, aDefaultDy), Format, &m_defaultDy);
    sscanf(lpFileName->GetKey(aCredits_3, aDeltatimeDiv), asc_1001B0FC,
           &m_scrollDiv);
    if (m_scrollDiv <= flt_1001A148)
        m_scrollDiv = 1.0f;
    m_defaultDy = (int)((float)m_defaultDy * flt_1001F320);

    int totalHeight = 0;
    for (i = 0; i < 0x200; ++i)
    {
        sprintf(Buffer, aSCreditsD, i);
        if (sub_10006DC0(creditsPath, aCredits_4, Buffer, m_004,
                         &m_lines[i], 0, 0, 1, 0))
            totalHeight += m_defaultDy + m_lines[i].y;
    }

    RECT contentRect;
    contentRect.left = 0;
    contentRect.top = 0;
    contentRect.right = m_viewRect.right - m_viewRect.left;
    contentRect.bottom = totalHeight;
    m_totalHeight = totalHeight;
    m_contentSurface = sub_10011A70(&contentRect);

    UI_FORMAT temporaryLine;
    int lineY = 0;
    for (i = 0; i < 0x200; ++i)
    {
        sprintf(Buffer, aSCreditsD_0, i);
        if (sub_10006DC0(creditsPath, aCredits_5, Buffer, m_contentSurface,
                         &temporaryLine, 0, lineY, 1, 1))
            lineY += m_defaultDy + m_lines[i].y;
    }

    if (creditsPath)
    {
        nullsub_1(creditsPath);
        operator delete(creditsPath);
    }

    m_scrollPos = (float)(m_viewRect.bottom - m_viewRect.top + 10);
    return sub_100072E0(aCredits_6, aLbExit, m_004, 0, 0, 15,
                        (int)CreditsWindowButtonNotify, (int)this,
                        &m_buttonSlots[0], m_2d);
}

// ref 0x10001430 (slot 1)
void CreditsWindow::Show()
{
    if (!m_010)
    {
        Create();
        m_010 = 1;
    }
    sub_10012060(m_008, m_004, 0, 0, 0);
    m_2d->SetModal(0);
    m_2d->Reset();
    m_scrollForward = 0;
    m_scrollBack = 0;
    m_038 = 1;
}


// ref 0x100014A0 (slot 4)
int CreditsWindow::Update()
{
    if (m_03C)
    {
        sub_10012060(m_008, m_004, 0, 0, 0);
        m_2d->Reset();
        m_03C = 0;
        m_038 = 1;
    }
    if (m_038)
    {
        sub_10011FD0(m_008, m_018, m_01C, 0);
    }
    m_038 = 0;
    return 1;
}

// ref 0x10001500 (slot 5)
int CreditsWindow::MouseMove(int a2)
{
    POINT pt;
    sub_10011960(&pt);

    if ((double)(m_totalHeight + 10) < fabs(m_scrollPos))
        m_scrollPos = (float)(m_viewRect.bottom - m_viewRect.top + 10);
    if (m_scrollForward)
        m_scrollPos = m_scrollPos - (double)(10 * a2) / m_scrollDiv;
    if (m_scrollBack)
        m_scrollPos = (double)(12 * a2) / m_scrollDiv + m_scrollPos;

    int pause = m_scrollPause - a2;
    m_scrollPause = pause;
    if (pause <= 0)
    {
        m_scrollPause = 0;
        m_scrollPos = m_scrollPos - (double)a2 / m_scrollDiv;
    }

    sub_10012240(m_008, m_004, &m_viewRect, 0, 0, 0);
    sub_100120F0(m_008, m_contentSurface, &m_viewRect, m_viewRect.left,
                 m_viewRect.top + (int)m_scrollPos, 1);
    m_038 = 1;
    m_2d->ProcessEvent(&pt, 275, a2, 0);
    return 1;
}


// ref 0x10001670 (slot 6)
int CreditsWindow::Input(int a2, int a3, int a4)
{
    POINT pt;
    sub_10011960(&pt);

    unsigned int event = (unsigned int)a2;
    if (event > 0x204)
    {
        if (event == 0x205)
        {
            m_scrollBack = 0;
        }
        else if (event == 0x20A)
        {
            int steps = (int)((float)(short)(a3 >> 16) * flt_1001A14C);
            m_scrollPause = 3000;
            m_scrollPos += (float)(25 * steps);
        }
    }
    else if (event == 0x204)
    {
        m_scrollBack = 1;
    }
    else if (event == 0x100)
    {
        if (a3 == 0x1B)
            sub_100060F0(0);
    }
    else if (event == 0x201)
    {
        m_scrollForward = 1;
    }
    else if (event == 0x202)
    {
        m_scrollForward = 0;
    }

    m_2d->ProcessEvent(&pt, a2, a3, a4);
    return 1;
}

// ref 0x10001760
int __fastcall CreditsWindowButtonNotify(MenuButton * button,
                                        CreditsWindow * window)
{
    int state = button->m_20;
    BOOL clicked = button->m_24 == 1;
    int left = button->m_rect.left;
    int top = button->m_rect.top;
    int id = button->m_1C;
    button->m_24 = 0;

    int surface = window->m_buttonSlots[id].m_surfaces[state];
    sub_10012060(window->m_008, surface, left, top, 1);

    int result = 0;
    if (clicked && button->m_1C == 0)
        result = sub_100060F0(0);
    window->m_038 = 1;
    return result;
}

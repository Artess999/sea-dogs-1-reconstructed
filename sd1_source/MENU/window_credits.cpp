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
int __fastcall ParseTextFormatSlot(const char *app, const char *key, int surface, MENU_UI_SLOT *slot);
int __fastcall ParseTextFormatWithPath(LOCALIZED_PATH *path, const char *app, const char *key, int surface,
                                       UI_FORMAT *format, int x, int y, int flags, int draw);
int __fastcall CreateLayoutButton(const char *app, const char *key, int surface, int id, int style, int flags,
                                  int callback, int owner, MENU_UI_SLOT *slot, Menu2D *menu2d);
int __fastcall RequestScreenSwitch(int screenIndex);

// ---------------------------------------------------------------------------
// Engine key binding table entry accessor (g_keyTable).
// ---------------------------------------------------------------------------

// ref 0x10001000
MENU_KEY_LINE *MenuKeyTable::GetLineAt(int index)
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
    m_ui2d = 0;
}

// ref 0x10001090
CreditsWindow::~CreditsWindow()
{
    Menu2D *d = m_ui2d;
    if (d)
    {
        d->~Menu2D();
        operator delete(d);
    }
}

// ref 0x100010C0 (slot 0)
void CreditsWindow::Create()
{
    m_ui2d = new Menu2D(g_vapi, 0);
    m_backgroundSurface = LoadImageUncached(g_menuPath->GetKey(g_strCredits, g_strBackground), g_pathPrefix);
    m_offsetX = 0;
    m_offsetY = 0;
    m_ui2d->SetViewport(0, 0);

    m_screenRect = g_screenRect;
    m_screenSurface = CreateTrackedSurface(&m_screenRect);
    int backgroundSurface = CreateTrackedSurface(&m_screenRect);
    DrawImageRect(backgroundSurface, m_backgroundSurface, &g_screenRect, 0);
    g_api2d->ReleaseSprite(m_backgroundSurface);
    m_backgroundSurface = backgroundSurface;

    char Buffer[256];
    int i = 0;
    MENU_UI_SLOT *title = &m_titles[0];
    while (i < 0x40)
    {
        sprintf(Buffer, g_strTitleD, i);
        if (!ParseTextFormatSlot(g_strCredits_2, Buffer, m_backgroundSurface, title))
            break;
        ++i;
        ++title;
    }

    sprintf(Buffer, g_strResourceTextsSIniCreditsIni, ((ENGINE_CONFIG *)g_gameInfo)->language);
    LOCALIZED_PATH *creditsPath = new LOCALIZED_PATH(Buffer, g_creditsDir, ((ENGINE_CONFIG *)g_gameInfo)->language);

    g_menuPath->GetRect(g_strCredits_3, g_strRectCredits, &m_viewRect, g_uiScaleX, g_uiScaleY);
    sscanf(g_menuPath->GetKey(g_strCredits_4, g_strDefaultDy), g_strDefaultDyFormat, &m_defaultDy);
    sscanf(g_menuPath->GetKey(g_strCredits_5, g_strDeltatimeDiv), g_strFormatFloat, &m_scrollDiv);
    if (m_scrollDiv <= g_zeroFloat)
        m_scrollDiv = 1.0f;
    m_defaultDy = (int)((float)m_defaultDy * g_uiScaleY);

    int totalHeight = 0;
    for (i = 0; i < 0x200; ++i)
    {
        sprintf(Buffer, g_strSCreditsD, i);
        if (ParseTextFormatWithPath(creditsPath, g_strCredits_6, Buffer, m_backgroundSurface, &m_lines[i], 0, 0, 1, 0))
            totalHeight += m_lines[i].y + m_defaultDy;
    }

    RECT contentRect;
    contentRect.right = m_viewRect.right - m_viewRect.left;
    m_totalHeight = totalHeight;
    contentRect.left = 0;
    contentRect.top = 0;
    contentRect.bottom = totalHeight;
    m_contentSurface = CreateTrackedSurface(&contentRect);

    UI_FORMAT temporaryLine;
    int lineY = 0;
    for (int drawIndex = 0; drawIndex < 0x200; ++drawIndex)
    {
        sprintf(Buffer, g_strSCreditsD_2, drawIndex);
        if (ParseTextFormatWithPath(creditsPath, g_strCredits_7, Buffer, m_contentSurface, &temporaryLine, 0, lineY, 1,
                                    1))
            lineY += m_lines[drawIndex].y + m_defaultDy;
    }

    if (creditsPath)
    {
        MenuEmptyCallback(creditsPath);
        operator delete(creditsPath);
    }

    m_scrollPos = (float)(m_viewRect.bottom - m_viewRect.top + 10);
    CreateLayoutButton(g_strCredits_8, g_strLbExit, m_backgroundSurface, 0, 0, 15, (int)CreditsWindowButtonNotify,
                       (int)this, &m_buttonSlots[0], m_ui2d);
}

// ref 0x10001430 (slot 1)
void CreditsWindow::Show()
{
    if (!m_created)
    {
        Create();
        m_created = 1;
    }
    DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
    m_ui2d->SetModal(0);
    m_ui2d->Reset();
    m_scrollForward = 0;
    m_scrollBack = 0;
    m_redraw = 1;
}

// ref 0x100014A0 (slot 4)
int CreditsWindow::Update()
{
    if (m_refresh)
    {
        DrawImageAt(m_screenSurface, m_backgroundSurface, 0, 0, 0);
        m_ui2d->Reset();
        m_refresh = 0;
        m_redraw = 1;
    }
    if (m_redraw)
    {
        DrawSurfaceAt(m_screenSurface, m_offsetX, m_offsetY, 0);
    }
    m_redraw = 0;
    return 1;
}

// ref 0x10001500 (slot 5)
int CreditsWindow::MouseMove(int delta)
{
    POINT pt;
    GetMenuCursorPos(&pt);

    if (fabs(m_scrollPos) > (double)(m_totalHeight + 10))
        m_scrollPos = (float)(m_viewRect.bottom - m_viewRect.top + 10);
    if (m_scrollForward)
        m_scrollPos = m_scrollPos - (float)(unsigned int)(10 * delta) / m_scrollDiv;
    if (m_scrollBack)
        m_scrollPos = (float)(unsigned int)(12 * delta) / m_scrollDiv + m_scrollPos;

    m_scrollPause -= delta;
    if (m_scrollPause <= 0)
    {
        m_scrollPause = 0;
        m_scrollPos = m_scrollPos - (float)(unsigned int)delta / m_scrollDiv;
    }

    DrawImageClippedToSurface(m_screenSurface, m_backgroundSurface, &m_viewRect, 0, 0, 0);
    DrawImageClipped(m_screenSurface, m_contentSurface, &m_viewRect, m_viewRect.left, m_viewRect.top + (int)m_scrollPos,
                     1);
    m_redraw = 1;
    m_ui2d->ProcessEvent(&pt, 275, delta, 0);
    return 1;
}

// ref 0x10001670 (slot 6)
int CreditsWindow::Input(int msg, int wParam, int lParam)
{
    POINT pt;
    GetMenuCursorPos(&pt);

    unsigned int event = (unsigned int)msg;
    switch (event)
    {
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE)
                RequestScreenSwitch(0);
            break;
        case WM_LBUTTONDOWN:
            m_scrollForward = 1;
            break;
        case WM_LBUTTONUP:
            m_scrollForward = 0;
            break;
        case WM_RBUTTONDOWN:
            m_scrollBack = 1;
            break;
        case WM_RBUTTONUP:
            m_scrollBack = 0;
            break;
        case WM_MOUSEWHEEL:
        {
            int steps = (int)(ShortToFloat(HIWORD(wParam)) * g_wheelStepScale);
            m_scrollPos += (float)(25 * steps);
            m_scrollPause = 3000;
            break;
        }
        default:
            break;
    }

    m_ui2d->ProcessEvent(&pt, msg, wParam, lParam);
    return 1;
}

// ref 0x10001760
void __fastcall CreditsWindowButtonNotify(MenuButton *button, CreditsWindow *window)
{
    int state = button->m_state;
    BOOL clicked = button->m_clickCode == 1;
    int left = button->m_rect.left;
    int top = button->m_rect.top;
    int id = button->m_id;
    button->m_clickCode = 0;

    int surface = window->m_buttonSlots[id].m_surfaces[state];
    DrawImageAt(window->m_screenSurface, surface, left, top, 1);

    if (clicked && button->m_id == 0)
        RequestScreenSwitch(0);
    window->m_redraw = 1;
}

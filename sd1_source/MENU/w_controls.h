#ifndef _MENU_W_CONTROLS_H_
#define _MENU_W_CONTROLS_H_

#include "MENU.h"
#include "idf.h"
#include "MENU_idf.h"

// One key-control row descriptor loaded from [KeyControls] control%d.
// Layout matches the 0x16C-byte structure filled by sub_10007AB0.
struct MENU_CONTROL_ENTRY
{
    char  text[0x100];          // +0x000 format string
    RECT  rect;                 // +0x100 measured text rectangle
    int   x;                    // +0x110 scaled X offset
    int   y;                    // +0x114 scaled Y offset
    char  fontName[0x40];       // +0x118 .. +0x157
    int   fontSize;             // +0x158
    int   flags;                // +0x15C text flags
    dword color;                // +0x160 text color
    int   code;                 // +0x164 control group index (0..5)
    int   keyIndex;             // +0x168 key binding table index (-1 = none)
};                              // size 0x16C

// One of the six control groups. Groups live contiguously at object +0x8698.
struct MENU_KEY_GROUP
{
    dword            surface;   // +0x000 group render surface
    RECT             rect;      // +0x004 group rectangle (0,0,width,height)
    int              count;     // +0x014 number of active rows
    MENU_CONTROL_ENTRY items[48]; // +0x018 .. +0x4457
};                              // size 0x4458

// Key controls screen (0x2A4E4 bytes, reference vtable 0x1001A158).
class KeyControlsWindow : public MenuScreenBase
{
public:
    KeyControlsWindow();                            // 0x10001D60
    ~KeyControlsWindow();                           // 0x10001DA0

    virtual int Create();                           // slot 0  0x10001DD0
    virtual void Show();                            // slot 1  0x10002380
    virtual int Update();                           // slot 4  0x100023D0
    virtual int Input(int a2, int a3, int a4);      // slot 6  0x10002C50
    int  BuildControls();                           // 0x10002050
    int  SelectItem(int group, int item, int highlight); // 0x100024E0
    int  HitTest(POINT * pt);                       // 0x10002740
    void RenderItem(int group, int item);           // 0x100028D0
    void ClampScroll();                             // 0x10002B00
    void RestoreDefaults();                         // 0x100031E0
    void SaveControls();                            // 0x10003260

    dword    unk_8684;              // +0x8684
    dword    m_overlaySurface;      // +0x8688 1x1 overlay image surface
    int      m_editing;             // +0x868C key capture active
    dword    unk_8690[2];           // +0x8690 .. +0x8697
    MENU_KEY_GROUP m_groups[6];     // +0x8698 .. +0x220A7 six control groups
    IDF_FIELD m_keyFields[256];    // +0x220A8 .. +0x2A4A7 #Key_%d# names
    RECT     m_controlsRect;        // +0x2A4A8 "rect_controls"
    dword    unk_2A4B8[2];          // +0x2A4B8 .. +0x2A4BF
    int      m_captureGroup;        // +0x2A4C0 group being rebound
    int      m_captureItem;         // +0x2A4C4 row being rebound
    MenuTextPanel * m_descControl;  // +0x2A4C8 EditControlsDesc control
    MenuTextPanel * m_keysControl;  // +0x2A4CC EditControlsKeys control
    dword    unk_2A4D0;             // +0x2A4D0
    int      m_scrollY;             // +0x2A4D4 vertical scroll offset
    int      m_contentHeight;       // +0x2A4D8 total scrolled content height
    int      m_selectedGroup;       // +0x2A4DC selected group (-1 = none)
    int      m_selectedItem;        // +0x2A4E0 selected row (-1 = none)
};                                  // size 0x2A4E4

// 0x10003360 button notification callback.
int __fastcall sub_10003360(MenuButton * button, KeyControlsWindow * window);

#endif

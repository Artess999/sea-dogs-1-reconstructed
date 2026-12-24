#ifndef _RANSACK_WIN_H_
#define _RANSACK_WIN_H_

#include "RANSACK.h"

class Ransack2D;
class RansackButton;
class RansackTextPanel;

typedef void(__fastcall *RANSACK_WINDOW_CALLBACK)(dword arg, dword button);

// Common 0x60-byte base prefix shared by the message box, ShipExchange and
// Transfer windows (reference vtable slot order 0x100016D0..0x10001680).
class RansackWindowBase
{
public:
    RansackWindowBase()
    {
        m_active = 1;
        m_created = 0;
        m_backgroundSurface = 0xFFFFFFFF;
        m_screenSurface = 0xFFFFFFFF;
        m_redraw = 1;
        unk_040 = 0;
        m_canBringToFront = 0;
        m_modal = 0;
        unk_05C = 0;
        m_refresh = 1;
    }

    virtual void Create() = 0;                      // slot 0
    virtual void Show() = 0;                        // slot 1
    virtual int Activate() = 0;                     // slot 2
    virtual int AlwaysOne();                        // slot 3  0x10001660
    virtual int Update() = 0;                       // slot 4
    virtual int MouseMove(int delta) = 0;           // slot 5
    virtual int Input(int event, int wParam, int lParam) = 0;  // slot 6
    virtual BOOL OnNotify(void *message) = 0;                  // slot 7
    virtual void NoopArg(int value);                           // slot 8  0x10001670

    virtual void Noop()
    {
    }  // slot 9  0x10001680

    dword m_backgroundSurface;  // +0x004 surface handle (-1)
    dword m_screenSurface;      // +0x008 surface handle (-1)
    dword unk_00C;              // +0x00C
    dword m_created;            // +0x010 created flag
    dword m_active;             // +0x014 active flag

    dword m_offsetX;  // +0x018 window x
    dword m_offsetY;  // +0x01C window y
    dword unk_020;    // +0x020
    dword unk_024;    // +0x024
    dword unk_028;    // +0x028
    dword unk_02C;    // +0x02C
    dword unk_030;    // +0x030
    dword unk_034;    // +0x034
    dword m_redraw;   // +0x038 needs-redraw flag
    dword m_refresh;  // +0x03C needs-reset/visible flag
    dword unk_040;    // +0x040

    union
    {
        RECT m_screenRect;  // +0x044 .. +0x053

        struct
        {
            LONG m_rectLeft;    // +0x044 left
            LONG m_rectTop;     // +0x048 top
            LONG m_rectRight;   // +0x04C right
            LONG m_rectBottom;  // +0x050 bottom
        };
    };

    dword m_canBringToFront;  // +0x054
    dword m_modal;            // +0x058
    dword unk_05C;            // +0x05C
};

// One message-box button descriptor (0x1D0 bytes).  RansackCreateButton
// (0x10003E40) fills the text/layout fields and stores the created button at
// +0x1CC; RansackWindowButtonNotify (0x10001EF0) reads the per-state images.
struct RANSACK_DIALOG_SLOT
{
    char m_text[0x80];        // +0x000 .. +0x07F button text ("txt:")
    char m_text1[0x100];      // +0x080 .. +0x17F alternate text ("txt1:")
    int m_x;                  // +0x180 layout x offset
    int m_y;                  // +0x184 layout y offset
    byte pad_188[8];          // +0x188 .. +0x18F
    int m_type;               // +0x190 "type:" index (-1 = none)
    int m_surfaces[4];        // +0x194 .. +0x1A3 normal/hover/pressed/disabled
    byte pad_1A4[0x28];       // +0x1A4 .. +0x1CB
    RansackButton *m_widget;  // +0x1CC created button control
};

// Message-box window (0x9B4 bytes).
class RansackWindow : public RansackWindowBase
{
public:
    RansackWindow();   // 0x10001610
    ~RansackWindow();  // 0x10001690

    virtual void Create();                      // slot 0  0x100016D0
    virtual void Show();                        // slot 1  0x100018C0
    virtual int Activate();                     // slot 2  0x10001920
    virtual int Update();                       // slot 4  0x10001930
    virtual int MouseMove(int delta);           // slot 5  0x100019C0
    virtual int Input(int event, int wParam, int lParam);  // slot 6  0x10001A10
    virtual BOOL OnNotify(void *message);                  // slot 7  0x10001A00

    void OpenDialog(int image, char *source, int callbackData, int flags, int callback);  // 0x10001BE0
    void CloseDialog();
    void ResetDialog();

    RANSACK_DIALOG_SLOT m_slots[5];   // +0x060 .. +0x96F
    int m_buttonOrder[5];             // +0x970 .. +0x983 active button ids
    int m_currentButton;              // +0x984 index into m_buttonOrder
    int m_buttonCount;                // +0x988 active button count
    Ransack2D *m_ui2d;                // +0x98C
    RansackTextPanel *m_editControl;  // +0x990 dialog text control
    dword m_frameImage;               // +0x994 created image handle (-1)

    union
    {
        RECT m_frameRect;  // +0x998 .. +0x9A7 dialog frame
        int m_frame[4];    // +0x998 .. +0x9A7 GetRectKey target
    };

    dword m_callbackData;                // +0x9A8 first callback argument
    dword m_dialogFlags;                 // +0x9AC button/flag mask
    RANSACK_WINDOW_CALLBACK m_callback;  // +0x9B0 button notify callback
};

// Typed views of the game fleet/ship objects used by RansackFleetAddShip
// (0x100021C0) and RansackFleetRemoveSlot (0x10002280).
struct RANSACK_FLEET_OVERLAY;

struct RANSACK_FLEET_SHIP_OVERLAY
{
    byte pad_000[0x128];             // +0x000 .. +0x127
    RANSACK_FLEET_OVERLAY *m_fleet;  // +0x128 owning fleet/leader
};

struct RANSACK_FLEET_OVERLAY
{
    byte pad_000[0x12C];                       // +0x000 .. +0x12B
    RANSACK_FLEET_OVERLAY *m_leader;           // +0x12C leader reference copied to ship+0x128
    RANSACK_FLEET_SHIP_OVERLAY *m_ships[7];    // +0x130 .. +0x148 fleet member slots
    byte pad_14C[0xA40 - 0x14C];               // +0x14C .. +0xA3F
    RANSACK_FLEET_SHIP_OVERLAY *m_reserve[6];  // +0xA40 .. +0xA54 reserve/prize slots

    int AddShip(void *shipPtr);     // +0x100021C0
    int RemoveSlot(void *shipPtr);  // +0x10002280
};

int __fastcall RansackWindowButtonNotify(RansackButton *button, RansackWindow *win);
int __fastcall RansackWindowEditNotify(RansackTextPanel *edit, RansackWindow *win);

#endif

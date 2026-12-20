#ifndef _ENGINE_H_
#define _ENGINE_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "idf.h"
#include "ENGINE_SERVER_TYPES.h"

// ---------------------------------------------------------------------------
// Engine font manager (global object 0x711F78, vtable 0x431340).
// ---------------------------------------------------------------------------
struct ENGINE_FONT_COLOR
{
    float m_a;          // +0x00
    float m_b;          // +0x04
    dword m_rgb;        // +0x08
    dword m_alpha;      // +0x0C
    dword m_pad[4];     // +0x10
};

class ENGINE_FONT_MANAGER
{
public:
    ENGINE_FONT_MANAGER();
    virtual ~ENGINE_FONT_MANAGER();

    void * m_fonts[256];            // +0x0004 .. +0x0403
    dword m_unk_0404[2];            // +0x0404
    ENGINE_FONT_COLOR m_colors[6];  // +0x040C .. +0x04CB
    dword m_unk_04CC[6];            // +0x04CC .. +0x04E3 (incl. zeroed 0x4E4 block below)
    dword m_unk_04E4[4];            // +0x04E4 .. +0x04F3
    dword m_unk_04F4[0x400];        // +0x04F4 .. +0x14F3
    float m_scaleX;                 // +0x14F4
    float m_scaleY;                 // +0x14F8
    dword m_unk_14FC;               // +0x14FC
};

// ---------------------------------------------------------------------------
// Model/geometry cache (global object 0x7C9388, 0x1000 records of 0x13C).
// ---------------------------------------------------------------------------
struct ENGINE_CACHE_ENTRY
{
    int    m_used;      // +0x00
    void * m_dataA;     // +0x04
    dword  m_pad_08[3]; // +0x08
    void * m_dataB;     // +0x14
    byte   m_pad_18[0x124]; // +0x18 .. +0x13B
};

class ENGINE_CACHE
{
public:
    ENGINE_CACHE();
    ~ENGINE_CACHE();

    int m_count;                    // +0x0000
    int m_total;                    // +0x0004
    dword m_pad_08[9];              // +0x0008 .. +0x002B
    ENGINE_CACHE_ENTRY m_entries[0x1000]; // +0x002C
};

// ---------------------------------------------------------------------------
// Engine.ini file-name holder (global object 0x7C8D30).
// ---------------------------------------------------------------------------
class ENGINE_INI_NAME
{
public:
    ENGINE_INI_NAME(const char * fileName);
    ~ENGINE_INI_NAME();

    char m_fileName[0x108];         // +0x0000
};

// ---------------------------------------------------------------------------
// MCI AVI playback helper (global object 0x9A3C70).
// ---------------------------------------------------------------------------
class ENGINE_MCI_VIDEO
{
public:
    ENGINE_MCI_VIDEO();
    ~ENGINE_MCI_VIDEO();

    void SetWnd(HWND hwnd);

    MCIDEVICEID m_device;           // +0x000
    dword m_unk_004;                // +0x004
    dword m_unk_008[0x14];          // +0x008 .. +0x057
    HWND m_hwnd;                    // +0x058
    char m_errorText[0x100];        // +0x05C .. +0x15B
    byte m_pad_15C[4];              // +0x15C .. +0x15F
};

#endif

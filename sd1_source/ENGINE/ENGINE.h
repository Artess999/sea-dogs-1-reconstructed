#ifndef _ENGINE_H_
#define _ENGINE_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"

// Indexed data file reader used by the engine core (same format as the
// module-local IDF readers).
struct ENGINE_IDF_FIELD
{
    dword id;               // +0x00
    char  name[64];         // +0x04
    char  value[64];        // +0x44
};

struct ENGINE_IDF_CACHE_ENTRY
{
    dword count;            // +0x00
    ENGINE_IDF_FIELD fields[32]; // +0x04
};

class ENGINE_IDF
{
public:
    ENGINE_IDF();
    virtual ~ENGINE_IDF();
    virtual int Open(const char * fileName);

    int LoadIndex();
    int LoadRecord(int index);

    dword m_header04;                 // +0x0004
    dword m_recordCount;              // +0x0008
    dword m_header0C;                 // +0x000C
    dword m_fieldCount;               // +0x0010
    ENGINE_IDF_FIELD m_fields[32];    // +0x0014 .. +0x1093
    int m_cacheEnabled;               // +0x1094
    int m_cacheCount;                 // +0x1098
    int m_cacheNext;                  // +0x109C
    dword m_cacheIndices[32];         // +0x10A0 .. +0x111F
    ENGINE_IDF_CACHE_ENTRY m_cache[32]; // +0x1120 .. +0x2219F
    HANDLE m_file;                    // +0x221A0
    int m_cachedRecord;               // +0x221A4
    dword m_unk_221A8;                // +0x221A8
    char m_fileName[260];             // +0x221AC .. +0x222AF
    dword * m_recordOffsets;          // +0x222B0
    dword * m_recordKeys;             // +0x222B4
};

// ---------------------------------------------------------------------------
// Small interface object constructed at SERVER+0x498F4 (0x401000).
// Two adjacent vtables: derived 0x4311F0 (11 slots), base 0x43121C (9 slots).
// ---------------------------------------------------------------------------
class ENGINE_BASE
{
public:
    virtual ~ENGINE_BASE();
    virtual dword InitBase(void * api);
    virtual dword Notify0(void * a) { return 0; }
    virtual dword Notify0b(void * a) { return 0; }
    virtual dword Notify1(void * a, dword b) { return 0; }
    virtual dword Notify2(void * a, dword b, dword c) { return 0; }
    virtual dword Notify3(void * a) { return 0; }
    virtual dword Notify4(void * a) { return 0; }
    virtual dword Notify5(void * a, dword b) { return 0; }
};

class ENGINE_API_OBJECT : public ENGINE_BASE
{
public:
    ENGINE_API_OBJECT();
    virtual ~ENGINE_API_OBJECT() {}
    virtual dword InitBase(void * api);
    virtual dword Notify0b(void * a);
    virtual dword Notify1(void * a, dword b);
    virtual dword Notify3(void * a);
    virtual dword SetValue(dword index, float value);
    virtual dword SetParams(float a, float b, float c, float d, float e, float f);

    dword m_pad_04[2];      // +0x04 .. +0x0B
    dword m_0C;             // +0x0C
    int   m_10;             // +0x10 (-1)
    dword m_14;             // +0x14
    dword m_18;             // +0x18 (1)
    byte  m_1C[0x68];       // +0x1C .. +0x83
    byte  m_84[0x40];       // +0x84 .. +0xC3
    byte  m_C4[0x40];       // +0xC4 .. +0x103
    dword m_104[3];         // +0x104 .. +0x10F
    byte  m_110[0x30];      // +0x110 .. +0x13F
    float m_140[6];         // +0x140 .. +0x157
};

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

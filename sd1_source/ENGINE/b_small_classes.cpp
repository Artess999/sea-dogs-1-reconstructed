#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <string.h>
#include "ENGINE.h"

// ---------------------------------------------------------------------------
// ENGINE_API_OBJECT / ENGINE_BASE (reference 0x401000..0x401070, 0x4010a0,
// 0x4010c0, 0x4010d0, 0x401120, 0x401140, 0x401d80, 0x411980, 0x4119c0).
// ---------------------------------------------------------------------------

ENGINE_BASE::~ENGINE_BASE()
{
}

dword ENGINE_BASE::InitBase(void * api)
{
    return 1;
}

dword ENGINE_BASE::Notify0(void * a)
{
    return 0;
}

dword ENGINE_BASE::Notify0b(void * a)
{
    return 0;
}

dword ENGINE_BASE::Notify1(void * a, dword b)
{
    return 0;
}

dword ENGINE_BASE::Notify2(void * a, dword b, dword c)
{
    return 0;
}

dword ENGINE_BASE::Notify3(void * a)
{
    return 0;
}

dword ENGINE_BASE::Notify4(void * a)
{
    return 0;
}

dword ENGINE_BASE::Notify5(void * a, dword b)
{
    return 0;
}

ENGINE_API_OBJECT::ENGINE_API_OBJECT()
{
    memset(m_84, 0, sizeof(m_84));
    memset(m_104, 0, sizeof(m_104));
    memset(m_140, 0, sizeof(m_140));
    m_18 = 1;
    m_10 = -1;
}

dword ENGINE_API_OBJECT::InitBase(void * api)
{
    m_0C = 16;
    return 1;
}

dword ENGINE_API_OBJECT::Notify0b(void * a)
{
    return 0;
}

dword ENGINE_API_OBJECT::Notify1(void * a, dword b)
{
    return 1;
}

dword ENGINE_API_OBJECT::Notify3(void * a)
{
    return 0;
}

dword ENGINE_API_OBJECT::SetValue(dword index, float value)
{
    m_140[index] = value;
    return 1;
}

dword ENGINE_API_OBJECT::SetParams(float a, float b, float c, float d, float e, float f)
{
    m_140[0] = a;
    m_140[1] = b;
    m_140[2] = c;
    m_140[3] = d;
    m_140[4] = e;
    m_140[5] = f;
    return 1;
}

// ---------------------------------------------------------------------------
// Font manager.
// Reference: constructor 0x40D590, scalar deleting destructor 0x40D610,
// destructor 0x40D650, vtable 0x431340.
// ---------------------------------------------------------------------------

ENGINE_FONT_MANAGER::ENGINE_FONT_MANAGER()
{
    memset(m_fonts, 0, sizeof(m_fonts));
    memset(&m_unk_04E4[0], 0, sizeof(m_unk_04E4));
    memset(&m_unk_0404[0], 0, 0x30 * sizeof(dword));
    for (int i = 0; i < 6; ++i)
    {
        m_colors[i].m_rgb = 0x00FFFFFF;
        m_colors[i].m_alpha = 0xFF000000;
        m_colors[i].m_b = 0.5f;
        m_colors[i].m_a = 0.99999f;
    }
    m_scaleX = 1.0f;
    m_scaleY = 1.0f;
    m_unk_14FC = 0;
}

ENGINE_FONT_MANAGER::~ENGINE_FONT_MANAGER()
{
    for (int i = 0; i < 256; ++i)
    {
        if (m_fonts[i])
            operator delete(m_fonts[i]);
    }
}

// ---------------------------------------------------------------------------
// Geometry/model cache.
// Reference: constructor 0x40EC50, destructor 0x40EC80.
// ---------------------------------------------------------------------------

ENGINE_CACHE::ENGINE_CACHE()
{
    m_count = 0;
    m_total = 0;
    for (int i = 0; i < 0x1000; ++i)
    {
        m_entries[i].m_used = 0;
        m_entries[i].m_dataB = 0;
    }
}

ENGINE_CACHE::~ENGINE_CACHE()
{
    for (int i = 0; i < m_count; ++i)
    {
        if (m_entries[i].m_used)
            operator delete(m_entries[i].m_dataA);
        if (m_entries[i].m_dataB)
            operator delete(m_entries[i].m_dataB);
    }
}

// ---------------------------------------------------------------------------
// Engine.ini name holder.
// Reference: constructor 0x410B40, empty destructor 0x410B70 (ICF nullsub_1).
// ---------------------------------------------------------------------------

ENGINE_INI_NAME::ENGINE_INI_NAME(const char * fileName)
{
    strcpy(m_fileName, fileName);
}

ENGINE_INI_NAME::~ENGINE_INI_NAME()
{
}

// ---------------------------------------------------------------------------
// MCI AVI player.
// Reference: constructor 0x417EF0, destructor 0x417F00, SetWnd 0x417F20.
// ---------------------------------------------------------------------------

ENGINE_MCI_VIDEO::ENGINE_MCI_VIDEO()
{
    m_device = 0;
}

ENGINE_MCI_VIDEO::~ENGINE_MCI_VIDEO()
{
    mciSendCommandA(m_device, MCI_CLOSE, 2, (DWORD_PTR)&m_unk_004);
}

void ENGINE_MCI_VIDEO::SetWnd(HWND hwnd)
{
    m_hwnd = hwnd;
}

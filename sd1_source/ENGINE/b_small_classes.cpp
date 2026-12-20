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

dword ENGINE_BASE::InitBase(void *api)
{
    return 1;
}

ENGINE_API_OBJECT::ENGINE_API_OBJECT()
{
    memset(m_matrix, 0, sizeof(m_matrix));
    memset(m_unk_104, 0, sizeof(m_unk_104));
    memset(m_cameraParams, 0, sizeof(m_cameraParams));
    m_unk_18 = 1;
    m_texture = -1;
}

dword ENGINE_API_OBJECT::InitBase(void *api)
{
    m_flags = 16;
    return 1;
}

dword ENGINE_API_OBJECT::Execute(dword DeltaTime)
{
    return 0;
}

dword ENGINE_API_OBJECT::Realize(dword DeltaTime, dword viewportCode)
{
    return 1;
}

dword ENGINE_API_OBJECT::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword ENGINE_API_OBJECT::SetValue(dword index, float value)
{
    m_cameraParams[index] = value;
    return 1;
}

dword ENGINE_API_OBJECT::SetAllValues(float value0, float value1, float value2, float value3, float value4,
                                      float value5)
{
    m_cameraParams[0] = value0;
    m_cameraParams[1] = value1;
    m_cameraParams[2] = value2;
    m_cameraParams[3] = value3;
    m_cameraParams[4] = value4;
    m_cameraParams[5] = value5;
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
    memset(&m_clipRect, 0, sizeof(m_clipRect));
    memset(m_vertices, 0, sizeof(m_vertices));
    for (int i = 0; i < 6; ++i)
    {
        m_vertices[i].m_rgb = 0x00FFFFFF;
        m_vertices[i].m_alpha = 0xFF000000;
        m_vertices[i].m_b = 0.5f;
        m_vertices[i].m_a = 0.99999f;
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
    m_records[0].m_unk_00 = 0;
    m_records[0].m_unk_04 = 0;
    for (int i = 0; i < 0x1000; ++i)
    {
        m_records[i].m_partCount = 0;
        m_records[i].m_extra.m_pointer = 0;
    }
}

ENGINE_CACHE::~ENGINE_CACHE()
{
    for (int i = 0; i < m_records[0].m_unk_00; ++i)
    {
        if (m_records[i].m_partCount)
            operator delete(m_records[i].m_parts[0]);
        if (m_records[i].m_extra.m_pointer)
            operator delete(m_records[i].m_extra.m_pointer);
    }
}

// ---------------------------------------------------------------------------
// Engine.ini name holder.
// Reference: constructor 0x410B40, empty destructor 0x410B70 (ICF nullsub_1).
// ---------------------------------------------------------------------------

ENGINE_INI_NAME::ENGINE_INI_NAME(const char *fileName)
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
    mciSendCommandA(m_device, MCI_CLOSE, 2, (DWORD_PTR)&m_closeParms);
}

void ENGINE_MCI_VIDEO::SetWnd(HWND hwnd)
{
    m_hwnd = hwnd;
}

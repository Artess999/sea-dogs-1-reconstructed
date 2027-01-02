#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <string.h>
#include "ENGINE.h"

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
    memset(m_angles, 0, sizeof(m_angles));
    memset(m_cameraParams, 0, sizeof(m_cameraParams));
    m_active = 1;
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

long ENGINE_API_OBJECT::Realize(dword DeltaTime, long viewportCode)
{
    return 1;
}

dword ENGINE_API_OBJECT::ProcessMessage(LPBYTE pData)
{
    return 0;
}

dword ENGINE_API_OBJECT::SetValue(dword cameraParamIndex, float cameraParamValue)
{
    if (cameraParamIndex >= ENGINE_CAMERA_PARAM_COUNT)
    {
        return 0;
    }
    m_cameraParams[cameraParamIndex] = cameraParamValue;
    return 1;
}

dword ENGINE_API_OBJECT::SetAllValues(float cameraPosX, float cameraPosY, float cameraPosZ, float cameraAngleX,
                                      float cameraAngleY, float cameraAngleZ)
{
    m_cameraParams[0] = cameraPosX;
    m_cameraParams[1] = cameraPosY;
    m_cameraParams[2] = cameraPosZ;
    m_cameraParams[3] = cameraAngleX;
    m_cameraParams[4] = cameraAngleY;
    m_cameraParams[5] = cameraAngleZ;
    return 1;
}

ENGINE_FONT_MANAGER::ENGINE_FONT_MANAGER()
{
    memset(m_fonts, 0, sizeof(m_fonts));
    memset(&m_clipRect, 0, sizeof(m_clipRect));
    memset(m_vertices, 0, sizeof(m_vertices));
    for (int i = 0; i < (int)(ENGINE_FONT_VERTEX_COUNT); ++i)
    {
        m_vertices[i].m_diffuse = 0x00FFFFFF;
        m_vertices[i].m_specular = 0xFF000000;
        m_vertices[i].m_rhw = 0.5f;
        m_vertices[i].m_z = 0.99999f;
    }
    m_scaleX = 1.0f;
    m_scaleY = 1.0f;
    m_unk_14FC = 0;
}

ENGINE_FONT_MANAGER::~ENGINE_FONT_MANAGER()
{
    for (int i = 0; i < (int)(ENGINE_FONT_CAPACITY); ++i)
    {
        if (m_fonts[i])
            operator delete(m_fonts[i]);
    }
}

GEOMETRY::GEOMETRY()
{
    m_count = 0;
    m_cacheLimit = 0;
    for (int i = 0; i < (int)(ENGINE_GEOM_RECORD_CAPACITY); ++i)
    {
        m_records[i].m_lodCount = 0;
        m_records[i].m_bsp.m_root = 0;
    }
}

GEOMETRY::~GEOMETRY()
{
    for (int i = 0; i < m_count; ++i)
    {
        if (m_records[i].m_lodCount)
            operator delete(m_records[i].m_lods[0]);
        if (m_records[i].m_bsp.m_root)
            operator delete(m_records[i].m_bsp.m_root);
    }
}

ENGINE_INI_NAME::ENGINE_INI_NAME(const char *fileName)
{
    strcpy(m_fileName, fileName);
}

ENGINE_INI_NAME::~ENGINE_INI_NAME()
{
}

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

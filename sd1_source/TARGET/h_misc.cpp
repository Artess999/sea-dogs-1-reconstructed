#include <windows.h>
#include "TARGET.h"

TARGET::~TARGET()
{
    if (m_font > 0)
        m_api->ReleaseFontPage((dword)m_font);

    m_api->SetWatcher(0, m_id, 0);

    if (m_path)
        delete m_path;
}

TARGET_DEFAULT Default;
TARGET_WORLD_DATA g_targetData;
dword g_textureFill;
float g_scaleX;
dword g_textureTube;
float g_scaleY;
dword g_unused43108;
char g_emptyLogic[4];
char g_emptySub[4];
char g_emptySuffix[8];

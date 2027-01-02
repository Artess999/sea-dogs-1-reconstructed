#include <windows.h>
#include "TARGET.h"

TARGET::~TARGET()
{
    if (m_font > 0 && m_api)
    {
        m_api->ReleaseFontPage(m_font);
    }

    if (m_api)
    {
        m_api->SetWatcher(0, m_id, 0);
    }

    if (m_path)
        delete m_path;
    m_path = 0;
}

TARGET_DEFAULT Default;
TARGET_WORLD_DATA g_targetData;
dword g_textureFill;
float g_scaleX;
dword g_textureTube;
float g_scaleY;
dword g_unused43108;
char g_emptyLogic[TARGET_EMPTY_PATH_CAPACITY];
char g_emptySub[TARGET_EMPTY_PATH_CAPACITY];
char g_emptySuffix[TARGET_EMPTY_SUFFIX_CAPACITY];

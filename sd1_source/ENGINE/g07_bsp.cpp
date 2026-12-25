#include <windows.h>
#include "g07_geometry.h"

// 0x403d70
BspBuildNode::~BspBuildNode()
{
    if (m_frontChild)
    {
        delete m_frontChild;
    }
    if (m_backChild)
    {
        delete m_backChild;
    }
}

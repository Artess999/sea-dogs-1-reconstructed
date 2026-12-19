#include <windows.h>
#include "g07_geometry.h"

// 0x403d70
BspBuildNode::~BspBuildNode()
{
    if (m_frontChild)
    {
        m_frontChild->~BspBuildNode();
        ::operator delete(m_frontChild);
    }
    if (m_backChild)
    {
        m_backChild->~BspBuildNode();
        ::operator delete(m_backChild);
    }
}

#include <windows.h>
#include <string.h>
#include "DEMOLOGIC.h"

DEMOLOGIC_INNER::DEMOLOGIC_INNER()
{
    memset(m_34, 0, sizeof(m_34));
    memset(m_04, 0, sizeof(m_04));
    memset(m_1C, 0, sizeof(m_1C));

    m_04[0] = 60000;
    m_04[1] = 60;
    m_04[2] = 24;
    m_04[3] = 31;
    m_04[4] = 12;
    m_04[5] = (dword)-1;
    m_1C[0] = 0;
    m_1C[1] = 1;
    m_1C[2] = 0;
    m_1C[3] = 1;
    m_1C[4] = 1;
    m_1C[5] = 0;
    m_4C = 1.0f;
    m_50 = (dword)-1;
    m_54 = 0;
    m_58 = 0;
}

DEMOLOGIC_SHIP::DEMOLOGIC_SHIP()
{
    memset((char *)this + 0x178, 0, 0x338);
    memset((char *)this + 0x4D4, 0, 0x2F0);
    memset((char *)this + 0x4B0, 0, 0x24);
    memset((char *)this + 0x7EC, 0, 0x50);
    memset((char *)this + 0x83C, 0, 0x200);
    *(dword *)((char *)this + 0xA58) = 0;
    *(dword *)((char *)this + 0xA5C) = 0;
    memset((char *)this + 0x12C, 0, 0x20);
    memset((char *)this + 0x8C, 0, 0x20);
    *(dword *)((char *)this + 0x128) = 0;
    m_88 = 0;
    memset((char *)this + 0xA3C, 0, 0x1C);
    m_84 = 3000;
    *(dword *)((char *)this + 0x1CC) = 1;
    *(dword *)((char *)this + 0xA3C) = (dword)-1;
}

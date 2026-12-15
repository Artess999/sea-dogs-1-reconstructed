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
    memset(&m_body, 0, sizeof(m_body));
    memset(&m_tail, 0, sizeof(m_tail));
    memset(m_4B0, 0, sizeof(m_4B0));
    memset(m_7EC, 0, sizeof(m_7EC));
    memset(m_83C, 0, sizeof(m_83C));
    m_A58 = 0;
    m_A5C = 0;
    memset(m_12C, 0, sizeof(m_12C));
    memset(m_8C, 0, sizeof(m_8C));
    m_128 = 0;
    m_88 = 0;
    memset(&m_state, 0, sizeof(m_state));
    m_84 = 3000;
    m_body.m_1CC = 1;
    m_state.m_A3C = (dword)-1;
}

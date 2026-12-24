#include <windows.h>
#include <string.h>
#include "DEMOLOGIC.h"

DEMOLOGIC_INNER::DEMOLOGIC_INNER()
{
    memset(unk_34, 0, sizeof(unk_34));
    memset(unk_04, 0, sizeof(unk_04));
    memset(unk_1C, 0, sizeof(unk_1C));

    unk_1C[0] = 0;
    unk_1C[1] = 1;
    unk_1C[2] = 0;
    unk_1C[3] = 1;
    unk_1C[4] = 1;
    unk_1C[5] = 0;
    unk_04[0] = 60000;
    unk_4C = 1.0f;
    unk_04[1] = 60;
    unk_04[2] = 24;
    unk_04[3] = 31;
    unk_04[4] = 12;
    unk_04[5] = 0xFFFFFFFF;
    unk_50 = 0xFFFFFFFF;
    unk_54 = 0;
    unk_58 = 0;
}

DEMOLOGIC_SHIP::DEMOLOGIC_SHIP()
{
    memset(&m_body, 0, sizeof(m_body));
    memset(&m_tail, 0, sizeof(m_tail));
    memset(unk_4B0, 0, sizeof(unk_4B0));
    memset(unk_7EC, 0, sizeof(unk_7EC));
    memset(unk_83C, 0, sizeof(unk_83C));
    unk_A58 = 0;
    unk_A5C = 0;
    memset(unk_12C, 0, sizeof(unk_12C));
    memset(unk_8C, 0, sizeof(unk_8C));
    unk_128 = 0;
    unk_88 = 0;
    memset(&m_state, 0, sizeof(m_state));
    unk_84 = 3000;
    m_body.m_active = 1;
    m_state.unk_A3C = 0xFFFFFFFF;
}

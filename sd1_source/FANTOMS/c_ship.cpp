#include <windows.h>
#include <string.h>
#include "FANTOMS.h"

FantomCargo::FantomCargo()
{
    memset(&m_block34, 0, sizeof(m_block34));
    memset(&m_block04, 0, sizeof(m_block04));
    memset(&m_block1C, 0, sizeof(m_block1C));
    m_block04.m_04 = 60000;
    m_4C = 1.0f;
    m_block04.m_08 = 60;
    m_block04.m_0C = 24;
    m_block04.m_10 = 31;
    m_block04.m_14 = 12;
    m_block1C.m_1C = 0;
    m_block1C.m_20 = 1;
    m_block1C.m_24 = 0;
    m_block1C.m_28 = 1;
    m_block1C.m_2C = 1;
    m_block1C.m_30 = 0;
    m_block04.m_18 = -1;
    m_50 = -1;
    m_54 = 0;
    m_58 = 0;
}

FantomShip::FantomShip()
{
    memset(&m_block178, 0, sizeof(m_block178));
    memset(&m_block4D4, 0, sizeof(m_block4D4));
    memset(unk_4B0, 0, sizeof(unk_4B0));
    memset(unk_7EC, 0, sizeof(unk_7EC));
    memset(&m_block83C, 0, sizeof(m_block83C));
    m_tableA = 0;
    m_tableB = 0;
    memset(unk_12C, 0, sizeof(unk_12C));
    memset(&m_block08C, 0, sizeof(m_block08C));
    m_128 = 0;
    m_088 = 0;
    memset(&m_blockA3C, 0, sizeof(m_blockA3C));
    m_084 = 3000;
    m_block178.m_1CC = 1;
    m_blockA3C.m_A3C = -1;
}

void * FantomShip::SetTables(void * tableA, void * tableB)
{
    m_tableA = tableA;
    m_tableB = tableB;
    return tableA;
}

BOOL FantomShip::SetName(const char * name)
{
    if (!name)
        return 0;
    int len = (int)strlen(name);
    if (len >= 0x20)
        return 0;
    memset(m_block178.name, 0, sizeof(m_block178.name));
    memcpy(m_block178.name, name, len);
    return 1;
}

int FantomShip::AddGood(const char * name, int count)
{
    if (m_tableA)
    {
        int i = 0;
        int offset = 0;
        while (offset < 0x1000)
        {
            if (!((char *)m_tableA + offset))
                return 0;
            if (_strcmpi(name, (char *)m_tableA + offset) == 0)
            {
                if (i < 0 || i >= 0x80)
                    return 0;
                m_block4D4.goods[i] += count;
                if (m_block178.special[i] < 0)
                    m_block178.special[i] = 0;
                return count;
            }
            offset += 0x20;
            ++i;
        }
    }
    return 0;
}

int FantomShip::RemoveGood(const char * name, int count)
{
    if (!m_tableA)
        return 0;
    int i = 0;
    int offset = 0;
    while (offset < 0x1000)
    {
        if (!((char *)m_tableA + offset))
            return 0;
        if (_strcmpi(name, (char *)m_tableA + offset) == 0)
        {
            if (i < 0 || i >= 0x80)
                return 0;
            int have = m_block4D4.goods[i];
            if (have >= count)
            {
                m_block4D4.goods[i] = have - count;
                return count;
            }
            m_block4D4.goods[i] = 0;
            return have;
        }
        offset += 0x20;
        ++i;
    }
    return 0;
}

int FantomShip::AddSpecial(const char * name, int count)
{
    if (!m_tableB)
        return 0;
    int i = 0;
    int offset = 0;
    while (offset < 0x1000)
    {
        if (!((char *)m_tableB + offset))
            return 0;
        if (_strcmpi(name, (char *)m_tableB + offset) == 0)
        {
            if (i < 0 || i >= 0x80)
                return 0;
            m_block178.special[i] += count;
            if (m_block178.special[i] < 0)
                m_block178.special[i] = 0;
            return count;
        }
        offset += 0x20;
        ++i;
    }
    return 0;
}

FantomsData::FantomsData()
{
    m_nationCount = 0;
    m_cannonCount = 0;
    unk_25B24 = 0;
    m_maxShipClass = 0;
    m_shipCount = 0;
    unk_2AB34 = 0;
}

FantomsData::~FantomsData()
{
}

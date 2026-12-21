#include <windows.h>
#include <string.h>
#include "FANTOMS.h"

FantomTime::FantomTime()
{
    memset(&unk_block34, 0, sizeof(unk_block34));
    memset(&unk_block04, 0, sizeof(unk_block04));
    memset(&unk_block1C, 0, sizeof(unk_block1C));
    unk_block04.unk_04 = 60000;
    unk_4C = 1.0f;
    unk_block04.unk_08 = 60;
    unk_block04.unk_0C = 24;
    unk_block04.unk_10 = 31;
    unk_block04.unk_14 = 12;
    unk_block1C.unk_1C = 0;
    unk_block1C.unk_20 = 1;
    unk_block1C.unk_24 = 0;
    unk_block1C.unk_28 = 1;
    unk_block1C.unk_2C = 1;
    unk_block1C.unk_30 = 0;
    unk_block04.unk_18 = -1;
    unk_50 = -1;
    unk_54 = 0;
    unk_58 = 0;
}

FantomShip::FantomShip()
{
    memset(&m_shipInfo, 0, sizeof(m_shipInfo));
    memset(&m_stats, 0, sizeof(m_stats));
    memset(unk_4B0, 0, sizeof(unk_4B0));
    memset(unk_7EC, 0, sizeof(unk_7EC));
    memset(&m_traits, 0, sizeof(m_traits));
    m_goodsTable = 0;
    m_specialTable = 0;
    memset(unk_12C, 0, sizeof(unk_12C));
    memset(&unk_block08C, 0, sizeof(unk_block08C));
    unk_128 = 0;
    m_levelUpPending = 0;
    memset(&unk_blockA3C, 0, sizeof(unk_blockA3C));
    m_nextRank = 3000;
    m_shipInfo.m_rankNum = 1;
    unk_blockA3C.unk_A3C = -1;
}

char *FantomShip::SetTables(char *goodsTable, char *specialTable)
{
    m_goodsTable = goodsTable;
    m_specialTable = specialTable;
    return goodsTable;
}

BOOL FantomShip::SetName(const char *name)
{
    if (!name)
        return 0;
    int nameLength = (int)strlen(name);
    if (nameLength >= 0x20)
        return 0;
    memset(m_shipInfo.name, 0, sizeof(m_shipInfo.name));
    memcpy(m_shipInfo.name, name, nameLength);
    return 1;
}

int FantomShip::AddGood(const char *name, int count)
{
    if (m_goodsTable)
    {
        int itemIndex = 0;
        int nameOffset = 0;
        while (nameOffset < 0x1000)
        {
            if (!(m_goodsTable + nameOffset))
                return 0;
            if (_strcmpi(name, m_goodsTable + nameOffset) == 0)
            {
                if (itemIndex < 0 || itemIndex >= 0x80)
                    return 0;
                m_stats.goods[itemIndex] += count;
                if (m_shipInfo.specialItems[itemIndex] < 0)
                    m_shipInfo.specialItems[itemIndex] = 0;
                return count;
            }
            nameOffset += 0x20;
            ++itemIndex;
        }
    }
    return 0;
}

int FantomShip::RemoveGood(const char *name, int count)
{
    if (!m_goodsTable)
        return 0;
    int itemIndex = 0;
    int nameOffset = 0;
    while (nameOffset < 0x1000)
    {
        if (!(m_goodsTable + nameOffset))
            return 0;
        if (_strcmpi(name, m_goodsTable + nameOffset) == 0)
        {
            if (itemIndex < 0 || itemIndex >= 0x80)
                return 0;
            int available = m_stats.goods[itemIndex];
            if (available >= count)
            {
                m_stats.goods[itemIndex] = available - count;
                return count;
            }
            m_stats.goods[itemIndex] = 0;
            return available;
        }
        nameOffset += 0x20;
        ++itemIndex;
    }
    return 0;
}

int FantomShip::AddSpecial(const char *name, int count)
{
    if (!m_specialTable)
        return 0;
    int itemIndex = 0;
    int nameOffset = 0;
    while (nameOffset < 0x1000)
    {
        if (!(m_specialTable + nameOffset))
            return 0;
        if (_strcmpi(name, m_specialTable + nameOffset) == 0)
        {
            if (itemIndex < 0 || itemIndex >= 0x80)
                return 0;
            m_shipInfo.specialItems[itemIndex] += count;
            if (m_shipInfo.specialItems[itemIndex] < 0)
                m_shipInfo.specialItems[itemIndex] = 0;
            return count;
        }
        nameOffset += 0x20;
        ++itemIndex;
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

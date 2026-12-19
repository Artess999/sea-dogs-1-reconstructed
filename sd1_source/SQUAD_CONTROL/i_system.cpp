#include <windows.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

int SQC_SHIP_OBJECT::FindSquadMember(long value)
{
    for (int i = 0; i < 8; ++i)
    {
        if (m_squad[i] == 0 && i != 0)
            break;
        if (value == m_squad[i])
            return i;
    }
    return -1;
}

dword SQC_SHIP_OBJECT::GetA(int index)
{
    if (index < 0 || index >= 0x80)
        return 0;
    return m_valuesA[index];
}

dword SQC_SHIP_OBJECT::GetB(int index)
{
    if (index < 0 || index >= 0x80)
        return 0;
    return m_valuesB[index];
}

int SQC_SHIP_OBJECT::FindNameA(const char * name)
{
    if (m_namesA)
    {
        for (int i = 0; i < 0x80; ++i)
        {
            char * p = m_namesA[i];
            if (!p)
                break;
            if (_stricmp(name, p) == 0)
                return i;
        }
    }
    return -1;
}


int SQC_SHIP_OBJECT::FindNameB(const char * name)
{
    if (m_namesB)
    {
        for (int i = 0; i < 0x80; ++i)
        {
            char * p = m_namesB[i];
            if (!p)
                break;
            if (_stricmp(name, p) == 0)
                return i;
        }
    }
    return -1;
}


#ifndef _GAME_DATE_H_
#define _GAME_DATE_H_

#include "d_types.h"

class GAME_DATE
{
public:
    GAME_DATE();

    virtual ~GAME_DATE()
    {
    }

    void Set(int year, int month, int day, int hour, int minute);
    void Format(char *buffer);

    dword m_divisors[6];
    dword m_resets[6];
    dword m_milliseconds;
    dword m_minute;
    dword m_hour;
    dword m_day;
    dword m_month;
    dword m_year;
    float m_rate;
    dword m_watchUnit;
    dword m_rolloverFlag;
    dword m_waitForSavedDate;
};

#endif

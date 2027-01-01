#ifndef _GAME_DATE_H_
#define _GAME_DATE_H_

#include "d_types.h"

#define GAME_DATE_PART_COUNT 6
#define GAME_MONTH_COUNT 12
#define GAME_MONTH_TABLE_ROW_COUNT 13
#define GAME_MONTH_NAME_CAPACITY 32
struct GAME_DATE_TIME
{
    dword m_milliseconds;
    dword m_minute;
    dword m_hour;
    dword m_day;
    dword m_month;
    dword m_year;

    dword GetMinute() const
    {
        return m_minute;
    }

    dword GetHour() const
    {
        return m_hour;
    }

    dword GetDay() const
    {
        return m_day;
    }

    dword GetMonth() const
    {
        return m_month;
    }

    dword GetYear() const
    {
        return m_year;
    }

    double SerialValue() const
    {
        return ((((double)m_minute * 0.016666666666666666 + (double)m_hour) * 0.041666666666666664 + (double)m_day)
                    * 0.03225806451612903
                + (double)m_month)
                   * 0.08333333333333333
               + (double)m_year;
    }
};

struct PLAYER_TIME_TAIL
{
    int m_savedDateReached;
    int m_savedParts[GAME_DATE_PART_COUNT];
};

class GAME_DATE
{
public:
    GAME_DATE();

    virtual ~GAME_DATE()
    {
    }

    void Set(int year, int month, int day, int hour, int minute);
    void Format(char *buffer);
    int TimeSet(float value);
    void TimeUpdate(int delta);

    dword m_divisors[GAME_DATE_PART_COUNT];
    dword m_resets[GAME_DATE_PART_COUNT];
    GAME_DATE_TIME m_time;
    float m_rate;
    dword m_watchUnit;
    dword m_rolloverFlag;
    dword m_waitForSavedDate;
    PLAYER_TIME_TAIL m_timeTail;
};

#endif

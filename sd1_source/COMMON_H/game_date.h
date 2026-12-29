#ifndef _GAME_DATE_H_
#define _GAME_DATE_H_

#include "d_types.h"

// Shared 0x5C-byte calendar/date block embedded at +0xB0 of the player,
// fort, character and ship/editor records. Each module defines its own
// constructor; CORE provides the shared Set/Format bodies.
class GAME_DATE
{
public:
    GAME_DATE();

    virtual ~GAME_DATE()
    {
    }

    void Set(int year, int month, int day, int hour, int minute);
    void Format(char *buffer);

    dword m_divisors[6];       // +0x04 .. +0x1B time-unit carry divisors
    dword m_resets[6];         // +0x1C .. +0x33 values reset after a carry
    dword m_milliseconds;      // +0x34 milliseconds within minute (0..59999; divisor 60000)
    dword m_minute;            // +0x38
    dword m_hour;              // +0x3C
    dword m_day;               // +0x40
    dword m_month;             // +0x44
    dword m_year;              // +0x48
    float m_rate;              // +0x4C time rate (1.0f)
    dword m_watchUnit;         // +0x50 1-based watched unit (-1 = disabled)
    dword m_rolloverFlag;      // +0x54 watched unit carried flag
    dword m_waitForSavedDate;  // +0x58 wait until the saved date is reached
};

#endif

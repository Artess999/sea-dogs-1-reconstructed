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

    dword m_unk_04[6];  // +0x04 .. +0x1B time unit factors
    dword m_unk_1C[6];  // +0x1C .. +0x33 calendar state
    dword m_unk_34;     // +0x34
    dword m_minute;     // +0x38
    dword m_hour;       // +0x3C
    dword m_day;        // +0x40
    dword m_month;      // +0x44
    dword m_year;       // +0x48
    float m_unk_4C;     // +0x4C (1.0f)
    dword m_unk_50;     // +0x50 (-1)
    dword m_unk_54;     // +0x54
    dword m_unk_58;     // +0x58
};

#endif

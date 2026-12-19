// Save game screen extra data beyond MENU.h / 0_globals.cpp.
#include "MENU.h"
#include "w_savegame.h"

// Reference bytes at 0x1001C3DC: 13 NUL-padded 32-byte month names; index 0
// is the empty string and indices 1..12 are January..December.
char byte_1001C3DC[13][32] =
{
    "",
    "January",
    "February",
    "March",
    "April",
    "May",
    "June",
    "July",
    "August",
    "September",
    "October",
    "November",
    "December"
};

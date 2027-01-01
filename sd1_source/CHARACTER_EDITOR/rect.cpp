#include "d_types.h"
#include "game_date.h"

void RECT_F::Offset(float dx, float dy)
{
    left = left + dx;
    right = right + dx;
    top = top + dy;
    bottom = bottom + dy;
}

char *g_months[GAME_MONTH_COUNT] = {"January", "February", "March",     "April",   "May",      "June",
                                    "July",    "August",   "September", "October", "November", "December"};

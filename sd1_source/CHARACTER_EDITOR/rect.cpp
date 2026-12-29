#include "d_types.h"

void RECT_F::Offset(float dx, float dy)
{
    left = left + dx;
    right = right + dx;
    top = top + dy;
    bottom = bottom + dy;
}

char *g_months[12] = {"January", "February", "March",     "April",   "May",      "June",
                      "July",    "August",   "September", "October", "November", "December"};

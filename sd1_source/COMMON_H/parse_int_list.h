#ifndef _PARSE_INT_LIST_H_
#define _PARSE_INT_LIST_H_

#include <stdio.h>

inline int ParseFourCommaIntegers(const char *text, int *first, int *second, int *third, int *fourth)
{
    return sscanf(text, "%d,%d,%d,%d", first, second, third, fourth);
}

#endif

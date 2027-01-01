#ifndef _TOKEN_SEARCH_H_
#define _TOKEN_SEARCH_H_

#include <string.h>

inline const char *FindTokenAfterMarker(const char *source, const char *marker)
{
    if (!source || !marker || !*source || !*marker)
        return 0;
    const char *found = strstr(source, marker);
    if (!found)
        return 0;
    const char *scan = found + strlen(marker);
    while (*scan == ' ')
        ++scan;
    return scan;
}

#endif

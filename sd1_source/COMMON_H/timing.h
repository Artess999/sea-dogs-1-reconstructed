#ifndef _TIMING_H_
#define _TIMING_H_

#include <windows.h>
#include "d_types.h"

__inline dword ReadPerformanceCounter()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (dword)counter.LowPart;
}

#endif

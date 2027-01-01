#ifndef _DEBUG_BREAK_H_
#define _DEBUG_BREAK_H_

#include <windows.h>

__inline void TriggerDebugBreak()
{
    DebugBreak();
}

#endif

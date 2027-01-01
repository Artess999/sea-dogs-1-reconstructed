#ifndef _FLOAT_CONTROL_H_
#define _FLOAT_CONTROL_H_

#include <float.h>

__inline void SetFloatingPoint24BitPrecision()
{
    _controlfp(_PC_24, _MCW_PC);
}

__inline void SetFloatingPoint64BitPrecision()
{
    _controlfp(_PC_64, _MCW_PC);
}

__inline void ResetFloatingPointUnit()
{
    _fpreset();
    _controlfp(_PC_64, _MCW_PC);
}

#endif

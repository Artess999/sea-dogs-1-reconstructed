#ifndef _VEC3_H_
#define _VEC3_H_

#include "d_types.h"

// Common three-component float vector layouts used by the game modules.
struct VEC3
{
    float x;
    float y;
    float z;
};

struct VEC3_UNION
{
    union
    {
        struct
        {
            float x;
            float y;
            float z;
        };

        float f[3];
        dword bits[3];
    };
};

#endif

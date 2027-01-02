#ifndef _GAME_VECTOR_H_
#define _GAME_VECTOR_H_

#include "d_types.h"

#define GAME_VECTOR_COMPONENT_COUNT 3
struct GAME_MATRIX
{
    union
    {
        float m[16];
        float m4[4][4];

        struct
        {
            float m00, m01, m02, m03;
            float m10, m11, m12, m13;
            float m20, m21, m22, m23;
            float m30, m31, m32, m33;
        };
    };
};

struct GAME_VECTOR
{
    union
    {
        struct
        {
            float x, y, z;
        };

        float v[GAME_VECTOR_COMPONENT_COUNT];
        dword bits[GAME_VECTOR_COMPONENT_COUNT];
    };
};

#endif

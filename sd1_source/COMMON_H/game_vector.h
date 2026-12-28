#ifndef _GAME_VECTOR_H_
#define _GAME_VECTOR_H_

#include "d_types.h"

// Shared 4x4 transform matrix at GAME_ENTITY+0x084 (+0x40 bytes). The array
// and named row/column views cover the same 16 floats; SHIP and TARGET keep
// their local wrapper types as field views without changing the layout.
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

// Three-float plain-data vector view used by the +0x140..+0x157 position/
// direction block and the camera record's position/angle vectors. It is
// layout-compatible with CVECTOR but lives inside the shared value union.
struct GAME_VECTOR
{
    union
    {
        struct
        {
            float x, y, z;
        };

        float v[3];
        dword bits[3];
    };
};

#endif

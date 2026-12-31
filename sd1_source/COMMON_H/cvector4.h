#ifndef __CVECTOR4_HPP__
#define __CVECTOR4_HPP__

struct CVECTOR4
{
    union
    {
        struct
        {
            float x, y, z, w;
        };

        float v[4];
    };

    CVECTOR4()
    {
    }

    CVECTOR4(float scalar)
    {
        x = scalar;
        y = scalar;
        z = scalar;
        w = 1.0f;
    }

    CVECTOR4(float _x, float _y, float _z, float _w)
    {
        x = _x;
        y = _y;
        z = _z;
        w = _w;
    }

    CVECTOR4(float components[4])
    {
        x = components[0];
        y = components[1];
        z = components[2];
        w = components[3];
    }
};

#endif

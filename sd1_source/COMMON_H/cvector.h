#ifndef _CVECTOR_H_
#define _CVECTOR_H_

#include <math.h>

// Three-float vector shared by the geometry, camera and boarding code.
struct CVECTOR
{
    union
    {
        struct
        {
            float x, y, z;
        };
        float v[3];
    };

    CVECTOR()
    {
    }
    CVECTOR(float a)
    {
        x = a;
        y = a;
        z = a;
    }
    CVECTOR(double a)
    {
        x = (float)a;
        y = (float)a;
        z = (float)a;
    }
// SHIP's reference carries out-of-line CVECTOR(float,float,float) and
// LengthSq symbols (z_vec.cpp), while the other modules inline them.
#ifdef CVECTOR_OUT_OF_LINE
    CVECTOR(float vx, float vy, float vz);
    float LengthSq() const;
#else
    CVECTOR(float _x, float _y, float _z)
    {
        x = _x;
        y = _y;
        z = _z;
    }
    float LengthSq() const
    {
        return x * x + y * y + z * z;
    }
#endif
    CVECTOR(double _x, double _y, double _z)
    {
        x = (float)_x;
        y = (float)_y;
        z = (float)_z;
    }

    inline CVECTOR & operator+=(const CVECTOR & v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    inline CVECTOR & operator-=(const CVECTOR & v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    inline CVECTOR & operator*=(const CVECTOR & v)
    {
        x *= v.x;
        y *= v.y;
        z *= v.z;
        return *this;
    }
    inline CVECTOR & operator/=(const CVECTOR & v)
    {
        x /= v.x;
        y /= v.y;
        z /= v.z;
        return *this;
    }
    friend inline float operator~(const CVECTOR & v)
    {
        return v.x * v.x + v.y * v.y + v.z * v.z;
    }
    friend inline CVECTOR operator!(const CVECTOR & v)
    {
        float len = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
        return v / len;
    }
    friend inline CVECTOR operator+(const CVECTOR & v)
    {
        return v;
    }
    friend inline CVECTOR operator+(const CVECTOR & v1, const CVECTOR & v2)
    {
        return CVECTOR(v1.x + v2.x, v1.y + v2.y, v1.z + v2.z);
    }
    friend inline CVECTOR operator-(const CVECTOR & v)
    {
        return CVECTOR(-v.x, -v.y, -v.z);
    }
    friend inline CVECTOR operator-(const CVECTOR & v1, const CVECTOR & v2)
    {
        return CVECTOR(v1.x - v2.x, v1.y - v2.y, v1.z - v2.z);
    }
    friend inline CVECTOR operator*(const CVECTOR & v1, const CVECTOR & v2)
    {
        return CVECTOR(v1.x * v2.x, v1.y * v2.y, v1.z * v2.z);
    }
    friend inline CVECTOR operator*(const CVECTOR & v1, float f)
    {
        return CVECTOR(v1.x * f, v1.y * f, v1.z * f);
    }
    friend inline CVECTOR operator*(float f, const CVECTOR & v1)
    {
        return CVECTOR(v1.x * f, v1.y * f, v1.z * f);
    }
    friend inline CVECTOR operator/(const CVECTOR & v1, const CVECTOR & v2)
    {
        return CVECTOR(v1.x / v2.x, v1.y / v2.y, v1.z / v2.z);
    }
    friend inline CVECTOR operator/(const CVECTOR & v1, float f)
    {
        return CVECTOR(v1.x / f, v1.y / f, v1.z / f);
    }
    friend inline CVECTOR operator^(const CVECTOR & v1, const CVECTOR & v2)
    {
        CVECTOR r;
        r.x = v1.y * v2.z - v1.z * v2.y;
        r.y = v1.z * v2.x - v1.x * v2.z;
        r.z = v1.x * v2.y - v1.y * v2.x;
        return r;
    }
    friend inline float operator|(const CVECTOR & v1, const CVECTOR & v2)
    {
        return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
    }
};

#endif

#ifndef _CVECTOR_H_
#define _CVECTOR_H_

#include <math.h>
#include "d_types.h"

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
        dword bits[3];
    };

    CVECTOR()
    {
    }

    CVECTOR(float a)
    {
#ifdef CVECTOR_FLOAT_REVERSE
        z = a;
        y = a;
        x = a;
#else
        x = a;
        y = a;
        z = a;
#endif
    }

    CVECTOR(double a)
    {
        x = (float)a;
        y = (float)a;
        z = (float)a;
    }

// SHIP's reference carries out-of-line CVECTOR::Set and LengthSq symbols
// (z_vec.cpp), while the other modules inline them.
#ifdef CVECTOR_OUT_OF_LINE
    CVECTOR(float vx, float vy, float vz)
    {
        x = vx;
        y = vy;
        z = vz;
    }

    CVECTOR &Set(float vx, float vy, float vz);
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

    CVECTOR(float a[3])
    {
        x = a[0];
        y = a[1];
        z = a[2];
    }

    CVECTOR *Copy(const CVECTOR *src);

    inline CVECTOR &operator+=(const CVECTOR &v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }

    inline CVECTOR &operator-=(const CVECTOR &v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }

    inline CVECTOR &operator*=(const CVECTOR &v)
    {
        x *= v.x;
        y *= v.y;
        z *= v.z;
        return *this;
    }

    inline CVECTOR &operator*=(float factor)
    {
        x *= factor;
        y *= factor;
        z *= factor;
        return *this;
    }

    inline CVECTOR &operator/=(const CVECTOR &v)
    {
        x /= v.x;
        y /= v.y;
        z /= v.z;
        return *this;
    }

    friend inline float operator~(const CVECTOR &v)
    {
#ifdef CVECTOR_PAREN_LENGTH
        return (v.x * v.x + v.y * v.y) + v.z * v.z;
#else
        return v.x * v.x + v.y * v.y + v.z * v.z;
#endif
    }

#ifndef CVECTOR_OUT_OF_LINE
    static inline float GetLength(const CVECTOR &v)
    {
        return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    }
#endif

    friend inline CVECTOR operator!(const CVECTOR &v)
    {
#ifdef CVECTOR_OUT_OF_LINE
#ifdef CVECTOR_UPDATE_NORMALIZE_LOCALS
        float length = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
        CVECTOR normal;
        return normal.Set(v.x / length, v.y / length, v.z / length);
#else
        float len = (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
        CVECTOR result;
        return result.Set(v.x / len, v.y / len, v.z / len);
#endif
#else
        return v / GetLength(v);
#endif
    }

    friend inline CVECTOR operator+(const CVECTOR &v)
    {
        return v;
    }

    friend inline CVECTOR operator+(const CVECTOR &lhs, const CVECTOR &rhs)
    {
        return CVECTOR(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z);
    }

    friend inline CVECTOR operator-(const CVECTOR &v)
    {
        return CVECTOR(-v.x, -v.y, -v.z);
    }

    friend inline CVECTOR operator-(const CVECTOR &lhs, const CVECTOR &rhs)
    {
        return CVECTOR(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
    }

    friend inline CVECTOR operator*(const CVECTOR &lhs, const CVECTOR &rhs)
    {
        return CVECTOR(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z);
    }

    friend inline CVECTOR operator*(const CVECTOR &lhs, float f)
    {
        return CVECTOR(lhs.x * f, lhs.y * f, lhs.z * f);
    }

    friend inline CVECTOR operator*(float f, const CVECTOR &rhs)
    {
        return CVECTOR(rhs.x * f, rhs.y * f, rhs.z * f);
    }

    friend inline CVECTOR operator/(const CVECTOR &lhs, const CVECTOR &rhs)
    {
        return CVECTOR(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z);
    }

    friend inline CVECTOR operator/(const CVECTOR &lhs, float f)
    {
        return CVECTOR(lhs.x / f, lhs.y / f, lhs.z / f);
    }

    friend inline CVECTOR operator^(const CVECTOR &lhs, const CVECTOR &rhs)
    {
        CVECTOR r;
        r.x = (lhs.y * rhs.z) - (lhs.z * rhs.y);
        r.y = (lhs.z * rhs.x) - (lhs.x * rhs.z);
        r.z = (lhs.x * rhs.y) - (lhs.y * rhs.x);
        return r;
    }

#ifdef CVECTOR_OUT_OF_LINE
#ifdef CVECTOR_CONST_REF_DOT
    friend inline float operator|(const CVECTOR &lhs, const CVECTOR &rhs)
#else
    friend inline float operator|(CVECTOR lhs, const CVECTOR &rhs)
#endif
    {
        return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
    }
#else
    friend inline float operator|(const CVECTOR &lhs, const CVECTOR &rhs)
    {
        return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
    }
#endif
};

#endif

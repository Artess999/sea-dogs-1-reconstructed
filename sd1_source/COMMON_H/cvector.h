#ifndef _CVECTOR_H_
#define _CVECTOR_H_

#include <math.h>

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

    CVECTOR(float scalar)
    {
#ifdef CVECTOR_FLOAT_REVERSE
        z = scalar;
        y = scalar;
        x = scalar;
#else
        x = scalar;
        y = scalar;
        z = scalar;
#endif
    }

    CVECTOR(double scalar)
    {
        x = (float)scalar;
        y = (float)scalar;
        z = (float)scalar;
    }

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

    CVECTOR(float components[3])
    {
        x = components[0];
        y = components[1];
        z = components[2];
    }

    CVECTOR *Copy(const CVECTOR *src);

    inline CVECTOR &operator+=(const CVECTOR &rhs)
    {
        x += rhs.x;
        y += rhs.y;
        z += rhs.z;
        return *this;
    }

    inline CVECTOR &operator-=(const CVECTOR &rhs)
    {
        x -= rhs.x;
        y -= rhs.y;
        z -= rhs.z;
        return *this;
    }

    inline CVECTOR &operator*=(const CVECTOR &rhs)
    {
        x *= rhs.x;
        y *= rhs.y;
        z *= rhs.z;
        return *this;
    }

    inline CVECTOR &operator*=(float factor)
    {
        x *= factor;
        y *= factor;
        z *= factor;
        return *this;
    }

    inline CVECTOR &operator/=(const CVECTOR &rhs)
    {
        x /= rhs.x;
        y /= rhs.y;
        z /= rhs.z;
        return *this;
    }

    friend inline float operator~(const CVECTOR &vector)
    {
#ifdef CVECTOR_PAREN_LENGTH
        return (vector.x * vector.x + vector.y * vector.y) + vector.z * vector.z;
#else
        return vector.x * vector.x + vector.y * vector.y + vector.z * vector.z;
#endif
    }

#ifndef CVECTOR_OUT_OF_LINE
    static inline float GetLength(const CVECTOR &vector)
    {
        return (float)sqrt(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
    }
#endif

    friend inline CVECTOR operator!(const CVECTOR &vector)
    {
#ifdef CVECTOR_OUT_OF_LINE
#ifdef CVECTOR_UPDATE_NORMALIZE_LOCALS
        float length = (float)sqrt(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
        CVECTOR normal;
        return normal.Set(vector.x / length, vector.y / length, vector.z / length);
#else
        float vectorLength = (float)sqrt(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
        CVECTOR result;
        return result.Set(vector.x / vectorLength, vector.y / vectorLength, vector.z / vectorLength);
#endif
#else
        return vector / GetLength(vector);
#endif
    }

    friend inline CVECTOR operator+(const CVECTOR &vector)
    {
        return vector;
    }

    friend inline CVECTOR operator+(const CVECTOR &lhs, const CVECTOR &rhs)
    {
        return CVECTOR(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z);
    }

    friend inline CVECTOR operator-(const CVECTOR &vector)
    {
        return CVECTOR(-vector.x, -vector.y, -vector.z);
    }

    friend inline CVECTOR operator-(const CVECTOR &lhs, const CVECTOR &rhs)
    {
        return CVECTOR(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
    }

    friend inline CVECTOR operator*(const CVECTOR &lhs, const CVECTOR &rhs)
    {
        return CVECTOR(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z);
    }

    friend inline CVECTOR operator*(const CVECTOR &lhs, float scale)
    {
        return CVECTOR(lhs.x * scale, lhs.y * scale, lhs.z * scale);
    }

    friend inline CVECTOR operator*(float scale, const CVECTOR &rhs)
    {
        return CVECTOR(rhs.x * scale, rhs.y * scale, rhs.z * scale);
    }

    friend inline CVECTOR operator/(const CVECTOR &lhs, const CVECTOR &rhs)
    {
        return CVECTOR(lhs.x / rhs.x, lhs.y / rhs.y, lhs.z / rhs.z);
    }

    friend inline CVECTOR operator/(const CVECTOR &lhs, float scale)
    {
        return CVECTOR(lhs.x / scale, lhs.y / scale, lhs.z / scale);
    }

    friend inline CVECTOR operator^(const CVECTOR &lhs, const CVECTOR &rhs)
    {
        CVECTOR crossProduct;
        crossProduct.x = (lhs.y * rhs.z) - (lhs.z * rhs.y);
        crossProduct.y = (lhs.z * rhs.x) - (lhs.x * rhs.z);
        crossProduct.z = (lhs.x * rhs.y) - (lhs.y * rhs.x);
        return crossProduct;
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

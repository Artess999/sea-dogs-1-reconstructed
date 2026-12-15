#include <math.h>
#include "FOUNTAIN.h"

// FOUNTAIN.dll: particle record methods (one translation unit).

void FOUNTAIN_PARTICLE::Setup(float px, float py, int ptype,
                              FOUNTAIN_COORD * coord)
{
    if (coord)
    {
        field18 = coord->GetFloat(3);
        field1C = (float)coord->GetInt(0) * 0.0039215689f;
        coord->GetVec3(2, (FOUNTAIN_VEC3 *)&r);

        float scale = coord->GetFloat(2);
        FOUNTAIN_VEC3 * color = (FOUNTAIN_VEC3 *)&r;
        color->x = scale * color->x;
        color->y = scale * color->y;
        color->z = scale * color->z;
        color->x = color->x * 255.0f;
        color->y = color->y * 255.0f;
        color->z = color->z * 255.0f;
    }
    else
    {
        FOUNTAIN_VEC3 white = { 255.0f, 255.0f, 255.0f };
        *(FOUNTAIN_VEC3 *)&r = white;
        field18 = 0.0f;
        field1C = 0.0f;
    }

    type = ptype;
    x = px;
    y = py;
    age = 0.0f;
    active = 1;
}

void FOUNTAIN_PARTICLE::Update(float delta, float camX, float camZ)
{
    if (!active)
        return;

    float t = delta + age;
    age = t;

    float dx = x - camX;
    float dz = y - camZ;
    float v = (float)sqrt(dz * dz + dx * dx) * 0.2f;
    v = v * (field18 + 0.01f);
    if (v > field1C)
        v = field1C;

    float fade = 0.3f - v;
    if (fade > 1.0f)
        fade = 1.0f;
    if (fade < 0.0f)
        fade = 0.0f;

    int red = (int)(fade * r);
    int green = (int)(fade * g);
    int blue = (int)(fade * b);
    color = ((dword)red << 16) |
            ((dword)green << 8) |
            (dword)blue;

    if (t >= 1.0f)
    {
        age = 1.0f;
        active = 0;
    }
}

float FOUNTAIN_PARTICLE::AgeClamped()
{
    float v = age;
    if (v >= 0.999f)
        v = 0.999f;
    return v;
}

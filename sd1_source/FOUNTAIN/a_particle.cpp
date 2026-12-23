#include <math.h>
#include "cvector.h"
#include "FOUNTAIN.h"

// FOUNTAIN.dll: particle record methods (one translation unit).

void FOUNTAIN_PARTICLE::Setup(float positionX, float positionY, int particleType, COORDINATOR_API *coordinator)
{
    if (coordinator)
    {
        speedScale = coordinator->GetFloat(3);
        fadeCap = (float)coordinator->GetInt(0) * 0.0039215689f;
        coordinator->GetVec3(2, &colour);

        float scale = coordinator->GetFloat(2);
        CVECTOR *color = &colour;
        color->x = scale * color->x;
        color->y = scale * color->y;
        color->z = scale * color->z;
        color->x = color->x * 255.0f;
        color->y = color->y * 255.0f;
        color->z = color->z * 255.0f;
    }
    else
    {
        CVECTOR white(255.0f, 255.0f, 255.0f);
        colour = white;
        speedScale = 0.0f;
        fadeCap = 0.0f;
    }

    type = particleType;
    x = positionX;
    y = positionY;
    age = 0.0f;
    active = 1;
}

void FOUNTAIN_PARTICLE::Update(float delta, float camX, float camZ)
{
    if (!active)
        return;

    float currentAge = delta + age;
    age = currentAge;

    float offsetX = x - camX;
    float offsetZ = y - camZ;
    float attenuation = (float)sqrt(offsetZ * offsetZ + offsetX * offsetX) * 0.2f;
    attenuation = attenuation * (speedScale + 0.01f);
    if (attenuation > fadeCap)
        attenuation = fadeCap;

    float fade = 0.3f - attenuation;
    if (fade > 1.0f)
        fade = 1.0f;
    if (fade < 0.0f)
        fade = 0.0f;

    int red = (int)(fade * colour.x);
    int green = (int)(fade * colour.y);
    int blue = (int)(fade * colour.z);
    color = ((dword)red << 16) | ((dword)green << 8) | (dword)blue;

    if (currentAge >= 1.0f)
    {
        age = 1.0f;
        active = 0;
    }
}

float FOUNTAIN_PARTICLE::AgeClamped()
{
    float clampedAge = age;
    if (clampedAge >= 0.999f)
        clampedAge = 0.999f;
    return clampedAge;
}

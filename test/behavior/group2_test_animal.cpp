#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "ANIMAL.h"

class AnimalTestService : public FakeService
{
public:
    AnimalTestService()
    {
        frameCount = 5;
    }
    virtual long GetFrameCount(dword) { return frameCount; }
    virtual float GetBounds(dword, float *outA, float *outB)
    {
        if (outA)
            outA[0] = outA[1] = outA[2] = 0.0f;
        if (outB)
            outB[0] = outB[1] = outB[2] = 1.0f;
        return 1.0f;
    }
    long frameCount;
};

class AnimalTestSound : public SOUND_API
{
public:
    virtual long PlaySoundByName(const char *, dword, dword) { return 0; }
};

class AnimalTestApi : public FakeVapi
{
public:
    AnimalTestApi()
    {
        service = 0;
        sound = 0;
        resourceHandle = 42;
    }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return service;
        if (interfaceType == 3)
            return sound;
        return 0;
    }
    virtual long LoadResourceByName(long, const char *) { return resourceHandle; }
    AnimalTestService *service;
    AnimalTestSound *sound;
    long resourceHandle;
};

SD1_TEST(animal_init_rejects_missing_sound_service)
{
    AnimalTestApi api;
    AnimalTestService service;
    api.service = &service;
    api.sound = 0;
    ANIMAL *animal = new ANIMAL;
    SD1_CHECK_INT(animal->Init(&api), 0);
    SD1_CHECK(animal->m_secondaryService == 0);
    delete animal;
}

SD1_TEST(animal_init_initializes_frame_count_and_signed_turn_rate)
{
    AnimalTestApi api;
    AnimalTestService service;
    AnimalTestSound sound;
    api.service = &service;
    api.sound = &sound;

    ANIMAL *animal = new ANIMAL;
    animal->m_frameCount = 999;
    srand(7);
    SD1_CHECK_INT(animal->Init(&api), 1);
    SD1_CHECK_INT(animal->m_frameCount, 5);
    SD1_CHECK(animal->m_turnRate >= -0.0011f && animal->m_turnRate <= 0.0011f);
    delete animal;

    int negativeSeen = 0;
    srand(123);
    for (int attempt = 0; attempt < 100; ++attempt)
    {
        ANIMAL *sample = new ANIMAL;
        SD1_CHECK_INT(sample->Init(&api), 1);
        SD1_CHECK(sample->m_turnRate >= -0.0011f && sample->m_turnRate <= 0.0011f);
        if (sample->m_turnRate < 0.0f)
            negativeSeen = 1;
        delete sample;
    }
    SD1_CHECK_INT(negativeSeen, 1);
}

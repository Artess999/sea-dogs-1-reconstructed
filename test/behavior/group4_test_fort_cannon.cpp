#include "test_framework.h"
#include <windows.h>
#include <stdarg.h>
#include <string.h>
#include "fake_api.h"
#include "FORT_CANNON/FORT_CANNON.h"

class Group4FortApi : public FakeVapi
{
public:
    Group4FortApi()
        : m_targetEntity(0), m_cloudCount(0), m_eventCount(0), m_explosionId(99)
    {
        for (int i = 0; i < 16; ++i)
        {
            m_cloudX[i] = 0.0f;
            m_eventX[i] = 0.0f;
            m_eventY[i] = 0.0f;
            m_eventZ[i] = 0.0f;
        }
    }

    virtual dword GetEntity(dword)
    {
        return (dword)m_targetEntity;
    }

    virtual long __cdecl Send_Message(long message, long destination, long, char *fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        if (message == MSG_ENGINE_SET_DATA && destination == m_explosionId && fmt && fmt[0] == 's')
        {
            va_arg(args, dword);
            dword positionPtr = va_arg(args, dword);
            const float *position = (const float *)positionPtr;
            if (m_cloudCount < 16 && position)
                m_cloudX[m_cloudCount++] = position[0];
        }
        else if (message == MSG_FORT_FIND_TARGET && fmt && strcmp(fmt, "fffff") == 0)
        {
            float x = (float)va_arg(args, double);
            float y = (float)va_arg(args, double);
            float z = (float)va_arg(args, double);
            va_arg(args, double);
            va_arg(args, double);
            if (m_eventCount < 16)
            {
                m_eventX[m_eventCount] = x;
                m_eventY[m_eventCount] = y;
                m_eventZ[m_eventCount] = z;
                ++m_eventCount;
            }
        }
        va_end(args);
        return 0;
    }

    GAME_ENTITY *m_targetEntity;
    int m_cloudCount;
    int m_eventCount;
    long m_explosionId;
    float m_cloudX[16];
    float m_eventX[16];
    float m_eventY[16];
    float m_eventZ[16];
};

SD1_TEST(fort_cannon_get_shots_validates_output_pointer)
{
    FORT_CANNON *fort = new FORT_CANNON;
    fort->m_shotCount = 5;
    char buffer[64];
    memset(buffer, 0, sizeof(buffer));
    ((MESSAGE_HEAD *)buffer)->type = MSG_FORT_CANNON_GET_SHOTS;
    SD1_CHECK_INT(fort->ProcessMessage((LPBYTE)buffer), 5);

    FORT_CANNON_SHOT *shotOutput = 0;
    *(dword *)(buffer + sizeof(MESSAGE_HEAD)) = (dword)&shotOutput;
    SD1_CHECK_INT(fort->ProcessMessage((LPBYTE)buffer), 5);
    SD1_CHECK(shotOutput == &fort->m_shots[0]);

    FORT_CANNON_SHOT *sentinel = (FORT_CANNON_SHOT *)0x12345;
    shotOutput = sentinel;
    ((MESSAGE_HEAD *)buffer)->id = sizeof(MESSAGE_HEAD);
    SD1_CHECK_INT(fort->ProcessMessage((LPBYTE)buffer), 0);
    SD1_CHECK(shotOutput == sentinel);
    ((MESSAGE_HEAD *)buffer)->id = sizeof(MESSAGE_HEAD) + 2;
    SD1_CHECK_INT(fort->ProcessMessage((LPBYTE)buffer), 0);
    SD1_CHECK(shotOutput == sentinel);
    delete fort;
}

SD1_TEST(fort_cannon_select_target_handles_null_world_and_marque_states)
{
    FORT_CANNON *fort = new FORT_CANNON;
    Group4FortApi api;
    PLAYER *ownFort = (PLAYER *)calloc(1, sizeof(PLAYER));
    PLAYER *targetFort = (PLAYER *)calloc(1, sizeof(PLAYER));
    PLAYER *worldFort = (PLAYER *)calloc(1, sizeof(PLAYER));
    GAME_ENTITY targetEntity;
    ownFort->m_profile.m_nation = 0;
    targetFort->m_profile.m_nation = 1;
    targetFort->m_state = 2;
    targetEntity.m_owner = targetFort;
    targetEntity.m_id = 10;
    targetEntity.m_matrix.m30 = 0.0f;
    targetEntity.m_matrix.m31 = 0.0f;
    targetEntity.m_matrix.m32 = 4.0f;
    targetEntity.m_radius = 1.0f;

    fort->m_api = &api;
    fort->m_owner = ownFort;
    fort->m_destroyed = 0;
    fort->m_worldFort = worldFort;
    fort->m_shotCount = 1;
    fort->m_shots[0].m_health = 1.0f;
    fort->m_shots[0].pos.x = 0.0f;
    fort->m_shots[0].pos.y = 0.0f;
    fort->m_shots[0].pos.z = 0.0f;
    fort->m_shots[0].m_yaw = 0.0f;
    fort->m_shots[0].m_yawCos = 1.0f;
    fort->m_shots[0].m_yawSin = 0.0f;
    for (int heightIndex = 0; heightIndex < FORT_CANNON_SHOT_HEIGHT_COUNT; ++heightIndex)
        fort->m_shots[0].m_heights[heightIndex] = 100.0f;
    fort->m_targetCount = 1;
    fort->m_targets[0].id = 10;
    fort->m_targets[0].entity = &targetEntity;
    api.m_targetEntity = &targetEntity;
    worldFort->m_pointers.m_pMarqueStates = 0;
    float outPos[3];

    SD1_CHECK_INT(fort->SelectTarget(0, outPos), 1);
    SD1_CHECK_NEAR(outPos[2], 4.0f, 0.001f);

    fort->m_worldFort = 0;
    SD1_CHECK_INT(fort->SelectTarget(0, outPos), 0);
    delete fort;
    free(ownFort);
    free(targetFort);
    free(worldFort);
}

SD1_TEST(fort_cannon_apply_damage_uses_selected_shot_for_explosion_events)
{
    FORT_CANNON *fort = new FORT_CANNON;
    Group4FortApi api;
    SOUND_API sound;
    fort->m_api = &api;
    fort->m_soundService = &sound;
    fort->m_path = new LOCALIZED_PATH(0, 0, "");
    fort->m_destroyed = 0;
    fort->m_owner = 0;
    fort->m_explosionId = api.m_explosionId;
    fort->m_linkId = 5;
    fort->m_id = 7;
    fort->m_shotCount = 4;
    for (int shotIndex = 0; shotIndex < FORT_CANNON_SHOT_COUNT; ++shotIndex)
    {
        fort->m_shots[shotIndex].pos.x = (float)(shotIndex * 10);
        fort->m_shots[shotIndex].pos.y = 0.0f;
        fort->m_shots[shotIndex].pos.z = 0.0f;
        fort->m_shots[shotIndex].m_yaw = 0.0f;
        fort->m_shots[shotIndex].m_health = 0.0f;
    }
    fort->m_shots[0].m_health = 0.1f;
    CVECTOR damagePos(1000.0f, 0.0f, 0.0f);

    fort->ApplyDamage(10.0f, damagePos, 1, 0);
    SD1_CHECK_INT(fort->m_destroyed, 1);
    SD1_CHECK_INT(api.m_cloudCount, 8);
    SD1_CHECK_INT(api.m_eventCount, 8);
    for (int eventIndex = 0; eventIndex < api.m_eventCount; ++eventIndex)
        SD1_CHECK_NEAR(api.m_eventX[eventIndex], api.m_cloudX[eventIndex], 0.001f);
    delete fort;
}

#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include <math.h>
#include "group3_mocks.h"
#include "FALL.h"

static Group3Service g_service;
static Group3Vapi g_api;
static GAME_ENTITY g_targetEntity;

static dword g_chainIds[300];
static dword g_chainCount;
static int g_chainNull;

static dword g_collisionHandles[4];
static int g_collisionCalls;
static long g_collisionResult;

static int g_getEntityCalls;
static dword g_getEntityHandles[512];
static int g_returnTargetFirstOnly;

static const char *g_lastResourceName;
static int g_modelResourceRequested;

static dword g_targetId;

static void *BuildChainHook(dword rootId, void *outCount)
{
    *reinterpret_cast<dword *>(outCount) = g_chainCount;
    if (g_chainNull)
        return 0;
    return g_chainIds;
}

static void *GetEntityHook(dword handle)
{
    if (g_getEntityCalls < 512)
        g_getEntityHandles[g_getEntityCalls] = handle;
    ++g_getEntityCalls;
    if (handle == g_targetId)
    {
        if (g_returnTargetFirstOnly)
        {
            if (g_getEntityCalls == 1)
                return &g_targetEntity;
            return 0;
        }
        return &g_targetEntity;
    }
    return 0;
}

static long FindResourceHook(const char *moduleName, const char *dataName)
{
    if (strcmp(moduleName, "island") == 0)
        return 5;
    if (strcmp(moduleName, "fort") == 0)
        return 6;
    if (strcmp(moduleName, "model") == 0)
    {
        g_modelResourceRequested = 1;
        return 7;
    }
    return -1;
}

static long QueryCollisionHook(dword origin, dword angles, dword extents, dword outCount, dword flags, dword handles)
{
    ++g_collisionCalls;
    const long *list = reinterpret_cast<const long *>(handles);
    for (int index = 0; index < 4; ++index)
        g_collisionHandles[index] = (dword)list[index];
    return g_collisionResult;
}

static long FrameCountHook(dword index)
{
    return 1;
}

static long TrackHook(dword outVertices, dword outTriangles, dword index, dword subIndex)
{
    return 0;
}

static void resetTest()
{
    g_api.m_services[2] = &g_service;
    g_api.m_buildChainHook = BuildChainHook;
    g_api.m_getEntityHook = GetEntityHook;
    g_api.m_findResourceHook = FindResourceHook;
    g_api.m_findEntityHook = 0;
    g_api.ResetMessages();
    g_service.m_queryCollisionHook = QueryCollisionHook;
    g_service.m_frameCountHook = FrameCountHook;
    g_service.m_trackHook = TrackHook;
    g_service.m_setAnimIndexResult = 0;
    g_chainCount = 2;
    g_chainNull = 0;
    g_chainIds[0] = 10;
    g_chainIds[1] = 11;
    g_targetId = 11;
    g_collisionCalls = 0;
    g_collisionResult = 0;
    memset(g_collisionHandles, 0xCC, sizeof(g_collisionHandles));
    g_getEntityCalls = 0;
    g_returnTargetFirstOnly = 0;
    g_lastResourceName = 0;
    g_modelResourceRequested = 0;
    g_targetEntity.m_flags = 0;
    g_targetEntity.m_handle = 42;
    g_targetEntity.m_value[0] = 0.0f;
    g_targetEntity.m_value[1] = 0.0f;
    g_targetEntity.m_value[2] = 0.0f;
}

static FALL *createFall()
{
    FALL *fall = new FALL;
    fall->m_id = 10;
    fall->m_serviceId = 0;
    fall->m_flags = 0;
    fall->m_handle = -1;
    fall->m_matrix.m[0] = 1.0f;
    fall->m_matrix.m[5] = 1.0f;
    fall->m_matrix.m[10] = 1.0f;
    fall->m_matrix.m[15] = 1.0f;
    fall->m_value[0] = 0.0f;
    fall->m_value[1] = 0.0f;
    fall->m_value[2] = 0.0f;
    fall->m_value[3] = 0.0f;
    fall->m_value[4] = 0.0f;
    fall->m_value[5] = 0.0f;
    fall->m_boundsB = CVECTOR(1.0f, 1.0f, 1.0f);
    SD1_CHECK(fall->Init(&g_api) != 0);
    return fall;
}

SD1_TEST(group3_fall_collision_targets_skip_absent_model_slot)
{
    resetTest();
    g_chainIds[0] = 10;
    g_chainIds[1] = 11;
    g_chainCount = 2;
    FALL *fall = createFall();
    fall->m_state = 0;
    SD1_CHECK_INT(fall->Execute(0), 1);
    SD1_CHECK_INT(g_collisionCalls, 1);
    SD1_CHECK_INT(g_collisionHandles[0], 5);
    SD1_CHECK_INT(g_collisionHandles[1], 6);
    SD1_CHECK_INT((long)g_collisionHandles[2], -1);
    SD1_CHECK_INT(g_modelResourceRequested, 0);
    delete fall;

    resetTest();
    fall = createFall();
    fall->m_state = 1;
    SD1_CHECK_INT(fall->Execute(0), 1);
    SD1_CHECK_INT(g_collisionCalls, 1);
    SD1_CHECK_INT(g_collisionHandles[0], 5);
    SD1_CHECK_INT(g_collisionHandles[1], 6);
    SD1_CHECK_INT(g_collisionHandles[2], 7);
    SD1_CHECK_INT((long)g_collisionHandles[3], -1);
    SD1_CHECK_INT(g_modelResourceRequested, 1);
    delete fall;
}

SD1_TEST(group3_fall_chain_copy_is_bounded_and_handles_missing_target)
{
    resetTest();
    g_chainCount = 300;
    for (dword index = 0; index < 300; ++index)
        g_chainIds[index] = 100 + index;
    g_chainIds[0] = 10;
    g_chainIds[1] = 11;
    g_targetId = 11;
    g_returnTargetFirstOnly = 1;
    FALL *fall = createFall();
    fall->m_state = 0;
    fall->m_value[1] = -10.0f;
    SD1_CHECK_INT(fall->Execute(0), 1);
    SD1_CHECK_INT(g_api.m_deleteEntityCount, 255);
    SD1_CHECK_INT(g_api.m_messageCount, 0);
    delete fall;

    resetTest();
    g_chainCount = 1;
    g_chainIds[0] = 10;
    g_targetId = 0xDEADBEEF;
    fall = createFall();
    g_getEntityCalls = 0;
    SD1_CHECK_INT(fall->Execute(0), -1);
    SD1_CHECK(g_getEntityCalls >= 1);
    SD1_CHECK_INT((long)g_getEntityHandles[0], -1);
    delete fall;

    resetTest();
    g_chainNull = 1;
    g_chainCount = 2;
    g_chainIds[0] = 10;
    g_chainIds[1] = 0xDEADBEEF;
    g_targetId = 0xDEADBEEF;
    fall = createFall();
    g_getEntityCalls = 0;
    SD1_CHECK_INT(fall->Execute(0), -1);
    SD1_CHECK(g_getEntityCalls >= 1);
    SD1_CHECK_INT((long)g_getEntityHandles[0], -1);
    delete fall;
}

SD1_TEST(group3_fall_uninitialized_state_and_missing_track_are_safe)
{
    resetTest();
    FALL *fall = new FALL;
    SD1_CHECK_INT(fall->m_state, 0);
    SD1_CHECK_NEAR(fall->m_mass, 1.0f, 0.0001f);
    SD1_CHECK_NEAR(fall->m_velocity.x, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(fall->m_angularVelocity.z, 0.0f, 0.0001f);
    fall->m_id = 10;
    fall->m_serviceId = 0;
    fall->m_flags = 0;
    fall->m_handle = -1;
    fall->m_matrix.m[0] = 1.0f;
    fall->m_matrix.m[5] = 1.0f;
    fall->m_matrix.m[10] = 1.0f;
    fall->m_matrix.m[15] = 1.0f;
    fall->m_value[0] = 0.0f;
    fall->m_value[1] = 0.0f;
    fall->m_value[2] = 0.0f;
    fall->m_value[3] = 0.0f;
    fall->m_value[4] = 0.0f;
    fall->m_value[5] = 0.0f;
    fall->m_boundsB = CVECTOR(1.0f, 1.0f, 1.0f);
    SD1_CHECK(fall->Init(&g_api) != 0);

    g_collisionResult = 1;
    SD1_CHECK_INT(fall->Execute(0), 1);
    SD1_CHECK_INT(g_collisionCalls, 1);
    SD1_CHECK_INT(fall->m_state, 0);
    delete fall;

    resetTest();
    g_collisionResult = 1;
    fall = createFall();
    SD1_CHECK_INT(fall->Execute(0), 1);
    SD1_CHECK_INT(g_collisionCalls, 1);
    delete fall;
}

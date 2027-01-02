#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "FORT/FORT.h"

class FortService : public FakeService
{
public:
    FortService()
    {
        memset(&m_group, 0, sizeof(m_group));
        memset(&m_points, 0, sizeof(m_points));
        m_group.m_vertexCount = 1;
        m_points[0].x = 0.0f;
        m_points[0].y = 0.0f;
        m_points[0].z = 0.0f;
    }

    GeometryGroup m_group;
    FORT_POINT m_points[1];

    virtual long GetFrameCount(dword) { return 1; }

    virtual long GetTrack(dword outVertices, dword outTriangles, dword, dword)
    {
        *(FORT_POINT **)outVertices = m_points;
        *(void **)outTriangles = (void *)1;
        m_group.m_vertexCount = 1;
        return (long)&m_group;
    }
};

class FortVapi : public FakeVapi
{
public:
    FortVapi() : m_returnCore(true) {}

    bool m_returnCore;

    virtual long __cdecl Send_Message(long, long, long, char *, ...)
    {
        return 0;
    }

    virtual void *GetCoreInterface(long)
    {
        return m_returnCore ? this : 0;
    }
};

SD1_TEST(fort_init_rejects_null_api)
{
    FORT *fort = new FORT;
    SD1_CHECK(fort->m_api == 0);
    SD1_CHECK_INT(fort->m_damageHandle, -1);
    SD1_CHECK_INT(fort->m_smokeHandle, -1);
    SD1_CHECK_INT(fort->m_records[0].id, -1);
    SD1_CHECK_INT(fort->Init(0), 0);
    SD1_CHECK(fort->m_api == 0);
    delete fort;

    FortVapi api;
    fort = new FORT;
    SD1_CHECK_INT(fort->Init(&api), 0);
    SD1_CHECK(fort->m_api == &api);
    SD1_CHECK_INT(fort->m_damageHandle, -1);
    SD1_CHECK_INT(fort->m_smokeHandle, -1);
    delete fort;
}

SD1_TEST(fort_find_target_handles_missing_core_player)
{
    FortVapi api;
    FortService service;
    PLAYER *owner = (PLAYER *)calloc(1, sizeof(PLAYER));
    FORT *fort = new FORT;
    fort->m_api = &api;
    fort->m_meshService = &service;
    fort->m_owner = owner;
    fort->m_damageHandle = -1;
    fort->m_smokeHandle = -1;
    fort->m_handle = 1;
    for (int i = 0; i < FORT_RECORD_CAPACITY; ++i)
        fort->m_records[i].id = -1;
    memset(owner->m_rig.m_rigDamage, 0, sizeof(owner->m_rig.m_rigDamage));
    owner->m_rig.m_rigDamage[0] = 0x12345678;

    fort->FindTarget(0.0f, 0.0f, 1.0f, 0.0f, 1.0f);
    SD1_CHECK_INT(fort->m_records[0].id, 0);
    SD1_CHECK_INT(owner->m_rig.m_rigDamage[0], 0);
    delete fort;
    free(owner);
}

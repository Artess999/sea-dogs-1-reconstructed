#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "engine_views.h"
#include "layer_data.h"
#include "coordinator/coordinator.h"

class CoordinatorService : public FakeService
{
public:
    CoordinatorService() : m_layerData(0), m_light(0) {}

    LAYER_DATA *m_layerData;
    RENDER_NODE *m_light;

    virtual void *GetLayerData()
    {
        return m_layerData;
    }

    virtual long GetLight(dword)
    {
        return (long)m_light;
    }

    virtual long AddLight()
    {
        return 3;
    }
};

class CoordinatorVapi : public FakeVapi
{
public:
    CoordinatorVapi() : m_service(0) {}

    CoordinatorService *m_service;

    virtual void *GetService(long, long)
    {
        return m_service;
    }

    virtual long GetLayerId()
    {
        return 0;
    }
};

SD1_TEST(coordinator_value_type2_uses_vector_storage)
{
    CoordinatorVapi api;
    CoordinatorService service;
    api.m_service = &service;
    COORDINATOR coordinator;
    coordinator.m_api = &api;
    coordinator.m_service = &service;

    CVECTOR value(1.0f, 2.0f, 3.0f);
    SD1_CHECK_INT(coordinator.SetValue(2, 30, (dword *)&value), 1);
    SD1_CHECK_NEAR(coordinator.m_vecs[30].x, 1.0f, 0.0001f);
    SD1_CHECK_NEAR(coordinator.m_vecs[30].y, 2.0f, 0.0001f);
    SD1_CHECK_NEAR(coordinator.m_vecs[30].z, 3.0f, 0.0001f);
    SD1_CHECK_NEAR(coordinator.m_floats[0].asFloat, 1.0f, 0.0001f);
    SD1_CHECK_INT(coordinator.m_ints[30], 0);

    CVECTOR roundTrip;
    memset(&roundTrip, 0, sizeof(roundTrip));
    SD1_CHECK_INT(coordinator.GetValue(2, 30, (dword *)&roundTrip), 1);
    SD1_CHECK_NEAR(roundTrip.x, 1.0f, 0.0001f);
    SD1_CHECK_NEAR(roundTrip.y, 2.0f, 0.0001f);
    SD1_CHECK_NEAR(roundTrip.z, 3.0f, 0.0001f);

    value = CVECTOR(4.0f, 5.0f, 6.0f);
    SD1_CHECK_INT(coordinator.SetValue(2, 31, (dword *)&value), 1);
    SD1_CHECK_NEAR(coordinator.m_floats[0].asFloat, 1.0f, 0.0001f);
    SD1_CHECK_NEAR(coordinator.m_vecs[31].x, 4.0f, 0.0001f);
}

SD1_TEST(coordinator_vec3_rejects_null_pointers)
{
    CoordinatorVapi api;
    CoordinatorService service;
    api.m_service = &service;
    COORDINATOR coordinator;
    coordinator.m_api = &api;
    coordinator.m_service = &service;

    SD1_CHECK_INT(coordinator.GetVec3(0, 0), 0);
    SD1_CHECK_INT(coordinator.SetVec3(0, 0), 0);
    CVECTOR value(7.0f, 8.0f, 9.0f);
    SD1_CHECK_INT(coordinator.SetVec3(1, &value), 1);
    CVECTOR out;
    SD1_CHECK_INT(coordinator.GetVec3(1, &out), 1);
    SD1_CHECK_NEAR(out.x, 7.0f, 0.0001f);
    SD1_CHECK_NEAR(out.y, 8.0f, 0.0001f);
    SD1_CHECK_NEAR(out.z, 9.0f, 0.0001f);
}

SD1_TEST(coordinator_execute_handles_missing_layer_data_and_light)
{
    CoordinatorVapi api;
    CoordinatorService service;
    api.m_service = &service;
    COORDINATOR coordinator;
    coordinator.m_api = &api;
    coordinator.m_service = &service;
    coordinator.m_dirty = 1;
    coordinator.m_nodeHandle = 0;
    SD1_CHECK_INT(coordinator.Execute(16), 1);
    SD1_CHECK_INT(coordinator.m_dirty, 0);

    LAYER_DATA layer;
    memset(&layer, 0, sizeof(layer));
    service.m_layerData = &layer;
    service.m_light = 0;
    coordinator.m_dirty = 1;
    SD1_CHECK_INT(coordinator.Execute(16), 1);
    SD1_CHECK_INT(coordinator.m_dirty, 0);

    RENDER_NODE node;
    memset(&node, 0, sizeof(node));
    service.m_light = &node;
    coordinator.m_dirty = 1;
    SD1_CHECK_INT(coordinator.Execute(16), 1);
    SD1_CHECK_INT(node.kind, 1);
}

SD1_TEST(coordinator_handles_missing_gamma_buffer)
{
    CoordinatorVapi api;
    CoordinatorService service;
    api.m_service = &service;
    COORDINATOR coordinator;
    coordinator.m_api = &api;
    coordinator.m_service = &service;
    coordinator.m_texbuf = 0;
    SD1_CHECK_INT(coordinator.Init(&api), 0);
    coordinator.m_dirty = 1;
    SD1_CHECK_INT(coordinator.Execute(16), 1);
    SD1_CHECK_INT(coordinator.m_dirty, 0);
}

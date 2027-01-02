#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "face.h"
#include "Lightning/LIGHTNING.h"

class Group4LightningService : public FakeService
{
public:
    Group4LightningService() : m_light(0), m_drawCount(0), m_getLightCount(0)
    {
        memset(m_vertices, 0, sizeof(m_vertices));
    }

    virtual void DrawProjectedTriangles(dword verts, dword)
    {
        if (m_drawCount < 2)
        {
            D3D_TLVERTEX *triangles = (D3D_TLVERTEX *)verts;
            for (int vertexIndex = 0; vertexIndex < 3; ++vertexIndex)
                m_vertices[m_drawCount][vertexIndex] = triangles[vertexIndex];
        }
        ++m_drawCount;
    }

    virtual long GetLight(dword)
    {
        ++m_getLightCount;
        return (long)m_light;
    }

    LIGHTNING_QUAD *m_light;
    int m_drawCount;
    int m_getLightCount;
    D3D_TLVERTEX m_vertices[2][3];
};

SD1_TEST(lightning_failed_init_destructor_is_safe)
{
    LIGHTNING *lightning = new LIGHTNING;
    SD1_CHECK_INT(lightning->Init(0), 0);
    SD1_CHECK_INT(lightning->m_handle, -1);
    SD1_CHECK(lightning->m_service == 0);
    delete lightning;
}

SD1_TEST(lightning_draw_thunder_second_triangle_uses_left_top)
{
    LIGHTNING *lightning = new LIGHTNING;
    Group4LightningService service;
    ENGINE_CAMERA_RECORD view;
    memset(&view, 0, sizeof(view));
    view.m_rect.left = 10;
    view.m_rect.top = 20;
    view.m_rect.right = 110;
    view.m_rect.bottom = 120;
    lightning->m_service = &service;
    lightning->m_view = &view;
    lightning->m_texture = 3;

    lightning->DrawThunder(0);
    SD1_CHECK_INT(service.m_drawCount, 2);
    SD1_CHECK_NEAR(service.m_vertices[1][2].x, 10.0f, 0.001f);
    SD1_CHECK_NEAR(service.m_vertices[1][2].y, 20.0f, 0.001f);
    delete lightning;
}

SD1_TEST(lightning_realize_clamps_point_index_and_checks_light)
{
    LIGHTNING *lightning = new LIGHTNING;
    Group4LightningService service;
    LIGHTNING_QUAD quad;
    memset(&quad, 0, sizeof(quad));
    lightning->m_active = 1;
    lightning->m_service = &service;
    lightning->m_handle = 0;
    lightning->m_quadVisible = 0;
    lightning->m_progress = 3;
    lightning->m_pointCount = 3;
    for (int pointIndex = 0; pointIndex < 5; ++pointIndex)
    {
        lightning->m_points[pointIndex].x = (float)(pointIndex + 1);
        lightning->m_points[pointIndex].y = (float)(pointIndex + 11);
        lightning->m_points[pointIndex].z = (float)(pointIndex + 21);
    }
    service.m_light = &quad;

    SD1_CHECK_INT(lightning->Realize(0, 0), 0);
    SD1_CHECK_INT(lightning->m_quadVisible, 1);
    SD1_CHECK_NEAR(quad.pos.x, 3.0f, 0.001f);
    SD1_CHECK_NEAR(quad.pos.y, 13.0f, 0.001f);
    SD1_CHECK_NEAR(quad.pos.z, 23.0f, 0.001f);

    lightning->m_quadVisible = 0;
    lightning->m_progress = LIGHTNING_POINT_CAPACITY;
    lightning->m_pointCount = LIGHTNING_POINT_CAPACITY;
    lightning->m_points[LIGHTNING_POINT_CAPACITY - 1].x = 77.0f;
    lightning->m_points[LIGHTNING_POINT_CAPACITY - 1].y = 78.0f;
    lightning->m_points[LIGHTNING_POINT_CAPACITY - 1].z = 79.0f;
    SD1_CHECK_INT(lightning->Realize(0, 0), 0);
    SD1_CHECK_INT(lightning->m_quadVisible, 1);
    SD1_CHECK_NEAR(quad.pos.x, 77.0f, 0.001f);
    SD1_CHECK_NEAR(quad.pos.y, 78.0f, 0.001f);
    SD1_CHECK_NEAR(quad.pos.z, 79.0f, 0.001f);

    lightning->m_quadVisible = 0;
    lightning->m_progress = 0;
    lightning->m_pointCount = 0;
    service.m_light = 0;
    SD1_CHECK_INT(lightning->Realize(0, 0), 0);
    SD1_CHECK_INT(lightning->m_quadVisible, 0);
    delete lightning;
}

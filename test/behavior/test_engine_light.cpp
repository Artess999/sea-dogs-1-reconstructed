#include "test_framework.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "ENGINE/g10_render3d.h"

extern const float g_f_zero = 0.0f;
extern const float g_f_depthMask = 0.99998999f;
extern const float g_cameraAngleSpeed = 0.01f;
extern const double g_d_zero = 0.0;
extern const double g_d_one = 1.0;
int g_lightPassCounterA = 0;
int g_lightPassCounterB = 0;

static GeometryVertex *g_testVertices;
static GeometryGroup *g_testGroup;

GEOMETRY::GEOMETRY()
{
    memset(this, 0, sizeof(*this));
}

GEOMETRY::~GEOMETRY()
{
}

GEOMETRY g_geometryCache;

int GEOMETRY::GetFrameCount(int)
{
    return 1;
}

GeometryGroup *GEOMETRY::GetTrack(void **outVertices, void **outTriangles, int, int)
{
    if (outVertices)
        *outVertices = g_testVertices;
    if (outTriangles)
        *outTriangles = 0;
    return g_testGroup;
}

int GEOMETRY::GetAnimIndex(int)
{
    return 3;
}

int GEOMETRY::SetAnimIndex(int, int)
{
    return 0;
}

float GEOMETRY::TraceModel(int, const float *, const float *, dword *, dword *, dword *, float *, dword, const dword *)
{
    return 1.0f;
}

static void setIdentity(GAME_MATRIX &matrix)
{
    memset(&matrix, 0, sizeof(matrix));
    matrix.m4[0][0] = 1.0f;
    matrix.m4[1][1] = 1.0f;
    matrix.m4[2][2] = 1.0f;
    matrix.m4[3][3] = 1.0f;
}

static void prepareSpecularScene(GeometryGroup &group, GeometryVertex *vertices, int vertexCount)
{
    memset(&group, 0, sizeof(group));
    setIdentity(group.m_matrix);
    group.m_flags = 0;
    group.m_vertexCount = vertexCount;
    group.m_radius = 100.0f;
    group.m_center = CVECTOR(0.0f, 0.0f, 0.0f);
    g_testGroup = &group;
    g_testVertices = vertices;
}

static void prepareLight(ENGINE_LIGHT_ITEM &light, float x, float y, float z, float scale)
{
    light.x = x;
    light.y = y;
    light.z = z;
    light.m_red = 0.5f;
    light.m_green = 0.25f;
    light.m_blue = 0.75f;
    light.scale = scale;
    light.exponent = 1.0f;
    light.count = 0;
    light.groups = 0;
}

static void prepareNode(ENGINE_LAYER_NODE &node)
{
    memset(&node, 0, sizeof(node));
    setIdentity(node.matrix);
    node.m_fields.meshRef.meshId = 7;
    node.radius = 1.0f;
}

static void freeLightGroups(ENGINE_LIGHT_ITEM &light)
{
    if (light.groups)
    {
        for (int i = 0; i < light.count; ++i)
            operator delete(light.groups[i].records);
        free(light.groups);
    }
}

SD1_TEST(apply_specular_matches_reference_power_and_rounding)
{
    GeometryGroup group;
    GeometryVertex vertices[2];
    memset(vertices, 0, sizeof(vertices));
    prepareSpecularScene(group, vertices, 2);

    vertices[0].m_nz = -1.0f;
    vertices[0].m_color = 0x00102030;
    vertices[0].m_specular = 0x00010203;

    vertices[1].m_nz = -1.0f;
    vertices[1].m_color = 0x00FEFF01;
    vertices[1].m_specular = 0x000001FE;

    ENGINE_LAYER_NODE node;
    prepareNode(node);
    ENGINE_LIGHT_ITEM light;
    prepareLight(light, 0.0f, 0.0f, 1.0f, 1.0f);
    g_lightPassCounterB = 0;

    light.ApplySpecular(0, &node);

    SD1_CHECK_INT(vertices[0].m_color, 0x009060EF);
    SD1_CHECK_INT(vertices[0].m_specular, 0x020E0816);
    SD1_CHECK_INT(vertices[1].m_color, 0x00FFFFC0);
    SD1_CHECK_INT(vertices[1].m_specular, 0x020D07FF);
    SD1_CHECK_INT(light.count, 1);
    SD1_CHECK_INT(light.groups[0].selection, 3);
    SD1_CHECK(g_lightPassCounterB == 2);
    freeLightGroups(light);
}

SD1_TEST(apply_specular_scales_attenuation_by_distance_power)
{
    GeometryGroup group;
    GeometryVertex vertex;
    memset(&vertex, 0, sizeof(vertex));
    prepareSpecularScene(group, &vertex, 1);
    vertex.m_nz = -1.0f;

    ENGINE_LAYER_NODE node;
    prepareNode(node);
    ENGINE_LIGHT_ITEM light;
    prepareLight(light, 0.0f, 0.0f, 2.0f, 10.0f);
    g_lightPassCounterB = 0;

    light.ApplySpecular(0, &node);

    SD1_CHECK_INT(vertex.m_color, 0x00FFFFFF);
    SD1_CHECK_INT(vertex.m_specular, 0x02402060);
    SD1_CHECK_INT(light.count, 1);
    SD1_CHECK(g_lightPassCounterB == 1);
    freeLightGroups(light);
}

SD1_TEST(apply_specular_skips_flagged_and_unlit_vertices)
{
    GeometryGroup group;
    GeometryVertex vertices[3];
    memset(vertices, 0, sizeof(vertices));
    prepareSpecularScene(group, vertices, 3);

    for (int i = 0; i < 3; ++i)
    {
        vertices[i].m_color = 0x00102030;
        vertices[i].m_specular = 0x00010203;
    }
    vertices[0].m_nz = 1.0f;
    vertices[1].m_nz = -1.0f;
    vertices[1].m_specular |= 0x01000000;
    vertices[2].m_nz = -1.0f;

    ENGINE_LAYER_NODE node;
    prepareNode(node);
    ENGINE_LIGHT_ITEM light;
    prepareLight(light, 0.0f, 0.0f, 1.0f, 1.0f);
    g_lightPassCounterB = 0;

    light.ApplySpecular(0, &node);

    SD1_CHECK_INT(vertices[0].m_color, 0x00102030);
    SD1_CHECK_INT(vertices[0].m_specular, 0x00010203);
    SD1_CHECK_INT(vertices[1].m_color, 0x00102030);
    SD1_CHECK_INT(vertices[1].m_specular, 0x01010203);
    SD1_CHECK_INT(vertices[2].m_color, 0x009060EF);
    SD1_CHECK_INT(vertices[2].m_specular, 0x020E0816);
    SD1_CHECK_INT(light.count, 1);
    SD1_CHECK(g_lightPassCounterB == 1);
    freeLightGroups(light);
}

#include "test_framework.h"
#include <windows.h>
#include <d3d.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "ENGINE/g11_skin.h"
#include "ENGINE/g12_math.h"
#include "ENGINE/g07_geometry.h"

float g_secondTextureScale = 1.0f;
float g_depthFogScale = 0.02f;
float g_accumulatedArea = 0.0f;

static GeometryVertex *g_testVertices;
static GeometryGroup *g_testGroup;
static byte g_alphaRampData[65536];
static int g_sendCommandCount;
static int g_sendCommandVertexCount;
static dword g_sendCommandTextureId;

GEOMETRY::GEOMETRY()
{
    memset(this, 0, sizeof(*this));
}

GEOMETRY::~GEOMETRY()
{
}

GEOMETRY g_geometryCache;

GeometryGroup *GEOMETRY::GetTrack(void **outVertices, void **outTriangles, int, int)
{
    if (outVertices)
        *outVertices = g_testVertices;
    if (outTriangles)
        *outTriangles = 0;
    return g_testGroup;
}

int GEOMETRY::GetFrameCount(int)
{
    return 1;
}

GeometryVec3 *GeometryVec3::Set(float x, float y, float z)
{
    m_x = x;
    m_y = y;
    m_z = z;
    return this;
}

double __fastcall GeometryLengthSquared(const float *vector)
{
    return (double)vector[0] * vector[0] + (double)vector[1] * vector[1] + (double)vector[2] * vector[2];
}

int ENGINE::BindTexture(int, int)
{
    return 0;
}

dword ENGINE::SendEntityCommand(dword, int vertexCount, dword textureId)
{
    ++g_sendCommandCount;
    g_sendCommandVertexCount = vertexCount;
    g_sendCommandTextureId = textureId;
    return (dword)vertexCount;
}

static long __stdcall fakeSetRenderState(IDirect3DDevice3 *, int, dword)
{
    return 0;
}

static long __stdcall fakeSetTextureStageState(IDirect3DDevice3 *, dword, int, dword)
{
    return 0;
}

static long __stdcall fakeDrawPrimitive(IDirect3DDevice3 *, int, dword, void *, dword, dword)
{
    return 0;
}

static long __stdcall fakeDrawIndexedPrimitive(IDirect3DDevice3 *, int, dword, void *, dword, word *, dword, dword)
{
    return 0;
}

struct FakeD3DDevice
{
    void **lpVtbl;
};

static void *g_fakeDeviceVtable[64];
static FakeD3DDevice g_fakeDevice;

static void initFakeDevice(ENGINE *engine)
{
    memset(g_fakeDeviceVtable, 0, sizeof(g_fakeDeviceVtable));
    g_fakeDeviceVtable[22] = (void *)fakeSetRenderState;
    g_fakeDeviceVtable[28] = (void *)fakeDrawPrimitive;
    g_fakeDeviceVtable[29] = (void *)fakeDrawIndexedPrimitive;
    g_fakeDeviceVtable[40] = (void *)fakeSetTextureStageState;
    g_fakeDevice.lpVtbl = g_fakeDeviceVtable;
    engine->m_device = (IDirect3DDevice3 *)&g_fakeDevice;
}

static ENGINE *createEngine()
{
    ENGINE *engine = (ENGINE *)calloc(1, sizeof(ENGINE));
    initFakeDevice(engine);
    return engine;
}

static void destroyEngine(ENGINE *engine)
{
    free(engine);
}

static void initClipTransform()
{
    g_clipM00 = 1.0f;
    g_clipM01 = 0.0f;
    g_clipM02 = 0.0f;
    g_clipTx = 10.0f;
    g_clipM10 = 0.0f;
    g_clipM11 = 1.0f;
    g_clipM12 = 0.0f;
    g_clipTy = 20.0f;
    g_clipM20 = 0.0f;
    g_clipM21 = 0.0f;
    g_clipM22 = 1.0f;
    g_clipTz = 30.0f;
    g_invZScale = 1.0f;
    g_depthFogScale = 0.25f;
    g_secondTextureScale = 3.0f;
    g_clipScaleB = 0.5f;
    g_alphaRamp = g_alphaRampData;
    memset(g_alphaRampData, 0, sizeof(g_alphaRampData));
    g_alphaRampData[0] = 0x11;
    g_alphaRampData[16] = 0x7F;
}

static void setIdentity(GAME_MATRIX &matrix)
{
    memset(&matrix, 0, sizeof(matrix));
    matrix.m4[0][0] = 1.0f;
    matrix.m4[1][1] = 1.0f;
    matrix.m4[2][2] = 1.0f;
    matrix.m4[3][3] = 1.0f;
}

static void prepareGeometryScene(GeometryGroup &group, GeometryGroupSubmesh &submesh, GeometryVertex &vertex)
{
    memset(&group, 0, sizeof(group));
    memset(&submesh, 0, sizeof(submesh));
    memset(&vertex, 0, sizeof(vertex));
    group.m_flags = 0;
    group.m_count = 0;
    group.m_vertexCount = 1;
    group.m_triangleCount = 1;
    group.m_radius = 0.0f;
    group.m_center = CVECTOR(0.0f, 0.0f, 0.0f);
    group.m_material.m_subRecordCount = 1;
    group.m_subRecords = &submesh;
    vertex.m_x = 1.0f;
    vertex.m_y = 2.0f;
    vertex.m_z = 2.0f;
    vertex.m_u = 0.25f;
    vertex.m_v = 0.75f;
    vertex.m_color = 0x11223344;
    vertex.m_specular = 0xFFAABBCC;
    g_testGroup = &group;
    g_testVertices = &vertex;
}

SD1_TEST(render_geometry_transforms_vertex_to_screen_space)
{
    GeometryGroup group;
    GeometryGroupSubmesh submesh;
    GeometryVertex vertex;
    prepareGeometryScene(group, submesh, vertex);
    initClipTransform();
    ENGINE *engine = createEngine();
    engine->m_centerX = 100.0f;
    engine->m_centerY = 200.0f;
    engine->m_projScale = 2.0f;
    engine->m_tanHalfFov = 1.0f;
    engine->m_planeScaleB = 1.0f;
    engine->m_planeInvB = 1.0f;

    engine->RenderGeometry(0, 0, 0);

    ENGINE_SCREEN_VERTEX &out = g_geometryVertexBuffer[0];
    SD1_CHECK_NEAR(out.screenX, 100.6875f, 0.0001f);
    SD1_CHECK_NEAR(out.screenY, 198.625f, 0.0001f);
    SD1_CHECK_NEAR(out.fog, 0.0078125f, 0.0001f);
    SD1_CHECK_NEAR(out.invZ, 0.03125f, 0.0001f);
    SD1_CHECK_INT(out.diffuse, 0x11223344);
    SD1_CHECK_INT(out.specular, 0x7FAABBCC);
    SD1_CHECK_NEAR(out.tex0u, 0.25f, 0.0001f);
    SD1_CHECK_NEAR(out.tex0v, 0.75f, 0.0001f);
    SD1_CHECK_NEAR(out.tex1u, 0.75f, 0.0001f);
    SD1_CHECK_NEAR(out.tex1v, 2.25f, 0.0001f);
    SD1_CHECK((_controlfp(0, 0) & _MCW_PC) == _PC_64);
    destroyEngine(engine);
}

SD1_TEST(render_geometry_flag_clears_active_depth_alpha)
{
    GeometryGroup group;
    GeometryGroupSubmesh submesh;
    GeometryVertex vertex;
    prepareGeometryScene(group, submesh, vertex);
    initClipTransform();
    ENGINE *engine = createEngine();
    engine->m_centerX = 100.0f;
    engine->m_centerY = 200.0f;
    engine->m_projScale = 2.0f;
    engine->m_tanHalfFov = 1.0f;
    engine->m_planeScaleB = 1.0f;
    engine->m_planeInvB = 1.0f;

    engine->RenderGeometry(0, 0, 1);

    SD1_CHECK_INT(g_geometryVertexBuffer[0].specular, 0x11AABBCC);
    SD1_CHECK((_controlfp(0, 0) & _MCW_PC) == _PC_64);
    destroyEngine(engine);
}

SD1_TEST(draw_mesh_transforms_and_emits_batch)
{
    initClipTransform();
    g_clipScaleB = 0.5f;
    g_planeScaleACached = 1.0f;
    g_planeScaleBCached = 1.0f;
    g_projScaleCached = 2.0f;
    g_screenCenterX = 100.0f;
    g_screenCenterY = 200.0f;
    ENGINE *engine = createEngine();
    engine->m_centerX = 100.0f;
    engine->m_centerY = 200.0f;
    engine->m_projScale = 2.0f;
    engine->m_tanHalfFov = 1.0f;
    engine->m_planeScaleB = 1.0f;
    engine->m_planeInvB = 1.0f;
    engine->m_clipLeft = -1000.0f;
    engine->m_clipRight = 1000.0f;
    engine->m_clipTop = -1000.0f;
    engine->m_clipBottom = 1000.0f;

    ENGINE_MODEL_VERTEX vertices[3];
    memset(vertices, 0, sizeof(vertices));
    vertices[0].x = 1.0f;
    vertices[0].y = 2.0f;
    vertices[0].z = 3.0f;
    vertices[0].u = 0.25f;
    vertices[0].v = 0.75f;
    vertices[0].color0 = 0x11223344;
    vertices[0].color1 = 0x89AABBCC;
    vertices[1] = vertices[0];
    vertices[1].x = 2.0f;
    vertices[1].y = 3.0f;
    vertices[1].z = 4.0f;
    vertices[2] = vertices[1];
    vertices[2].x = 3.0f;
    vertices[2].y = 4.0f;
    vertices[2].z = 5.0f;
    ENGINE_MESH_TRIANGLE triangle;
    triangle.index[0] = 0;
    triangle.index[1] = 1;
    triangle.index[2] = 2;
    triangle.group = 5;
    ENGINE_MESH mesh;
    mesh.flags = 0;
    mesh.verts = vertices;
    mesh.tris = &triangle;
    mesh.vertCount = 3;
    mesh.triCount = 1;

    g_sendCommandCount = 0;
    g_sendCommandVertexCount = 0;
    g_sendCommandTextureId = 0xFFFFFFFF;
    engine->DrawMesh(&mesh);

    float invZ = 1.0f / 33.0f;
    float fog = 0.25f * invZ;
    float proj = invZ * 2.0f;
    float screenX = 100.0f + 11.0f * proj;
    float screenY = 200.0f - 22.0f * proj;
    ENGINE_TRANSFORMED_VERTEX &transformed = g_transformedVertices[0];
    SD1_CHECK_NEAR(transformed.clipX, 11.0f, 0.0001f);
    SD1_CHECK_NEAR(transformed.clipY, 22.0f, 0.0001f);
    SD1_CHECK_NEAR(transformed.clipZ, 33.0f, 0.0001f);
    SD1_CHECK_INT(transformed.clipFlags[0], 0);
    SD1_CHECK_INT(transformed.clipFlags[1], 0);
    SD1_CHECK_INT(transformed.clipFlags[2], 0);
    SD1_CHECK_INT(transformed.clipFlags[3], 0);
    SD1_CHECK_NEAR(transformed.screenX, screenX, 0.0001f);
    SD1_CHECK_NEAR(transformed.screenY, screenY, 0.0001f);
    SD1_CHECK_NEAR(transformed.fog, fog, 0.0001f);
    SD1_CHECK_NEAR(transformed.invZ, invZ, 0.0001f);
    SD1_CHECK_INT(transformed.diffuse, 0x11223344);
    SD1_CHECK_INT(transformed.color, 0xFFAABBCC);
    SD1_CHECK_NEAR(transformed.texU, 0.25f, 0.0001f);
    SD1_CHECK_NEAR(transformed.texV, 0.75f, 0.0001f);

    SD1_CHECK_INT(g_sendCommandCount, 1);
    SD1_CHECK_INT(g_sendCommandVertexCount, 3);
    SD1_CHECK_INT(g_sendCommandTextureId, 5);
    SD1_CHECK_NEAR(g_screenVertices[0].x, screenX, 0.0001f);
    SD1_CHECK_NEAR(g_screenVertices[0].y, screenY, 0.0001f);
    SD1_CHECK_NEAR(g_screenVertices[0].z, fog, 0.0001f);
    SD1_CHECK_NEAR(g_screenVertices[0].rhw, invZ, 0.0001f);
    SD1_CHECK_INT(g_screenVertices[0].color0, 0x11223344);
    SD1_CHECK_INT(g_screenVertices[0].color1, 0xFFAABBCC);
    SD1_CHECK_NEAR(g_screenVertices[0].u, 0.25f, 0.0001f);
    SD1_CHECK_NEAR(g_screenVertices[0].v, 0.75f, 0.0001f);
    SD1_CHECK((_controlfp(0, 0) & _MCW_PC) == _PC_64);
    destroyEngine(engine);
}

#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "nsea/NSEA.h"

static int g_allocations = 0;

void *__cdecl operator new(size_t size)
{
    ++g_allocations;
    return malloc(size ? size : 1);
}

void __cdecl operator delete(void *memory)
{
    if (memory)
        --g_allocations;
    free(memory);
}

void *__cdecl operator new[](size_t size)
{
    ++g_allocations;
    return malloc(size ? size : 1);
}

void __cdecl operator delete[](void *memory)
{
    if (memory)
        --g_allocations;
    free(memory);
}

class NseaTestApi : public FakeVapi
{
public:
    virtual long GetLayerId() { return 0; }
    virtual void *GetCamera(dword) { return 0; }
};

class NseaTestService : public FakeService
{
};

static void zeroLodGrids(NSEA *nsea)
{
    for (int layer = 0; layer < NSEA_LOD_COUNT; ++layer)
    {
        NSEA_LOD *lod = &nsea->m_lods[layer];
        int dim = lod->m_size;
        for (int level = 0; level < lod->m_levels; ++level)
        {
            memset(lod->m_grids[level], 0, sizeof(NSEA_GRID_CELL) * dim * dim);
            dim >>= 1;
        }
    }
}

SD1_TEST(nsea_destructor_releases_mesh_arrays)
{
    int before = g_allocations;
    NSEA *nsea = new NSEA;
    SD1_CHECK(nsea->m_mesh.m_vertices != 0);
    SD1_CHECK(nsea->m_mesh.m_triangles != 0);
    delete nsea;
    SD1_CHECK_INT(g_allocations, before);
}

SD1_TEST(nsea_realize_guards_missing_camera)
{
    NSEA *nsea = new NSEA;
    NseaTestApi api;
    NseaTestService service;
    nsea->m_api = &api;
    nsea->m_service = &service;
    SD1_CHECK_INT(nsea->Realize(0, 0), 0);
    delete nsea;
}

SD1_TEST(nsea_update_transform_guards_degenerate_determinant)
{
    NSEA *nsea = new NSEA;
    nsea->UpdateTransform(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    for (int index = 0; index < (int)(NSEA_MATRIX_ELEMENT_COUNT); ++index)
    {
        float value = nsea->m_inv[index];
        SD1_CHECK(value == value);
    }
    delete nsea;
}

SD1_TEST(nsea_fill_patch_uses_z_normal_step)
{
    NSEA *nsea = new NSEA;
    zeroLodGrids(nsea);
    NSEA_GRID_CELL *grid = nsea->m_lods[1].m_grids[0];
    grid[0].m_normal.m_re = 0.0f;
    grid[0].m_normal.m_im = 0.0f;
    grid[32].m_normal.m_re = 0.0f;
    grid[32].m_normal.m_im = 200.0f;
    grid[1].m_normal.m_re = 0.0f;
    grid[1].m_normal.m_im = 0.0f;
    grid[33].m_normal.m_re = 0.0f;
    grid[33].m_normal.m_im = 0.0f;

    NSEA_VERTEX vertices[9];
    memset(vertices, 0, sizeof(vertices));
    nsea->FillPatchVertices(vertices, 0, 0, 2, 0);
    int intermediateValueSeen = 0;
    for (int index = 0; index < 9; ++index)
    {
        float value = vertices[index].normal.z;
        if (value > 0.001f && value < 199.9f)
            intermediateValueSeen = 1;
    }
    SD1_CHECK_INT(intermediateValueSeen, 1);
    delete nsea;
}

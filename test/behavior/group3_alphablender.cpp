#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "group3_mocks.h"

static int g_reallocCalls = 0;
static int g_failOnCall = -1;

extern "C" void *group3_tracked_realloc(void *ptr, size_t size)
{
    ++g_reallocCalls;
    if (g_failOnCall >= 0)
    {
        if (g_failOnCall == 0)
        {
            g_failOnCall = -1;
            return 0;
        }
        --g_failOnCall;
    }
    return realloc(ptr, size);
}

#define realloc group3_tracked_realloc
#include "AlphaBlender.h"
#undef realloc

static Group3Service g_mockService;
static Group3Vapi g_api;

static void resetAllocControl()
{
    g_reallocCalls = 0;
    g_failOnCall = -1;
}

static void fillRecordData(ALPHABLENDER_RECORD_DATA *records, int count)
{
    for (int index = 0; index < count; ++index)
    {
        memset(&records[index], 0, sizeof(records[index]));
        for (int vertex = 0; vertex < 3; ++vertex)
        {
            records[index].m_vertex[vertex].x = (float)(index * 10 + vertex);
            records[index].m_vertex[vertex].y = (float)(index * 10 + vertex + 1);
            records[index].m_vertex[vertex].z = (float)(index * 10 + vertex + 2);
        }
    }
}

static void fillFlatRecords(ALPHABLENDER_RECORD *records, int count)
{
    for (int index = 0; index < count; ++index)
    {
        memset(&records[index], 0, sizeof(records[index]));
        records[index].m_id = (dword)(index + 1);
        records[index].m_matrixA = 0;
        records[index].m_matrixB = 0;
        float value = (float)((index * 37) % 131);
        records[index].m_vertex[0].x = value;
        records[index].m_vertex[1].x = value;
        records[index].m_vertex[2].x = value;
        records[index].m_origin[0].x = value;
        records[index].m_origin[1].x = value;
        records[index].m_origin[2].x = value;
    }
}

SD1_TEST(group3_alphablender_capacity_growth_does_not_underflow)
{
    AlphaBlender blender;
    resetAllocControl();
    SD1_CHECK(blender.EnsureItemCapacity(1));
    SD1_CHECK_INT(g_reallocCalls, 1);
    SD1_CHECK_INT(blender.m_itemCapacity, 33);

    SD1_CHECK(blender.EnsureItemCapacity(1));
    SD1_CHECK_INT(g_reallocCalls, 1);

    ALPHABLENDER_ITEM **oldItems = blender.m_items;
    g_failOnCall = 0;
    SD1_CHECK(!blender.EnsureItemCapacity(100));
    SD1_CHECK(blender.m_items == oldItems);
    SD1_CHECK_INT(blender.m_itemCapacity, 33);

    resetAllocControl();
    SD1_CHECK(blender.EnsureItemCapacity(66));
    SD1_CHECK_INT(blender.m_itemCapacity, 98);
    SD1_CHECK(blender.m_items != 0);

    resetAllocControl();
    SD1_CHECK(blender.EnsureItemCapacity(1));
    SD1_CHECK_INT(g_reallocCalls, 1);
    SD1_CHECK_INT(blender.m_itemCapacity, 33);
    SD1_CHECK(blender.m_items != 0);
}

SD1_TEST(group3_alphablender_sort_at_chunk_boundary)
{
    static ALPHABLENDER_RECORD records[128];
    fillFlatRecords(records, 128);
    float plane[4] = {1.0f, 0.0f, 0.0f, 0.0f};
    ALPHABLENDER_RENDER_MANAGER manager;
    manager.SetTransform(plane);
    for (int index = 0; index < 128; ++index)
        manager.AddRecord(&records[index]);
    SD1_CHECK_INT(manager.m_count, 128);
    SD1_CHECK_INT(manager.m_capacity, 128);
    ALPHABLENDER_RENDER_INFO *info = manager.BuildRenderList();
    SD1_CHECK_INT(info->m_primitiveCount, 128);
    SD1_CHECK_INT(info->m_vertexCount, 384);
    for (dword position = 1; position < manager.m_count; ++position)
        SD1_CHECK(manager.m_entries[position - 1].m_key >= manager.m_entries[position].m_key);
}

SD1_TEST(group3_alphablender_empty_compute_bounds_is_safe)
{
    ALPHABLENDER_ITEM empty(1);
    empty.ComputeBounds();
    SD1_CHECK_INT(empty.m_boundsValid, 0);
    SD1_CHECK_NEAR(empty.m_centerX, 0.0f, 0.0001f);
    SD1_CHECK_NEAR(empty.m_radius, 0.0f, 0.0001f);

    ALPHABLENDER_RECORD_DATA data[1];
    memset(data, 0, sizeof(data));
    data[0].m_vertex[0].x = 0.0f;
    data[0].m_vertex[0].y = 0.0f;
    data[0].m_vertex[0].z = 0.0f;
    data[0].m_vertex[1].x = 2.0f;
    data[0].m_vertex[1].y = 0.0f;
    data[0].m_vertex[1].z = 0.0f;
    data[0].m_vertex[2].x = 0.0f;
    data[0].m_vertex[2].y = 4.0f;
    data[0].m_vertex[2].z = 0.0f;
    ALPHABLENDER_ITEM item(2);
    SD1_CHECK_INT(item.AddFrom(data, 1, 5), 0);
    item.ComputeBounds();
    SD1_CHECK_INT(item.m_boundsValid, 1);
    SD1_CHECK_NEAR(item.m_centerX, 1.0f, 0.0001f);
    SD1_CHECK_NEAR(item.m_centerY, 2.0f, 0.0001f);
    SD1_CHECK_NEAR(item.m_centerZ, 0.0f, 0.0001f);
}

SD1_TEST(group3_alphablender_realloc_failures_preserve_state)
{
    ALPHABLENDER_RECORD_DATA data[1];
    fillRecordData(data, 1);
    ALPHABLENDER_ITEM item(3);
    SD1_CHECK_INT(item.AddFrom(data, 1, 1), 0);
    ALPHABLENDER_RECORD *oldRecords = item.m_records;
    SD1_CHECK(oldRecords != 0);

    resetAllocControl();
    g_failOnCall = 0;
    SD1_CHECK_INT(item.AddFrom(data, 1, 2), -1);
    SD1_CHECK_INT(item.GetCount(), 1);
    SD1_CHECK(item.m_records == oldRecords);

    ALPHABLENDER_RENDER_MANAGER manager;
    static ALPHABLENDER_RECORD records[2];
    fillFlatRecords(records, 2);
    float plane[4] = {1.0f, 0.0f, 0.0f, 0.0f};
    manager.SetTransform(plane);
    resetAllocControl();
    g_failOnCall = 0;
    manager.AddRecord(&records[0]);
    SD1_CHECK_INT(manager.m_count, 0);
    SD1_CHECK(manager.m_entries == 0);
    SD1_CHECK_INT(manager.m_capacity, 0);

    resetAllocControl();
    manager.AddRecord(&records[0]);
    manager.AddRecord(&records[1]);
    SD1_CHECK_INT(manager.m_count, 2);
    g_failOnCall = 0;
    ALPHABLENDER_RENDER_INFO *info = manager.BuildRenderList();
    SD1_CHECK_INT(info->m_primitiveCount, 0);
    SD1_CHECK(manager.m_temp == 0);

    resetAllocControl();
    info = manager.BuildRenderList();
    SD1_CHECK_INT(info->m_primitiveCount, 2);
    SD1_CHECK(manager.m_vertices != 0);
    SD1_CHECK(manager.m_indices != 0);

    ALPHABLENDER_RENDER_MANAGER indexManager;
    indexManager.SetTransform(plane);
    resetAllocControl();
    indexManager.AddRecord(&records[0]);
    indexManager.AddRecord(&records[1]);
    SD1_CHECK_INT(indexManager.m_count, 2);
    g_failOnCall = 1;
    info = indexManager.BuildRenderList();
    SD1_CHECK_INT(info->m_primitiveCount, 0);
    SD1_CHECK(indexManager.m_indices == 0);
    resetAllocControl();
    info = indexManager.BuildRenderList();
    SD1_CHECK_INT(info->m_primitiveCount, 2);

    ALPHABLENDER_RENDER_MANAGER vertexManager;
    vertexManager.SetTransform(plane);
    resetAllocControl();
    vertexManager.AddRecord(&records[0]);
    vertexManager.AddRecord(&records[1]);
    g_failOnCall = 2;
    info = vertexManager.BuildRenderList();
    SD1_CHECK_INT(info->m_primitiveCount, 0);
    SD1_CHECK(vertexManager.m_vertices == 0);
    resetAllocControl();
    info = vertexManager.BuildRenderList();
    SD1_CHECK_INT(info->m_primitiveCount, 2);
    SD1_CHECK(vertexManager.m_vertices != 0);

    AlphaBlender blender;
    blender.m_api = &g_api;
    blender.m_service = &g_mockService;
    resetAllocControl();
    g_failOnCall = 0;
    unsigned char messageBuffer[sizeof(MESSAGE_CURSOR)];
    memset(messageBuffer, 0, sizeof(messageBuffer));
    MESSAGE_CURSOR *message = (MESSAGE_CURSOR *)messageBuffer;
    message->head.type = MSG_ALPHABLENDER_CREATE_ITEM;
    message->payload.word.firstWord = 11;
    SD1_CHECK_INT(blender.ProcessMessage((LPBYTE)messageBuffer), 0);
    SD1_CHECK_INT(blender.m_itemCount, 0);
    SD1_CHECK(blender.m_items == 0);

    resetAllocControl();
    SD1_CHECK(blender.ProcessMessage((LPBYTE)messageBuffer) != 0);
    SD1_CHECK_INT(blender.m_itemCount, 1);
}

static GeometryGroup g_segment;
static ALPHABLENDER_MODEL g_model;
static long g_fakeFrameCount;

static long TrackReturnsSegment(dword outVertices, dword outTriangles, dword index, dword subIndex)
{
    return (long)&g_segment;
}

static ENGINE_CONTEXT_SLOT *ContextReturnsModel(dword index)
{
    return reinterpret_cast<ENGINE_CONTEXT_SLOT *>(&g_model);
}

static long FrameCountReturnsOne(dword index)
{
    return g_fakeFrameCount;
}

SD1_TEST(group3_alphablender_unchecked_camera_track_and_geometry_are_safe)
{
    g_mockService.m_trackHook = 0;
    g_mockService.m_contextSlotHook = 0;
    g_mockService.m_frameCountHook = 0;
    g_mockService.m_setAnimIndexResult = 2;
    g_service = &g_mockService;

    ALPHABLENDER_ITEM item(4);
    item.AddSegment(10, 0, 0);
    SD1_CHECK_INT(item.GetCount(), 0);

    memset(&g_segment, 0, sizeof(g_segment));
    g_segment.m_triangleCount = 0;
    g_segment.m_unk_04 = 5;
    memset(&g_model, 0, sizeof(g_model));
    g_model.m_geometry = 0;
    g_mockService.m_trackHook = TrackReturnsSegment;
    g_mockService.m_contextSlotHook = ContextReturnsModel;
    g_mockService.m_frameCountHook = FrameCountReturnsOne;
    g_fakeFrameCount = 1;

    ALPHABLENDER_ITEM geometryItem(5);
    geometryItem.AddSegment(11, 0, 1);
    SD1_CHECK_INT(geometryItem.GetCount(), 0);
    SD1_CHECK_INT(geometryItem.Load(12), 0);
    SD1_CHECK_INT(geometryItem.GetCount(), 0);

    AlphaBlender blender;
    blender.m_api = &g_api;
    blender.m_service = &g_mockService;
    g_api.m_camera = 0;
    SD1_CHECK_INT(blender.Realize(0, 0), 0);
}

SD1_TEST(group3_alphablender_add_segment_realloc_failure_preserves_state)
{
    memset(&g_segment, 0, sizeof(g_segment));
    g_segment.m_triangleCount = 1;
    g_mockService.m_trackHook = TrackReturnsSegment;
    g_mockService.m_contextSlotHook = 0;
    g_service = &g_mockService;

    ALPHABLENDER_ITEM item(6);
    resetAllocControl();
    g_failOnCall = 0;
    item.AddSegment(20, 0, 0);
    SD1_CHECK_INT(item.GetCount(), 0);
    SD1_CHECK(item.m_records == 0);
}

#include "test_framework.h"
#include <stddef.h>
#include "ENGINE/ENGINE_SERVER_TYPES.h"
#include "ENGINE/g09_layer.h"
#include "ENGINE/g10_render3d.h"

SD1_TEST(engine_renderer_fields_keep_reference_offsets)
{
    SD1_CHECK_INT(offsetof(ENGINE, m_clipA), 0x9C1D8);
    SD1_CHECK_INT(offsetof(ENGINE, m_clipU), 0x9C2C8);
    SD1_CHECK_INT(offsetof(ENGINE, m_clipCount), 0x9C368);
    SD1_CHECK_INT(offsetof(ENGINE, m_orient), 0x9C390);
    SD1_CHECK_INT(offsetof(ENGINE, m_unk_9C3B4), 0x9C3B4);
    SD1_CHECK_INT(offsetof(ENGINE, m_unk_9C3B8), 0x9C3B8);
    SD1_CHECK_INT(offsetof(ENGINE, m_processedTriangles), 0x9C3BC);
    SD1_CHECK_INT(offsetof(ENGINE, m_frustumPlane), 0x9C3C0);
    SD1_CHECK_INT(offsetof(ENGINE, m_screenWidth), 0x9C3F0);
    SD1_CHECK_INT(offsetof(ENGINE, m_flags), 0x9C3F8);
    SD1_CHECK_INT(offsetof(ENGINE, m_hwnd), 0x9C3FC);
    SD1_CHECK_INT(offsetof(ENGINE, m_angleX), 0x9C400);
    SD1_CHECK_INT(offsetof(ENGINE, m_cameraX), 0x9C40C);
    SD1_CHECK_INT(offsetof(ENGINE, m_cosY), 0x9C418);
    SD1_CHECK_INT(offsetof(ENGINE, m_cosNegY), 0x9C430);
    SD1_CHECK_INT(offsetof(ENGINE, m_tanHalfFov), 0x9C448);
    SD1_CHECK_INT(offsetof(ENGINE, m_planeScaleB), 0x9C44C);
    SD1_CHECK_INT(offsetof(ENGINE, m_projInvTan), 0x9C450);
    SD1_CHECK_INT(offsetof(ENGINE, m_planeInvB), 0x9C454);
    SD1_CHECK_INT(offsetof(ENGINE, m_camMatrix), 0x9C458);
    SD1_CHECK_INT(offsetof(ENGINE, m_cameraRotation), 0x9C47C);
    SD1_CHECK_INT(offsetof(ENGINE, m_cameraPosition), 0x9C4A0);
    SD1_CHECK_INT(offsetof(ENGINE, m_gamma), 0x9C4AC);
}

SD1_TEST(entity_and_layer_node_layouts_unchanged)
{
    SD1_CHECK_INT(sizeof(ENGINE_ENTITY_FIELDS), 0x80);
    SD1_CHECK_INT(sizeof(ENGINE_ENTITY), 0x15C);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY, m_fields), 0x04);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY, m_fields) + offsetof(ENGINE_ENTITY_FIELDS, m_resourceIndex), 0x10);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY, m_matrix), 0x84);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY, m_angle), 0x104);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY, m_boundsA), 0x110);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY, m_position), 0x140);
    SD1_CHECK_INT(sizeof(ENGINE_LAYER_NODE_FIELDS), 0x80);
    SD1_CHECK_INT(sizeof(ENGINE_LAYER_NODE), 0x140);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE, m_fields), 0x04);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE, matrix), 0x84);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE, m_angles), 0x104);
}

SD1_TEST(entity_and_layer_node_field_word_offsets_unchanged)
{
    SD1_CHECK_INT(sizeof(ENGINE_ENTITY_FIELDS), 32 * sizeof(dword));
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_id), 0x00);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_serviceId), 0x04);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_flags), 0x08);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_resourceIndex), 0x0C);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_configId), 0x10);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_active), 0x14);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_unk_1C), 0x18);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_ownerId), 0x1C);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_unk_24), 0x20);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_type), 0x24);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_ticks), 0x28);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_time), 0x2C);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_linkId), 0x30);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_flags2), 0x34);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_layerTag), 0x38);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_unk_40), 0x3C);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_unk_44), 0x40);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_unk_48), 0x44);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_unk_4C), 0x48);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_owner), 0x4C);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_slotIndex), 0x50);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_pad_054), 0x54);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_pad_054) + 8 * sizeof(dword), 0x74);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, unk_7C), 0x78);
    SD1_CHECK_INT(offsetof(ENGINE_ENTITY_FIELDS, m_pad_07C), 0x7C);

    SD1_CHECK_INT(sizeof(ENGINE_LAYER_NODE_FIELDS), 32 * sizeof(dword));
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, id), 0x00);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, m_serviceId), 0x04);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, flags), 0x08);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, meshRef), 0x0C);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, unk_14), 0x10);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, m_active), 0x14);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, unk_1C), 0x18);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, parentId), 0x1C);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, unk_24), 0x20);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, group), 0x24);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, unk_2C), 0x28);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, unk_30), 0x2C);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, m_linkId), 0x30);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, pad_038), 0x34);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, m_categoryFlags), 0x3C);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, firstChild), 0x40);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, prevSibling), 0x44);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, nextSibling), 0x48);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, m_owner), 0x4C);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, pad_054), 0x50);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, pad_054) + 9 * sizeof(dword), 0x74);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, unk_7C), 0x78);
    SD1_CHECK_INT(offsetof(ENGINE_LAYER_NODE_FIELDS, pad_080), 0x7C);
}

SD1_TEST(collision_query_fields_are_distinct)
{
    SD1_CHECK_INT(sizeof(CollisionQueryState), 0x2100);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_origin), 0x00);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_bspHitTriangleIndex), 0x0C);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_hitGroupIndex), 0x10);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_corner0), 0x18);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_hitNormal), 0x48);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_treeHitNormal), 0x58);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_scanStart), 0x64);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_hitCount), 0x9C);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_hitTriangleIndex), 0xA0);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_flags), 0xA4);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_meshTable), 0xA8);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_activeGroupTable), 0xAC);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_bspTail), 0xB0);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_bspTail) + offsetof(CollisionQueryScratch, m_treeHitT), 0xB4);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_bspTail) + offsetof(CollisionQueryScratch, m_bestHitDistance), 0xB8);
    SD1_CHECK_INT(offsetof(CollisionQueryState, m_transformedOrigin), 0xBC);
    SD1_CHECK(offsetof(CollisionQueryState, m_hitTriangleIndex) != offsetof(CollisionQueryState, m_bspTail));
}

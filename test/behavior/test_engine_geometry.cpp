#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "ENGINE/g05_geom_types.h"
#include "ENGINE/g05_geom_validation.h"
#include "ENGINE/g05_geom_animation.h"

SD1_TEST(geom_header_validation_rejects_out_of_range_counts)
{
    ENGINE_GEOM_FILEHDR header;
    memset(&header, 0, sizeof(header));
    header.m_textureCount = 1;
    header.m_materialCount = 1;
    header.m_lodCount = 1;
    header.m_bspOffset = 0;
    dword fileSize = 4096;
    SD1_CHECK(IsValidGeomFileHeader(header, fileSize));

    header.m_textureCount = -1;
    SD1_CHECK(!IsValidGeomFileHeader(header, fileSize));
    header.m_textureCount = ENGINE_GEOM_TEXTURE_TABLE_CAPACITY + 1;
    SD1_CHECK(!IsValidGeomFileHeader(header, fileSize));
    header.m_textureCount = 0;
    SD1_CHECK(IsValidGeomFileHeader(header, fileSize));

    header.m_textureCount = 1;
    header.m_materialCount = 0;
    SD1_CHECK(!IsValidGeomFileHeader(header, fileSize));
    header.m_materialCount = -5;
    SD1_CHECK(!IsValidGeomFileHeader(header, fileSize));
    fileSize = sizeof(GeometryGroupMaterial);
    header.m_materialCount = 2;
    SD1_CHECK(!IsValidGeomFileHeader(header, fileSize));

    header.m_materialCount = 1;
    fileSize = 4096;
    header.m_lodCount = 0;
    SD1_CHECK(!IsValidGeomFileHeader(header, fileSize));
    header.m_lodCount = ENGINE_GEOM_LOD_COUNT + 1;
    SD1_CHECK(!IsValidGeomFileHeader(header, fileSize));

    header.m_lodCount = 1;
    header.m_bspOffset = -1;
    SD1_CHECK(!IsValidGeomFileHeader(header, fileSize));
}

SD1_TEST(geom_subrecord_validation_rejects_negative_and_oversized_counts)
{
    dword fileSize = sizeof(ENGINE_GEOM_SUBRECORD) * 2;
    SD1_CHECK(IsValidGeomSubRecordCount(0, fileSize));
    SD1_CHECK(IsValidGeomSubRecordCount(2, fileSize));
    SD1_CHECK(!IsValidGeomSubRecordCount(-1, fileSize));
    SD1_CHECK(!IsValidGeomSubRecordCount(3, fileSize));
}

static void writeKey(ENGINE_GEOM_ANIMATION_KEY *key, float x, float y, float z)
{
    memset(key, 0, sizeof(*key));
    key->m_rot.x = x;
    key->m_rot.y = y;
    key->m_rot.z = z;
}

SD1_TEST(geom_animation_normalization_uses_each_lod_and_all_keys)
{
    byte lod0Storage[512];
    byte lod1Storage[512];
    memset(lod0Storage, 0, sizeof(lod0Storage));
    memset(lod1Storage, 0, sizeof(lod1Storage));
    ENGINE_GEOM_LOD *lod0 = (ENGINE_GEOM_LOD *)lod0Storage;
    ENGINE_GEOM_LOD *lod1 = (ENGINE_GEOM_LOD *)lod1Storage;
    lod0->m_submeshCount = 1;
    lod0->m_maxAnimationKeyCount = 2;
    lod1->m_submeshCount = 1;
    lod1->m_maxAnimationKeyCount = 1;

    ENGINE_GEOM_SUBMESH *mesh0 = GeomSubmeshFromSlot(&lod0->m_submeshes[1]);
    ENGINE_GEOM_SUBMESH *mesh1 = GeomSubmeshFromSlot(&lod1->m_submeshes[1]);
    lod0->m_submeshes[0] = mesh0;
    lod1->m_submeshes[0] = mesh1;
    mesh0->m_vertexCount = 0;
    mesh0->m_indexCount = 0;
    mesh0->m_animationKeyCount = 2;
    mesh1->m_vertexCount = 0;
    mesh1->m_indexCount = 0;
    mesh1->m_animationKeyCount = 1;
    word *indices0 = GeomIndexWordsAfterVertices(mesh0, 0);
    word *indices1 = GeomIndexWordsAfterVertices(mesh1, 0);
    ENGINE_GEOM_ANIMATION_KEY *keys0 = GeomAnimationKeysAfterIndices(indices0, 0);
    ENGINE_GEOM_ANIMATION_KEY *keys1 = GeomAnimationKeysAfterIndices(indices1, 0);
    writeKey(&keys0[0], 7.0f, 0.0f, 0.0f);
    writeKey(&keys0[1], 0.0f, 12.0f, 0.0f);
    writeKey(&keys1[0], 0.0f, 0.0f, 13.0f);

    ENGINE_GEOM_RECORD record;
    memset(&record, 0, sizeof(record));
    record.m_lodCount = 2;
    record.m_lods[0] = lod0;
    record.m_lods[1] = lod1;
    NormalizeGeometryRecordAnimationKeys(record);

    SD1_CHECK_NEAR(keys0[0].m_rot.x, 7.0f - 6.28318548f, 0.0001f);
    SD1_CHECK_NEAR(keys0[1].m_rot.y, 12.0f - 6.28318548f, 0.0001f);
    SD1_CHECK_NEAR(keys1[0].m_rot.z, 13.0f - 12.56637096f, 0.0001f);
}

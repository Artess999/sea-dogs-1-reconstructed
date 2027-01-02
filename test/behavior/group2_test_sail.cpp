#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fake_api.h"
#include "SAIL.h"
#include "message_cursor.h"

class SailTestService : public FakeService
{
public:
    virtual long LoadTextureResource(dword) { return 1; }
};

class SailTestApi : public FakeVapi
{
public:
    SailTestApi()
    {
        service = 0;
        sound = 0;
        texture = 0;
        coreInterface = 0;
        camera = 0;
        cameraSlot = 0;
    }
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long interfaceType)
    {
        if (interfaceType == 2)
            return service;
        if (interfaceType == 3)
            return sound;
        return 0;
    }
    virtual long FindEntityByName(const char *, const char *) { return -1; }
    virtual void *GetCoreInterface(long) { return coreInterface; }
    virtual void *GetCamera(dword) { return camera; }
    virtual long GetCameraSlotByIndex(long) { return cameraSlot; }

    SailTestService *service;
    SOUND_API *sound;
    SailTestService *texture;
    void *coreInterface;
    void *camera;
    long cameraSlot;
};

static void fillSailDesc(SAIL_DESC *desc, dword key, int sectionCount)
{
    memset(desc, 0, sizeof(*desc));
    desc->m_key = key;
    desc->m_type = SAIL_DESC_TYPE_LOD0_A;
    desc->m_scale = 1.0f;
    desc->m_cornerA.x = 0.0f;
    desc->m_cornerA.y = 0.0f;
    desc->m_cornerA.z = 0.0f;
    desc->m_cornerB.x = 0.0f;
    desc->m_cornerB.y = 0.0f;
    desc->m_cornerB.z = 1.0f;
    desc->m_cornerC.x = 1.0f;
    desc->m_cornerC.y = 0.0f;
    desc->m_cornerC.z = 1.0f;
    desc->m_cornerD.x = 1.0f;
    desc->m_cornerD.y = 0.0f;
    desc->m_cornerD.z = 0.0f;
    desc->m_sectionCount = sectionCount;
}

static void writeSailFile(const char *path, dword key, unsigned short i2, const float *uv)
{
    FILE *stream = fopen(path, "wb");
    if (!stream)
        return;
    SAIL_DESC desc;
    fillSailDesc(&desc, key, 1);
    fwrite(&desc, sizeof(desc), 1, stream);
    SAIL_FILE_SECTION section;
    memset(&section, 0, sizeof(section));
    strcpy(section.m_name, "sail.tf");
    section.m_vertCount = 3;
    section.m_faceCount = 1;
    fwrite(&section, sizeof(section), 1, stream);
    for (int vertexIndex = 0; vertexIndex < 3; ++vertexIndex)
    {
        SAIL_FILE_VERTEX vertex;
        memset(&vertex, 0, sizeof(vertex));
        fwrite(&vertex, sizeof(vertex), 1, stream);
    }
    SAIL_FILE_FACE face;
    memset(&face, 0, sizeof(face));
    face.m_i0 = 0;
    face.m_i1 = 1;
    face.m_i2 = i2;
    memcpy(face.m_uv, uv, sizeof(face.m_uv));
    fwrite(&face, sizeof(face), 1, stream);
    fclose(stream);
}

SD1_TEST(sail_init_and_process_message_guard_null_results)
{
    SailTestApi api;
    SailTestService service;
    SOUND_API *sound = (SOUND_API *)&service;
    api.service = &service;
    api.sound = sound;
    api.coreInterface = 0;
    SAIL sail;
    SD1_CHECK_INT(sail.SAIL::Init(&api), 1);
    SD1_CHECK(sail.m_timeObj == 0);
    SD1_CHECK_INT(sail.ProcessMessage(0), 0);
}

SD1_TEST(sail_change_colors_updates_all_face_groups)
{
    SAIL_DESC desc;
    fillSailDesc(&desc, 1, 0);
    SAIL_MESH_LOD0 mesh(&desc, 0x00111111, 0x00222222, 1);
    dword oldBlocked = 0x00222222;
    dword newBlocked = 0x00333333;
    dword newNormal = 0x00444444;
    for (int face32Index = 0; face32Index < (int)(SAIL_MESH_LOD0_FACE_COUNT); ++face32Index)
        mesh.m_faces32[face32Index].color = 0x00111111;
    for (int face8Index = 0; face8Index < (int)(SAIL_MESH_LOD0_FACE8_COUNT); ++face8Index)
        mesh.m_faces8[face8Index].color = oldBlocked;
    for (int face2Index = 0; face2Index < (int)(SAIL_MESH_LOD0_FACE2_COUNT); ++face2Index)
        mesh.m_faces2[face2Index].color = oldBlocked;
    mesh.ChangeColors((int)newBlocked, (int)newNormal);
    for (int checkFace8 = 0; checkFace8 < (int)(SAIL_MESH_LOD0_FACE8_COUNT); ++checkFace8)
        SD1_CHECK_INT(mesh.m_faces8[checkFace8].color, newBlocked);
    for (int checkFace2 = 0; checkFace2 < (int)(SAIL_MESH_LOD0_FACE2_COUNT); ++checkFace2)
        SD1_CHECK_INT(mesh.m_faces2[checkFace2].color, newBlocked);
    for (int checkFace32 = 0; checkFace32 < (int)(SAIL_MESH_LOD0_FACE_COUNT); ++checkFace32)
        SD1_CHECK_INT(mesh.m_faces32[checkFace32].color, newNormal);

    SAIL_MESH_LOD1_LOW lod1(&desc, 0x00111111, 0x00222222, 1);
    for (int lod1Face32 = 0; lod1Face32 < (int)(SAIL_MESH_LOD1_FACE_COUNT); ++lod1Face32)
        lod1.m_faces32[lod1Face32].color = 0x00111111;
    for (int lod1Face8 = 0; lod1Face8 < 4; ++lod1Face8)
        lod1.m_faces8[lod1Face8].color = oldBlocked;
    lod1.m_faces2[0].color = oldBlocked;
    lod1.ChangeColors((int)newBlocked, (int)newNormal);
    for (int lod1Check8 = 0; lod1Check8 < 4; ++lod1Check8)
        SD1_CHECK_INT(lod1.m_faces8[lod1Check8].color, newBlocked);
    SD1_CHECK_INT(lod1.m_faces2[0].color, newBlocked);
    for (int lod1Check32 = 0; lod1Check32 < (int)(SAIL_MESH_LOD1_FACE_COUNT); ++lod1Check32)
        SD1_CHECK_INT(lod1.m_faces32[lod1Check32].color, newNormal);
}

SD1_TEST(sail_load_resource_reads_uv_and_validates_face_indices)
{
    char originalDir[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDir), originalDir);
    const char *workDir = "sd1_source\\BUILD\\behavior_group2\\sailwork";
    CreateDirectoryA(workDir, 0);
    char resourceDir[MAX_PATH];
    sprintf(resourceDir, "%s\\RESOURCE", workDir);
    CreateDirectoryA(resourceDir, 0);
    char descDir[MAX_PATH];
    sprintf(descDir, "%s\\DESC", resourceDir);
    CreateDirectoryA(descDir, 0);
    SetCurrentDirectoryA(workDir);

    float uv[6] = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f};
    writeSailFile("RESOURCE\\DESC\\group2_sail.sail", 7, 2, uv);
    writeSailFile("RESOURCE\\DESC\\group2_bad.sail", 8, 99, uv);

    SailTestService service;
    SAIL *sail = new SAIL;
    sail->m_renderService = &service;
    SD1_CHECK_INT(sail->LoadResource("group2_sail.sail", 7), 1);
    SD1_CHECK_INT(sail->m_sectionCount, 1);
    SD1_CHECK(sail->m_sections != 0);
    if (sail->m_sections)
    {
        SD1_CHECK_NEAR(sail->m_sections[0].m_verts[0].u, 0.1f, 0.0001f);
        SD1_CHECK_NEAR(sail->m_sections[0].m_verts[0].v, 0.2f, 0.0001f);
        SD1_CHECK_NEAR(sail->m_sections[0].m_verts[1].u, 0.3f, 0.0001f);
        SD1_CHECK_NEAR(sail->m_sections[0].m_verts[1].v, 0.4f, 0.0001f);
        SD1_CHECK_NEAR(sail->m_sections[0].m_verts[2].u, 0.5f, 0.0001f);
        SD1_CHECK_NEAR(sail->m_sections[0].m_verts[2].v, 0.6f, 0.0001f);
    }
    SD1_CHECK_INT(sail->LoadResource("group2_sail.sail", 7), 1);
    SD1_CHECK_INT(sail->m_sectionCount, 1);
    SD1_CHECK_INT(sail->LoadResource("group2_bad.sail", 8), 0);
    SD1_CHECK(sail->m_sections == 0);
    SD1_CHECK_INT(sail->m_sectionCount, 0);
    delete sail;
    DeleteFileA("RESOURCE\\DESC\\group2_sail.sail");
    DeleteFileA("RESOURCE\\DESC\\group2_bad.sail");
    SetCurrentDirectoryA(originalDir);
}

SD1_TEST(sail_realize_and_release_cloth_guard_state)
{
    SailTestApi api;
    SailTestService service;
    api.service = &service;
    api.cameraSlot = 0;
    api.camera = 0;

    SAIL *sail = new SAIL;
    sail->m_api = &api;
    sail->m_renderService = &service;
    SD1_CHECK_INT(sail->Realize(0, 0), 1);

    SAIL_DESC desc;
    fillSailDesc(&desc, 2, 0);
    SAIL_MESH_LOD0 *cloth = new SAIL_MESH_LOD0(&desc, 0x00111111, 0x00222222, 1);
    sail->m_cloth = cloth;
    sail->m_clothReleased = 0;
    sail->m_advanceRequested = 0;
    SD1_CHECK_INT(sail->Realize(0, 0), 1);

    char playerStorage[sizeof(PLAYER)];
    memset(playerStorage, 0xAB, sizeof(playerStorage));
    PLAYER *player = (PLAYER *)playerStorage;
    player->m_rig.m_maxRig = 100;
    player->m_rig.m_curRig = 50.0f;
    dword guardBefore = *(dword *)((char *)&player->m_rig - sizeof(dword));
    sail->m_owner = player;
    sail->m_slotIndex = -5;
    sail->ReleaseCloth();
    dword guardAfter = *(dword *)((char *)&player->m_rig - sizeof(dword));
    SD1_CHECK_INT(guardAfter, guardBefore);
    sail->m_owner = 0;
    sail->m_cloth = 0;
    delete cloth;
    delete sail;
}

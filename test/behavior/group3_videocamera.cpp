#include "test_framework.h"
#include <windows.h>
#include <ddraw.h>
#include <vfw.h>
#include <string.h>
#include <stdio.h>
#include "group3_mocks.h"
#include "win32_import_hook.h"
#include "VideoCamera.h"

static Group3Service g_service;
static Group3Vapi g_api;
static DDSURFACEDESC2 g_desc;
static GAME_ENTITY g_newEntity;
static GAME_ENTITY g_oldEntity;
static unsigned char g_dummyInterface;

static unsigned char g_lockedBuffer[64];
static HGLOBAL g_lockResult = 0;
static int g_globalAllocCount = 0;
static int g_globalLockCount = 0;
static int g_globalFreeCount = 0;
static int g_globalUnlockCount = 0;
static int g_streamReleaseCount = 0;
static int g_fileReleaseCount = 0;

static long GetTextureDescHook(dword index)
{
    return (long)&g_desc;
}

static void *GetEntityHook(dword handle)
{
    if (handle == 99)
        return &g_newEntity;
    return 0;
}

static void *GetEntityNullHook(dword handle)
{
    if (handle == 99)
        return &g_newEntity;
    return 0;
}

static HGLOBAL WINAPI FakeGlobalAlloc(UINT flags, DWORD bytes)
{
    ++g_globalAllocCount;
    return (HGLOBAL)0x3333;
}

static LPVOID WINAPI FakeGlobalLock(HGLOBAL handle)
{
    ++g_globalLockCount;
    return g_lockResult;
}

static HGLOBAL WINAPI FakeGlobalFree(HGLOBAL handle)
{
    ++g_globalFreeCount;
    return 0;
}

static BOOL WINAPI FakeGlobalUnlock(HGLOBAL handle)
{
    ++g_globalUnlockCount;
    return 1;
}

STDAPI FakeAVIFileOpenA(PAVIFILE *ppfile, LPCSTR szFile, UINT mode, CLSID *pHandler)
{
    if (ppfile)
        *ppfile = (PAVIFILE)0x1111;
    return AVIERR_OK;
}

STDAPI FakeAVIFileCreateStreamA(PAVIFILE pfile, PAVISTREAM *ppstream, AVISTREAMINFOA *psi)
{
    if (ppstream)
        *ppstream = (PAVISTREAM)0x2222;
    return AVIERR_OK;
}

STDAPI FakeAVIStreamSetFormat(PAVISTREAM pavi, LONG lPos, LPVOID lpFormat, LONG cbFormat)
{
    return AVIERR_OK;
}

STDAPI_(ULONG) FakeAVIStreamRelease(PAVISTREAM pavi)
{
    ++g_streamReleaseCount;
    return 0;
}

STDAPI_(ULONG) FakeAVIFileRelease(PAVIFILE pfile)
{
    ++g_fileReleaseCount;
    return 0;
}

struct HookSet
{
    Sd1ImportPatch globalAlloc;
    Sd1ImportPatch globalLock;
    Sd1ImportPatch globalFree;
    Sd1ImportPatch globalUnlock;
    Sd1ImportPatch aviOpen;
    Sd1ImportPatch aviCreate;
    Sd1ImportPatch aviSetFormat;
    Sd1ImportPatch aviStreamRelease;
    Sd1ImportPatch aviFileRelease;
};

static void installHooks(HookSet *hooks, int lockSucceeds)
{
    HMODULE module = GetModuleHandleA(0);
    g_lockResult = lockSucceeds ? g_lockedBuffer : 0;
    g_globalAllocCount = 0;
    g_globalLockCount = 0;
    g_globalFreeCount = 0;
    g_globalUnlockCount = 0;
    g_streamReleaseCount = 0;
    g_fileReleaseCount = 0;
    Sd1HookImport(module, "GlobalAlloc", (void *)FakeGlobalAlloc, &hooks->globalAlloc);
    Sd1HookImport(module, "GlobalLock", (void *)FakeGlobalLock, &hooks->globalLock);
    Sd1HookImport(module, "GlobalFree", (void *)FakeGlobalFree, &hooks->globalFree);
    Sd1HookImport(module, "GlobalUnlock", (void *)FakeGlobalUnlock, &hooks->globalUnlock);
    Sd1HookImport(module, "AVIFileOpenA", (void *)FakeAVIFileOpenA, &hooks->aviOpen);
    Sd1HookImport(module, "AVIFileCreateStreamA", (void *)FakeAVIFileCreateStreamA, &hooks->aviCreate);
    Sd1HookImport(module, "AVIStreamSetFormat", (void *)FakeAVIStreamSetFormat, &hooks->aviSetFormat);
    Sd1HookImport(module, "AVIStreamRelease", (void *)FakeAVIStreamRelease, &hooks->aviStreamRelease);
    Sd1HookImport(module, "AVIFileRelease", (void *)FakeAVIFileRelease, &hooks->aviFileRelease);
}

static void removeHooks(HookSet *hooks)
{
    Sd1RestoreImport(&hooks->globalAlloc);
    Sd1RestoreImport(&hooks->globalLock);
    Sd1RestoreImport(&hooks->globalFree);
    Sd1RestoreImport(&hooks->globalUnlock);
    Sd1RestoreImport(&hooks->aviOpen);
    Sd1RestoreImport(&hooks->aviCreate);
    Sd1RestoreImport(&hooks->aviSetFormat);
    Sd1RestoreImport(&hooks->aviStreamRelease);
    Sd1RestoreImport(&hooks->aviFileRelease);
}

static void setupInputs()
{
    memset(&g_desc, 0, sizeof(g_desc));
    g_desc.dwWidth = 640;
    g_desc.dwHeight = 480;
    g_desc.lPitch = 1280;
    g_desc.ddpfPixelFormat.dwRGBBitCount = 16;
    g_desc.ddpfPixelFormat.dwGBitMask = 0x03E0;
    g_api.m_services[1] = &g_dummyInterface;
    g_api.m_services[2] = &g_service;
    g_api.m_services[3] = &g_dummyInterface;
    g_api.m_camera = 0;
    g_api.m_coreInterface = 0;
    g_api.m_getEntityHook = GetEntityHook;
    g_api.m_cameraSlot = 0;
    g_service.m_textureDescHook = GetTextureDescHook;
    g_service.m_texture = 1000;
    g_api.ResetMessages();
}

SD1_TEST(group3_videocamera_init_checks_and_green_mask)
{
    setupInputs();
    VideoCamera *camera = new VideoCamera;
    SD1_CHECK_INT(camera->Init(0), 0);
    delete camera;

    g_api.m_services[1] = 0;
    camera = new VideoCamera;
    SD1_CHECK_INT(camera->Init(&g_api), 0);
    delete camera;

    setupInputs();
    g_service.m_textureDescHook = 0;
    camera = new VideoCamera;
    SD1_CHECK_INT(camera->Init(&g_api), 0);
    delete camera;

    setupInputs();
    camera = new VideoCamera;
    SD1_CHECK_INT(camera->Init(&g_api), 1);
    SD1_CHECK_INT(g_desc.ddpfPixelFormat.dwGBitMask, 0x07E0);
    SD1_CHECK_INT(camera->m_bytesPerPixel, 2);
    SD1_CHECK_INT(camera->m_pitch, 1280);
    SD1_CHECK_INT(camera->m_screenWidth, 640);
    SD1_CHECK_INT(camera->m_screenHeight, 480);
    delete camera;

    VIDEO_HUD *hud = new VIDEO_HUD;
    delete hud;
}

SD1_TEST(group3_videocamera_key_handlers_check_entity_results)
{
    setupInputs();
    VideoCamera *camera = new VideoCamera;
    SD1_CHECK_INT(camera->Init(&g_api), 1);

    g_api.m_getEntityHook = GetEntityNullHook;
    g_api.m_selectNextHook = 0;
    g_api.m_findEntityHook = 0;
    camera->m_attachEntityId = 0;
    SD1_CHECK_INT(camera->ProcessMessage(WM_KEYDOWN, 'T', 0), 0);

    g_newEntity.m_radius = 1.0f;
    g_newEntity.m_matrix.m[12] = 7.0f;
    g_newEntity.m_matrix.m[13] = 8.0f;
    g_newEntity.m_matrix.m[14] = 9.0f;
    camera->m_attached = 1;
    camera->m_refId = 88;
    camera->m_followEntityId = 99;
    camera->m_targetEntityId = 99;
    camera->m_targetMarkerId = -1;
    camera->m_distanceOffset = 0.0f;
    camera->m_pos.x = 1.0f;
    camera->m_pos.y = 2.0f;
    camera->m_pos.z = 3.0f;
    camera->m_matrix.m[8] = 0.0f;
    camera->m_matrix.m[9] = 0.0f;
    camera->m_matrix.m[10] = 0.0f;
    g_api.m_getEntityHook = GetEntityHook;
    SD1_CHECK_INT(camera->ProcessMessage(WM_KEYDOWN, 'Q', 0), 0);
    SD1_CHECK_INT(camera->m_attached, 0);
    SD1_CHECK_NEAR(camera->m_cameraPos.x, 1.0f, 0.0001f);
    SD1_CHECK_NEAR(camera->m_cameraPos.y, 2.0f, 0.0001f);
    SD1_CHECK_NEAR(camera->m_cameraPos.z, 3.0f, 0.0001f);
    SD1_CHECK_NEAR(camera->m_pos.x, 7.0f, 0.0001f);
    SD1_CHECK_NEAR(camera->m_pos.y, 8.0f, 0.0001f);
    SD1_CHECK_NEAR(camera->m_pos.z, 9.0f, 0.0001f);
    delete camera;
}

SD1_TEST(group3_videocamera_avi_open_frees_memory_on_lock_failure)
{
    HookSet hooks;
    memset(&hooks, 0, sizeof(hooks));
    installHooks(&hooks, 0);
    VIDEO_AVI *avi = new VIDEO_AVI;
    SD1_CHECK_INT(avi->Open("group3_test_video.avi", 4, 4, 0), 0);
    SD1_CHECK_INT(g_globalAllocCount, 1);
    SD1_CHECK_INT(g_globalLockCount, 1);
    SD1_CHECK_INT(g_globalFreeCount, 1);
    delete avi;
    removeHooks(&hooks);
}

SD1_TEST(group3_videocamera_recording_handlers_check_core_interface)
{
    setupInputs();
    VideoCamera *camera = new VideoCamera;
    SD1_CHECK_INT(camera->Init(&g_api), 1);
    HookSet hooks;
    memset(&hooks, 0, sizeof(hooks));
    installHooks(&hooks, 1);

    camera->m_bytesPerPixel = 2;
    camera->m_screenWidth = 4;
    camera->m_screenHeight = 4;
    g_api.m_coreInterface = 0;
    SD1_CHECK_INT(camera->ProcessMessage(WM_KEYDOWN, 's', 0), 0);
    SD1_CHECK_INT(camera->m_recording, 0);
    SD1_CHECK(g_globalFreeCount >= 1);
    SD1_CHECK(g_fileReleaseCount >= 1);

    camera->m_recording = 1;
    SD1_CHECK_INT(camera->ProcessMessage(WM_KEYDOWN, 't', 0), 0);
    SD1_CHECK_INT(camera->m_recording, 0);
    removeHooks(&hooks);
    delete camera;
}

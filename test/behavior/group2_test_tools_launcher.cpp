#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "TOOLS_LAUNCHER.h"

class LauncherTestApi : public FakeVapi
{
public:
    LauncherTestApi()
    {
        createCount = 0;
        lastHandle = 0;
        lastCreatedName[0] = 0;
        controlledEntity = 0;
    }

    virtual long GetLayerId() { return 0; }
    virtual long CreateCore(const char *) { return 1; }
    virtual long DestroyCore(long) { return 0; }
    virtual void *GetCoreInterface(long) { return this; }
    virtual void GetScreenSize(void *size)
    {
        long *values = (long *)size;
        values[0] = 800;
        values[1] = 600;
    }
    virtual long AddCamera(const void *) { return 0; }
    virtual long CreateEntityDefault(const char *name, long, long)
    {
        strncpy(lastCreatedName, name, sizeof(lastCreatedName) - 1);
        lastCreatedName[sizeof(lastCreatedName) - 1] = 0;
        ++createCount;
        lastHandle = 100 + createCount;
        return lastHandle;
    }
    virtual long SetControlledEntity(long handle)
    {
        controlledEntity = handle;
        return 0;
    }
    virtual void SetFrameFlags(dword) {}

    int createCount;
    long lastHandle;
    char lastCreatedName[64];
    long controlledEntity;
};

SD1_TEST(tools_launcher_stores_handles_by_menu_row)
{
    LauncherTestApi api;
    TOOLS_LAUNCHER launcher;
    launcher.m_api = &api;
    launcher.m_screen[0].index = -2;
    memset(launcher.m_handles, 0, sizeof(launcher.m_handles));
    SD1_CHECK(LAUNCHER_HANDLE_COUNT >= 7);

    launcher.m_page = 0;
    launcher.Execute(0);
    SD1_CHECK_INT((int)launcher.m_handles[0], 101);
    SD1_CHECK_STR(api.lastCreatedName, "character_editor");

    launcher.m_page = 2;
    launcher.Execute(0);
    SD1_CHECK_INT((int)launcher.m_handles[2], 102);
    SD1_CHECK_STR(api.lastCreatedName, "quest_editor");
    SD1_CHECK_INT((int)launcher.m_handles[0], 101);

    launcher.m_page = 4;
    launcher.Execute(0);
    SD1_CHECK_INT((int)launcher.m_handles[4], 103);
    SD1_CHECK_STR(api.lastCreatedName, "tools_shipeditor");
    SD1_CHECK_INT((int)launcher.m_handles[0], 101);

    launcher.m_page = 5;
    launcher.Execute(0);
    SD1_CHECK_INT((int)launcher.m_handles[5], 104);
    SD1_CHECK_STR(api.lastCreatedName, "action_editor");

    launcher.m_page = 6;
    launcher.Execute(0);
    SD1_CHECK_INT((int)launcher.m_handles[6], 105);
    SD1_CHECK_STR(api.lastCreatedName, "tools_tactic");

    int createsBeforeItem = api.createCount;
    launcher.m_page = 3;
    launcher.Execute(0);
    SD1_CHECK_INT(api.createCount, createsBeforeItem);
}

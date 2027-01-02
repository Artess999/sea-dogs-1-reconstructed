#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "CORE.h"
#include "win32_import_hook.h"

char g_emptyProfileDefault[CORE_EMPTY_PROFILE_DEFAULT_CAPACITY];

typedef DWORD (WINAPI *Sd1GetPrivateProfileStringAFn)(LPCSTR, LPCSTR, LPCSTR, LPSTR, DWORD, LPCSTR);

static Sd1GetPrivateProfileStringAFn g_realGetPrivateProfileStringA;
static DWORD g_control0ProfileSize;
static int g_profileCallCount;
static int g_profileSizeMismatch;

static DWORD WINAPI Sd1TestGetPrivateProfileStringA(LPCSTR app, LPCSTR key, LPCSTR defaultText, LPSTR out,
                                                    DWORD size, LPCSTR fileName)
{
    ++g_profileCallCount;
    if (key && strcmp(key, "control0") == 0)
        g_control0ProfileSize = size;
    if (size != 256)
        g_profileSizeMismatch = 1;
    return g_realGetPrivateProfileStringA(app, key, defaultText, out, size, fileName);
}

SD1_TEST(key_table_load_bounds_long_profile_value)
{
    const char *iniPath = "sd1_source\\BUILD\\behavior\\core_key_table_test.ini";
    DeleteFileA(iniPath);
    char value[500];
    strcpy(value, "1,2,3,4,5,");
    int used = (int)strlen(value);
    for (int i = used; i < 450; ++i)
        value[i] = '9';
    value[450] = 0;
    WritePrivateProfileStringA("Controls", "control0", value, iniPath);

    KEY_TABLE *table = new KEY_TABLE;
    strcpy(table->m_fileName, iniPath);
    SD1_CHECK_INT(table->Load(), 1);
    SD1_CHECK_INT(table->m_entries[0].m_type, 1);
    SD1_CHECK_INT(table->m_entries[0].m_defaultKey, 2);
    SD1_CHECK_INT(table->m_entries[0].m_defaultAltKey, 3);
    SD1_CHECK_INT(table->m_entries[0].m_primaryKey, 4);
    SD1_CHECK_INT(table->m_entries[0].m_secondaryKey, 5);
    SD1_CHECK_INT(table->Find(1, 4), 0);
    SD1_CHECK_INT(table->Find(1, 5), 0);
    SD1_CHECK(table->m_entries[1].m_type == 0xFFFFFFFFu);
    delete table;
    DeleteFileA(iniPath);
}

SD1_TEST(key_table_load_passes_buffer_size_to_profile_api)
{
    const char *iniPath = "sd1_source\\BUILD\\behavior\\core_key_table_size_test.ini";
    DeleteFileA(iniPath);
    WritePrivateProfileStringA("Controls", "control0", "1,2,3,4,5", iniPath);
    KEY_TABLE *table = new KEY_TABLE;
    strcpy(table->m_fileName, iniPath);

    Sd1ImportPatch patch;
    int hooked = Sd1HookImport(GetModuleHandleA(0), "GetPrivateProfileStringA",
                               (void *)Sd1TestGetPrivateProfileStringA, &patch);
    SD1_CHECK_INT(hooked, 1);
    g_profileCallCount = 0;
    g_control0ProfileSize = 0;
    g_profileSizeMismatch = 0;
    if (hooked)
    {
        g_realGetPrivateProfileStringA = (Sd1GetPrivateProfileStringAFn)patch.original;
        SD1_CHECK_INT(table->Load(), 1);
    }
    Sd1RestoreImport(&patch);

    SD1_CHECK_INT(g_profileCallCount, KEY_TABLE_ENTRY_CAPACITY);
    SD1_CHECK_INT(g_control0ProfileSize, 256);
    SD1_CHECK_INT(g_profileSizeMismatch, 0);
    SD1_CHECK_INT(table->m_entries[0].m_type, 1);
    SD1_CHECK_INT(table->m_entries[0].m_defaultKey, 2);
    SD1_CHECK_INT(table->m_entries[0].m_defaultAltKey, 3);
    SD1_CHECK_INT(table->m_entries[0].m_primaryKey, 4);
    SD1_CHECK_INT(table->m_entries[0].m_secondaryKey, 5);
    SD1_CHECK_INT(table->Find(1, 4), 0);
    delete table;
    DeleteFileA(iniPath);
}

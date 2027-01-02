#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "fake_api.h"
#include "ADDRESS_MAKER.h"
#include "idf_test_writer.h"

Entity *CreateEntity(char *name);

SD1_TEST(address_maker_idf_bounds_and_cache)
{
    const char *path = "sd1_source\\BUILD\\behavior_group2\\group2_address_maker.idf";
    Sd1IdfRecord records[2];
    memset(records, 0, sizeof(records));
    records[0].fieldCount = 1;
    records[0].names[0] = "name";
    records[0].values[0] = "first";
    records[1].fieldCount = 1;
    records[1].names[0] = "name";
    records[1].values[0] = "second";
    SD1_CHECK_INT(Sd1WriteIdfFile(path, records, 2), 1);

    IDF idf;
    SD1_CHECK_INT(idf.Open(path), 1);
    SD1_CHECK_INT(idf.m_recordCount, 2);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(1), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 1);
    SD1_CHECK_INT(idf.LoadRecord(0), 1);
    SD1_CHECK_INT(idf.m_currentRecord, 0);
    SD1_CHECK_INT(idf.LoadRecord(-1), 0);
    SD1_CHECK(idf.FindField(-1, "name") == 0);
    SD1_CHECK_STR(idf.FindField(1, "name"), "second");
    idf.Close();

    SD1_CHECK_INT(idf.Open("Z:\\group2_missing_address_maker.idf"), 0);
    SD1_CHECK_INT((int)idf.m_hFile, 0);
    idf.Close();
    DeleteFileA(path);
}

SD1_TEST(address_maker_name_copy_is_bounded)
{
    ADDRESS_MAKER *maker = (ADDRESS_MAKER *)CreateEntity(0);
    FakeVapi api;
    maker->m_api = &api;
    maker->m_specialApi = &api;
    maker->m_listState = ADDRESS_MAKER_LIST_ISLAND;
    maker->m_addressType = 0;
    maker->m_xwindowsHandle = 1;
    maker->m_listHandle = 1;
    maker->m_data.value = 0x12345678;
    maker->m_data.spare = 0x9ABCDEF0;

    char message[256];
    memset(message, 0, sizeof(message));
    MESSAGE_HEAD *head = (MESSAGE_HEAD *)message;
    head->type = MSG_XWINDOWS_NOTIFY_ACTION;
    char *text = ((MESSAGE_STRING_PACKET *)message)->text;
    for (int index = 0; index < (int)(sizeof(maker->m_data.name)) + 20; ++index)
        text[index] = 'A';
    text[sizeof(maker->m_data.name) + 20] = 0;

    SD1_CHECK_INT(maker->ProcessMessage((LPBYTE)message), 0);
    SD1_CHECK_INT(strlen(maker->m_data.name), sizeof(maker->m_data.name) - 1);
    SD1_CHECK_INT(maker->m_data.name[sizeof(maker->m_data.name) - 1], 0);
    SD1_CHECK_INT(maker->m_data.value, 0x12345678);
    SD1_CHECK_INT(maker->m_data.spare, 0x9ABCDEF0);
    delete maker;
}

SD1_TEST(address_maker_destructor_safe_after_failed_init)
{
    ADDRESS_MAKER *noApi = (ADDRESS_MAKER *)CreateEntity(0);
    SD1_CHECK_INT(noApi->Init(0), 0);
    delete noApi;

    class NoCoreApi : public FakeVapi
    {
    public:
        virtual void *GetCoreInterface(long) { return 0; }
    };
    NoCoreApi api;
    ADDRESS_MAKER *noCore = (ADDRESS_MAKER *)CreateEntity(0);
    SD1_CHECK_INT(noCore->Init(&api), 0);
    delete noCore;
}

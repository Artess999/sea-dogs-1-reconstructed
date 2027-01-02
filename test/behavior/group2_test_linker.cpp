#include "test_framework.h"
#include <windows.h>
#include "fake_api.h"
#include "Linker.h"

class LinkerNoServiceApi : public FakeVapi
{
public:
    virtual long GetLayerId() { return 0; }
    virtual void *GetService(long, long) { return 0; }
};

SD1_TEST(linker_init_rejects_null_api_and_missing_service)
{
    LINKER linker;
    SD1_CHECK_INT(linker.Init(0), 0);
    LinkerNoServiceApi api;
    SD1_CHECK_INT(linker.Init(&api), 0);
}

SD1_TEST(linker_process_message_guards_null_data)
{
    LINKER linker;
    LINKER *linkerPtr = new LINKER;
    SD1_CHECK_INT(linkerPtr->ProcessMessage(0), 0);
    delete linkerPtr;
}

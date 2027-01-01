#include "test_framework.h"
#include <windows.h>
#include <stdlib.h>
#include "fake_api.h"
#include "SEA/SEA.h"

class RealizeTestVapi : public FakeVapi
{
public:
    long GetCameraSlotByIndex(long)
    {
        return 42;
    }

    void *GetCamera(dword)
    {
        return 0;
    }
};

static int sd1SeaRealizeExceptionFilter(unsigned long exceptionCode)
{
    return exceptionCode == EXCEPTION_BREAKPOINT || exceptionCode == EXCEPTION_ACCESS_VIOLATION
                   ? EXCEPTION_EXECUTE_HANDLER
                   : EXCEPTION_CONTINUE_SEARCH;
}

SD1_TEST(sea_realize_returns_zero_when_camera_is_missing)
{
    RealizeTestVapi *api = new RealizeTestVapi;
    SEA *sea = (SEA *)calloc(1, sizeof(SEA));
    sea->m_api = api;
    long result = -1;
    int caught = 0;
    __try
    {
        result = sea->SEA::Realize(0, 0);
    }
    __except (sd1SeaRealizeExceptionFilter(GetExceptionCode()))
    {
        caught = 1;
    }
    SD1_CHECK_INT(caught, 0);
    SD1_CHECK_INT(result, 0);
    free(sea);
    delete api;
}

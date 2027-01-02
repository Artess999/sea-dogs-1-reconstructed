#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "STATUS.h"
#include "path.h"

char g_rectFormat[] = "%d,%d,%d,%d";
char g_pointFormat[] = "%d,%d";
char g_iniKeyDelim[] = "#";
char g_atKeyDelim[] = "@";
char g_defaultStrings[STATUS_DEFAULT_STRING_CAPACITY];

SD1_TEST(status_get_pair_scaled_uses_separate_axes)
{
    const char *iniPath = "sd1_source\\BUILD\\behavior\\status_path_test.ini";
    DeleteFileA(iniPath);
    WritePrivateProfileStringA("test", "point", "10,20", iniPath);
    LOCALIZED_PATH *path = new LOCALIZED_PATH(iniPath, 0, 0);
    int out[2] = {0, 0};
    path->GetPairScaled("test", "point", out, 2.0f, 3.0f);
    SD1_CHECK_INT(out[0], 20);
    SD1_CHECK_INT(out[1], 60);
    out[0] = 0;
    out[1] = 0;
    path->GetPairScaled("test", "point", out, 0.5f, 4.0f);
    SD1_CHECK_INT(out[0], 5);
    SD1_CHECK_INT(out[1], 80);
    delete path;
    DeleteFileA(iniPath);
}

#include "test_framework.h"
#include <windows.h>
#include <string.h>
#include "INTRODUCTION.h"
#include "path.h"

char g_iniKeyDelim[] = "#";
char g_atKeyDelim[] = "@";
char g_defaultStrings[INTRODUCTION_DEFAULT_STRING_CAPACITY];

SD1_TEST(intro_resolve_at_ignores_null_source)
{
    LOCALIZED_PATH *path = new LOCALIZED_PATH(0, 0, 0);
    path->ResolveAt("missing", 0);
    char text[] = "plain text";
    path->ResolveAt("missing", text);
    SD1_CHECK_STR(text, "plain text");
    delete path;
}

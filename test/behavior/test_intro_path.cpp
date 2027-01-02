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

static void SetLongIntroPathValue(char *buffer, int length, char value)
{
    for (int i = 0; i < length; ++i)
        buffer[i] = value;
    buffer[length] = 0;
}

SD1_TEST(intro_old_path_long_strings_are_bounded)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\intro_path_long_dir";
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\INI", 0);
    CreateDirectoryA("RESOURCE\\TEXTS", 0);
    CreateDirectoryA("RESOURCE\\TEXTS\\eng", 0);
    CreateDirectoryA("RESOURCE\\TEXTS\\eng\\INI", 0);

    const char *fontsPath = "RESOURCE\\INI\\fonts.ini";
    const char *interfacePath = "RESOURCE\\TEXTS\\eng\\INI\\interface.ini";
    DeleteFileA(fontsPath);
    DeleteFileA(interfacePath);
    char longValue[1800];
    SetLongIntroPathValue(longValue, 1700, 'X');
    WritePrivateProfileStringA("eng", "FaceName", longValue, fontsPath);
    SetLongIntroPathValue(longValue, 1700, 'B');
    WritePrivateProfileStringA("main", "big", longValue, fontsPath);
    WritePrivateProfileStringA("sec", "key", longValue, fontsPath);
    SetLongIntroPathValue(longValue, 1700, 'C');
    WritePrivateProfileStringA("main", "big", longValue, interfacePath);

    LOCALIZED_PATH *path = new LOCALIZED_PATH("fonts.ini", "RESOURCE\\INI\\", "eng");
    char *resolved = path->GetString("eng", "FaceName");
    SD1_CHECK(resolved != 0);
    SD1_CHECK(strlen(resolved) <= LOCALIZED_PATH_KEY_CAPACITY - 1);
    SD1_CHECK(resolved[0] == 'X');

    char *bigValue = path->GetString("main", "big");
    SD1_CHECK(strlen(bigValue) <= LOCALIZED_PATH_KEY_CAPACITY - 1);
    SD1_CHECK(bigValue[0] == 'B');

    char text[LOCALIZED_PATH_KEY_CAPACITY];
    strcpy(text, "pre @key@ post");
    path->ResolveAt("sec", text);
    SD1_CHECK(strlen(text) <= LOCALIZED_PATH_KEY_CAPACITY - 1);
    SD1_CHECK(strncmp(text, "pre BBBB", 8) == 0);

    char source[LOCALIZED_PATH_KEY_CAPACITY];
    strcpy(source, "x#big#y");
    path->ResolveIni(source);
    SD1_CHECK(strlen(source) <= LOCALIZED_PATH_KEY_CAPACITY - 1);
    SD1_CHECK(source[0] == 'x' && source[1] == 'C');

    char expansionValue[800];
    expansionValue[0] = 'Y';
    for (int index = 1; index < 700; ++index)
        expansionValue[index] = '$';
    expansionValue[700] = 0;
    WritePrivateProfileStringA("main", "expand", expansionValue, fontsPath);
    char *expanded = path->GetString("main", "expand");
    SD1_CHECK(strlen(expanded) <= LOCALIZED_PATH_KEY_CAPACITY - 1);
    SD1_CHECK(strlen(expanded) == LOCALIZED_PATH_KEY_CAPACITY - 1);

    char longDir[500];
    char longFile[500];
    char longLang[400];
    SetLongIntroPathValue(longDir, 480, 'D');
    SetLongIntroPathValue(longFile, 480, 'F');
    SetLongIntroPathValue(longLang, 380, 'L');
    LOCALIZED_PATH *longPath = new LOCALIZED_PATH(longFile, longDir, longLang);
    SD1_CHECK_INT(longPath->m_dir[LOCALIZED_PATH_DIR_CAPACITY - 1], 0);
    SD1_CHECK_INT(longPath->m_language[LOCALIZED_PATH_LANGUAGE_CAPACITY - 1], 0);
    SD1_CHECK_INT(longPath->m_ini[LOCALIZED_PATH_INI_CAPACITY - 1], 0);
    delete longPath;
    delete path;
    DeleteFileA(fontsPath);
    DeleteFileA(interfacePath);
    SetCurrentDirectoryA(originalDirectory);
}

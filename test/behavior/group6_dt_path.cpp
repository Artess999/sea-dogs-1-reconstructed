#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "DIALOG_TERMINAL.h"
#include "path.h"

static void setLongString(char *buffer, int length, char value)
{
    for (int i = 0; i < length; ++i)
        buffer[i] = value;
    buffer[length] = 0;
}

SD1_TEST(dt_path_resolve_at_uses_interface_ini_and_is_bounded)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group6_dt_path_dir";
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\INI", 0);
    CreateDirectoryA("RESOURCE\\TEXTS", 0);
    CreateDirectoryA("RESOURCE\\TEXTS\\eng", 0);
    CreateDirectoryA("RESOURCE\\TEXTS\\eng\\INI", 0);
    const char *iniPath = "RESOURCE\\INI\\fonts.ini";
    DeleteFileA(iniPath);
    const char *interfacePath = "RESOURCE\\TEXTS\\eng\\INI\\interface.ini";
    DeleteFileA(interfacePath);
    WritePrivateProfileStringA("main", "expin", "Z", interfacePath);
    char longValue[1800];
    setLongString(longValue, 1700, 'A');
    WritePrivateProfileStringA("sec", "key", longValue, iniPath);
    WritePrivateProfileStringA("sec", "short", "OK", iniPath);

    LOCALIZED_PATH *path = new LOCALIZED_PATH("fonts.ini", "RESOURCE\\INI\\", "eng");
    char text[LOCALIZED_PATH_KEY_CAPACITY];
    strcpy(text, "pre @key@ post");
    path->ResolveAt("sec", text);
    SD1_CHECK(strlen(text) <= LOCALIZED_PATH_KEY_CAPACITY - 1);
    SD1_CHECK(strncmp(text, "pre AAAA", 8) == 0);
    strcpy(text, "pre @short@ post");
    path->ResolveAt("sec", text);
    SD1_CHECK_STR(text, "pre OK post");
    strcpy(text, "left#expin#right");
    path->ResolveIni(text);
    SD1_CHECK_STR(text, "leftZright");

    char *resolved = path->GetString("sec", "key");
    SD1_CHECK(strlen(resolved) <= LOCALIZED_PATH_KEY_CAPACITY - 1);
    SD1_CHECK(resolved[0] == 'A' && resolved[1] == 'A');

    delete path;
    DeleteFileA(iniPath);
    DeleteFileA(interfacePath);
    SetCurrentDirectoryA(originalDirectory);
}

SD1_TEST(dt_path_long_constructor_and_resolve_ini_are_bounded)
{
    char longDir[500];
    char longFile[500];
    char longLang[400];
    setLongString(longDir, 480, 'D');
    setLongString(longFile, 480, 'F');
    setLongString(longLang, 380, 'L');
    LOCALIZED_PATH *path = new LOCALIZED_PATH(longFile, longDir, longLang);
    SD1_CHECK_INT(path->m_dir[LOCALIZED_PATH_DIR_CAPACITY - 1], 0);
    SD1_CHECK_INT(path->m_language[LOCALIZED_PATH_LANGUAGE_CAPACITY - 1], 0);
    SD1_CHECK_INT(path->m_ini[LOCALIZED_PATH_INI_CAPACITY - 1], 0);
    SD1_CHECK_INT((int)strlen(path->m_dir), LOCALIZED_PATH_DIR_CAPACITY - 1);
    SD1_CHECK_INT((int)strlen(path->m_language), LOCALIZED_PATH_LANGUAGE_CAPACITY - 1);

    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group6_dt_path_dir2";
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\TEXTS", 0);
    CreateDirectoryA("RESOURCE\\TEXTS\\eng", 0);
    CreateDirectoryA("RESOURCE\\TEXTS\\eng\\INI", 0);
    const char *iniPath = "RESOURCE\\TEXTS\\eng\\INI\\interface.ini";
    DeleteFileA(iniPath);
    char longValue[1800];
    setLongString(longValue, 1700, 'B');
    WritePrivateProfileStringA("main", "big", longValue, iniPath);
    LOCALIZED_PATH *shortPath = new LOCALIZED_PATH(0, 0, "eng");
    char source[LOCALIZED_PATH_KEY_CAPACITY];
    strcpy(source, "x#big#y");
    shortPath->ResolveIni(source);
    SD1_CHECK(strlen(source) <= LOCALIZED_PATH_KEY_CAPACITY - 1);
    SD1_CHECK(source[0] == 'x' && source[1] == 'B');
    delete shortPath;
    DeleteFileA(iniPath);
    SetCurrentDirectoryA(originalDirectory);
    delete path;
}

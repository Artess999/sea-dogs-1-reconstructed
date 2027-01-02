#include "test_framework.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "INTRODUCTION_NEW.h"
#include "path.h"

char g_iniKeyDelim[] = "#";
char g_atKeyDelim[] = "@";
char g_defaultStrings[INTRODUCTION_NEW_DEFAULT_STRING_CAPACITY];

static void setLongValue(char *buffer, int length, char value)
{
    for (int i = 0; i < length; ++i)
        buffer[i] = value;
    buffer[length] = 0;
}

SD1_TEST(intro_path_long_strings_are_bounded)
{
    char originalDirectory[MAX_PATH];
    GetCurrentDirectoryA(sizeof(originalDirectory), originalDirectory);
    const char *testDirectory = "sd1_source\\BUILD\\behavior\\group6_intro_path_dir";
    CreateDirectoryA("sd1_source\\BUILD\\behavior", 0);
    CreateDirectoryA(testDirectory, 0);
    SD1_CHECK(SetCurrentDirectoryA(testDirectory));
    CreateDirectoryA("RESOURCE", 0);
    CreateDirectoryA("RESOURCE\\INI", 0);
    const char *iniPath = "RESOURCE\\INI\\fonts.ini";
    DeleteFileA(iniPath);
    char longValue[1800];
    setLongValue(longValue, 1700, 'X');
    longValue[1700] = 0;
    WritePrivateProfileStringA("eng", "FaceName", longValue, iniPath);

    LOCALIZED_PATH *path = new LOCALIZED_PATH("fonts.ini", "RESOURCE\\INI\\", "");
    char *resolved = path->GetString("eng", "FaceName");
    SD1_CHECK(resolved != 0);
    SD1_CHECK(strlen(resolved) <= LOCALIZED_PATH_KEY_CAPACITY - 1);
    SD1_CHECK(resolved[0] == 'X');

    CreateDirectoryA("RESOURCE\\TEXTS", 0);
    CreateDirectoryA("RESOURCE\\TEXTS\\eng", 0);
    CreateDirectoryA("RESOURCE\\TEXTS\\eng\\INI", 0);
    const char *interfacePath = "RESOURCE\\TEXTS\\eng\\INI\\interface.ini";
    DeleteFileA(interfacePath);
    WritePrivateProfileStringA("main", "expin", "Z", interfacePath);
    char expansionValue[800];
    expansionValue[0] = 'Y';
    for (int index = 1; index < 700; ++index)
        expansionValue[index] = '$';
    expansionValue[700] = 0;
    WritePrivateProfileStringA("main", "expand", expansionValue, iniPath);
    LOCALIZED_PATH *languagePath = new LOCALIZED_PATH("fonts.ini", "RESOURCE\\INI\\", "eng");
    char *expanded = languagePath->GetString("main", "expand");
    SD1_CHECK(strlen(expanded) <= LOCALIZED_PATH_KEY_CAPACITY - 1);
    SD1_CHECK(strlen(expanded) == LOCALIZED_PATH_KEY_CAPACITY - 1);
    char *resolvedLanguage = languagePath->GetString("eng", "FaceName");
    SD1_CHECK(resolvedLanguage != 0);
    SD1_CHECK(strlen(resolvedLanguage) <= LOCALIZED_PATH_KEY_CAPACITY - 1);
    SD1_CHECK(resolvedLanguage[0] == 'X');
    char tokenText[LOCALIZED_PATH_KEY_CAPACITY];
    strcpy(tokenText, "left#expin#right");
    languagePath->ResolveIni(tokenText);
    SD1_CHECK_STR(tokenText, "leftZright");
    delete languagePath;
    DeleteFileA(interfacePath);

    char longDir[500];
    char longFile[500];
    char longLang[400];
    setLongValue(longDir, 480, 'D');
    setLongValue(longFile, 480, 'F');
    setLongValue(longLang, 380, 'L');
    LOCALIZED_PATH *longPath = new LOCALIZED_PATH(longFile, longDir, longLang);
    SD1_CHECK_INT(longPath->m_dir[LOCALIZED_PATH_DIR_CAPACITY - 1], 0);
    SD1_CHECK_INT(longPath->m_language[LOCALIZED_PATH_LANGUAGE_CAPACITY - 1], 0);
    SD1_CHECK_INT(longPath->m_ini[LOCALIZED_PATH_INI_CAPACITY - 1], 0);

    char text[LOCALIZED_PATH_KEY_CAPACITY];
    strcpy(text, "head @FaceName@ tail");
    longPath->ResolveAt("eng", text);
    SD1_CHECK(strlen(text) <= LOCALIZED_PATH_KEY_CAPACITY - 1);

    delete longPath;
    delete path;
    DeleteFileA(iniPath);
    SetCurrentDirectoryA(originalDirectory);
}

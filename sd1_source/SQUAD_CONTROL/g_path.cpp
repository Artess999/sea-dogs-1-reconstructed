#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *pathSuffix, const char *pathPrefix, const char *language)
{
    GetCurrentDirectoryA(sizeof(m_dir) - 1, m_dir);
    strcat(m_dir, "\\");
    if (pathPrefix)
        strcat(m_dir, pathPrefix);
    if (pathSuffix)
        strcat(m_dir, pathSuffix);
    m_language[0] = 0;
    if (language)
        strcpy(m_language, language);
    m_ini[0] = 0;
    if (language)
        sprintf(m_ini, "RESOURCE\\TEXTS\\%s\\INI\\interface.ini", language);
}

dword LOCALIZED_PATH::GetIniString(const char *app, const char *key, char *out)
{
    *out = 0;
    return GetPrivateProfileStringA(app, key, g_iniDefaultString, out, sizeof(m_key), m_ini);
}

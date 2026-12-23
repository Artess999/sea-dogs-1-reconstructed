#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

SQC_PATH::~SQC_PATH()
{
}

SQC_PATH::SQC_PATH(const char *pathSuffix, const char *pathPrefix, const char *language)
{
    GetCurrentDirectoryA(0xFF, m_path);
    strcat(m_path, "\\");
    if (pathPrefix)
        strcat(m_path, pathPrefix);
    if (pathSuffix)
        strcat(m_path, pathSuffix);
    m_language[0] = 0;
    if (language)
        strcpy(m_language, language);
    m_iniPath[0] = 0;
    if (language)
        sprintf(m_iniPath, g_strInterfaceIniPathFormat, language);
}

dword SQC_PATH::ReadIni(const char *app, const char *key, char *out)
{
    *out = 0;
    return GetPrivateProfileStringA(app, key, g_iniDefaultString, out, 0x400, m_iniPath);
}

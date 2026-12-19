#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "SQUAD_CONTROL.h"

SQC_PATH::SQC_PATH(const char * a2, const char * a3, const char * a4)
{
    GetCurrentDirectoryA(0xFF, m_path);
    strcat(m_path, "\\");
    if (a3)
        strcat(m_path, a3);
    if (a2)
        strcat(m_path, a2);
    m_language[0] = 0;
    if (a4)
        strcpy(m_language, a4);
    m_iniPath[0] = 0;
    if (a4)
        sprintf(m_iniPath, Format, a4);
}

dword SQC_PATH::ReadIni(const char * app, const char * key, char * out)
{
    *out = 0;
    return GetPrivateProfileStringA(app, key, g_defaultString, out, 0x400,
                                    m_iniPath);
}


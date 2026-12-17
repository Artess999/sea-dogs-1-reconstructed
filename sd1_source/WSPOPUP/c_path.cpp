#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "WSPOPUP.h"

static char g_interfacePathFormat[] =
    "RESOURCE\\TEXTS\\%s\\INI\\interface.ini";

WSPOPUP_PATH::WSPOPUP_PATH(const char * file, const char * dir,
                           const char * lang)
{
    GetCurrentDirectoryA(0xFF, m_path);
    strcat(m_path, "\\");

    if (dir)
        strcat(m_path, dir);

    if (file)
        strcat(m_path, file);

    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);

    m_interface[0] = 0;
    if (lang)
        sprintf(m_interface, g_interfacePathFormat, lang);
}

WSPOPUP_PATH::~WSPOPUP_PATH()
{
}

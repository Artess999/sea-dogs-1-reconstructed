#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "WSPOPUP.h"

LOCALIZED_PATH::LOCALIZED_PATH(const char *file, const char *dir, const char *lang)
{
    GetCurrentDirectoryA(sizeof(m_dir) - 1, m_dir);
    strcat(m_dir, "\\");

    if (dir)
        strcat(m_dir, dir);

    if (file)
        strcat(m_dir, file);

    m_language[0] = 0;
    if (lang)
        strcpy(m_language, lang);

    m_ini[0] = 0;
    if (lang)
        sprintf(m_ini, "RESOURCE\\TEXTS\\%s\\INI\\interface.ini", lang);
}

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

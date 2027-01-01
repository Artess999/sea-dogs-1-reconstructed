#include <windows.h>
#include "MAP/MAP.h"
#include "path.h"

float g_half = 0.5f;
char g_fontLang[MAP_FONT_LANGUAGE_CAPACITY];

LOCALIZED_PATH::~LOCALIZED_PATH()
{
}

LOCALIZED_PATH::LOCALIZED_PATH(const char *, const char *, const char *)
{
}

char *LOCALIZED_PATH::GetKey(const char *, const char *)
{
    return m_key;
}

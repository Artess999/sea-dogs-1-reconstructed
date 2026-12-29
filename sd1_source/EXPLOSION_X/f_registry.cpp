#include <windows.h>
#include "EXPLOSION_X.h"

extern char g_particle0[];

static char *s_particleTextureNames[5] = {g_particle0, "particle1.cff", "particle2.cff", "particle3.cff",
                                          "particle4.cff"};

char g_particle0[] = "particle0.cff";

EXPLOSION_X_REGISTRY::EXPLOSION_X_REGISTRY()
{
    m_api = 0;
    for (int i = 0; i < 5; ++i)
        m_textures[i] = -1;
}

EXPLOSION_X_REGISTRY::~EXPLOSION_X_REGISTRY()
{
    if (m_api)
    {
        for (int i = 0; i < 5; ++i)
            m_api->ReleaseGeometryRecord((dword)m_textures[i]);
    }
}

char EXPLOSION_X_REGISTRY::EnsureTextures(VAPI *api)
{
    if (m_api)
        return 1;

    int count = 0;
    while (count < 5)
    {
        dword handle = api->LoadResourceByName(1, s_particleTextureNames[count]);
        m_textures[count] = (long)handle;
        if ((long)handle < 0)
        {
            --count;
            if (count >= 0)
            {
                long *texturePtr = &m_textures[count];
                int remaining = count + 1;
                do
                {
                    api->ReleaseGeometryRecord((dword)*texturePtr);
                    --texturePtr;
                } while (--remaining);
            }
            return 0;
        }
        ++count;
    }
    m_api = api;
    return 1;
}

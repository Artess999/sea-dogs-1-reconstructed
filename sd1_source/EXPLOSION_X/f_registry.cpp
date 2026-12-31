#include <windows.h>
#include "EXPLOSION_X.h"

#define EXPLOSION_X_PARTICLE_TEXTURE_COUNT 5

static char *s_particleTextureNames[5] = {"particle0.cff", "particle1.cff", "particle2.cff", "particle3.cff",
                                          "particle4.cff"};

EXPLOSION_X_REGISTRY::EXPLOSION_X_REGISTRY()
{
    m_api = 0;
    for (int i = 0; i < (int)(EXPLOSION_X_TEXTURE_COUNT); ++i)
        m_textures[i] = -1;
}

EXPLOSION_X_REGISTRY::~EXPLOSION_X_REGISTRY()
{
    if (m_api)
    {
        for (int i = 0; i < (int)(EXPLOSION_X_TEXTURE_COUNT); ++i)
            m_api->ReleaseGeometryRecord((dword)m_textures[i]);
    }
}

char EXPLOSION_X_REGISTRY::EnsureTextures(VAPI *api)
{
    if (m_api)
        return 1;

    int count = 0;
    while (count < (int)(EXPLOSION_X_PARTICLE_TEXTURE_COUNT))
    {
        dword handle = api->LoadResourceByName(VAPI_RESOURCE_TYPE_GEOMETRY, s_particleTextureNames[count]);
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

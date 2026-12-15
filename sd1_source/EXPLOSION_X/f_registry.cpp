#include <windows.h>
#include "EXPLOSION_X.h"

static char * s_particle_names[5] = {
    (char *)"particle0.cff",
    (char *)"particle1.cff",
    (char *)"particle2.cff",
    (char *)"particle3.cff",
    (char *)"particle4.cff"
};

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
            m_api->v08((dword)m_textures[i]);
    }
}

char EXPLOSION_X_REGISTRY::EnsureTextures(VAPI * api)
{
    if (m_api)
        return 1;

    char ** name = s_particle_names;
    int count = 0;
    while (name < s_particle_names + 5)
    {
        dword handle = api->v06(1, *name);
        m_textures[count] = (long)handle;
        if ((long)handle < 0)
        {
            --count;
            if (count >= 0)
            {
                long * p = &m_textures[count];
                int n = count + 1;
                do
                {
                    api->v08((dword)*p);
                    --p;
                } while (--n);
            }
            return 0;
        }
        ++name;
        ++count;
    }
    m_api = api;
    return 1;
}

#include <windows.h>
#include "EXPLOSION_X.h"

extern char g_particle0[];
extern char g_particle1[];
extern char g_particle2[];
extern char g_particle3[];
extern char g_particle4[];

static char * s_particle_names[5] = {
    g_particle0,
    g_particle1,
    g_particle2,
    g_particle3,
    g_particle4
};

char g_particle0[] = "particle0.cff";
char g_particle1[] = "particle1.cff";
char g_particle2[] = "particle2.cff";
char g_particle3[] = "particle3.cff";
char g_particle4[] = "particle4.cff";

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

    int count = 0;
    char ** name = s_particle_names;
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

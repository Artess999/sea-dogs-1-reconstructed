#include "g01_types.h"

// 0x4030d0 (G06 wrapper bound as the virtual PlayMovie slot of the
// interface object embedded at SERVER+0x477b0).  Kept in its own translation
// unit so VC6 emits the small wrapper instead of inlining SERVER::PlayMovie.
dword SERVER_API_4::PlayMovie(const char * fileName)
{
    return g_server.PlayMovie(fileName);
}

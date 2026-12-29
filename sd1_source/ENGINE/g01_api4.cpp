#include "g01_types.h"

dword SERVER_API_4::PlayMovie(const char *fileName)
{
    return g_server.PlayMovie(fileName);
}

#include "g01_types.h"

dword SERVER_MOVIE_API::PlayMovie(const char *fileName)
{
    return g_server.PlayMovie(fileName);
}

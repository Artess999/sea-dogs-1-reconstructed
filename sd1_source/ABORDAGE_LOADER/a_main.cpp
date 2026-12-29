#include <windows.h>
#include "face.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ABORDAGE_LOADER.h"
#include "message_cursor.h"

// Module strings in reference .data order.

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new ABORDAGE_LOADER;
}

ABORDAGE_LOADER::~ABORDAGE_LOADER()
{
    ReleaseNodes();

    if (m_world.path)
        delete m_world.path;
}

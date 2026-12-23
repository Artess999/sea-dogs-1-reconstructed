#include <windows.h>
#include "face.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ABORDAGE_LOADER.h"
#include "message_cursor.h"

// Module strings in reference .data order.
char g_toolbarWhiteTexture[28] = "toolbar\\white-zapolnenie.tf";
char g_navigatorKey[10] = "navigator";
char g_navigationEventLl[3] = "ll";
char g_cameraFollowKey[14] = "camera_follow";
char g_boardingExpFormat[25] = "#exp_point_for_abordage#";
char g_eventTypeString[2] = "s";
char g_messageTerminalKey[17] = "message_terminal";
char g_boardingStringArg[9] = "boarding";
char g_boardingString[9] = "boarding";
char g_boardingCommandSl[3] = "sl";
char g_navigationResetLl[3] = "ll";
char g_noneStringArg[5] = "none";
char g_noneString[5] = "none";
char g_statusTypeString[2] = "s";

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

#include <windows.h>
#include "face.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "ABORDAGE_LOADER.h"
#include "message_cursor.h"

__declspec(dllexport) Entity *CreateEntity(char *name)
{
    return new ABORDAGE_LOADER;
}

ABORDAGE_LOADER::ABORDAGE_LOADER()
{
    m_api = 0;
    m_gameInfo = 0;
    m_handle1 = -1;
    m_handle2 = -1;
    m_world.api = 0;
    m_world.extra = 0;
    m_world.nodeApi = 0;
    m_world.service = 0;
    m_world.m_soundService = 0;
    m_world.path = 0;
    m_world.entity1 = 0;
    m_world.entity2 = 0;
    m_world.entity1Id = (dword)-1;
    m_world.entity2Id = (dword)-1;
    m_world.shipData1 = 0;
    m_world.shipData2 = 0;
    m_world.travelDuration = 1.0f;
    m_world.distance = 0.0f;
    m_world.stopDistance = 0.0f;
    m_world.deltaX = 0.0f;
    m_world.deltaY = 0.0f;
    m_world.active = 0;
    m_world.fadeState = 0;
    m_world.fadeTimer = 0.0f;
    m_world.baseFov = 1.2f;
}

ABORDAGE_LOADER::~ABORDAGE_LOADER()
{
    ReleaseNodes();

    if (m_world.path)
        delete m_world.path;
    m_world.path = 0;
}

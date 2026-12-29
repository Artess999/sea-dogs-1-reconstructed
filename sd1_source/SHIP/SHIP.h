#ifndef _SHIP_H_
#define _SHIP_H_

#include "engine_config.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
#include "d_types.h"
#include "path.h"
#define CVECTOR_OUT_OF_LINE
#include "cvector.h"
#undef CVECTOR_OUT_OF_LINE
#include "idf_reader.h"
#include "player_types.h"
#include "log.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "message_cursor.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "engine_views.h"
#include "coordinator.h"
#include "ui_globals.h"
#include "ship_entity.h"

CVECTOR *__fastcall VecDivide(CVECTOR *out, const CVECTOR *in, float scale);

const char *__fastcall SHIP_FindDelimiter(const char *text, const char *delim);

union SHIP_DEF_VALUE
{
    float f;
    dword d;
};

struct SHIP_DEF_RECORD
{
    dword m_index;
    dword m_type;
    dword m_subtype;
    char m_name[0x100];
    SHIP_DEF_VALUE m_values[6];
    int m_parent;
};

struct SHIP_MESH_VERTEX
{
    float x;
    float y;
    float z;
    float m_normalX;
    float m_normalY;
    float m_normalZ;
    float u;
    float v;
    dword diffuse;
    dword specular;
};

struct SHIP_MESH_RESULT
{
    dword m_unk_00;
    dword m_unk_04;
    dword m_vertexCount;
    dword m_triangleCount;
};

struct SHIP_MESSAGE_EXT
{
    MESSAGE_HEAD head;
    SHIP_DEF_VALUE payload[16];
};

struct SHIP_ENTRY
{
    int m_entityId;
    int m_ownerIndex;
    int m_level;
    dword m_type;
    dword m_subtype;
    dword m_hitCount;
};

extern char g_defaultEnemyName[4];
extern char g_defaultEntityName[4];

__declspec(dllexport) Entity *CreateEntity(char *name);

#include "SHIP_data.h"

extern int g_waveOffsetRaw;
extern char g_defErrorBuffer[256];
extern char g_defaultEnemyName[4];
extern char g_defaultEntityName[4];
extern char g_controlsBuffer[4];
extern float g_avoidRangeTable[16];
extern char g_pathLogic[4];
extern char g_pathSub[4];
extern char g_avoidRangeNeedsInit;
extern char g_strIniDefaultValue[12];

#endif

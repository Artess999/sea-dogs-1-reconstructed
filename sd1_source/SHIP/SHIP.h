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
#define CVECTOR_OUT_OF_LINE
#include "cvector.h"
#undef CVECTOR_OUT_OF_LINE
#include "g04_track.h"
#include "path.h"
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
#include "game_codes.h"

#define SHIP_HULL_CORNER_COUNT 4

#define SHIP_GOODS_INDEX_COUNT 13
#define SHIP_FIRE_RANGE_TIER_COUNT 4

#define SHIP_DEF_NAME_CAPACITY 256
#define SHIP_DEF_ERROR_CAPACITY 256

#define SHIP_DEF_VALUE_COUNT 6
#define SHIP_DEF_PAYLOAD_COUNT 16

#define SHIP_DEFAULT_NAME_CAPACITY 4
#define SHIP_CONTROLS_BUFFER_CAPACITY 4
#define SHIP_PATH_PART_CAPACITY 4
#define SHIP_INI_DEFAULT_VALUE_CAPACITY 12
struct MESSAGE_DATE_PAYLOAD
{
    dword m_reserved;
    dword m_minute;
    dword m_hour;
    dword m_day;
    dword m_month;
    dword m_year;
};

CVECTOR *__fastcall VecDivide(CVECTOR *out, const CVECTOR *in, float scale);

const char *__fastcall SHIP_FindDelimiter(const char *text, const char *delim);

union SHIP_DEF_VALUE
{
    float floatValue;
    dword dwordValue;
};

enum SHIP_DEF_RECORD_TYPE
{
    SHIP_DEF_TYPE_MODEL = 200,
    SHIP_DEF_TYPE_MODEL_REY = 201,
    SHIP_DEF_TYPE_SAIL = 202,
    SHIP_DEF_TYPE_CANNON = 203,
    SHIP_DEF_TYPE_FLAG = 204,
    SHIP_DEF_TYPE_WAVE_OFFSET = 205,
    SHIP_DEF_TYPE_MODEL_PATCH = 206,
    SHIP_DEF_TYPE_WATERTRAIL = 210
};

enum SHIP_DEF_SUBTYPE
{
    SHIP_SAIL_SUBTYPE_LOWER_SAIL = 1,
    SHIP_SAIL_SUBTYPE_LOWER_SAIL_ALT = 4,
    SHIP_SAIL_SUBTYPE_JIB = 5,
    SHIP_SAIL_SUBTYPE_EMBLEM = 6,
    SHIP_SAIL_SUBTYPE_STAYSAIL = 7,
    SHIP_FLAG_SUBTYPE_HULL = 1,
    SHIP_FLAG_SUBTYPE_MAST = 2,
    SHIP_MODEL_SUBTYPE_RIGGING = 220,
    SHIP_MODEL_SUBTYPE_MAST_1 = 221,
    SHIP_MODEL_SUBTYPE_MAST_0 = 222,
    SHIP_MODEL_SUBTYPE_CANNONS = 224,
    SHIP_MODEL_SUBTYPE_MAST_2 = 225
};

enum SHIP_SAIL_LEVEL
{
    SHIP_SAIL_LEVEL_FURLED = 0,
    SHIP_SAIL_LEVEL_HALF = 1,
    SHIP_SAIL_LEVEL_FULL = 2,
    SHIP_SAIL_LEVEL_COUNT = 3
};

enum SHIP_DAMAGE_TYPE
{
    SHIP_DAMAGE_HULL = 0,
    SHIP_DAMAGE_CREW = 2
};

struct SHIP_DEF_RECORD
{
    dword m_index;
    dword m_type;
    dword m_subtype;
    char m_name[SHIP_DEF_NAME_CAPACITY];
    SHIP_DEF_VALUE m_values[SHIP_DEF_VALUE_COUNT];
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

struct SHIP_MESSAGE_EXT
{
    MESSAGE_HEAD head;
    SHIP_DEF_VALUE payload[SHIP_DEF_PAYLOAD_COUNT];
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

extern char g_defaultEnemyName[SHIP_DEFAULT_NAME_CAPACITY];
extern char g_defaultEntityName[SHIP_DEFAULT_NAME_CAPACITY];

__declspec(dllexport) Entity *CreateEntity(char *name);

#include "SHIP_data.h"

extern int g_waveOffsetRaw;
extern char g_defErrorBuffer[SHIP_DEF_ERROR_CAPACITY];
extern char g_defaultEnemyName[SHIP_DEFAULT_NAME_CAPACITY];
extern char g_defaultEntityName[SHIP_DEFAULT_NAME_CAPACITY];
extern char g_controlsBuffer[SHIP_CONTROLS_BUFFER_CAPACITY];
extern float g_avoidRangeTable[SHIP_FIRE_RANGE_TIER_COUNT][SHIP_FIRE_RANGE_TIER_COUNT];
extern char g_pathLogic[SHIP_PATH_PART_CAPACITY];
extern char g_pathSub[SHIP_PATH_PART_CAPACITY];
extern char g_avoidRangeNeedsInit;
extern char g_strIniDefaultValue[SHIP_INI_DEFAULT_VALUE_CAPACITY];

#endif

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

// ---------------------------------------------------------------------------
// Small geometry helper shared by the module.
// ---------------------------------------------------------------------------

CVECTOR *__fastcall VecDivide(CVECTOR *out, const CVECTOR *in, float scale);

// ---------------------------------------------------------------------------
// Engine interfaces used by SHIP.  VAPI/SERVICE carry the base layout; the
// shared SERVICE/SOUND_API/COORDINATOR/SEA views name the slots the
// module actually calls.
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Shared path helper and IDF reader.
// ---------------------------------------------------------------------------

const char *__fastcall SHIP_FindDelimiter(const char *text, const char *delim);

// ---------------------------------------------------------------------------
// Game player/ship object reached through the SHIP +0x50 field and the main
// player returned by dispatch event 0xBC5.  Layout matches the shared PLAYER.
// ---------------------------------------------------------------------------
union SHIP_DEF_VALUE
{
    float f;
    dword d;
};

struct SHIP_DEF_RECORD
{
    dword m_index;               // +0x000
    dword m_type;                // +0x004
    dword m_subtype;             // +0x008
    char m_name[0x100];          // +0x00C .. +0x10B
    SHIP_DEF_VALUE m_values[6];  // +0x10C .. +0x123
    int m_parent;                // +0x124
};

struct SHIP_MESH_VERTEX
{
    float x;          // +0x00
    float y;          // +0x04
    float z;          // +0x08
    float m_normalX;  // +0x0C
    float m_normalY;  // +0x10
    float m_normalZ;  // +0x14
    float u;          // +0x18
    float v;          // +0x1C
    dword diffuse;    // +0x20
    dword specular;   // +0x24
};

struct SHIP_MESH_RESULT
{
    dword m_unk_00;         // +0x00
    dword m_unk_04;         // +0x04
    dword m_vertexCount;    // +0x08
    dword m_triangleCount;  // +0x0C
};

struct SHIP_MESSAGE_EXT
{
    MESSAGE_HEAD head;           // +0x00 .. +0x0F
    SHIP_DEF_VALUE payload[16];  // +0x10 .. +0x4F
};

struct SHIP_ENTRY
{
    int m_entityId;    // +0x00
    int m_ownerIndex;  // +0x04
    int m_level;       // +0x08 hierarchy level in the def tree
    dword m_type;      // +0x0C
    dword m_subtype;   // +0x10
    dword m_hitCount;  // +0x14 accumulated hits before mast fall
};

// ---------------------------------------------------------------------------
// Entity hierarchy: GAME_ENTITY (11 slots), SHIP_MID (12 slots), SHIP (16 slots).
// ---------------------------------------------------------------------------
extern char g_defaultEnemyName[4];
extern char g_defaultEntityName[4];

__declspec(dllexport) Entity *CreateEntity(char *name);

// ---------------------------------------------------------------------------
// Data globals (defined in 0_data.cpp).
// ---------------------------------------------------------------------------
#include "SHIP_data.h"

extern int g_waveOffsetRaw;
extern char g_defErrorBuffer[256];
extern char g_defaultEnemyName[4];
extern char g_defaultEntityName[4];
extern char g_controlsBuffer[4];
extern float g_avoidRangeTable[16];
extern char g_pathLogic[4];
extern char g_pathSub[4];
extern char g_alphablenderFormat[4];
extern char g_avoidRangeNeedsInit;
extern char g_strIniDefaultValue[12];

#endif

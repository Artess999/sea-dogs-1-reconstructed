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
struct SHIP_MATRIX
{
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
};

union SHIP_DEF_VALUE
{
    float f;
    dword d;
};

struct SHIP_DEF_RECORD
{
    dword unk_00;                // +0x000
    dword m_type;                // +0x004
    dword m_subtype;             // +0x008
    char m_name[0x100];          // +0x00C .. +0x10B
    SHIP_DEF_VALUE m_values[6];  // +0x10C .. +0x123
    int m_parent;                // +0x124
};

struct SHIP_ENTITY
{
    byte unk_000[0x04];
    dword m_entityId;  // +0x04 entity handle used for messages and parent links
    byte unk_008[0x04];
    dword m_flags;         // +0x0C
    dword m_meshHandle;    // +0x10 mesh/model handle for render service queries
    byte unk_014[0x0C];    // +0x14 .. +0x1F
    dword m_ownerEntityId;  // +0x20 parent/owner entity id
    byte unk_024[0x04];     // +0x24 .. +0x27
    dword m_damageIndex;   // +0x28 base index of the damage entity definition
    byte unk_02C[0x08];    // +0x2C .. +0x33
    dword m_ownerShipId;   // +0x34 owning ship id
    byte unk_038[0x18];    // +0x38 .. +0x4F
    dword m_player;        // +0x50 owning PLAYER pointer
    byte unk_054[0x30];    // +0x54 .. +0x83
    SHIP_MATRIX m_matrix;  // +0x84 .. +0xC3
    byte unk_0C4[0x40];    // +0xC4 .. +0x103
    float m_axisX;         // +0x104
    float m_axisY;         // +0x108
    float m_axisZ;         // +0x10C
    CVECTOR m_min;         // +0x110
    CVECTOR m_max;         // +0x11C
    dword unk_128;         // +0x128
    dword unk_12C;         // +0x12C
    dword unk_130;         // +0x130
    float m_radius;        // +0x134 collision/bounds radius
    byte unk_138[0x08];    // +0x138 .. +0x13F
    float m_destX;         // +0x140
    float m_destY;         // +0x144
    float m_destZ;         // +0x148
    float m_destAxisX;     // +0x14C
    float m_destAxisY;     // +0x150
    float m_destAxisZ;     // +0x154
};

struct SHIP_MESH_VERTEX
{
    float x;           // +0x00
    float y;           // +0x04
    float z;           // +0x08
    byte unk_0C[0x1C];  // +0x0C .. +0x27
};

struct SHIP_MESH_RESULT
{
    byte unk_00[0x08];
    dword m_vertexCount;  // +0x08
    dword m_triangleCount;  // +0x0C
};

struct SHIP_PLAYER_HOLDER
{
    byte unk_000[0x50];
    PLAYER *m_player;  // +0x50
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

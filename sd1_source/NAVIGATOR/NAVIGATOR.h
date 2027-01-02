#ifndef _NAVIGATOR_H_
#define _NAVIGATOR_H_

#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "face.h"
#include "engine_views.h"
#include "coordinator.h"
#include "game_data.h"
#include "cvector.h"
#include "idf_reader.h"
#include "entity.h"
#include "game_entity.h"
#include "player_types.h"
#include "message.h"
#include "game_codes.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "api2d.h"
#include "log.h"

#define NAVIGATOR_MUSIC_NAME_COUNT 32
#define NAVIGATOR_AMMO_NAME_CAPACITY 32
#define NAVIGATOR_PATTERN_NATION_COUNT 2
#define NAVIGATOR_SKY_GROUP_COUNT 2
#define NAVIGATOR_CLASS_TEXTURE_COUNT 33
#define NAVIGATOR_SHIP_CAPACITY 64
#define NAVIGATOR_TOWN_NATION_DATA_COUNT 211
#define NAVIGATOR_CHARGE_NAME_CAPACITY 256
enum NAV_TARGET_MODE
{
    NAV_TARGET_MODE_SCAN = -1,
    NAV_TARGET_MODE_NONE = 0,
    NAV_TARGET_MODE_NEARBY = 1,
    NAV_TARGET_MODE_BOARDING = 2
};

enum NAV_MODE_TEXT
{
    NAV_MODE_TEXT_MUSIC = 1,
    NAV_MODE_TEXT_WIN = 2,
    NAV_MODE_TEXT_DIE = 3
};

class NAVIGATOR;
class NAVIGATOR_MAP;
class NAVIGATOR_UI;
struct NAV_ISLAND_TOWN_LIST;

struct NAV_POINT
{
    int x;
    int y;
};

struct NAV_ROUTE_POINT
{
    float x;
    float unk_04;
    float y;
};

#include "world_data.h"
#include "ui_globals.h"

#define NAVIGATOR_CHARGE_NAME_COUNT 3

#define NAVIGATOR_AMMO_TYPE_COUNT 4
#define NAVIGATOR_WAYPOINT_CAPACITY 32
#define NAVIGATOR_ROUTE_POINT_COUNT 64
#define NAVIGATOR_CLASS_CAPACITY 32

#define NAVIGATOR_PANEL_BAR_COUNT 4
#define NAVIGATOR_RENDER_STATE_COUNT 4
#define NAVIGATOR_COMPASS_CORNER_COUNT 4
#define NAVIGATOR_DAMAGE_LEVEL_COUNT 3
#define NAVIGATOR_CHARGE_BAR_COUNT 4
#define NAVIGATOR_UI_ROW_COUNT 6
#define NAVIGATOR_TARGET_LINK_COUNT 16
#define NAVIGATOR_TARGET_NAME_CAPACITY 64
#define NAVIGATOR_RAY_POINT_COUNT 8

#define NAVIGATOR_RAY_DIRECTION_COMPONENT_COUNT 2
#define NAVIGATOR_SKY_SHIP_SLOT_COUNT 24

#define NAVIGATOR_STATUS_TEXT_CAPACITY 256
#define NAVIGATOR_MAP_NAME_CAPACITY 64
#define NAVIGATOR_ISLAND_TOWN_NAME_CAPACITY 64
#define NAVIGATOR_ISLAND_TOWN_ENTRY_REST_BYTES 720
#define NAVIGATOR_MAP_DESCRIPTOR_NAME_CAPACITY 64
#define NAVIGATOR_SKY_EVENT_NAME_CAPACITY 20
#define NAVIGATOR_HUD_TEXT_CAPACITY 256
#define NAVIGATOR_MAP_SCRATCH_BYTES 16384
#define NAVIGATOR_RECT_COMPONENT_COUNT 4
#define NAVIGATOR_TRIANGLE_VERTEX_COUNT 3
#define NAVIGATOR_MIP_DECIMATE_FACTOR 2

enum
{
    NAVIGATOR_MAP_GRID_SIZE = 256,
    NAVIGATOR_MAP_REDUCE_EXTENT = NAVIGATOR_MAP_GRID_SIZE - 2,
    NAVIGATOR_TARGET_CAPACITY = 256,
    NAVIGATOR_POINT_CAPACITY = 2048,
    NAVIGATOR_COMPASS_TRIANGLE_COUNT = 28,
    NAVIGATOR_COMPASS_VERTEX_COUNT = NAVIGATOR_COMPASS_TRIANGLE_COUNT * 3
};

#define NAVIGATOR_MUSIC_COUNT 4
#define NAVIGATOR_MUSIC_NAME_CAPACITY 64

class NAVIGATOR_WORLD_DATA : public WORLD_DATA
{
public:
    char m_statusText[NAVIGATOR_STATUS_TEXT_CAPACITY];
    char m_musicNames[NAVIGATOR_MUSIC_NAME_COUNT][NAVIGATOR_MUSIC_NAME_CAPACITY];
    int m_targetScanTimer;
    int m_targetsUpdateTimer;
    char m_mapName[NAVIGATOR_MAP_NAME_CAPACITY];
    char m_mapPath[MAX_PATH];
    byte m_mapGrid[NAVIGATOR_MAP_GRID_SIZE][NAVIGATOR_MAP_GRID_SIZE];
    float m_worldScale;
    int m_islandEntityId;
    int m_auxEntityId;
};

struct NAV_ISLAND_TOWN_ENTRY
{
    char m_name[NAVIGATOR_ISLAND_TOWN_NAME_CAPACITY];
    int m_nation;
    byte m_rest[NAVIGATOR_ISLAND_TOWN_ENTRY_REST_BYTES];
};

struct NAV_ISLAND_TOWN_LIST
{
    int m_count;
    NAV_ISLAND_TOWN_ENTRY m_entries[1];
};

struct NAV_WAYPOINT
{
    int id;
    GAME_VECTOR m_from;
    GAME_VECTOR m_to;
};

struct NAV_TARGET_RECORD
{
    int id;
    int color;
    int m_highlightTimer;
    int m_visibilityTimer;
    int m_cooldownTimer;
    float m_worldX;
    float m_worldZ;
    byte unk_1C[0x08];

    union
    {
        char name[NAVIGATOR_TARGET_NAME_CAPACITY];
        int links[NAVIGATOR_TARGET_LINK_COUNT];
    };

    int m_highlightEnabled;
    int m_highlightApplied;
    int m_eventFlags;
    float m_alpha;
    float m_radius;
    byte unk_78[0x0C];
};

struct NAV_UV_RECT
{
    float u0;
    float v0;
    float u1;
    float v1;
};

struct NAV_PANEL_BAR
{
    union
    {
        struct
        {
            float m_u0;
            float m_v0;
            float m_u1;
            float m_v1;
        };

        NAV_UV_RECT m_uv;
    };

    RECT_F m_rect;
    byte unk_20[0x28];
};

struct NAV_CHARGE_BAR
{
    RECT_F m_rect;

    union
    {
        struct
        {
            float m_u0;
            float m_v0;
            float m_u1;
            float m_v1;
        };

        NAV_UV_RECT m_uv;
    };
};

struct NAV_UI_ROW
{
    RECT_F m_rect;
    float m_u0;
    float m_v0;
    float m_v1;
    float m_v0Next;
};

struct NAV_MAP_DESCRIPTOR
{
    char m_name[NAVIGATOR_MAP_DESCRIPTOR_NAME_CAPACITY];
    int m_mode;
    int m_subMode;
};

struct NAV_SKY_EVENT
{
    int m_state;

    union
    {
        struct
        {
            int m_nationA;
            int m_nationB;
        };

        int m_nations[NAVIGATOR_PATTERN_NATION_COUNT];
    };

    int m_shipSlots[NAVIGATOR_SKY_GROUP_COUNT][NAVIGATOR_SKY_SHIP_SLOT_COUNT];
    char m_name[NAVIGATOR_SKY_EVENT_NAME_CAPACITY];
    int m_flags;
    int m_extra;
};

struct NAV_DAMAGE_LEVEL
{
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
    float m_alphaLeft;
    float m_alphaRight;
    float m_uvLeft;
    float m_uvRight;
};

struct NAV_DAMAGE_LAYOUT
{
    float unk_00;
    float unk_04;
    NAV_DAMAGE_LEVEL m_levels[NAVIGATOR_DAMAGE_LEVEL_COUNT];
    int m_extraInt0;
    int m_extraInt1;
    int m_extraInt2;
};

struct NAV_MSG_WAYPOINT
{
    int m_id;
    int m_reserved;
    GAME_VECTOR m_to;
    int unk_14;
    GAME_VECTOR m_from;
};

struct NAV_MSG_CAMERA
{
    dword m_reserved;

    union
    {
        struct
        {
            float m_x;
            float m_y;
            float m_z;
        };

        GAME_VECTOR m_pos;
    };
};

struct NAV_MSG_MAP_DESC
{
    dword m_reserved;
    NAV_MAP_DESCRIPTOR m_desc;
};

struct NAV_MSG_SKY_EVENT
{
    dword m_reserved;
    NAV_SKY_EVENT m_event;
};

struct NAV_MSG_ID
{
    int m_id;
};

struct NAV_MSG_COMMAND
{
    dword m_reserved;
    int m_id;
};

struct NAV_MSG_AMMO
{
    dword m_reserved;
    char m_name[1];
};

struct NAV_MSG_TARGET_POS
{
    int m_id;
    dword m_reserved;
    CVECTOR m_pos;
};

struct NAV_MSG_FLOAT
{
    float m_value;
};

struct NAV_COMBAT_ARGS
{
    float m_angle;
    int m_combatArg0;
    int m_combatArg1;
};

struct NAV_MSG_COMBAT
{
    dword m_reserved;

    union
    {
        struct
        {
            float m_angle;
            int m_combatArg0;
            int m_combatArg1;
        };

        NAV_COMBAT_ARGS m_args;
    };
};

struct NAV_SCREEN_COORD
{
    int m_x;
    int m_y;
};

struct NAV_EVENT_PACKET
{
    MESSAGE m_message;
    dword m_payload[1];
};

class NAVIGATOR_MAP
{
public:
    NAVIGATOR_MAP();
    int InitMap(byte *grid, int width, int height);
    NAV_POINT *NextDir(NAV_POINT *out, NAV_POINT *from, NAV_POINT *to, int turn);
    NAV_POINT *StepDir(NAV_POINT *out, NAV_POINT *from, NAV_POINT *to, int turn);
    NAV_POINT *StepToClear(NAV_POINT *out, NAV_POINT *from);
    int BuildPath(int startX, int startY, NAV_POINT target);
    int MarkPath(int value);
    int AtTarget(int newValue, int edgeValue, int targetValue);
    int Offscreen(int target, int *out);
    int LineClear(int startX, int startY, int endX, int endY);
    int LineClearTarget(int target, int startX, int startY, int endX, int endY);
    int CheckPoint(int startX, int startY, int endX, int endY, int minRun, int minSteps, int *blocked);
    int ScanBlock(int startX, int startY, int endX, int endY, int *prevPoint, int *hitPoint, int *hitValue);
    int FindPath2(int startX, int startY, int targetX, int targetY);
    int FindPath3(int obstacleValue, NAV_POINT start, NAV_POINT away, int targetX, int targetY, int *outPoint,
                  int *stuckFlag);
    int PrunePath();

    int m_valid;
    byte *m_grid;
    int m_width;
    int m_height;
    NAV_POINT m_temp[NAVIGATOR_POINT_CAPACITY];
    int m_tempCount;
    NAV_POINT m_path[NAVIGATOR_POINT_CAPACITY];
    int m_pathCount;
    float m_scale;
    byte m_mapScratch[NAVIGATOR_MAP_SCRATCH_BYTES];
    NAV_SKY_EVENT m_skyEvent;
    int m_mapMode;
    int m_combatStarted;
    int m_skyEventActive;
    int m_combatState;
    long m_classTextures[NAVIGATOR_CLASS_TEXTURE_COUNT];
    long m_selectTexture;
    int m_classCount;
    NAV_WAYPOINT m_waypoints[NAVIGATOR_WAYPOINT_CAPACITY];
    int m_waypointCount;
    NAV_ROUTE_POINT m_routes[NAVIGATOR_ROUTE_POINT_COUNT];
    GAME_VECTOR m_waypointTarget;
    COORDINATOR *m_coordinator;
    int m_viewportId;
    int m_viewParam;
    int m_fortCannonId;
    int m_fortId;
    int m_mapActive;
    int m_fortEventState;
    int m_fortEventTimer;

    RECT_F m_viewBase;
    RECT_F m_view;
    float m_viewVelX;
    float m_viewVelY;
    float m_viewVelZ;
    float m_viewVelW;
    int m_compassCenterX;
    int m_compassCenterY;
    D3D_TLVERTEX m_verts[12];
    long m_compassFanTexture;
    long m_targetMarkerTexture;
    long m_mapTextureId;
    int m_mapFileData;
    int m_gridWidth;
    int m_gridHeight;
    int m_gridStride;
    float m_worldToMapScale;
    float m_worldToMapScaleY;
    NAV_TARGET_RECORD m_targets[NAVIGATOR_TARGET_CAPACITY];
    int m_targetCount;
    int m_currentId;
    int m_currentIndex;
    int m_showCompass;
    int m_abordageTriggered;
    D3D_TLVERTEX m_compassVerts[5];
    long m_windTexture;
    long m_enemySelectTexture;
    byte unk_7B5F0[0x550];
    int m_previousTargetId;
    int m_selectedTargetId;
    char m_speedText[NAVIGATOR_HUD_TEXT_CAPACITY];
    char m_windSpeedText[NAVIGATOR_HUD_TEXT_CAPACITY];
    char m_ammoText[NAVIGATOR_HUD_TEXT_CAPACITY];
    char m_chargeText[NAVIGATOR_HUD_TEXT_CAPACITY];
    NAV_PANEL_BAR m_panelBars[NAVIGATOR_PANEL_BAR_COUNT];
    long m_compassGearTextureA;
    long m_compassGearTextureB;
    D3D_TLVERTEX m_compassA[NAVIGATOR_COMPASS_VERTEX_COUNT];
    D3D_TLVERTEX m_compassB[NAVIGATOR_COMPASS_VERTEX_COUNT];
    D3D_TLVERTEX m_compassSrc[NAVIGATOR_COMPASS_VERTEX_COUNT];
    byte unk_7DFF0[0x4];
    float m_cannonSideX0;
    float m_cannonSideX1;
    float m_cannonSideX2;
    float m_cannonSideY0;
    float m_cannonSideY1;
    float m_mapScaleFactor;
    int m_cannonSideExtra;
    byte unk_7E010[0xC];
    RECT_F m_chargeIndicator[NAVIGATOR_CHARGE_NAME_COUNT];
    byte unk_7E04C[0x10];
    int m_damagePanelCenterX;
    int m_damagePanelCenterY;
    int m_damagePanelExtra;
    long m_whiteTexture;
    long m_reservedTexture;
    long m_font;
    long m_gunsStatusTexture;
    long m_gunsInfoTexture;
    float m_compassRadius;
    long m_cameraEntityId;
    int m_cameraViewId;
    int m_cameraMode;
    int m_cameraSubMode;
    int m_trackTargets;
    int m_targetInfoFlag;
    int m_trackedTargetId;
    long m_objectLandTexture;
    NAV_DAMAGE_LAYOUT m_damageLayout;
    NAV_CHARGE_BAR m_chargeBars[NAVIGATOR_CHARGE_BAR_COUNT];
    int m_selectedAmmo;
};

enum
{
    NAV_AMMO_CANNONBALLS = 0,
    NAV_AMMO_GRAPES = 1,
    NAV_AMMO_KNIPPELS = 2,
    NAV_AMMO_BOMBS = 3
};

class NAVIGATOR_UI
{
public:
    NAVIGATOR_UI();
    ~NAVIGATOR_UI();

    byte unk_ui_0000[0xF0C];
    int m_lastSelectedIndex;
    int m_lastSelectedSub;
    byte unk_ui_F14[0xD8];

    RECT_F m_commandRect;
    int m_commandState;
    float m_commandUVLeft;
    float m_commandUVTop;
    int m_commandUVRight;
    NAV_UI_ROW m_rows[NAVIGATOR_UI_ROW_COUNT];
    byte unk_ui_1264[0x40];
    int m_scrollTop;
    int m_scrollBottom;
    int m_commandLineHeight;
    int m_commandParam;
    float m_uiScale;
    int m_showFriendlyNames;
    int m_selectedClass;
    float m_nearestTargetDist;
    float m_nearestOtherDist;
    float m_compassAngle;
    int m_filterEnemies;
    int m_selectedAmmoType;
    long m_mapButtonTexture;
    long m_cityButtonTexture;
    long m_boardButtonTexture;
    long m_assaultButtonTexture;
    int m_buttonExtra0;
    int m_buttonExtra1;

    RECT_F m_mainButtonRect;
    float m_mainButtonU0;
    float m_mainButtonU1;
    float m_mainButtonV0;
    float m_mainButtonV1;
    NAV_MAP_DESCRIPTOR m_startMap;
    NAV_MAP_DESCRIPTOR m_viewMap;
    int m_width;
    int m_height;

    union
    {
        struct
        {
            float m_camX;
            float m_camY;
            float m_camZ;
        };

        GAME_VECTOR m_camPos;
    };

    int m_targetMode;
    int m_fantomCount;
    int m_hideInterface;
    int m_interfaceActive;
    float m_zoom;
    RECT_F m_zoomIn;
    RECT_F m_zoomOut;
    int m_zoomOutHeld;
    int m_zoomInHeld;
    int m_ammoCounts[NAVIGATOR_AMMO_TYPE_COUNT];
    RECT_F m_chargePos;
    PLAYER *m_currentShip;
    PLAYER *m_selectedTargetShip;
    float m_compassScale;
    int m_cameraActive;
    float m_cameraDistance;
    int m_dragX;
    int m_dragY;
    int m_boardingSkill;
    int m_boardingUpgradePerPoint;
    int m_boardingUpgradeMin;
    int m_boardingUpgradeMax;
};

struct NAV_QUAD_RECT
{
    float left;
    float right;
    float top;
    float bottom;
};

struct NAV_QUAD_UV
{
    float uLeft;
    float uRight;
    float vTop;
    float vBottom;
};

struct NAV_QUAD_BASE
{
    float originX;
    float width;
    float height;
    float originY;
};

class NAVIGATOR : public GAME_ENTITY
{
public:
    NAVIGATOR();
    virtual ~NAVIGATOR();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    int UpdateModeText(int mode, int musicIndex);
    void UpdateCompass();
    int LoadMap();
    int BuildMapMask();
    void SelectAmmo(char *name);
    int InitMapTexture(char *path);
    int DrawMap();
    int AddTarget(int id);
    int RemoveTarget(int id);
    int BuildMapData();
    void UpdateTargets(int delta);
    int CanTarget(int id);
    int IsFriendlyTarget(int id);
    int SendTargetEvent(NAV_EVENT_PACKET *eventPacket, int, int);
    int CheckTargets(int ignoreId, CVECTOR *pos);
    void ReduceMip(unsigned short *pixels);
    CVECTOR *FindNearbyPoint(CVECTOR *out, int id, CVECTOR *locate);
    int UpdateGame(NAV_COMBAT_ARGS params);
    int UpdateCompassUV(int id, void *, float scale);
    int RotateCompassUV(int id, void *);
    void BuildQuad(NAV_QUAD_RECT rect, D3D_TLVERTEX *verts);
    void BuildQuadColor(NAV_QUAD_RECT rect, NAV_QUAD_UV uv, D3D_TLVERTEX *verts);
    void BuildQuadU(NAV_QUAD_RECT rect, NAV_QUAD_UV uv, D3D_TLVERTEX *verts, float clipX);
    void BuildQuadU2(NAV_QUAD_RECT rect, NAV_QUAD_UV uv, D3D_TLVERTEX *verts, float clipX);
    void BuildQuadRot(NAV_QUAD_RECT rect, NAV_QUAD_UV uv, D3D_TLVERTEX *verts, int clipY);
    void BuildRotatedQuad(NAV_QUAD_BASE rect, float offsetX, float offsetY, float cosAngle, float sinAngle,
                          D3D_TLVERTEX *verts);

    VAPI *m_api;
    VAPI *m_dispatch;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
    API2D *m_api2d;
    IDF m_idf;
    NAVIGATOR_WORLD_DATA m_world;
    NAVIGATOR_MAP m_map;
    NAVIGATOR_UI m_ui;
};

extern int g_babaTopTexture;
extern int g_babaBottomTexture;
extern int g_fantomId;

struct NAV_COMBAT_SHIPS
{
    int m_count;
    int m_listSize;
    PLAYER *m_ships[NAVIGATOR_SHIP_CAPACITY];
};

extern NAV_COMBAT_SHIPS g_combatShips;

extern PLAYER g_clockManager;

#endif

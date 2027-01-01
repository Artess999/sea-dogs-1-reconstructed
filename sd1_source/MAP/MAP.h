#ifndef _MAP_H_
#define _MAP_H_

#include "engine_config.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdarg.h>
#include "d_types.h"
#include "font.h"
#include "path.h"
#include "ui_types.h"
#include "game_data.h"
#include "idf.h"
#include "idf_reader.h"
#include "world_data.h"
#include "sound_api.h"
#include "api2d.h"
#include "entity.h"
#include "entity_base.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "log.h"
#include "MAP_data.h"
#include "game_codes.h"

#include "ui_controls.h"

#include "ui_2d.h"

#define MAP_REPAIR_TEXT_COUNT 6
#define MAP_REPAIR_TEXT_CAPACITY 256
#define MAP_PATTERN_LAYER_COUNT 5
#define MAP_PATTERN_WIDTH 20
#define MAP_PATTERN_HEIGHT 15
#define MAP_CURSOR_COUNT 8
#define MAP_FACE_TEXTURE_COUNT 27
#define MAP_PLAYER_ISLAND_NAME_CAPACITY 64
#define MAP_ISLAND_CLASS_NAME_CAPACITY 64
#define MAP_ISLAND_DISPLAY_NAME_CAPACITY 64
#define MAP_ISLAND_NAME_CAPACITY 64
#define MAP_ISLAND_TEXT_CAPACITY 512
#define MAP_ISLAND_TOWN_CAPACITY 64
#define MAP_ANCHOR_POSITION_CAPACITY 64
#define MAP_MESSAGE_TEXT_CAPACITY 2048
#define MAP_ARMADA_LABEL_CAPACITY 256
#define MAP_FLEET_LABEL_CAPACITY 256

#define MAP_ISLAND_CAPACITY 64
#define MAP_SPRITE_CAPACITY 64
#define MAP_ANCHOR_CAPACITY 10
#define MAP_MESSAGE_CAPACITY 64
#define MAP_PATTERN_ISLAND_SIZE 32
#define MAP_PLAYER_STATE_COUNT 6
#define MAP_SAVED_STATE_COUNT 7
#define MAP_BUTTON_CAPACITY 20
#define MAP_CURSOR_TEXTURE_COUNT 9
#define MAP_TYPE_ICON_COUNT 32
#define MAP_MAX_RECORD_COUNT 20
#define MAP_SPRITE_CELL_CAPACITY 98
#define MAP_SECTOR_NAME_CAPACITY 64

#define MAP_RETURNED_STRING_CAPACITY 4096
#define MAP_IMAGE_PREFIX_CAPACITY 2
#define MAP_ISLAND_NAME_BUFFER_CAPACITY 256
#define MAP_EMPTY_DIR_COUNT 6
#define MAP_EMPTY_DIR_CAPACITY 4
#define MAP_EMPTY_TEXT_CAPACITY 4
#define MAP_FONT_LANGUAGE_CAPACITY 4
#define MAP_INI_DEFAULT_VALUE_CAPACITY 4
#define MAP_REPUTATION_FLOOR 35
#define MAP_REPUTATION_MUTINY_THRESHOLD 30
#define MAP_MESSAGE_HEAD_DWORD_COUNT 4
struct MAP_EDITBOX_LAYOUT
{
    int unk_00;
    int scrollUpX;
    int scrollUpY;
    int scrollDownX;
    int scrollDownY;
    int editBoxX;
    int editBoxY;
    int unk_1C[12];
    int height;
    int unk_50;
};

#define UI_PANEL_CONCRETE
#include "ui_panel.h"
#include "MAP_ui_manager.h"
#include "ui_globals.h"

#define MAP_FLAG_TYPE_COUNT 4
#define MAP_FLAG_FRAME_COUNT 10
#define MAP_SCROLL_IMAGE_COUNT 3

#define MAP_TITLE_COUNT 64
#define MAP_CELL_ROW_COUNT 1200
#define MAP_CELL_COLUMN_COUNT 900
#define MAP_PATTERN_NATION_COUNT 2
#define MAP_ENEMY_PATTERN_FLEET_COUNT 24
#define MAP_PATTERN_INFO_COUNT 64
#define MAP_PATTERN_FIXED_MAX 20
#define MAP_PATTERN_RANDOM_BASE 21
#define MAP_PATTERN_FLEET_BASE 16
#define MAP_PATTERN_FLEET_VARIANT_COUNT 3

#undef UI_PANEL_CONCRETE

struct MAP_TYPE_ICON
{
    int surface;
    int unk[7];
};

class CMainMap;

class MAP : public Entity, public ENTITY_BASE_FIELDS
{
public:
    MAP();
    virtual ~MAP();
    virtual BOOL Init(void *__API);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(dword msg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);
};

struct MAP_PLAYER_ISLAND_ENTRY
{
    int count;
    char name[MAP_PLAYER_ISLAND_NAME_CAPACITY];
    int nation;
    byte pad_48[0x2CC];
};

struct MAP_ISLAND_ENTRY
{
    int active;
    int mapCell;
    char className[MAP_ISLAND_CLASS_NAME_CAPACITY];
    char displayName[MAP_ISLAND_DISPLAY_NAME_CAPACITY];
    char name[MAP_ISLAND_NAME_CAPACITY];
    char text[MAP_ISLAND_TEXT_CAPACITY];
    int nation;
    char town[MAP_ISLAND_TOWN_CAPACITY];
    int flagX;
    int flagY;
};

struct MAP_SPRITE_ENTRY
{
    int unk_00[3];
    int active;
    int count;
    word cells[MAP_SPRITE_CELL_CAPACITY];
};

struct MAP_ANCHOR
{
    char pos[MAP_ANCHOR_POSITION_CAPACITY];
    int island;
};

struct MAP_MESSAGE_ENTRY
{
    int unk_0;
    int number;
    char text[MAP_MESSAGE_TEXT_CAPACITY];
};

struct MAP_PATTERN_INFO
{
    int merchantCount, merchantMaxClass, merchantMinClass, enemyCount, enemyMaxClass, enemyMinClass;
};

class CMainMap : public UI_PANEL
{
public:
    CMainMap();
    ~CMainMap();
    void SaveAllFiles();
    void LoadFlags();
    virtual void Init();
    void UpdateIslandsLayer();
    void LoadPatterns();
    void LoadMessages();
    void LoadSprites();
    void LoadIslands();
    void LoadAnchors();
    BOOL ShowIslandCell(long x, long y, long flag, long sprite);
    BOOL ShowCell(long x, long y, long flag, long sprite);
    virtual void Start();
    virtual BOOL Stop();
    virtual BOOL Realize();
    void CheckCell(long CELL);
    void WaitForTime(DWORD DeltaTime);
    void StartNewSector(long island);
    long GetNationFromLayer(long layer, long x, long z, long near_island, long *pattern);
    long GetShipType(BOOL merchant, long min_class, long max_class);
    long GetShipType(BOOL merchant, long class_code);
    long ProcessPattern(long idx, long _nation, long _pattern);
    void CalculateOurEnemyHP(long *our_hp, long *enemy_hp);
    BOOL isEnemy(long nation1, long nation2);
    BOOL GetWar(long exist_layer, long x, long y, long first_nation, long near_island, long *nation);
    void MapSailAndEvent(DWORD DeltaTime, float x, float z);
    void OpenIsland(char *_NewIslandName, BOOL set_ship);
    void OpenIsland(long i, long cell);
    int CalculateCrewSalary();
    virtual BOOL Execute(DWORD DeltaTime);
    virtual BOOL ProcessMessage(LPBYTE pMData);
    virtual BOOL ProcessMessage(DWORD iMsg, DWORD wParam, DWORD lParam);
    void GoGoGo();

    void DrawIslands();
    void DrawAnchors();
    void DrawIslandsFlags();
    void SetMessages(BOOL flag, long message, char *txt);
    long SetReputationMessage();
    BOOL TryBuntInSea();
    void TryBunt();
    void ProcessButtonYes();
    void PressExit();
    static void __fastcall ButtonCallback(CButton *b, char *Temp);
    static void __fastcall EditCallback(CEdit *e, char *Temp);
    static void __fastcall EditMessagesCallback(CEdit *e, char *Temp);
    static void __fastcall EditAnchorCallback(CEdit *e, char *Temp);
    BOOL Sail2Island(long island);
    static void __fastcall EditIslandCallback(CEdit *e, char *Temp);

    int m_suppressIslandMessage;
    int m_messageOpen;
    IDF m_idf;
    MAP_ISLAND_ENTRY m_islands[MAP_ISLAND_CAPACITY];
    int m_visibleIslands[MAP_ISLAND_CAPACITY];
    int m_islandCount;
    int m_visibleIslandCount;
    int m_currentIsland;
    int m_currentAnchor;
    int m_nearIsland;
    MAP_SPRITE_ENTRY m_sprites[MAP_SPRITE_CAPACITY];
    int m_spriteCount;
    MAP_ANCHOR m_anchors[MAP_ANCHOR_CAPACITY];
    int m_anchorCount;
    int unk_321EC;
    MAP_MESSAGE_ENTRY m_messages[MAP_MESSAGE_CAPACITY];
    int m_messageCount;
    char m_repairText[MAP_REPAIR_TEXT_COUNT][MAP_REPAIR_TEXT_CAPACITY];
    int m_patternWidth;
    int m_patternHeight;
    int m_patterns[MAP_PATTERN_LAYER_COUNT][MAP_PATTERN_WIDTH][MAP_PATTERN_HEIGHT];
    int m_patternIsland[MAP_PATTERN_ISLAND_SIZE][MAP_PATTERN_ISLAND_SIZE];
    MAP_PATTERN_INFO m_patternInfo[MAP_PATTERN_INFO_COUNT];
    int m_patternCount2;
    float m_playerState[MAP_PLAYER_STATE_COUNT];
    int m_messageDelay;
    int m_eventType;
    int m_patternNations[MAP_PATTERN_NATION_COUNT];
    int m_enemyPatterns[MAP_PATTERN_NATION_COUNT][MAP_ENEMY_PATTERN_FLEET_COUNT];
    int m_savedState[MAP_SAVED_STATE_COUNT];
    CEdit *m_editDesc;
    CEdit *m_editTime;
    CEdit *m_editIsland;
    CEdit *m_editAnchor;
    CEdit *m_editMessages;
    int m_pendingSectorStart;
    byte pad_5588C[0xFA0];
    int unk_5682C;
    int m_cursorMode;
    int m_prevHour;
    RECT m_shipRect;
    RECT m_anchorRect;
    int m_anchorTexture;
    int m_messageTexture;
    RECT m_messageRect;
    int m_lastWeek;
    float m_timeFactor;
    float m_lastSailX;
    float m_lastSailZ;
    byte m_cells[MAP_CELL_ROW_COUNT][MAP_CELL_COLUMN_COUNT];
    UI_FORMAT_BLOCK m_buttons[MAP_BUTTON_CAPACITY];
    UI_FORMAT_BLOCK m_titles[MAP_TITLE_COUNT];
    UI_2D *m_map2d;
    int m_cachedSeconds;
    int m_cachedMinutes;
    int m_cachedHours;
    int m_cachedDays;
    int m_cachedMonths;
    int m_cachedYears;
    float m_moveDistance;
    float m_moveProgress;
    float m_moveDeltaX;
    float m_moveDeltaY;
    float m_shipX;
    float m_shipY;
    float m_prevShipX;
    float m_prevShipY;
    float m_targetX;
    float m_targetY;
    float m_moveStartX;
    float m_moveStartY;
    float m_mapPosX;
    float m_mapPosY;
    float m_mapShiftX;
    float m_mapShiftY;
    int m_moving;
    int unk_167BE0;
    int m_mapOpenImage;
    int m_mapCloseImage;
    int m_mapCloseSurface;
    int m_maskBlackImage;
    int m_shipImage;
    int m_islandMaskImage;
    RECT m_mapRect;
    RECT m_mapCloseRect;
    int unk_167C1C;
    int unk_167C20;
    int m_firstStart;
    int m_eventTimer;
    int m_lastEventType;
    int m_lastEventNation;
    int m_messageType;
    int m_selectedNation;
    int m_anchorExpireDay;
    int m_pendingMessage;
    int m_crewSalary;
    int m_crewAngryFlag;
    char m_armadaLabel[MAP_ARMADA_LABEL_CAPACITY];
    char m_fleetLabel[MAP_FLEET_LABEL_CAPACITY];
    CScrollBar *m_scroll;
    MAP_EDITBOX_LAYOUT m_editLayout;
};

extern SOUND_API *g_soundApi;
extern FONT *g_font;
extern SOUND_API *g_sound;
extern API2D *g_blitApi2d;
extern VAPI_DISPATCH_OBJECT *g_uiDispatch;

extern char ReturnedString[MAP_RETURNED_STRING_CAPACITY];
extern int g_surfaceHandles[UI_SURFACE_CAPACITY];
extern char g_surfaceNames[UI_SURFACE_CAPACITY][UI_SURFACE_PATH_CAPACITY];
extern char g_imagePrefix[MAP_IMAGE_PREFIX_CAPACITY];
extern MAP_TYPE_ICON g_typeIcons[MAP_TYPE_ICON_COUNT];
extern WORLD_DATA g_worldData;
extern CMainMap *g_mainMapA;
extern CMainMap *g_maps[MAP_MAX_RECORD_COUNT];
extern int g_cursorIndex;
extern int g_unk_100555A0;
extern int g_unk_100555A4;
extern int g_unk_100555A8;
extern int g_shadowTexture;

extern int g_activeMapIndex;
extern int g_prevMapIndex;
extern int g_mapActive;
extern int g_pendingIslandOpen;
extern int g_playerMonth;
extern int g_screenSurface;
extern int g_scrollTexUp[MAP_SCROLL_IMAGE_COUNT];
extern char g_islandNameBuf[MAP_ISLAND_NAME_BUFFER_CAPACITY];
extern int g_scrollUpTex[MAP_SCROLL_IMAGE_COUNT];
extern int g_scrollDownTex[MAP_SCROLL_IMAGE_COUNT];
extern int g_cursorTex[MAP_CURSOR_TEXTURE_COUNT];
extern char g_emptyDirs[MAP_EMPTY_DIR_COUNT][MAP_EMPTY_DIR_CAPACITY];
extern char g_emptyDescription[MAP_EMPTY_TEXT_CAPACITY];
extern char g_emptyMessage[MAP_EMPTY_TEXT_CAPACITY];
extern RECT g_cursorRects[MAP_CURSOR_COUNT];
extern byte g_unk_10055818[0x70];
extern int g_unk_10055888[0x55];
extern char g_emptyPath2[MAP_EMPTY_TEXT_CAPACITY];
extern int g_facesTex[MAP_FACE_TEXTURE_COUNT];
extern RECT g_screenRect2;
extern RECT g_messageEditRect;
extern int g_flagCounts[MAP_FLAG_TYPE_COUNT];
extern int g_flagTextures[MAP_FLAG_TYPE_COUNT][MAP_FLAG_FRAME_COUNT];
extern int g_flagMissing[MAP_FLAG_TYPE_COUNT];
extern int g_cursorOffsetX;
extern int g_cursorOffsetY;
extern int g_sectorActive;
extern float g_timeRate;
extern int g_moveSpeedRemainder;
extern int g_savedCursorMode;
extern int g_highlightTexture;
extern int g_lastDelta;
extern int g_fps;
extern int g_frameTimeAccum;
extern int g_frameCount;
extern RECT g_cursorBaseRect;

char *__fastcall MapFindToken(const char *text, const char *token);
char *__fastcall MapSplitToken(const char *source, char *out, const char *delim);
int __fastcall MapFileExists(const char *name);
void __fastcall MapReadFile(const char *name, void *destinationBuffer, size_t size);
void __fastcall MapRegisterApi2D(API2D *api2d);
void __fastcall MapSetCurrentSurface(dword surface);
void __stdcall MapSetScale(float sx, float sy);
void MapBlitBackground();
int __fastcall MapLoadImageVariant(const char *name, const char *suffix, const char *prefix);
int __fastcall MapLoadImage(const char *name, const char *prefix);
int __fastcall MapCreateSurface(RECT *rect);
void __fastcall MapReleaseSurfaces();
void __fastcall MapClipScreenRects(RECT *src, RECT *dst);
void __fastcall MapClipRects(RECT *src, RECT *dst, RECT *bounds);
BOOL __fastcall MapGetCursor(POINT *point);
void __fastcall MapBlit(int image, int x, int y, int blendFlags);
void __fastcall MapBlitImage(int surface, int image, int x, int y, int blendFlags);
void __fastcall MapBlitImageRaw(int surface, int image, int x, int y, int blendFlags);
void __fastcall MapBlitClipped(int surface, int image, RECT *bounds, int dx, int dy, int blendFlags);
void __fastcall MapBlitRect(int surface, int image, RECT *rect, int blendFlags);
void __fastcall MapBlitRectAt(int surface, int image, RECT *rect, int dx, int dy, int blendFlags);
void __fastcall MapBlitScaled(int surface, int image, RECT *rect, int, int, int blendFlags);
void __fastcall MapBlitRects(int surface, int image, RECT *dst, RECT *src, int blendFlags);

int __fastcall MapLayoutPositions(const char *layout, RECT *rect, int *xOut, int *yOut);
int __fastcall MapParseFormat(const char *app, const char *key, int surface, void *out);
CEdit *__fastcall MapCreateText(const char *app, const char *key, int surface, int id, UI_NOTIFY callback, dword owner,
                                UI_2D *r2d);
int __fastcall MapCreateButton(const char *app, const char *key, int surface, int id, int options, int flags,
                               UI_NOTIFY callback, dword owner, void *slot, UI_2D *r2d);
CScrollBar *__fastcall MapCreateTextBox(const char *app, const char *key, int surface, UI_2D *r2d, int id, void *desc,
                                        UI_NOTIFY callback, dword owner);
void __fastcall MapFillRect(int image, int fillType, int left, int top, int right, int bottom, RECT *out);
void __fastcall MapLoadLayoutRect(const char *app, const char *key, int id, int dx, int dy, int image, RECT *out);

long __cdecl MapDrawText(FONT *font, char *face, int size, int surface, int x, int y, int flags, int flags2,
                         COLORREF color, const char *fmt, ...);

#endif
extern char g_fontLang[MAP_FONT_LANGUAGE_CAPACITY];
extern char Default[MAP_INI_DEFAULT_VALUE_CAPACITY];
extern char g_empty1[MAP_EMPTY_TEXT_CAPACITY];
extern char g_empty2[MAP_EMPTY_TEXT_CAPACITY];
extern char g_emptyPath[MAP_EMPTY_TEXT_CAPACITY];

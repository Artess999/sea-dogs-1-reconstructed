#ifndef _TOOLS_TACTIC_H_
#define _TOOLS_TACTIC_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "face.h"
#include "idf.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "TOOLS_TACTIC_strings.h"

#include "idf_reader.h"
#include "ui_globals.h"
#include "math_constants.h"

#define TACTIC_SECTOR_FACE_COUNT 192
#define TACTIC_SECTOR_TRIANGLE_FACE_COUNT 3
#define TACTIC_MARKER_COORD_COUNT 4
#define TACTIC_CORNER_OFFSET_COUNT 4

#define TACTIC_SHIP_COUNT_PER_SIDE 8
#define TACTIC_SHIP_COUNT 16
#define TACTIC_SHIP_NAME_CAPACITY 64
#define TACTIC_SAVE_SHIP_NAME_CAPACITY 256
#define TACTIC_FORT_COUNT 64
#define TACTIC_NATION_CAPACITY 16
#define TACTIC_NATION_NAME_CAPACITY 64
#define TACTIC_SAVE_ISLAND_CLASS_CAPACITY 256
#define TACTIC_FORT_NAME_CAPACITY 64
#define TACTIC_FORT_CLASS_NAME_CAPACITY 64
#define TACTIC_SELECTED_NAME_CAPACITY 256

#define TACTIC_EMPTY_TEXT_CAPACITY 4

struct TACTIC_FORT
{
    char name[TACTIC_FORT_NAME_CAPACITY];
    char className[TACTIC_FORT_CLASS_NAME_CAPACITY];
    int nation;
};

struct TACTIC_SAVE_BLOCK
{
    dword fog;
    dword wind;
    dword time;
    dword weather;
    char islandClass[TACTIC_SAVE_ISLAND_CLASS_CAPACITY];
    dword fortNation;
    float ourX;
    float ourY;
    float enemyX;
    float enemyY;
    float compassAngle;
    float ourAngle;
    float enemyAngle;
    dword ourFlags;
    dword enemyFlags;
    dword ourCount;
    dword enemyCount;
    dword task;
    dword rain;
    dword tornado;
    dword lensflare;
    char ourNames[TACTIC_SHIP_COUNT_PER_SIDE][TACTIC_SHIP_NAME_CAPACITY];
    char enemyNames[TACTIC_SHIP_COUNT_PER_SIDE][TACTIC_SHIP_NAME_CAPACITY];
};

class TACTIC : public Entity, public ENTITY_BASE_FIELDS
{
public:
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword DeltaTime, long viewportCode);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    int LoadIslands();
    int BuildUI();
    void SaveTactic();
    void LoadTactic(const char *name);
    void BuildSaveBlock();
    void DrawShips();
    int LoadMap(const char *name);
    void RefreshShipMenus();
    void OnMouseMove(float x, float y);

    VAPI *m_api;
    SERVICE *m_service;
    TEXTURED_FACE m_sectors[TACTIC_SECTOR_FACE_COUNT];
    TEXTURED_FACE m_extraFaces[TACTIC_SECTOR_FACE_COUNT];
    TEXTURED_FACE m_screen[TACTIC_SECTOR_FACE_COUNT];
    TACTIC_SAVE_BLOCK m_save;
    char m_ourShipNames[TACTIC_SHIP_COUNT_PER_SIDE][TACTIC_SAVE_SHIP_NAME_CAPACITY];
    char m_enemyShipNames[TACTIC_SHIP_COUNT_PER_SIDE][TACTIC_SAVE_SHIP_NAME_CAPACITY];
    dword m_taskId;
    VAPI *m_taskApi;
    dword unk_5DE4;
    dword unk_5DE8;
    int m_selectedMode;
    int m_mouseState;
    float m_compassAngle;
    long m_windTexture;
    long m_enemyTexture;
    long m_ourTexture;
    long m_mapTexture;
    float m_ourX;
    float m_ourY;
    float m_enemyX;
    float m_enemyY;
    float m_ourAngle;
    float m_enemyAngle;
    long m_profileEdit;
    long m_saveButton;
    long m_menu;
    long m_shipList;
    long m_fileList;
    long m_weatherSlider;
    long m_fogSlider;
    long m_windSlider;
    long m_timeSlider;
    long m_weatherLabel;
    long m_fogLabel;
    long m_windLabel;
    long m_timeLabel;
    long m_mapRadio;
    long m_fortSpin;
    long m_nationSpin1;
    long m_nationSpin2;
    long m_nationSpin3;
    long m_ourCountSpin;
    long m_enemyCountSpin;
    long m_ourMenu;
    long m_enemyMenu;
    long m_windButton;
    long m_ourButton;
    long m_enemyButton;
    long m_taskRadio;
    long m_startButton;
    long m_rainCheck;
    long m_tornadoCheck;
    long m_lensflareCheck;
    int m_fortCount;
    int m_nationCount;
    int m_selectedShipIndex;
    char m_selectedName[TACTIC_SELECTED_NAME_CAPACITY];
    TACTIC_FORT m_forts[TACTIC_FORT_COUNT];
    char m_nations[TACTIC_NATION_CAPACITY][TACTIC_NATION_NAME_CAPACITY];
    char m_tacticName[MAX_PATH];
    byte unk_85A8[0x14];
};

extern dword unk_fbb4;
extern int g_started;
extern dword unk_fbc4;

struct TACTIC_MAP_FILE_HEADER
{
    dword size;
    dword width;
    dword height;
    dword levels;
    float scale;
};

extern RECT_F g_mapRect;
extern int g_screenWidth;
extern int g_screenHeight;
extern dword g_mapPixelDataSize;
extern dword unk_fbe4;
extern dword unk_fbe8;
extern dword unk_fbec;
extern float g_drawScale;
extern dword g_tornadoEnabled;
extern dword g_rainEnabled;
extern dword g_lensflareEnabled;
extern char g_emptyText0[TACTIC_EMPTY_TEXT_CAPACITY];
extern char g_emptyText1[TACTIC_EMPTY_TEXT_CAPACITY];
extern char g_emptyText2[TACTIC_EMPTY_TEXT_CAPACITY];
extern char g_emptyText3[TACTIC_EMPTY_TEXT_CAPACITY];
extern char g_emptyText4[TACTIC_EMPTY_TEXT_CAPACITY];
extern char g_emptyText5[TACTIC_EMPTY_TEXT_CAPACITY];
extern char g_emptyText6[TACTIC_EMPTY_TEXT_CAPACITY];

extern int g_compassTexture;
extern float g_mapScale;
extern int g_formation2[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_2_SHIP_COUNT];
extern int g_formation3[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_3_SHIP_COUNT];
extern int g_formation4[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_4_SHIP_COUNT];
extern int g_formation5[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_5_SHIP_COUNT];
extern int g_formation6[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_6_SHIP_COUNT];
extern int g_formation7[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_7_SHIP_COUNT];
extern int g_formation8[TACTIC_FORMATION_COUNT][TACTIC_FORMATION_8_SHIP_COUNT];

void __fastcall SetWidgetContext(VAPI *api, dword owner);
int __fastcall CreateRadioControl(int id, float x, float y, float width, float height, int style);
int __fastcall CreateButtonControl(int id, float x, float y, float width, float height, const char *text, int flags);
int __fastcall CreateCheckControl(int id, float x, float y, float width, float height, int flags);
int __fastcall CreateEditControl(int id, float x, float y, float width, float height, const char *text, int flags);
int __fastcall CreateBackgroundControl(int id, float x, float y, float width, float height, int style);
int __fastcall CreateSpinControl(dword *out, int initialValue, int low, int high, int id, float x, float y, float width,
                                 float height, int flags);
int __fastcall CreateVMenuControl(dword *out, int id, float x, float y, float width, float height, int flags);
int __fastcall CreateHMenuControl(dword *out, int id, float x, float y, float width, float height, int flags);
int __fastcall CreateSliderControl(dword *out, int value, int low, int high, int id, float x, float y, float width,
                                   float height, int flags);
int __fastcall CreateListControl(dword *out, int id, float x, float y, float width, float height, const char *text,
                                 int rows);
void __fastcall InitQuad(TEXTURED_FACE *faces, RECT_F rect);

#endif

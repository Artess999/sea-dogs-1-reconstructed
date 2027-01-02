#ifndef _LAND_SECTOR_H_
#define _LAND_SECTOR_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "d_types.h"
#include "camera.h"
#include "path.h"
#include "cvector.h"
#include "idf_reader.h"
#include "entity.h"
#include "entity_base.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "log.h"
#include "service.h"
#include "sound_api.h"
#include "api2d.h"
#include "player_types.h"
#include "engine_views.h"
#include "LAND_SECTOR_strings.h"

#define LAND_SECTOR_LOCATION_COUNT 70
#define LAND_SECTOR_WEIGHT_COUNT 128

#define LAND_LOCATION_NAME_CAPACITY 76
#define LAND_SOUND_NAME_CAPACITY 80
#define LAND_LOCMSG_NAME_CAPACITY 64
#define LAND_SECTOR_NAME_CAPACITY 80
#define LAND_SECTOR_LOCATION_NAME_CAPACITY 50
#define LAND_SECTOR_SELECTED_NAME_CAPACITY 30
#define LAND_SECTOR_POPUP_TEXT_CAPACITY 260

#define LAND_SECTOR_TYPE_COUNT 128

#define LAND_SECTOR_DEFAULT_STRING_CAPACITY 16
#define LAND_SECTOR_POPUP_PARAM_COUNT 4
#define LAND_SECTOR_PATH_SUBDIR_CAPACITY 4
#define LAND_SECTOR_PATH_FILE_CAPACITY 16
class LAND_SECTOR;

enum LAND_POINT_TYPE
{
    LAND_POINT_EXIT = 1,
    LAND_POINT_STATIC_NPC = 2,
    LAND_POINT_CROWD_NPC = 3,
    LAND_POINT_PLAYER_SPAWN = 4,
    LAND_POINT_DRUNKARD_1 = 5,
    LAND_POINT_DRUNKARD_2 = 6,
    LAND_POINT_DRUNKARD_3 = 7,
    LAND_POINT_FIRE = 8,
    LAND_POINT_CROWD_LEGACY_1 = 9,
    LAND_POINT_CROWD_LEGACY_2 = 10,
    LAND_POINT_ZOMBIE_1 = 11,
    LAND_POINT_ZOMBIE_2 = 12
};

struct LAND_LOCATION
{
    int type;
    float x;
    float y;
    float z;
    float angle;
    float minX;
    float minY;
    float minZ;
    float sizeX;
    float sizeY;
    float sizeZ;
    int entityId;
    PLAYER *player;
    char name[LAND_LOCATION_NAME_CAPACITY];
};

struct LAND_SOUND
{
    char soundNameA[LAND_SOUND_NAME_CAPACITY];
    char soundNameB[LAND_SOUND_NAME_CAPACITY];
    char soundNameC[LAND_SOUND_NAME_CAPACITY];
    char soundNameD[LAND_SOUND_NAME_CAPACITY];
    char soundNameE[LAND_SOUND_NAME_CAPACITY];
    char soundNameF[LAND_SOUND_NAME_CAPACITY];
    char soundNameG[LAND_SOUND_NAME_CAPACITY];
    char soundNameH[LAND_SOUND_NAME_CAPACITY];
    char soundNameI[LAND_SOUND_NAME_CAPACITY];
    int soundIntervalDefault;
    char soundNameJ[LAND_SOUND_NAME_CAPACITY];
    int soundIntervalMakeLight;
    char soundNameK[LAND_SOUND_NAME_CAPACITY];
    char soundNameL[LAND_SOUND_NAME_CAPACITY];
};

struct LAND_LOCMSG
{
    char name[LAND_LOCMSG_NAME_CAPACITY];
    int type;
    dword unk_44;
};

class LAND_SECTOR : public Entity, public ENTITY_BASE_FIELDS
{
public:
    LAND_SECTOR();

    virtual ~LAND_SECTOR();
    virtual BOOL Init(void *_API);
    virtual dword f2(dword apiValue);
    virtual long Execute(dword DeltaTime);
    virtual long Realize(dword delta, long viewportCode);
    virtual long ProcessMessage(dword iMsg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    int Check_dlg(float x, float z, float ay);
    int Check_exit(float x, float z, float ay, int mode);
    void setfantom();
    int setzombie(long entity_id1, PLAYER *pl_ptr);
    int LoadLocation();
    void loadpoint(FILE *f_id, int i);
    int LoadLocatinFile(char *name);
    void LoadLocSound(char *filename);
    int CheckModelType(char *name);
    void LoadGoodsWeight();
    long CalculateVirtualWeight(PLAYER *p);

    VAPI *m_api;
    API2D *m_api2d;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
    dword unk_094;
    LOCALIZED_PATH *m_path;
    dword unk_09C;
    byte pad_0A0[0x3F0];
    dword unk_490;
    byte pad_494[0xCD4];
    dword unk_1168;
    byte pad_116C[0x162C];
    char m_primaryModelName[LAND_SECTOR_NAME_CAPACITY];
    char m_secondaryModelName[LAND_SECTOR_NAME_CAPACITY];
    byte pad_2838[0xA0];
    char m_viewName[LAND_SECTOR_NAME_CAPACITY];
    char m_locationTypeName[LAND_SECTOR_NAME_CAPACITY];
    char m_tavernTemplate[LAND_SECTOR_NAME_CAPACITY];
    char m_storeTemplate[LAND_SECTOR_NAME_CAPACITY];
    char m_shipyardTemplate[LAND_SECTOR_NAME_CAPACITY];
    char m_townhallTemplate[LAND_SECTOR_NAME_CAPACITY];
    LAND_LOCATION m_locations[LAND_SECTOR_LOCATION_COUNT];
    int m_locationCount;
    LAND_SOUND m_sound;
    int m_lastExitId;
    char *m_entityTypeName;
    int m_locationLoaded;
    byte pad_5190[8];
    dword m_inputTargetId;
    byte pad_519c[4];
    GAME_ENTITY *m_playerModel;
    GAME_ENTITY *m_secondaryModel;
    ENGINE_CAMERA_RECORD m_view;
    RECT m_rect;
    int m_screenW;
    int m_screenH;
    long m_activeModelId;
    long m_primaryModelId;
    int m_playerSpawned;
    int m_exitPopupActive;
    long m_targetEntityId;
    char m_locationName[LAND_SECTOR_LOCATION_NAME_CAPACITY];
    char m_selectedName[LAND_SECTOR_SELECTED_NAME_CAPACITY];
    int m_displayedTargetId;
    int unk_528C;
    int unk_5290;
    byte pad_5294[0x50];
    int m_type2LocationCount;
    int m_type5to7LocationCount;
    int m_type3LocationCount;
    int m_soundTimer;
    int m_makeLightActive;
    LAND_LOCMSG m_msgA;
    LAND_LOCMSG m_msgB;
    LAND_LOCMSG m_msgC;
    float m_targetX;
    float m_targetY;
    float m_targetZ;
    int m_nationIndex;
    int unk_53E0;
    byte pad_53e4[4];
    int m_createEffects;
    int m_effectIdA;
    int m_effectIdB;
    int m_effectsPending;
    float m_exitAngle;
    int m_soundStarted;
    int m_spawnedCharacterCount;
    int unk_5404;
    int unk_5408;
    int m_alphaBlenderId;
    int m_weights[LAND_SECTOR_WEIGHT_COUNT];
    int m_types[LAND_SECTOR_TYPE_COUNT];
    int m_shipCapacity;
    int unk_5814;
    int m_realizePaused;
};

extern char g_defaultStrings[LAND_SECTOR_DEFAULT_STRING_CAPACITY];
extern float g_popupParams[LAND_SECTOR_POPUP_PARAM_COUNT];
extern void *g_logger;
extern int g_popupId;
extern char g_popupText[LAND_SECTOR_POPUP_TEXT_CAPACITY];
extern char g_pathSubdir[LAND_SECTOR_PATH_SUBDIR_CAPACITY];
extern char g_pathFile[LAND_SECTOR_PATH_FILE_CAPACITY];

extern const char g_funcInit[];
extern const char g_funcExecute[];
extern const char g_funcProcDword[];
extern const char g_funcProcDword2[];
extern const char g_funcCheckDlg[];
extern const char g_funcCheckExit[];
extern const char g_funcSetFantom[];
extern const char g_funcSetZombie[];
extern const char g_funcLoadLocation[];
extern const char g_funcLoadPoint[];
extern const char g_funcLoadLocFile[];
extern const char g_funcLoadLocSound[];
extern const char g_funcCheckModelType[];
extern const char g_funcLoadGoodsWeight[];
extern const char g_funcCalcVirtualWeight[];
inline LAND_SECTOR::LAND_SECTOR()
{
    m_api = 0;
    m_api2d = 0;
    m_renderService = 0;
    m_soundService = 0;
    m_path = 0;
    m_alphaBlenderId = -1;
    m_effectIdA = -1;
    m_effectIdB = -1;
    m_inputTargetId = -1;
    m_playerModel = 0;
    m_secondaryModel = 0;
    m_locationCount = 0;
    m_playerSpawned = 0;
    m_exitPopupActive = 0;
    m_locationLoaded = 0;
    m_targetEntityId = -1;
    m_displayedTargetId = -1;
    m_realizePaused = 0;
    m_soundTimer = 0;
    m_makeLightActive = 0;
    m_soundStarted = 0;
    m_effectsPending = 0;
    m_createEffects = 0;
    g_popupId = -1;
    memset(g_popupParams, 0, sizeof(g_popupParams));
    g_popupParams[1] = 1.0f;
    g_popupParams[0] = 0.6f;
    g_popupParams[2] = 0.01f;
}

#endif

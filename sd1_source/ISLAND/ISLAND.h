#ifndef _ISLAND_H_
#define _ISLAND_H_

#include <windows.h>
#include <stdlib.h>
#include "d_types.h"
#include "path.h"
#include "idf_reader.h"
#include "entity.h"
#include "game_entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"
#include "game_date.h"

#define ISLAND_DEF_NAME_CAPACITY 256
#define ISLAND_SCRIPT_NAME_CAPACITY 64
#define ISLAND_MODELS_DIR_CAPACITY 256

#define ISLAND_DEFAULT_STRING_CAPACITY 28

enum ISLAND_DEF_RECORD_TYPE
{
    ISLAND_DEF_TYPE_MODEL = 200,
    ISLAND_DEF_TYPE_MODEL_ALT = 201,
    ISLAND_DEF_TYPE_SAIL = 202,
    ISLAND_DEF_TYPE_FORT_CANNON = 203,
    ISLAND_DEF_TYPE_FLAG = 204,
    ISLAND_DEF_TYPE_MODEL_PATCH = 206,
    ISLAND_DEF_TYPE_NOTIFY = 210
};

enum ISLAND_DEF_SUBTYPE
{
    ISLAND_DEF_SUBTYPE_FORT = 223
};

struct ISLAND_DEF_RECORD
{
    dword m_index;
    dword type;
    dword subtype;
    char name[ISLAND_DEF_NAME_CAPACITY];
    dword posAX;
    dword posAY;
    dword posAZ;
    dword posBX;
    dword posBY;
    dword posBZ;
    int parent;
};

struct ISLAND_MODEL
{
    int id;
    int parentIndex;
    int depth;
    dword type;
    dword subtype;
};

struct ISLAND_SCRIPT_RECORD
{
    char name[ISLAND_SCRIPT_NAME_CAPACITY];
    dword m_fortIndex;
    byte pad44[0x2D0];
};

struct ISLAND_SCRIPT_LIST
{
    int count;
    ISLAND_SCRIPT_RECORD records[1];
};

union ISLAND_MESSAGE_FLOAT
{
    dword bits;
    float value;
};

class ISLAND : public GAME_ENTITY
{
public:
    ISLAND()
    {
        m_models = 0;
        m_islandId = -1;
        m_fortData = 0;
        m_path = 0;
    }

    virtual ~ISLAND()
    {
        if (m_models)
            free(m_models);
        m_models = 0;
        if (m_fortData)
            delete m_fortData;
        if (m_path)
            delete m_path;
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    int LoadModels();
    void LoadContext(char *name);
    void FortYouCanEnter();
    void FortAssault();

    VAPI *m_api;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
    dword unk_164;
    long m_islandId;
    LOCALIZED_PATH *m_path;
    char m_modelsDir[ISLAND_MODELS_DIR_CAPACITY];
    char m_modelsID[MAX_PATH];
    ISLAND_MODEL *m_models;
    int m_modelCount;
    long m_mainModelId;
    dword unk_380;
    dword m_notifyDataA;
    dword m_notifyDataB;
    dword m_notifyDataC;
    int m_notifyOnLoad;
    PLAYER *m_worldFort;
    PLAYER *m_fortData;
    int m_fortIndex;
};

#endif

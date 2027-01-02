#ifndef _DRUNKARD_H_
#define _DRUNKARD_H_

#include <windows.h>
#include "d_types.h"
#include "g04_track.h"
#include "game_data.h"
#include "idf_reader.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define DRUNKARD_QUEUE_CAPACITY 17

#define DRUNKARD_ANIM_NAME_CAPACITY 56
#define DRUNKARD_MODEL_NAME_CAPACITY 80
#define DRUNKARD_MODEL_PATH_CAPACITY 80
#define DRUNKARD_ANIM_FILE_CAPACITY 256
#define DRUNKARD_SCREEN_SIZE_COMPONENT_COUNT 2

#define DRUNKARD_MAX_ANIMS 35

#define DRUNKARD_ANIM_NAME_ROW_COUNT 45
#define DRUNKARD_ANIM_TABLE_NAME_CAPACITY 45
#define DRUNKARD_ANIMATION_GROUP_CAPACITY 5
class DRUNKARD_IDF
{
public:
    DRUNKARD_IDF();
    virtual ~DRUNKARD_IDF();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char *FindField(int record, const char *fieldName);

    dword m_header0;
    int m_recordCount;
    dword m_header2;
    dword m_fieldCount;
    IDF_FIELD m_fields[IDF_FIELD_COUNT];
    dword m_cacheEnabled;
    int m_cacheCount;
    int m_cacheNext;
    int m_cacheIds[IDF_CACHE_ENTRY_COUNT];
    IDF_CACHE_ENTRY m_cache[IDF_CACHE_ENTRY_COUNT];
    HANDLE m_hFile;
    int m_currentRecord;
    dword unk_221A8;
    char m_filename[MAX_PATH];
    dword *m_offsets;
    dword *m_keys;
    dword m_lastFindRecord;
    int m_lastFieldIndex;
    dword unk_222C0[2];
};

struct DRUNKARD_ANIM
{
    char name[DRUNKARD_ANIM_NAME_CAPACITY];
    int start_action;
    int end_action;
    dword unk_40;
    dword unk_44;
    int priority;
};

class DRUNKARD_MIDDLE : public GAME_ENTITY
{
public:
    dword unk_158[5];
};

class DRUNKARD : public DRUNKARD_MIDDLE
{
public:
    DRUNKARD();
    virtual ~DRUNKARD()
    {
    }

    virtual BOOL Init(void *api);
    virtual dword f2(dword delta);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    void LoadAnimSet(const char *filename);

    DRUNKARD_IDF m_file;
    VAPI *m_api;
    SERVICE *m_service;
    dword m_accum;
    dword m_modelHandle;
    dword m_animObject;
    dword unk_22448;
    dword m_frame;
    dword m_frameEnd;
    byte unk_22454[0x0C];
    GAME_ENTITY *m_target;
    byte unk_22464[0x0C];
    dword m_vertexData;
    dword m_triangleData;
    GeometryGroup *m_btl1[DRUNKARD_ANIMATION_GROUP_CAPACITY];
    GeometryGroup *m_btl2[DRUNKARD_ANIMATION_GROUP_CAPACITY];
    GeometryGroup *m_mug1[DRUNKARD_ANIMATION_GROUP_CAPACITY];
    GeometryGroup *m_mug2[DRUNKARD_ANIMATION_GROUP_CAPACITY];
    int m_btl1Count;
    int m_btl2Count;
    int m_mug1Count;
    int m_mug2Count;
    SOUND_API *m_soundService;
    dword unk_224DC;
    dword unk_224E0;
    byte unk_224E4[8];
    DRUNKARD_ANIM m_anims[DRUNKARD_MAX_ANIMS];
    byte unk_22F50[0x17C];
    int m_totalWeight;
    dword m_queue[DRUNKARD_QUEUE_CAPACITY];
    byte unk_23114[0x34];
    char m_slot;
    byte unk_23149[7];
    dword m_collisionTargetId;
    byte unk_23154[0x18];
    dword m_animHandle;

    union
    {
        dword dwordValue;
        float floatValue;
    } m_wordFloat;

    byte unk_23174[8];
    dword m_scriptMode;
    byte unk_23180[4];
    dword m_screenSize[DRUNKARD_SCREEN_SIZE_COMPONENT_COUNT];
    GeometryGroup *m_currentGroup;
    dword m_active;
    char m_modelName[DRUNKARD_MODEL_NAME_CAPACITY];
    char m_modelPath[DRUNKARD_MODEL_PATH_CAPACITY];
    dword m_mode;
    int m_prevChoice;
    char m_animFile[DRUNKARD_ANIM_FILE_CAPACITY];
};

#endif

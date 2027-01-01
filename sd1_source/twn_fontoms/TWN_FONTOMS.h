#ifndef _TWN_FONTOMS_H_
#define _TWN_FONTOMS_H_

#include <windows.h>
#include <math.h>
#include "d_types.h"
#include "cvector.h"
#include "game_data.h"
#include "idf_reader.h"
#include "entity.h"
#include "game_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "sound_api.h"

#define TWN_FONTOMS_ACTIONS 35

#define TWN_FONTOMS_QUEUE_STORAGE_COUNT 16
#define TWN_FONTOMS_TRACE_POINT_COUNT 6
#define TWN_FONTOMS_TRACE_OUT_COUNT 3
union TWN_WORD_FLOAT
{
    dword word;
    float value;
};

#include "idf_reader.h"

#define TWN_FONTOMS_QUEUE_CAPACITY 17

#define TWN_ACTION_NAME_CAPACITY 24

struct TWN_ACTION
{
    char name[TWN_ACTION_NAME_CAPACITY];
    int start_action;
    int end_action;
    int unk_20;
    int speed;
};

class TWN_FONTOMS : public GAME_ENTITY
{
public:
    TWN_FONTOMS();
    virtual ~TWN_FONTOMS();

    virtual BOOL Init(void *api);
    virtual dword f2(dword delta);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(dword, dword, dword);
    virtual long ProcessMessage(LPBYTE pData);

    int CheckZombi();
    int CheckMan();
    int CheckTrace();
    void UpdateDirection(dword);
    void SetQueue(int action1, int action2, int action3, int action4);
    void LoadActions(const char *filename);

    IDF m_file;
    VAPI *m_api;
    SERVICE *m_meshService;
    GAME_ENTITY *m_target;
    SOUND_API *m_soundService;
    TWN_ACTION m_actions[TWN_FONTOMS_ACTIONS];
    dword m_accum;
    dword m_animHandle;
    dword m_frame;
    dword m_frameEnd;

    union
    {
        dword m_queue[TWN_FONTOMS_QUEUE_CAPACITY];

        struct
        {
            int m_queueStorage[TWN_FONTOMS_QUEUE_STORAGE_COUNT];
            char m_slot;
            byte pad_229F1[3];
        };
    };

    byte pad_229F4[4];
    dword m_contextId;
    byte pad_229FC[4];
    CVECTOR m_tracePoints[TWN_FONTOMS_TRACE_POINT_COUNT];
    byte pad_22A48[0x30];
    float m_traceOut[TWN_FONTOMS_TRACE_OUT_COUNT];
    long m_targetId;
    dword m_flag;
    byte pad_22A8C[8];
    dword m_active;
    dword m_activeAnim;
    float m_speed;
    int m_direction;
    int m_timer;
};

float __stdcall TwnDist(float startX, float startY, float endX, float endY);

#endif

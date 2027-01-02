#ifndef _TARGET_H_
#define _TARGET_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "path.h"
#include "game_data.h"
#include "engine_views.h"
#include "face.h"
#include "panel.h"
#include "idf_reader.h"
#include "entity.h"
#include "game_entity.h"
#include "ship_entity.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "player_types.h"
#include "TARGET_strings.h"
#include "world_data.h"
#include "ui_globals.h"

#define TARGET_DEFAULT_FACE_COUNT 16

#define TARGET_TEXT_BUFFER_COUNT 5
#define TARGET_TEXT_BUFFER_CAPACITY 512
#define TARGET_GOODS_TYPE_COUNT 32
#define TARGET_GOODS_NAME_CAPACITY 64
#define TARGET_FORMAT_TEXT_CAPACITY 256

#define TARGET_EMPTY_PATH_CAPACITY 4
#define TARGET_EMPTY_SUFFIX_CAPACITY 8

#define TARGET_PANEL_WIDTH 256
#define TARGET_PANEL_MARGIN 5
#define TARGET_CENTER_PANEL_MARGIN 253
#define TARGET_INI_DEFAULT_CAPACITY 208
#define TARGET_MATRIX_ELEMENT_COUNT 16

enum TARGET_GLASS_LEVEL
{
    TARGET_GLASS_NONE = 0,
    TARGET_GLASS_ORDINARY = 1,
    TARGET_GLASS_GOOD = 2,
    TARGET_GLASS_FINE = 3,
    TARGET_GLASS_SUPERIOR = 4
};

struct TARGET_QUAD
{
    TEXTURED_FACE face[TEXTURED_QUAD_FACE_COUNT];

    void Setup(RECT_F rect);
};

void __fastcall SetupFace(TEXTURED_FACE *face, int color, float x, float y, float texU, float texV, float quadX,
                          float quadY, int back);

struct TARGET_MATRIX
{
    float m[TARGET_MATRIX_ELEMENT_COUNT];

    void Build(float posX, float posY, float posZ, float rotX, float rotY, float rotZ, float scale);
};

class TARGET_SYSTEMDATA : public PLAYER
{
public:
    dword GetItemCount(dword itemIndex);
    int FindGoodsType(char *name);
    int FindItemType(char *name);

    byte unk_A60[0x04];
};

struct TARGET_ENTITY : GAME_ENTITY
{
    SHIP_STATE m_state;
};

inline const char *WORLD_DATA::GetField(int recordIndex, const char *fieldName)
{
    strcpy(m_scratch, g_strDefaultFieldValue);
    const char *fieldValue = m_idf.FindField(recordIndex, fieldName);
    if (!fieldValue)
        return m_scratch;
    return fieldValue;
}

class TARGET_WORLD_DATA : public WORLD_DATA
{
public:
    byte m_pad_33884[4];
};

struct TARGET_DEFAULT
{
    char m_iniDefault[TARGET_INI_DEFAULT_CAPACITY];
    TEXTURED_FACE m_faces[TARGET_DEFAULT_FACE_COUNT];
    byte m_pad_2D0[0x60];
};

extern TARGET_DEFAULT Default;
extern TARGET_WORLD_DATA g_targetData;

extern dword g_textureFill;
extern dword g_textureTube;
extern char g_emptyLogic[TARGET_EMPTY_PATH_CAPACITY];
extern char g_emptySub[TARGET_EMPTY_PATH_CAPACITY];
extern char g_emptySuffix[TARGET_EMPTY_SUFFIX_CAPACITY];

class TARGET : public GAME_ENTITY
{
public:
    TARGET()
    {
        m_api = 0;
        m_service = 0;
        m_goodsCount = 0;
        m_cameraEntityId = -1;
        m_scrollMax = 0;
        m_scroll = 0.0f;
        m_path = 0;
        m_superiorIdx = -1;
        m_fineIdx = -1;
        m_goodIdx = -1;
        m_ordinaryIdx = -1;
        m_items = 0;
        m_showFlag = 0;
        m_scrollSpeed = 0.0f;
        m_stateA = 0;
        m_stateB = 0;
        unk_1C98 = 0;
        m_panelTimer = 0;
        m_font = INVALID_FONT;
        m_flags = 0;
        m_handle = -1;
        m_refId = 0;
    }

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewIndex);
    virtual long ProcessMessage(dword msg, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);
    virtual ~TARGET();

    void UpdateGeometry();

    VAPI *m_api;
    SERVICE *m_service;
    char m_textBuffers[TARGET_TEXT_BUFFER_COUNT][TARGET_TEXT_BUFFER_CAPACITY];
    char m_goodsNames[TARGET_GOODS_TYPE_COUNT][TARGET_GOODS_NAME_CAPACITY];
    int m_goodsCount;
    long m_cameraEntityId;
    int m_scrollMax;
    float m_scroll;
    char m_fmtFortGarrison[TARGET_FORMAT_TEXT_CAPACITY];
    char m_fmtFortCannons[TARGET_FORMAT_TEXT_CAPACITY];
    char m_fmtFortDestruct[TARGET_FORMAT_TEXT_CAPACITY];
    char m_fmtFortLocation[TARGET_FORMAT_TEXT_CAPACITY];
    char m_fmtShipSkills[TARGET_FORMAT_TEXT_CAPACITY];
    char m_fmtShipDamage[TARGET_FORMAT_TEXT_CAPACITY];
    char m_fmtShipCrew[TARGET_FORMAT_TEXT_CAPACITY];
    char m_fmtShipRealShip[TARGET_FORMAT_TEXT_CAPACITY];
    char m_fmtShipBoat[TARGET_FORMAT_TEXT_CAPACITY];
    LOCALIZED_PATH *m_path;
    int m_superiorIdx;
    int m_fineIdx;
    int m_goodIdx;
    int m_ordinaryIdx;
    TARGET_SYSTEMDATA *m_items;
    dword m_showFlag;
    float m_scrollSpeed;
    dword m_stateA;
    dword m_stateB;
    dword unk_1C98;
    byte unk_1C9C[0x10];
    PANEL m_leftPanel;
    PANEL m_rightPanel;
    PANEL m_centerPanel;
    int m_panelTimer;
    long m_font;
};

extern "C" FILE *TARGET_FopenWrapper(const char *name, const char *mode);

#endif

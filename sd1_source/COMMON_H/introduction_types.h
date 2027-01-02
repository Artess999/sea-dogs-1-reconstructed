#ifndef _INTRODUCTION_TYPES_H_
#define _INTRODUCTION_TYPES_H_

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "d_types.h"
#include "font.h"
#include "path.h"
#include "ui_types.h"
#include "ui_controls.h"
#include "game_data.h"
#include "face.h"
#include "idf_reader.h"
#include "service.h"
#include "sound_api.h"
#include "api2d.h"
#include "entity.h"
#include "entity_base.h"
#include "message.h"
#include "vapi.h"

#include "world_data.h"

#define INTRODUCTION_LINE_ID_CAPACITY 1024
inline const char *WORLD_DATA::GetField(int recordIndex, const char *name)
{
    strcpy(m_scratch, g_strDefaultValue);
    const char *fieldValue = m_idf.FindField(recordIndex, name);
    if (!fieldValue)
        return m_scratch;
    return fieldValue;
}

struct INTRO_SIZE
{
    int width;
    int height;
};

#include "ui_2d.h"

#define INTRODUCTION_FACE_COUNT 5

#define INTRODUCTION_RECORD_NAME_CAPACITY 256
#define INTRODUCTION_FONT_NAME_CAPACITY 256
#define INTRODUCTION_TAB_EXPANSION_CAPACITY 4

class INTRODUCTION : public Entity, public ENTITY_BASE_FIELDS
{
public:
    INTRODUCTION()
    {
        m_font = 0;
        m_surfaceA = -1;
        m_surfaceB = -1;
        m_textBox = 0;
        m_wrapper = 0;
        m_api = 0;
        m_dispatch = 0;
        m_api2d = 0;
        m_renderApi = 0;
        m_sound = 0;
        m_textBuffer = 0;
        m_texture = -1;
        m_navId = 0;
        m_surfaceId = 0;
        m_recordName[0] = 0;
    }

    virtual ~INTRODUCTION();

    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long Realize(dword delta, long viewportCode);
    virtual long ProcessMessage(dword message, dword wParam, dword lParam);
    virtual long ProcessMessage(LPBYTE pData);

    int LoadConfig(int recordIndex);
    void LoadRecord(const char *name);
    char *LoadTextResource(const char *name);

    FONT *m_font;
    int m_surfaceA;
    int m_surfaceB;
    WORLD_DATA m_data;
    INTRO_SIZE m_size;
    CEdit *m_textBox;
    UI_2D *m_wrapper;
    VAPI *m_api;
    VAPI *m_dispatch;
    API2D *m_api2d;
    SERVICE *m_renderApi;
    SOUND_API *m_sound;
    dword unk_33938;
    int m_time2Shade;
    dword unk_33940;
    dword unk_33944;
    int m_pendingStop;
    int unk_3394C;
    RECT m_clientRect;
    dword m_lastTime;
    float m_scroll;
    float m_scrollDelay;
    float m_scaleX;
    float m_scaleY;
    char *m_textBuffer;
    int m_lineIds[INTRODUCTION_LINE_ID_CAPACITY];
    RECT m_rectA;
    RECT m_rectB;
    RECT m_rectC;
    char m_recordName[INTRODUCTION_RECORD_NAME_CAPACITY];
    dword m_delta;
    dword m_lastFrameTick;
    dword m_shade;
    TEXTURED_FACE m_faces[INTRODUCTION_FACE_COUNT];
    byte pad_34B54[0x20];
    float m_fade;
    float m_alpha;
    float m_baseAlpha;
    float m_lineSpeed;
    int m_state;
    long m_texture;
    float m_elapsed;
    float m_fracLeft;
    float m_fracRight;
    float m_fracBottom;
    float m_fracTop;
    float m_fadeA;
    float m_fadeB;
    float m_colA;
    float m_colB;
    char m_fontName[INTRODUCTION_FONT_NAME_CAPACITY];
    int m_fontSize;
    dword m_fontColor;
    byte pad_34CB8[4];
    int m_textX;
    int m_textY;
    dword m_navId;
    dword m_surfaceId;
};

const char *__fastcall FindMarker(const char *text, const char *marker);

void __fastcall RegisterApi2D(API2D *api2d);
void __fastcall SetCurrentSurface(dword surface);
void __stdcall SetRenderScale(float sx, float sy);
BOOL __fastcall GetCursorPoint(LPPOINT point);
void ReleaseSurfaces();
dword __fastcall CreateManagedSurface(RECT *rect);
void __fastcall ClipRects(RECT *srcRect, RECT *dstRect, RECT *clipRect);
int __fastcall BlitSurface(int destSurface, int srcImage, RECT *clipRect, int dx, int dy, int flags);
int __fastcall BlitRect(int destSurface, int srcSurface, RECT *rect, dword, dword, dword flags);
long __cdecl IntroDrawText(FONT *font, char *face, int size, int surface, int x, int y, char flags, char flags2,
                           COLORREF color, char *fmt, ...);
void __fastcall NullPathDtor(LOCALIZED_PATH *path);
extern "C" void __fastcall NullSub1(void *widget, dword user);

#endif

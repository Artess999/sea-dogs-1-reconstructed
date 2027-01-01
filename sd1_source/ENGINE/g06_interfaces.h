#ifndef _ENGINE_INTERFACES_H_
#define _ENGINE_INTERFACES_H_

#include <windows.h>
#undef DrawText
#include <string.h>
#include "d_types.h"
#include "ENGINE_SERVER_TYPES.h"
#include "g03_sound.h"
#include "g09_layer.h"
#include "g10_render3d.h"

class IDF;
class LAYER;

extern float g_f_negOne;
extern const float g_f_zero;
extern unsigned int g_gammaRamp[ENGINE_GAMMA_RAMP_ENTRIES];

struct _DDSURFACEDESC2;
struct MESSAGE;
struct ENGINE_SPRITE_INSTANCE;
struct ENGINE_TL_VERTEX;
struct ENGINE_MESH;
struct ENGINE_LAYER_NODE;
class ENGINE_ENTITY;
struct ENGINE_FONT_DATA;
class ENGINE_LIGHT_ITEM;
struct ENGINE_CAMERA_RECORD;
struct ENGINE_STREAM_PACKET;
struct ENGINE_SERVER_MESSAGE;
struct GeometryGroup;

class IEngineHook
{
public:
    virtual ~IEngineHook();

    virtual long Hook(long fileName)
    {
        return -1;
    }
};

class SERVER_HOOK_API : public IEngineHook
{
public:
    virtual long Hook(long fileName);
};

extern ENGINE *lpContext;
extern SERVER g_server;
extern GEOMETRY g_geometryCache;
extern ENGINE_FONT_MANAGER g_fontManager;
extern ENGINE_DATA_TABLE g_dataTable;
extern CSOUND g_sound;
extern LOG_OBJECT g_log;
extern LOG_OBJECT *g_logPointer;
extern dword g_lightCache;

extern dword g_controlFlags;
extern dword g_activeEntityId;
extern int g_debugLineHeight;
extern float g_sensitivity;
extern dword g_displaySizeA;
extern dword g_displaySizeB;
extern dword g_displayOtherA;
extern dword g_displayOtherB;
#define ENGINE_GLOBAL_VARS_COUNT 4
#define ENGINE_SOUND_VARS_COUNT 3

extern dword g_globalVars1[ENGINE_GLOBAL_VARS_COUNT];
extern dword g_soundVarsA[ENGINE_SOUND_VARS_COUNT];
extern dword g_soundVarsB[ENGINE_SOUND_VARS_COUNT];
extern ENGINE_MESSAGE_BUFFER g_defaultMessage;
extern word g_screenSaveBuffer[ENGINE_SCREEN_SAVE_CAPACITY];

extern void __cdecl Engine_Trace(void *server, const char *fmt, ...);

typedef void *(__fastcall *ENGINE_CTOR_FN)(void *);
void __stdcall VectorConstruct(void *base, dword stride, int elementCount, ENGINE_CTOR_FN ctor);
void Engine_NoOpA();
void Engine_NoOpB();

int __cdecl ApiBaseConSendMessage(API_BASE_CON *target, long message, long destination, long source,
                                  const char *format);

#endif

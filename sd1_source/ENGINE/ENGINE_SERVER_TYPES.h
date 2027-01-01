#ifndef _ENGINE_SERVER_TYPES_H_
#define _ENGINE_SERVER_TYPES_H_

#include <windows.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <string.h>
#include <objbase.h>
#include "d_types.h"
#include "engine_config.h"
#include "message.h"
#include "idf_reader.h"
#include "ENGINE_strings.h"
#include "g01_api_base.h"
#include "cvector.h"
#include "game_vector.h"
#include "g04_track.h"

#define ENGINE_FONT_VERTEX_COUNT 6
#define ENGINE_FONT_CAPACITY 256
#define ENGINE_SERVER_LAYER_CAPACITY 1024
#define ENGINE_CORE_INDEX_MAP_CAPACITY 1024
#define ENGINE_SERVER_MODULE_CAPACITY 1024
#define ENGINE_SERVER_DATA_CAPACITY 1024
#define ENGINE_TEXTURE_STAGE_COUNT 8
#define ENGINE_RENDER_CACHE_COLOR_COUNT 4

#define ENGINE_SYSTEM_MESSAGE_CAPACITY 256
#define ENGINE_FONT_GLYPH_COUNT 256
#define ENGINE_CLIP_VERTEX_CAPACITY 10
#define ENGINE_COLLISION_FACE_CAPACITY 1024
#define ENGINE_GEOM_LOD_COUNT 4
#define ENGINE_SERVER_LAYER_TABLE_COUNT 20
#define ENGINE_GEOMETRY_VERTEX_CAPACITY 32768
#define ENGINE_CLIPPED_VERTEX_CAPACITY 256
#define ENGINE_TRANSFORMED_VERTEX_CAPACITY 32768
#define ENGINE_SCREEN_VERTEX_CAPACITY 256
#define ENGINE_TIMING_COUNT 4
struct IDirectDraw4;
struct IDirectDrawSurface4;
struct IDirectDrawGammaControl;
struct IDirect3DTexture2;
struct ENGINE_SPRITE_INSTANCE;
struct IDirect3D3;
struct IDirect3DDevice3;
struct IDirect3DViewport3;
struct IDirectDrawClipper;
class FontTexturePage;
class PLAYER;

#define ENGINE_LAYER_LIST_CAPACITY 1024
#define ENGINE_GAMMA_RAMP_ENTRIES 16384
#define ENGINE_SCREEN_SAVE_CAPACITY 2048
#define ENGINE_MESSAGE_DATA_CAPACITY 16368
#define ENGINE_SERVER_NAME_CAPACITY 32
#define ENGINE_CORE_NAME_CAPACITY 32
#define ENGINE_GEOM_FILENAME_CAPACITY 256
#define ENGINE_INI_FILENAME_CAPACITY 264
#define ENGINE_MCI_ERROR_TEXT_CAPACITY 256
#define ENGINE_TEXTURE_NAME_CAPACITY 256
#define ENGINE_VECTOR_COMPONENT_COUNT 3
#define ENGINE_CAMERA_PARAM_COUNT 6
#define ENGINE_GEOM_SUBMESH_ZERO_BYTES 64
#define ENGINE_MATRIX3_DIMENSION 3
#define ENGINE_MATRIX3_ELEMENT_COUNT 9
#define ENGINE_COLLISION_TRANSFORM_ROW_COUNT 3
#define ENGINE_COLLISION_TRANSFORM_COLUMN_COUNT 4
#define ENGINE_COLLISION_PLANE_COUNT 3
#define ENGINE_CLIP_PLANE_COUNT 4
#define ENGINE_TRIANGLE_VERTEX_COUNT 3
#define ENGINE_MATRIX4_DIMENSION 4
#define ENGINE_MATRIX4_ELEMENT_COUNT 16
#define ENGINE_GDRAW_VERTEX_DWORD_COUNT 8

class ENGINE_BASE
{
public:
#ifdef SD1_INLINE_BASE_DESTRUCTORS
    virtual ~ENGINE_BASE()
    {
    }
#else
    virtual ~ENGINE_BASE();
#endif
    virtual dword InitBase(void *api);

    virtual dword f2(dword value)
    {
        return 0;
    }

    virtual dword Execute(dword DeltaTime)
    {
        return 0;
    }

    virtual long Realize(dword DeltaTime, long viewportCode)
    {
        return 0;
    }

    virtual dword ProcessMessage(LPBYTE pData)
    {
        return 0;
    }

    virtual dword ProcessMessage(dword iMsg, dword wParam, dword lParam)
    {
        return 0;
    }

    virtual dword LoadState(dword state)
    {
        return 0;
    }

    virtual dword CreateState(dword state, dword mode)
    {
        return 0;
    }
};

class ENGINE_API_OBJECT : public ENGINE_BASE
{
public:
    ENGINE_API_OBJECT();

    virtual ~ENGINE_API_OBJECT()
    {
    }

    virtual dword InitBase(void *api);
    virtual dword Execute(dword DeltaTime);
    virtual long Realize(dword DeltaTime, long viewportCode);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword cameraParamIndex, float cameraParamValue);
    virtual dword SetAllValues(float cameraPosX, float cameraPosY, float cameraPosZ, float cameraAngleX,
                               float cameraAngleY, float cameraAngleZ);

    dword m_id;
    dword m_serviceId;
    dword m_flags;
    int m_texture;
    dword m_unk_14;
    dword m_active;
    dword unk_1C;
    dword m_refId;
    dword unk_24;
    dword m_level;
    byte pad_02C[0x08];
    long m_linkId;
    byte pad_038[0x08];
    dword m_categoryFlags;
    byte pad_044[0x0C];
    PLAYER *m_owner;
    byte pad_054[0x28];
    dword unk_7C;
    byte pad_080[0x04];
    int m_matrix[16];
    byte pad_0C4[0x20];
    float unk_E4;
    byte pad_0E8[0x1C];
    dword m_angles[ENGINE_VECTOR_COMPONENT_COUNT];
    CVECTOR m_boundsB;
    CVECTOR m_boundsA;
    CVECTOR unk_128;
    float m_boundsRadius;
    dword m_unk_138;
    dword m_unk_13C;

    union
    {
        float m_cameraParams[ENGINE_CAMERA_PARAM_COUNT];

        struct
        {
            float m_cameraPosX;
            float m_cameraPosY;
            float m_cameraPosZ;
            float m_cameraAngleX;
            float m_cameraAngleY;
            float m_cameraAngleZ;
        };
    };

    dword m_endSceneCountdown;
    dword m_soundEnabled;
};

struct CSOUND_TIMER
{
    dword m_lastTick;
    dword m_prevTick;
    dword m_delta;
    dword m_lastSecondFrames;
    dword m_framesThisSecond;
    dword m_msThisSecond;
    dword m_totalMs;
    dword m_rolledOver;
    int m_scaleEnabled;
    float m_scale;

    CSOUND_TIMER();

    ~CSOUND_TIMER()
    {
    }

    dword Update();
};

struct SYSTEM_MESSAGE
{
    dword message;
    dword wParam;
    dword lParam;
};

struct SERVER_LAYER
{
    dword unk_00;
    byte unk_04[0x10];
    char name[ENGINE_SERVER_NAME_CAPACITY];
};

struct SERVER_MODULE
{
    HMODULE hModule;
    void *(*createProc)(int);
    char name[ENGINE_SERVER_NAME_CAPACITY];
    dword refCount;
};

struct SERVER_DATA
{
    char name[ENGINE_SERVER_NAME_CAPACITY];
    int refCount;
};

struct ENGINE_MESSAGE_BUFFER
{
    dword m_size;
    dword m_message;
    dword m_destination;
    dword m_source;
    byte m_data[ENGINE_MESSAGE_DATA_CAPACITY];
};

class SERVER_MOVIE_API_BASE
{
public:
    virtual ~SERVER_MOVIE_API_BASE()
    {
    }

    virtual dword PlayMovie(const char *fileName)
    {
        return -1;
    }
};

class SERVER_MOVIE_API : public SERVER_MOVIE_API_BASE
{
public:
    SERVER_MOVIE_API()
    {
    }

    virtual ~SERVER_MOVIE_API();
    virtual dword PlayMovie(const char *fileName);

    dword m_unk_04;
    dword m_monitorPage;
};

class LAYER;
class ENGINE_ENTITY;

class SERVER
{
public:
    SERVER_LAYER m_layersA[ENGINE_SERVER_LAYER_TABLE_COUNT];
    SERVER_LAYER m_layersB[ENGINE_SERVER_LAYER_TABLE_COUNT];

    int m_tableLayerCount;

    IDF m_idf;

    SERVER_MODULE m_modules[ENGINE_SERVER_MODULE_CAPACITY];

    SERVER_DATA m_data[ENGINE_SERVER_DATA_CAPACITY];
    HANDLE m_mutex;

    dword m_exitCode;

    int m_moduleCount;
    int m_dataCount;
    char m_coreName[ENGINE_CORE_NAME_CAPACITY];

    ENGINE_ENTITY *m_coreModule;

    HWND m_hwnd;
    CSOUND_TIMER m_frameTimer;
    CSOUND_TIMER m_secondaryTimer;

    dword m_deltaTime;

    dword m_unk_36B70;

    float m_timeScale;

    dword m_unk_36B78;

    dword m_quitFlag;

    SYSTEM_MESSAGE m_events[ENGINE_SYSTEM_MESSAGE_CAPACITY];

    int m_eventCount;

    ENGINE_MESSAGE_BUFFER m_defaultMessage;
    byte m_unk_3B784[0xC000];

    char *m_messageBuffer;

    int m_messageSize;

    ENGINE_CORE_API m_coreApi;
    ENGINE_2D_API m_render2dApi;
    ENGINE_SOUND_API m_soundApi;
    SERVER_MOVIE_API m_movieApi;

    int m_savedState;

    int m_objectCount;

    dword m_unk_477C4;
    dword m_unk_477C8;
    int m_messageAbort;
    ENGINE_CONFIG m_config;

    LAYER *m_layerPtrs[ENGINE_LAYER_LIST_CAPACITY];

    int m_coreIndexMap[ENGINE_CORE_INDEX_MAP_CAPACITY];

    int m_layerCount;

    HANDLE m_auxHandle;

    dword m_unk_498BC;

    dword m_frameFlags;

    dword m_cursorTexture;

    dword m_cursorMode;

    POINT m_cursorPos;
    POINT m_cursorCenter;
    POINT m_cursorSaved;
    dword m_timing[ENGINE_TIMING_COUNT];
    ENGINE_API_OBJECT m_api;

    dword m_restartRequested;

    dword m_overrideDelta;

    int m_overrideDeltaValue;

    dword m_unk_49A60;
    dword m_unk_49A64;
    dword m_currentLayerIndex;

    int m_loadedModules;

    int m_logLoading;

    dword m_frameActive;

    dword m_exclusiveLayerActive;

    dword m_savedCursorMode;
    SERVER();
    ~SERVER();

    MCIERROR PlayMovie(const char *fileName);
    dword ProcessSystemMessages_Direct(DWORD Msg, DWORD wParam, DWORD lParam);
    int HardwareRestart();
    int Init(HWND hwnd);
    void Realize();
    void Realize_Core();
    void Realize_Layers();
    void ProcessSystemMessages();
    void *Transfer_Message(MESSAGE *message);
    int ProcessMessages();
    int Execute();
    dword SetFrameFlags(dword flags);
    dword SetCursorValue(dword value);
    void SetupCursor(dword mode, POINT *pos);
    dword GetCursorValue();
    POINT *GetCursorPosPtr();
    void AppendTrace(const char *text);
    void NotifyExclusiveLayer();
    void SetSoundEnabled(dword enabled);

    void ChangeMode(const ENGINE_CONFIG *config, int directCopy);
    int Shutdown();
    int OpenResourceStub(int type, dword name);
    int LoadResourceByName(int type, const char *name);
    void ReleaseLoadedResource(void *resource);
    int SetErrorText(const char *text);

    int SetWorldState(int mode, int handle, int value);

    int QueueMessage(const void *message);
    int PushEvent(dword message, dword wParam, dword lParam);
    void *ProcessSystemMessage(MESSAGE *message);
    int CreateCore(const char *fileName);
    int GetCoreIndex(int handle);
    int GetCoreId(int handle);
    int DestroyCore(int handle);
    int IsCoreValid(int handle);
    int SetCoreState(int handle, int shareMode, int paused, int shareLimit);
    void *GetCoreVisual(int handle);
    int MoveCoreZOrder(int handle, int direction);
    void RenderCoreItem(int handle, int itemIndex);

    int LoadModule(const char *name);
    int RegisterData(const char *name);
    int OpenResourceByName(const char *moduleName, const char *dataName);
    int InvokeModuleCreate(dword handle);
    void ReleaseResource(dword handle);
    int GetResourceNames(dword handle, char **moduleName, char **dataName);
    void ReleaseModule(int index);
    void ReleaseModuleByName(const char *name);
    void UnloadByName(const char *argModule, const char *argData);
    int FindModule(const char *name);
    int FindResourceHandle(const char *argModule, const char *argData);
};

class LOG_BASE
{
public:
    virtual ~LOG_BASE()
    {
    }

    virtual void AppendTrace(const char *text)
    {
    }
};

class LOG_OBJECT : public LOG_BASE
{
public:
    LOG_OBJECT();
    virtual ~LOG_OBJECT();
    virtual void AppendTrace(const char *text);

    byte m_unk_004[0x1004];
};

typedef RECT_F ENGINE_GLYPH_BOUNDS;

struct ENGINE_FONT_DATA
{
    int m_glyphCount;
    ENGINE_GLYPH_BOUNDS m_glyphs[ENGINE_FONT_GLYPH_COUNT];
    byte m_charMap[ENGINE_FONT_GLYPH_COUNT];
    char m_fontName[MAX_PATH];
    char m_fileName[MAX_PATH];
    int m_textureHandle;
    int m_refCount;
    int m_fontHeight;
    int m_spacing;
};

struct ENGINE_GDRAW_VERTEX
{
    float m_x;
    float m_y;
    float m_z;
    float m_rhw;
    dword m_diffuse;
    dword m_specular;
    float m_u;
    float m_v;
};

#define ENGINE_FONT_LINE_START_CAPACITY 1024

class ENGINE_FONT_MANAGER
{
public:
    ENGINE_FONT_MANAGER();
    virtual ~ENGINE_FONT_MANAGER();

    ENGINE_FONT_DATA *GetFont(int index);
    int LoadFont(const char *name, const char *fileName);
    int DrawGlyphQuad(int fontIndex, float *position, unsigned char ch);
    int MeasureWord(int fontIndex, const char *text);
    int MeasureText(int fontIndex, const char *text);
    void DrawText(int fontIndex, float *rect, const char *text, int flags);
    int WrapText(int fontIndex, void **lineStarts, const char *text);

    ENGINE_FONT_DATA *m_fonts[ENGINE_FONT_CAPACITY];
    ENGINE_GDRAW_VERTEX m_vertices[ENGINE_FONT_VERTEX_COUNT];
    RECT_F m_tempRect;
    RECT_F m_glyphRect;
    RECT_F m_clipRect;
    int m_lineStarts[ENGINE_FONT_LINE_START_CAPACITY];
    float m_scaleX;
    float m_scaleY;
    dword m_unk_14FC;
};

#define ENGINE_FONT_PAGE_CAPACITY 256

class FontTextureCache
{
public:
    FontTextureCache *Initialize();
    dword SetDevice(IDirect3DDevice3 *device);
    void ReleaseAllPages();
    int LoadPage(const char *faceName, int number, int style);
    int SetCurrentPage(int index);
    void ReleasePage(int index);
    void SetPose(const RECT *clipRect);
    dword ApplyColor(byte red, byte green, byte blue);
    dword SetCurrentPageAux(dword value);
    dword GetCurrentPageFontHeight();
    dword MeasureCurrentText(byte *text);
    dword DrawCurrentPage(int x, int y, byte *text);

    int m_initialized;
    int m_current;
    IDirect3DDevice3 *m_device;
    FontTexturePage *m_pages[ENGINE_FONT_PAGE_CAPACITY];
    RECT m_clipRect;
    dword m_hasPose;
    dword m_unk_420;
};

class ENGINE_DATA_TABLE : public FontTextureCache
{
public:
    ENGINE_DATA_TABLE()
    {
        Initialize();
    }

    ~ENGINE_DATA_TABLE()
    {
    }
};

#pragma pack(push, 1)

struct ENGINE_FONT_COLOR_ENTRY
{
    byte m_bytes[6];
    int m_handle;

    int GetHandle() const
    {
        return m_handle;
    }

    void SetHandle(int handle)
    {
        m_handle = handle;
    }
};

#pragma pack(pop)

class ENGINE_RENDER_CACHE
{
public:
    ENGINE_RENDER_CACHE();
    ~ENGINE_RENDER_CACHE();
    int Load(const void *fontData);
    int AddColor(unsigned char red, unsigned char green, unsigned char blue, unsigned char fallbackRed,
                 unsigned char fallbackGreen, unsigned char fallbackBlue);
    int ResetColors();

    ENGINE_FONT_COLOR_ENTRY m_entries[ENGINE_RENDER_CACHE_COLOR_COUNT];
    int m_colorCount;
    int m_loaded;
    int m_header[5];
    RECT m_glyphRects[ENGINE_FONT_GLYPH_COUNT];
    const void *m_pixelData;
    int m_currentHandle;
    int m_lineHeight;
    int m_targetLayer;
    byte m_maxComponent;
    byte m_pad_1055[3];
};

typedef GeometryGroupMaterial ENGINE_GEOM_MATERIAL;

struct ENGINE_GEOM_RAW_VECTOR
{
    dword m_unk[3];
};

struct ENGINE_GEOM_SUBMESH
{
    dword m_animationKeyCount;
    int m_textureHandle;
    int m_vertexCount;
    dword m_indexCount;
    dword m_radius;
    ENGINE_GEOM_RAW_VECTOR m_center;
    dword m_flags;
    dword m_name;
    ENGINE_GEOM_MATERIAL m_material;
    void *m_subRecords;
    byte m_zero54[ENGINE_GEOM_SUBMESH_ZERO_BYTES];
};

struct ENGINE_GEOM_SUBHDR
{
    ENGINE_GEOM_RAW_VECTOR m_center;
    float m_scale;
    dword m_radius;
    dword m_materialIndex;
    int m_vertexCount;
    dword m_indexCount;
    dword m_flags;
    dword m_animationKeyCount;
    dword m_name;
};

struct ENGINE_GEOM_LOD
{
    dword m_submeshCount;
    dword m_maxAnimationKeyCount;
    dword m_totalSize;
    ENGINE_GEOM_SUBMESH *m_submeshes[1];

    ENGINE_GEOM_SUBMESH **Submeshes()
    {
        return m_submeshes;
    }

};

struct BspNode;

union ENGINE_GEOM_BSP
{
    LONG m_fileOffset;
    BspNode *m_root;
};

struct ENGINE_GEOM_BOUNDS
{
    CVECTOR m_extent;
    CVECTOR m_min;
    float m_radius;
};

struct ENGINE_GEOM_RECORD
{
    int m_animIndex;
    float m_animTime;
    ENGINE_GEOM_BOUNDS m_bounds;
    int m_lodCount;
    ENGINE_GEOM_LOD *m_lods[ENGINE_GEOM_LOD_COUNT];
    ENGINE_GEOM_BSP m_bsp;
    char m_fileName[ENGINE_GEOM_FILENAME_CAPACITY];
};

struct GeometryMesh;
struct ENGINE_GEOM_INSTANCE;

#define ENGINE_GEOM_RECORD_CAPACITY 4096

class GEOMETRY
{
public:
    GEOMETRY();
    ~GEOMETRY();
    int LoadFile(char *fname, long pos);
    BspNode *LoadGeometry(int model, HANDLE hFile);
    float TraceModel(int model, const float *start, const float *end, dword *objectIdOut, dword *groupOut,
                     dword *triangleOut, float *normalOut, dword flags, const dword *idList);
    char TraceMeshTriangles(const float *start, const float *end, int model);
    char TraceBsp(BspNode *node, const double *start, const double *end);
    char IntersectMesh(GeometryMesh *mesh, const float *start, const float *end);
    void DeleteRecord(int index);
    int GetFrameCount(int index);
    GeometryGroup *GetTrack(void **outVertices, void **outTriangles, int index, int subIndex);
    int GetAnimIndex(int index);
    int SetAnimIndex(int index, int newIndex);
    float GetAnimTime(int index);
    double ComputeAnimation(int index, float time);
    float GetBounds(int index, float *outA, float *outB);
    int DrawInstance(int modelHandle, int coreItemId);
    int DrawInstanceSimple(ENGINE_GEOM_INSTANCE *instance);
    int IsInstanceVisible(int modelHandle, int coreItemId);
    float GetInstanceDistance(int modelHandle, int coreItemId);
    int AnimateInstance(int modelHandle, int index);

    int m_count;
    int m_cacheLimit;
    ENGINE_GEOM_RECORD m_records[ENGINE_GEOM_RECORD_CAPACITY];
};

class ENGINE_INI_NAME
{
public:
    ENGINE_INI_NAME(const char *fileName);
    ~ENGINE_INI_NAME();
    int Parse(ENGINE_CONFIG *config);
    int Save(ENGINE_CONFIG *config);

    char m_fileName[ENGINE_INI_FILENAME_CAPACITY];
};

class ENGINE_MCI_VIDEO
{
public:
    ENGINE_MCI_VIDEO();
    ~ENGINE_MCI_VIDEO();

    void SetWnd(HWND hwnd);
    MCIERROR Play(const char *fileName);
    MCIERROR Stop();

    MCIDEVICEID m_device;
    dword m_closeParms;
    MCI_PLAY_PARMS m_play;
    MCI_OPEN_PARMSA m_open;
    MCI_ANIM_WINDOW_PARMSA m_window;
    MCI_ANIM_RECT_PARMS m_rect;
    MCI_BREAK_PARMS m_break;
    HWND m_hwnd;
    char m_errorText[ENGINE_MCI_ERROR_TEXT_CAPACITY];
    byte m_pad_15C[4];
};

struct ENGINE_GEOM_INSTANCE
{
    byte pad_00[0x0C];
    dword m_flags;
    int m_recordIndex;
    byte pad_14[0xB4 - 0x14];
    float m_posX;
    float m_posY;
    float m_posZ;
    byte pad_C0[0x120 - 0xC0];
    float m_zOffset;
    byte pad_124[0x134 - 0x124];
    float m_radius;
};

struct ENGINE_TL_VERTEX
{
    float x;
    float y;
    float z;
    float rhw;
    dword color0;
    dword color1;
    float u;
    float v;
};

struct ENGINE_MODEL_VERTEX
{
    float x;
    float y;
    float z;
    float m_normalX;
    float m_normalY;
    float m_normalZ;
    float u;
    float v;
    dword color0;
    dword color1;
};

struct ENGINE_MESH_TRIANGLE
{
    int index[3];
    int group;
};

struct ENGINE_MESH
{
    dword flags;
    ENGINE_MODEL_VERTEX *verts;
    ENGINE_MESH_TRIANGLE *tris;
    int vertCount;
    int triCount;
};

class ENGINE_RENDER_DEVICE
{
public:
    virtual int __stdcall Unk00() = 0;
    virtual int __stdcall Unk01() = 0;
    virtual int __stdcall Unk02() = 0;
    virtual int __stdcall Unk03() = 0;
    virtual int __stdcall Unk04() = 0;
    virtual int __stdcall Unk05() = 0;
    virtual int __stdcall Unk06() = 0;
    virtual int __stdcall Unk07() = 0;
    virtual int __stdcall Unk08() = 0;
    virtual int __stdcall Unk09() = 0;
    virtual int __stdcall Unk10() = 0;
    virtual int __stdcall Unk11() = 0;
    virtual int __stdcall Unk12() = 0;
    virtual int __stdcall Unk13() = 0;
    virtual int __stdcall Unk14() = 0;
    virtual int __stdcall Unk15() = 0;
    virtual int __stdcall Unk16() = 0;
    virtual int __stdcall Unk17() = 0;
    virtual int __stdcall Unk18() = 0;
    virtual int __stdcall Unk19() = 0;
    virtual int __stdcall Unk20() = 0;
    virtual int __stdcall Unk21() = 0;
    virtual int __stdcall SetRenderState(dword state, dword value) = 0;
    virtual int __stdcall Unk23() = 0;
    virtual int __stdcall Unk24() = 0;
    virtual int __stdcall Unk25() = 0;
    virtual int __stdcall Unk26() = 0;
    virtual int __stdcall Unk27() = 0;
    virtual int __stdcall DrawPrimitive(dword primitive, dword fvf, const void *vertices, dword count, dword flags) = 0;
};

class ENGINE_3D_RENDERER
{
public:
    void SetupCamera(float posX, float posY, float posZ, float angleX, float angleY, float angleZ);
    void UpdateCamera(float posX, float posY, float posZ, float angleX, float angleY, float angleZ);
    void ApplyCamera(float posX, float posY, float posZ, float angleX, float angleY, float angleZ, GAME_MATRIX *matrix,
                     int useMatrix);
    void DrawClippedPolygon(int textureId, const ENGINE_TL_VERTEX *verts, int mode);
    void DrawGridSprite(float x, float y, float z, float size, int layer, float alpha, int columns, int rows,
                        int frame);
    void DrawProjectedTriangles(const ENGINE_TL_VERTEX *verts, int textureId);
    int ClipPolygonVertices(ENGINE_TL_VERTEX *verts, const float *plane, float distance, int vertexCount);
    void DrawMesh(ENGINE_MESH *mesh);
    void ApplyTransform(const GAME_MATRIX *matrix);

    byte m_unk_0000[0x9C17C];
    ENGINE_RENDER_DEVICE *m_device;
    byte m_unk_9C180[0x9C1D8 - 0x9C180];
    double m_clipX[ENGINE_CLIP_VERTEX_CAPACITY];
    double m_clipY[ENGINE_CLIP_VERTEX_CAPACITY];
    double m_clipZ[ENGINE_CLIP_VERTEX_CAPACITY];
    float m_polyU[ENGINE_CLIP_VERTEX_CAPACITY];
    float m_polyV[ENGINE_CLIP_VERTEX_CAPACITY];
    dword m_polyColor0[ENGINE_CLIP_VERTEX_CAPACITY];
    dword m_polyColor1[ENGINE_CLIP_VERTEX_CAPACITY];
    int m_polyCount;
    dword m_lockedScreen;
    dword m_is565;
    float m_centerX;
    float m_centerY;
    float m_clipLeft;
    float m_clipRight;
    float m_clipTop;
    float m_clipBottom;
    float m_projScale;
    float m_orient[ENGINE_MATRIX3_ELEMENT_COUNT];
    dword m_unk_9C3B4;
    dword m_unk_9C3B8;
    int m_statVertices;
    CVECTOR m_frustum[4];
    int m_screenWidth;
    int m_screenHeight;
    int m_flags;
    int m_hwnd;
    float m_angleX;
    float m_angleY;
    float m_angleZ;
    float m_posX;
    float m_posY;
    float m_posZ;
    float m_cosY;
    float m_sinY;
    float m_cosX;
    float m_sinX;
    float m_cosZ;
    float m_sinZ;
    float m_cosNegY;
    float m_sinNegY;
    float m_cosNegX;
    float m_sinNegX;
    float m_cosNegZ;
    float m_sinNegZ;
    float m_projTan;
    float m_projAspect;
    float m_projInvTan;
    float m_projInvAspect;
    float m_view[ENGINE_MATRIX3_ELEMENT_COUNT];
    float m_cameraRotation[ENGINE_MATRIX3_DIMENSION][ENGINE_MATRIX3_DIMENSION];
    float m_cameraPosition[ENGINE_VECTOR_COMPONENT_COUNT];
};

struct CollisionObject
{
    byte m_unk_00[4];
    dword m_id;
    dword m_filterIdB;
    dword m_flags;
    int m_sectorIndex;
    byte m_unk_14[0x20];
    dword m_filterIdC;
    byte m_unk_38[0x4C];
    float m_rotation[ENGINE_COLLISION_TRANSFORM_ROW_COUNT][ENGINE_COLLISION_TRANSFORM_COLUMN_COUNT];
    float m_position[ENGINE_VECTOR_COMPONENT_COUNT];
    byte m_unk_C0[0x74];
    float m_radius;
};

struct CollisionMeshVertex
{
    float x;
    float y;
    float z;
    byte m_pad[28];
};

struct CollisionMesh
{
    byte m_unk_00[8];
    dword m_vertexCount;
    byte m_unk_0C[0x88];
    CollisionMeshVertex m_vertices[1];

    CollisionMeshVertex *VertexAt(unsigned short index)
    {
        return &m_vertices[index];
    }

    unsigned short *IndexArray()
    {
        return reinterpret_cast<unsigned short *>(m_vertices + m_vertexCount);
    }
};

#define ENGINE_COLLISION_MESH_CAPACITY 32768

struct CollisionMeshTable
{
    byte m_unk_00[0x0C];
    CollisionMesh *m_meshes[ENGINE_COLLISION_MESH_CAPACITY];
};

struct CollisionNode
{
    CollisionNode *m_left;
    CollisionNode *m_right;
    float m_plane[ENGINE_VECTOR_COMPONENT_COUNT];
    float m_planeDist;
    dword m_faces[ENGINE_COLLISION_FACE_CAPACITY];
};

struct CollisionSector
{
    byte m_unk_00[0x30];
    CollisionMeshTable *m_meshTable;
    byte m_unk_34[0x0C];
    CollisionNode *m_rootNode;
    byte m_unk_44[0x13C - 0x44];
};

enum
{
    COLLISION_HIT_CAPACITY = 1024
};

#define COLLISION_SECTOR_CAPACITY 1024

struct CollisionHit
{
    dword m_objectId;
    dword m_faceIndex;
};

struct CollisionQueryState
{
    float m_origin[ENGINE_VECTOR_COMPONENT_COUNT];
    byte m_pad_0C[0x0C];
    GAME_VECTOR m_corner0;
    byte m_pad_24[4];
    GAME_VECTOR m_corner1;
    byte m_pad_34[4];
    GAME_VECTOR m_corner2;
    byte m_pad_44[0x20];
    int m_scanStart;
    float m_slabWidth[ENGINE_VECTOR_COMPONENT_COUNT];
    byte m_pad_74[4];
    float m_planes[ENGINE_COLLISION_PLANE_COUNT][ENGINE_VECTOR_COMPONENT_COUNT];
    int m_hitCount;
    dword m_endMarker;
    dword m_flags;
    CollisionMesh **m_meshTable;
    byte m_pad_AC[0x0C];
    float m_transformedOrigin[ENGINE_VECTOR_COMPONENT_COUNT];
    float m_tolerance;
    GAME_VECTOR m_rotRow0;
    byte m_pad_D4[4];
    GAME_VECTOR m_rotRow1;
    byte m_pad_E4[4];
    GAME_VECTOR m_rotRow2;
    byte m_pad_F4[4];
    CollisionHit m_hits[COLLISION_HIT_CAPACITY];
    byte m_pad_20F8[4];
};

class CollisionWorld
{
public:
    void *TestObject(CollisionObject *obj);
    void *Query(int layerHandle, float *origin, float *angles, float *extents, int *outCount, int flags, int *handles);

    CollisionSector m_sectors[COLLISION_SECTOR_CAPACITY];
};

struct ENGINE_TEXTURE_DATA
{
    byte *m_pixels;
    int m_width;
    int m_height;
    int m_mipCount;
};

struct ENGINE_TEXTURE_ENTRY
{
    char m_name[ENGINE_TEXTURE_NAME_CAPACITY];
    int m_width;
    int m_height;
    int m_usage;
    int m_pixelFormat;
    int m_lastUsedFrame;
    ENGINE_TEXTURE_DATA *m_data;
    IDirectDrawSurface4 *m_surface;
    IDirect3DTexture2 *m_texture;
};

#pragma pack(push, 4)

#define ENGINE_TEXTURE_SLOT_CAPACITY 2048
#define ENGINE_TEXTURE_CAPACITY 2048
#define ENGINE_GLOBAL_PARAM_COUNT 76
#define ENGINE_SPRITE_CAPACITY 1024

class ENGINE
{
public:
    ENGINE();
    virtual ~ENGINE();
    virtual const char *SetDisplayMode(int mode, int width, int height, int depth, int flags, HWND hwnd);
    char *ResetDirect3D(int width, int height);
    void ShutdownDirect3D();
    void FlipToGDISurface();

    void RenderGeometry(int geometryIndex, int meshIndex, dword flags);
    void RenderClippedGeometry(int geometryIndex, int meshIndex, dword flags);
    int ClipPolygon();

    dword SendEntityCommand(dword vertices, int vertexCount, dword textureId);
    int BindTexture(int texIndex, int stage);

    void ReleaseLostTextures();
    int UpdateTextureCache();
    void *LockScreen(int *outPitch);
    int IsScreenFlipped();
    void UnlockScreen();
    int EnumerateDisplayDevices(char *namesBuffer);
    int ClearViewport();
    char *BeginFrame();
    int EndScene();
    void FlipFrame();
    void FlipFrameSimple();
    char *LoadSprite(int *outIndex, const char *fileName);
    char *CreateSprite(int *outIndex, const RECT *rect);
    void SetSpriteSystemLocked(int index, int locked);
    void ReleaseSprite(int index);
    RECT *GetSpriteRect(RECT *outRect, int index);
    int GetSpriteLineSize(int index);
    void DrawSpriteProjected(int index, float leftFrac, float topFrac, float rightFrac, int flags);
    dword DrawSpriteBlend(int destId, int srcId, RECT *destRect, RECT *srcRect, int flags);
    void DrawSpriteClipped(int srcId, RECT *destRect, RECT *srcRect, dword flags);
    int FillSprite(int index, dword color);
    void *SpriteLock(long id);
    int UnlockSprite(int index, int);
    void SetProjection(float fov, float width, float height, float centerX, float centerY);
    char *LoadTexture(const char *fileName, int *outIndex);
    void FreeTexture(int index);
    void *GetTextureInfo(int index, dword *outA, dword *outB, dword *outC);
    void TextureSlotUnused(int index);
    int BindTextureSlot(int slot, int textureIndex);
    void BlendRawSprite(int destId, int srcId, RECT *srcRect, RECT *destRect);
    char *SetRenderState(int state, dword value);
    int GetRenderState(int state, dword *out);
    int ReleaseSpriteDC(int index, HDC hdc);
    void *GetSpriteDC(int index);
    bool SetGlobalParam(int index, dword value, float secondTextureScale);
    int SetTextureStageState(dword stage, dword type, dword value);
    float *ProjectToScreen(const float *world, float *screen);
    float *UnprojectFromScreen(const float *screen, float *world);
    void SetGamma(float gamma);
    dword SetClipScaleB(dword value);
    void DrawSpriteQuads(int, int textureId, int gridWidth, int gridHeight, int spriteCount,
                         ENGINE_SPRITE_INSTANCE *sprites);
    int GetFreeVideoMemory();
    void InitTextureCache();
    int ReleaseTextures();
    int CreateTexture(char *uni_name, int, int width, int height, int format, int *outDataIndex);
    int CreateTexture(char *fname);
    struct _DDSURFACEDESC2 *GetTextureDesc(int index);

    byte m_unk_0004[0x0008];

    ENGINE_TEXTURE_ENTRY m_textureSlots[ENGINE_TEXTURE_SLOT_CAPACITY];

    int m_deviceCount;

    int m_textureTimeout;
    int m_textureStages[ENGINE_TEXTURE_STAGE_COUNT];

    int m_globalParams[ENGINE_GLOBAL_PARAM_COUNT];

    IDirectDraw4 *m_ddraw;
    IDirectDrawSurface4 *m_primarySurface;
    IDirectDrawSurface4 *m_renderSurface;
    IDirectDrawSurface4 *m_zbufferSurface;

    IDirectDrawGammaControl *m_gammaControl;

    ENGINE_TEXTURE_DATA m_textures[ENGINE_TEXTURE_CAPACITY];

    void *m_sprites[ENGINE_SPRITE_CAPACITY];

    dword m_spriteFlags[ENGINE_SPRITE_CAPACITY];

    dword m_spriteHeights[ENGINE_SPRITE_CAPACITY];
    dword m_spriteWidths[ENGINE_SPRITE_CAPACITY];
    IDirect3D3 *m_d3d;

    IDirect3DDevice3 *m_device;

    IDirect3DViewport3 *m_viewport;
    IDirectDrawClipper *m_clipper;
    dword m_vidMemCaps10002000Free;
    dword m_vidMemCaps1000Free;
    dword m_unk_9C190;
    GUID m_deviceGuids[4];
    char (*m_deviceNames)[256];
    double m_clipA[ENGINE_CLIP_VERTEX_CAPACITY];
    double m_clipB[ENGINE_CLIP_VERTEX_CAPACITY];
    double m_clipC[ENGINE_CLIP_VERTEX_CAPACITY];
    float m_clipU[ENGINE_CLIP_VERTEX_CAPACITY];
    float m_clipV[ENGINE_CLIP_VERTEX_CAPACITY];
    dword m_clipColor0[ENGINE_CLIP_VERTEX_CAPACITY];
    dword m_clipColor1[ENGINE_CLIP_VERTEX_CAPACITY];
    int m_clipCount;

    void *m_lockedScreen;

    dword m_is565;

    float m_centerX;
    float m_centerY;

    float m_clipLeft;
    float m_clipRight;
    float m_clipTop;
    float m_clipBottom;

    float m_projScale;

    byte m_pad_9C390[0x9C3BC - 0x9C390];

    dword m_processedTriangles;

    CVECTOR m_frustumPlane[4];

    int m_screenWidth;
    int m_screenHeight;

    dword m_flags;

    HWND m_hwnd;

    byte m_pad_9C400[0x9C40C - 0x9C400];

    float m_cameraX;
    float m_cameraY;
    float m_cameraZ;

    float m_invProj[6];
    byte m_pad_9C430[0x9C448 - 0x9C430];

    float m_tanHalfFov;
    float m_planeScaleB;
    float m_projInvTan;
    float m_planeInvB;

    float m_camMatrix[9];

    float m_cameraRotation[ENGINE_MATRIX3_DIMENSION][ENGINE_MATRIX3_DIMENSION];

    float m_cameraPosition[ENGINE_VECTOR_COMPONENT_COUNT];

    float m_gamma;

    ENGINE_DATA_TABLE m_dataTable;
};

#pragma pack(pop)

extern SERVER g_server;

#endif

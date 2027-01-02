#ifndef _VIDEOCAMERA_H_
#define _VIDEOCAMERA_H_

#include <windows.h>
#include <vfw.h>
#include "d_types.h"
#include "g04_track.h"
#include "camera.h"
#include "cvector.h"
#include "entity.h"
#include "game_entity.h"
#include "player_types.h"
#include "message.h"
#include "vapi.h"
#include "service.h"
#include "api2d.h"
#include "sound_api.h"

#define VIDEOCAMERA_HUD_TEXT_CAPACITY 64
#define VIDEOCAMERA_FILENAME_CAPACITY 256

#define VIDEOCAMERA_TARGET_CAPACITY 16
#define VIDEOCAMERA_GEOMETRY_VERTEX_FLOAT_STRIDE 10
#define VIDEOCAMERA_TRIANGLE_VERTEX_COUNT 3

class VIDEO_HUD
{
public:
    VIDEO_HUD();
    virtual ~VIDEO_HUD();

    void Tick(int delta);
    void InitFont(unsigned int width, unsigned int height);

    HFONT m_font;
    dword m_time;
    dword unk_0C;
    dword unk_10;
    dword unk_14;
    dword unk_18;
    dword unk_1C;
    dword unk_20;
    dword unk_24;
    dword unk_28;
    char m_framesText[VIDEOCAMERA_HUD_TEXT_CAPACITY];
    char m_sizeText[VIDEOCAMERA_HUD_TEXT_CAPACITY];
};

class VIDEO_AVI
{
public:
    VIDEO_AVI();
    virtual ~VIDEO_AVI();

    byte Open(char *filename, unsigned int width, unsigned int height, byte compress);
    void Close();
    void Frame(unsigned int *pixels, int pitch, int format);
    byte WriteFrame();

    byte m_compress;
    char pad_05[3];
    AVICOMPRESSOPTIONS m_opts;
    byte m_open;
    char pad_35[3];
    PAVIFILE m_file;
    PAVISTREAM m_stream;
    PAVISTREAM m_compressed;
    BITMAPINFOHEADER m_bih;
    dword m_frame;
    HGLOBAL m_hMem;
    unsigned char *m_buffer;
    int m_stride;
};

class VideoCamera : public GAME_ENTITY
{
public:
    VideoCamera();
    virtual ~VideoCamera();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    CVECTOR MoveTo(CVECTOR from, CVECTOR to);
    float Collide(dword handle, float **outVerts, dword **outIdx, float *point);

    float m_mouseSensitivity;
    long m_followEntityId;
    long m_targetEntityId;
    long m_attachEntityId;
    float m_cameraDistance;
    long m_targetIds[VIDEOCAMERA_TARGET_CAPACITY];
    byte m_mouseLookEnabled;
    byte m_attached;
    char pad_1AE[2];
    float m_distanceOffset;
    CVECTOR m_savedCameraPos;
    CVECTOR m_cameraPos;
    long m_targetMarkerId;
    float m_collisionOffset;
    float m_zoom;
    byte m_moveForward;
    byte m_moveBackward;
    char pad_1DA[2];
    dword m_inputFlags;
    byte m_positionInitialized;
    char pad_1E1[3];
    dword m_screenWidth;
    dword m_screenHeight;
    dword m_pitch;
    long m_bytesPerPixel;
    VIDEO_AVI m_writer;
    byte m_recording;
    char pad_271[3];
    VIDEO_HUD m_hud;
    char m_filename[VIDEOCAMERA_FILENAME_CAPACITY];
    VAPI *m_api;
    API2D *m_api2d;
    SERVICE *m_renderService;
    SOUND_API *m_soundService;
};

#endif

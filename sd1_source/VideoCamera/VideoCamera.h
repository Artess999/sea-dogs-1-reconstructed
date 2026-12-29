#ifndef _VIDEOCAMERA_H_
#define _VIDEOCAMERA_H_

#include <windows.h>
#include <vfw.h>
#include "d_types.h"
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



// The sea object reached through VAPI::v40; slot 11 (+0x2C) is WaveHeight.

// The mesh descriptor returned by SERVICE::GetTrack.
struct VIDEO_MESH_INFO
{
    dword m_unk_00;     // +0x00
    dword m_unk_04;     // +0x04
    int m_vertexCount;  // +0x08
    int triangleCount;  // +0x0C
};

// The GDI text overlay helper at object +0x274 (0xAC bytes).
class VIDEO_HUD
{
public:
    VIDEO_HUD();
    virtual ~VIDEO_HUD();

    void Tick(int delta);
    void InitFont(unsigned int width, unsigned int height);

    HFONT m_font;             // +0x04
    dword m_time;             // +0x08
    dword unk_0C;             // +0x0C
    dword unk_10;             // +0x10
    dword unk_14;             // +0x14
    dword unk_18;             // +0x18
    dword unk_1C;             // +0x1C
    dword unk_20;             // +0x20
    dword unk_24;             // +0x24
    dword unk_28;             // +0x28
    char m_framesText[0x40];  // +0x2C .. +0x6B
    char m_sizeText[0x40];    // +0x6C .. +0xAB
};

// The AVI writer at object +0x1F4 (0x7C bytes).
class VIDEO_AVI
{
public:
    VIDEO_AVI();
    virtual ~VIDEO_AVI();

    byte Open(char *filename, unsigned int width, unsigned int height, byte compress);
    void Close();
    void Frame(unsigned int *pixels, int pitch, int format);
    byte WriteFrame();

    byte m_compress;  // +0x04
    char pad_05[3];
    AVICOMPRESSOPTIONS m_opts;  // +0x08 .. +0x33
    byte m_open;                // +0x34
    char pad_35[3];
    PAVIFILE m_file;          // +0x38
    PAVISTREAM m_stream;      // +0x3C
    PAVISTREAM m_compressed;  // +0x40
    BITMAPINFOHEADER m_bih;   // +0x44 .. +0x6B
    dword m_frame;            // +0x6C
    HGLOBAL m_hMem;           // +0x70
    unsigned char *m_buffer;  // +0x74
    int m_stride;             // +0x78
};

// Typed cursor over the message payload starting at message->reserved.
// The shared entity base (same layout as the other modules' base class).

class VideoCamera : public GAME_ENTITY
{
public:
    virtual ~VideoCamera();
    virtual BOOL Init(void *api);
    virtual long Execute(dword delta);
    virtual long ProcessMessage(dword msg, dword wparam, dword lparam);
    virtual long ProcessMessage(LPBYTE pData);

    CVECTOR MoveTo(CVECTOR from, CVECTOR to);
    float Collide(dword handle, float **outVerts, dword **outIdx, float *point);

    float m_mouseSensitivity;   // +0x158
    long m_followEntityId;      // +0x15C
    long m_targetEntityId;      // +0x160
    long m_attachEntityId;      // +0x164
    float m_cameraDistance;     // +0x168
    long m_targetIds[16];       // +0x16C .. +0x1AB
    byte m_mouseLookEnabled;    // +0x1AC
    byte m_attached;            // +0x1AD
    char pad_1AE[2];            // +0x1AE .. +0x1AF
    float m_distanceOffset;     // +0x1B0
    CVECTOR m_savedCameraPos;   // +0x1B4 .. +0x1BF
    CVECTOR m_cameraPos;        // +0x1C0 .. +0x1CB
    long m_targetMarkerId;        // +0x1CC
    float m_collisionOffset;      // +0x1D0
    float m_zoom;                 // +0x1D4
    byte m_moveForward;           // +0x1D8
    byte m_moveBackward;          // +0x1D9
    char pad_1DA[2];              // +0x1DA .. +0x1DB
    dword m_inputFlags;           // +0x1DC
    byte m_positionInitialized;   // +0x1E0
    char pad_1E1[3];              // +0x1E1 .. +0x1E3
    dword m_screenWidth;          // +0x1E4
    dword m_screenHeight;         // +0x1E8
    dword m_pitch;                // +0x1EC
    long m_bytesPerPixel;         // +0x1F0
    VIDEO_AVI m_writer;         // +0x1F4 .. +0x26F
    byte m_recording;           // +0x270
    char pad_271[3];            // +0x271 .. +0x273
    VIDEO_HUD m_hud;            // +0x274 .. +0x31F
    char m_filename[0x100];     // +0x320 .. +0x41F
    VAPI *m_api;                // +0x420
    API2D *m_api2d;             // +0x424
    SERVICE *m_renderService;   // +0x428
    SOUND_API *m_soundService;  // +0x42C
};

#endif

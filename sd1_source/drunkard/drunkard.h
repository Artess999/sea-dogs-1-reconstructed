#ifndef _DRUNKARD_H_
#define _DRUNKARD_H_

#include <windows.h>
#include "d_types.h"
#include "game_data.h"
#include "idf.h"
#include "entity.h"
#include "message.h"
#include "vapi.h"

// drunkard.dll: tavern drunkard entity.  The 0x2333C-byte object is a
// multiple-inheritance class:
//   +0x000  DRUNKARD_MIDDLE (Entity -> shared 0x158 base -> 0x14-byte layer)
//   +0x16C  DRUNKARD_FILE   (IDF record file reader, 0x222C8 bytes)
//   +0x22434 DRUNKARD own state (animation table, queues, handles, buffers)

#define DRUNKARD_MAX_FIELDS 32
#define DRUNKARD_FIELD_SIZE 132
#define DRUNKARD_CACHE_SIZE 32
#define DRUNKARD_MAX_ANIMS 35

// One field of an animation-types IDF record (132 bytes).  The leading dword
// is stored in the record index table at +0x222B4; FindField locates the
// 64-byte name and returns the 64-byte value.
class DRUNKARD_FILE
{
public:
    DRUNKARD_FILE();
    virtual ~DRUNKARD_FILE();
    virtual BOOL Open(const char *filename);

    void Close();
    BOOL LoadIndex();
    BOOL LoadRecord(int index);
    const char *FindField(int record, const char *fieldName);

    dword m_header0;                               // +0x0004
    int m_recordCount;                             // +0x0008
    dword m_header2;                               // +0x000C
    dword m_fieldCount;                            // +0x0010
    IDF_FIELD m_fields[DRUNKARD_MAX_FIELDS];       // +0x0014 .. +0x1093
    dword m_cacheEnabled;                          // +0x1094
    int m_cacheCount;                              // +0x1098
    int m_cacheNext;                               // +0x109C
    dword m_cacheIds[DRUNKARD_CACHE_SIZE];         // +0x10A0 .. +0x111F
    IDF_CACHE_ENTRY m_cache[DRUNKARD_CACHE_SIZE];  // +0x1120 .. +0x2219F
    HANDLE m_hFile;                                // +0x221A0
    dword m_currentRecord;                         // +0x221A4
    dword unk_221A8;                               // +0x221A8
    char m_filename[MAX_PATH];                     // +0x221AC .. +0x222AF
    dword *m_offsets;                              // +0x222B0
    dword *m_sizes;                                // +0x222B4
    dword unk_222B8;                               // +0x222B8
    int m_lastFieldIndex;                          // +0x222BC
    dword unk_222C0[2];                            // +0x222C0 .. +0x222C7
};

// One animation-table entry (76 bytes) parsed from the character animation
// IDF file.  The matched 45x45 name table row index selects the slot; the
// file's "class" field is the selection weight.
struct DRUNKARD_ANIM
{
    char name[56];     // +0x00
    int start_action;  // +0x38
    int end_action;    // +0x3C
    dword unk_40;      // +0x40
    dword unk_44;      // +0x44
    int priority;      // +0x48
};

// Model/frame object returned through VAPI and the animation service.
struct DRUNKARD_FRAME
{
    byte unk_00[0x20];  // +0x00 .. +0x1F
    dword flags;        // +0x20
    char name[4];       // +0x24
};

// Typed cursor over the variable-length type 0x7E9 payload. The word view
// reads the leading length and the tail dwords; the byte view skips the
// variable-length model name between them.
union DRUNKARD_MESSAGE_CURSOR
{
    dword *words;
    byte *bytes;
};

// Model instance returned by VAPI::v40: flags at +0x0C, current render
// object at +0x10, animation outputs at +0x110..+0x150.

// The animation service object returned by VAPI::v59(VAPI::v50(2/3)).
class DRUNKARD_SERVICE
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual float v19(dword handle, float *out1, float *out2);  // +0x4C
    virtual int v20(dword handle);                              // +0x50
    virtual void *v21(void *a, void *b, dword c, dword d);      // +0x54
    virtual void s22();                                         // +0x58
    virtual float v23(dword handle, float value);               // +0x5C
};

// The shared 0x158-byte base prefix (same family as RAIN_BASE/FALL_BASE):
// nine Entity slots followed by the SetValue/SetAllValues pair.
class DRUNKARD_BASE : public Entity
{
public:
    DRUNKARD_BASE();

    virtual dword Init(void *api);
    virtual dword Execute(dword delta);
    virtual dword Realize(dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);
    virtual dword SetValue(dword index, float value);
    virtual dword SetAllValues(dword value0, dword value1, dword value2, dword value3, dword value4, dword value5);

    dword m_id;          // +0x004
    dword unk_08;        // +0x008
    dword m_flags;       // +0x00C
    long m_handle;       // +0x010 (ctor -1)
    dword unk_14;        // +0x014
    dword unk_18;        // +0x018 (ctor 1)
    byte unk_1C[0x24];   // +0x01C .. +0x03F
    dword unk_40;        // +0x040
    byte unk_44[0x38];   // +0x044 .. +0x07B
    dword unk_7C;        // +0x07C
    byte unk_80[4];      // +0x080 .. +0x083
    float m_matrix[16];  // +0x084 .. +0x0C3
    byte unk_C4[0x40];   // +0x0C4 .. +0x103
    dword unk_104[3];    // +0x104 .. +0x10F
    byte unk_110[0x30];  // +0x110 .. +0x13F

    union
    {
        float f[6];
        dword u[6];
    } m_values;  // +0x140 .. +0x157
};

// Intermediate derived class (vtable identical to the base); its 0x14 bytes
// move the second base to +0x16C.
class DRUNKARD_MIDDLE : public DRUNKARD_BASE
{
public:
    dword unk_158[5];  // +0x158 .. +0x16B
};

class DRUNKARD : public DRUNKARD_MIDDLE
{
public:
    virtual ~DRUNKARD()
    {
    }

    virtual dword Init(void *api);
    virtual dword f2(dword delta);
    virtual dword Execute(dword delta);
    virtual dword ProcessMessage(dword, dword, dword);
    virtual dword ProcessMessage(LPBYTE pData);

    void LoadAnimSet(const char *filename);

    DRUNKARD_FILE m_file;                       // +0x16C .. +0x22433
    VAPI *m_api;                                // +0x22434
    DRUNKARD_SERVICE *m_service;                // +0x22438
    dword m_accum;                              // +0x2243C
    dword m_modelHandle;                        // +0x22440
    dword m_animObject;                         // +0x22444
    dword unk_22448;                            // +0x22448
    dword m_frame;                              // +0x2244C
    dword m_frameEnd;                           // +0x22450
    byte unk_22454[0x0C];                       // +0x22454 .. +0x2245F
    GAME_TARGET *m_target;                      // +0x22460
    byte unk_22464[0x0C];                       // +0x22464 .. +0x2246F
    dword unk_22470;                            // +0x22470
    dword unk_22474;                            // +0x22474
    DRUNKARD_FRAME *m_btl1[5];                  // +0x22478 .. +0x2248B
    DRUNKARD_FRAME *m_btl2[5];                  // +0x2248C .. +0x2249F
    DRUNKARD_FRAME *m_mug1[5];                  // +0x224A0 .. +0x224B3
    DRUNKARD_FRAME *m_mug2[5];                  // +0x224B4 .. +0x224C7
    int m_btl1Count;                            // +0x224C8
    int m_btl2Count;                            // +0x224CC
    int m_mug1Count;                            // +0x224D0
    int m_mug2Count;                            // +0x224D4
    DRUNKARD_SERVICE *m_service2;               // +0x224D8
    dword unk_224DC;                            // +0x224DC
    dword unk_224E0;                            // +0x224E0 (Init -1)
    byte unk_224E4[8];                          // +0x224E4 .. +0x224EB
    DRUNKARD_ANIM m_anims[DRUNKARD_MAX_ANIMS];  // +0x224EC .. +0x22F4F
    byte unk_22F50[0x17C];                      // +0x22F50 .. +0x230CB
    int m_totalWeight;                          // +0x230CC
    dword m_queue[17];                          // +0x230D0 .. +0x23113 (indices 0..14 used)
    byte unk_23114[0x34];                       // +0x23114 .. +0x23147
    char m_slot;                                // +0x23148
    byte unk_23149[7];                          // +0x23149 .. +0x2314F
    dword unk_23150;                            // +0x23150
    byte unk_23154[0x18];                       // +0x23154 .. +0x2316B
    dword m_animHandle;                         // +0x2316C

    union
    {
        dword u;
        float f;
    } m_wordFloat;  // +0x23170

    byte unk_23174[8];               // +0x23174 .. +0x2317B
    dword unk_2317C;                 // +0x2317C
    byte unk_23180[4];               // +0x23180 .. +0x23183
    dword m_screenSize[2];           // +0x23184 .. +0x2318B
    DRUNKARD_FRAME *m_currentFrame;  // +0x2318C
    dword m_active;                  // +0x23190
    char m_modelName[0x50];          // +0x23194 .. +0x231E3
    char m_modelPath[0x50];          // +0x231E4 .. +0x23233
    dword m_mode;                    // +0x23234
    int m_prevChoice;                // +0x23238
    char m_animFile[0x100];          // +0x2323C .. +0x2333B
};

#endif

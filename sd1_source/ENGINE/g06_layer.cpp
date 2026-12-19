#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "g06_interfaces.h"

// ---------------------------------------------------------------------------
// Base interface destructor bodies (reference 0x411970, 0x411AC0, 0x411B20,
// 0x411BF0).  The scalar deleting destructors are compiler-generated.
// ---------------------------------------------------------------------------
IEngineApi::~IEngineApi()
{
}

IRenderApi::~IRenderApi()
{
}

ICoreApi::~ICoreApi()
{
}

ISoundApi::~ISoundApi()
{
}

// ---------------------------------------------------------------------------
// LAYER (reference constructor 0x411830, destructor 0x411C40, cleanup 0x411E40,
// buffer allocation 0x411D70, context setters 0x411CF0/0x411D10/0x411D50).
// ---------------------------------------------------------------------------
LAYER::LAYER()
{
    m_entityCount = 0;       // 0x3D2C
    m_unk3D34 = 10;          // 0x3D34

    for (int i = 0; i < 0x200; ++i)
        m_chains[i].m_unk0 = 0;

    m_unk183C = 0;
    m_unk1848 = -1;
    m_unk1840 = 0;
    m_unk1844 = 0;
    m_unk2050 = 0;
    m_unk2054 = 0;

    for (i = 0; i < 0x100; ++i)
    {
        m_hash[i].m_id = -1;
        m_hash[i].m_unk4 = 0;
    }
    m_unk2058 = -1;

    m_slots[0xFF].m_unkC = 0; // 0x3D1C
    for (i = 0; i < 0x100; ++i)
        m_slots[i].m_index = -1;

    for (i = 0; i < 0x20; ++i)
        m_unk2C7C[i] = 0;

    m_unkBDAC = -1;
    m_unkBDB0 = -1;

    m_unk2CFC = 0;
    m_pDefaultData = 0;
    for (i = 0; i < 6; ++i)
        m_unk2D04[i] = 0;
    m_pDefaultData = g_gammaRamp;

    m_unk3D40 = 0;
    m_unkBD50 = 0;
    m_unk3D3C = 0;
    m_pEntityFilter = 0;
    m_unk3D38 = 0;
    m_unkBD9C = 0;
    m_unkBDA0 = 0;
    m_unkBDA4 = 0;
    m_unkBDA8 = 0;
    m_unk3D44 = 0;
    m_unkBD98 = 0;
}

LAYER::~LAYER()
{
    Reset();

    if (m_pEntityList)
        free(m_pEntityList);
    m_pEntityList = 0;

    if (m_pEntityMap)
        free(m_pEntityMap);
    m_pEntityMap = 0;

    if (m_pNameMap)
        free(m_pNameMap);
    m_pNameMap = 0;
}

long LAYER::Reset()
{
    m_unk3D38 = 0;

    for (int i = 0; i < m_entityCount; ++i)
    {
        LAYER_OBJECT * obj = m_pEntityList[i];
        if (obj)
        {
            dword id = obj->m_id;
            m_api1.v09(obj);
            delete obj;
            m_pEntityList[i] = 0;
            m_api1.v04(id);
        }
    }
    m_entityCount = 0;

    if (m_pEntityFilter)
    {
        delete m_pEntityFilter;
        m_pEntityFilter = 0;
        m_api1.v03(&m_unkBD54[0], &m_unkBD54[0]);
    }

    for (i = 0; i < 0x200; ++i)
        m_chains[i].m_unk0 = 0;

    m_unk1848 = -1;
    memset(m_pEntityMap, 0xFF, 0xA000);
    m_unk183C = 0;
    m_unk1840 = 0;
    m_unk1844 = 0;
    m_unk3D34 = 10;

    for (i = 0; i < 0x20; ++i)
        m_unk2C7C[i] = 0;

    m_unk3D40 = 0;
    return 1;
}

int LAYER::AllocateBuffers()
{
    m_pEntityList = (LAYER_OBJECT **)malloc(0xA000);
    if (!m_pEntityList)
        return 0;

    m_pEntityMap = (int *)malloc(0xA000);
    if (!m_pEntityMap)
    {
        if (m_pEntityList)
            free(m_pEntityList);
        m_pEntityList = 0;
        return 0;
    }

    memset(m_pEntityMap, 0xFF, 0xA000);

    m_pNameMap = malloc(0xFFFF);
    if (!m_pNameMap)
    {
        if (m_pEntityList)
            free(m_pEntityList);
        m_pEntityList = 0;
        if (m_pEntityMap)
            free(m_pEntityMap);
        m_pEntityMap = 0;
        return 0;
    }
    return 1;
}

long LAYER::SetLayerRange(long a, long b)
{
    m_unkBD9C = a;
    m_unkBDA0 = b;
    return a;
}

int LAYER::Init(ENGINE_IDF * idf, long layerId, long layerIndex)
{
    m_pIdf = idf;
    m_unk3D3C = layerId;

    m_api1.m_nLayerIndex = layerIndex;
    m_api1.m_nLayerId = layerId;
    m_api2.m_nLayerIndex = layerIndex;
    m_api2.m_nLayerId = layerId;
    m_api3.m_nLayerIndex = layerIndex;
    m_api3.m_nLayerId = layerId;
    m_api4.m_nLayerIndex = layerIndex;
    m_api4.m_nLayerId = layerId;

    return AllocateBuffers();
}

void LAYER::SetLayerIndex(long index)
{
    m_api1.m_nLayerIndex = index;
    m_api2.m_nLayerIndex = index;
    m_api3.m_nLayerIndex = index;
    m_api4.m_nLayerIndex = index;
}

// ---------------------------------------------------------------------------
// Small server hook method (vtable 0x431CA8 slot 1, reference 0x4030D0).
// ---------------------------------------------------------------------------
long SERVER_HOOK_API::Hook(long a)
{
    return (long)g_server.PlayMovie((const char *)a);
}

// ---------------------------------------------------------------------------
// Misc helpers in the G06 slice.
// ---------------------------------------------------------------------------
void __stdcall VectorConstruct(void * base, dword stride, int count,
                               ENGINE_CTOR_FN ctor)
{
    if ((int)((dword)count - 1) < 0)
        return;
    int n = count;
    byte * p = (byte *)base;
    do
    {
        ctor(p);
        p += stride;
        --n;
    } while (n);
}

// ---------------------------------------------------------------------------
// G06 varargs trace stub (reference 0x410B70 is a bare ret).
// ---------------------------------------------------------------------------
void __cdecl Engine_Trace(void * server, const char * fmt, ...)
{
    (void)server;
    (void)fmt;
}

// ---------------------------------------------------------------------------
// G01 calls this free wrapper; the reference body is API_BASE_CON::v46.
// ---------------------------------------------------------------------------
int __cdecl ApiBaseConSendMessage(API_BASE_CON * target, long message,
                                  long destination, long source,
                                  const char * format)
{
    return target->v46(message, destination, source, (char *)format);
}

// ---------------------------------------------------------------------------
// G06-owned globals shared with G02/G01 and the wrapper bodies.
// ---------------------------------------------------------------------------
dword g_controlFlags;
dword g_activeEntityId;
byte  g_global7C87F4;
float g_sensitivity;
dword g_displaySizeA;
dword g_displaySizeB;
dword g_displayOtherA;
dword g_displayOtherB;
dword g_globalVars1[4];
dword g_soundVarsA[3];
dword g_soundVarsB[3];
byte  g_global7C54B4;
byte  g_global7C54C0;
byte  g_global7C54CC;
byte  g_global7C54D8;
byte  g_global7C54F8;
ENGINE_MESSAGE_BUFFER g_defaultMessage;
word  g_screenSaveBuffer[0x800];
float flt_4312A4 = -1.0f;

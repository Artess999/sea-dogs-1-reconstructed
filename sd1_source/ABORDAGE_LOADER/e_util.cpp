#include <windows.h>
#include "ABORDAGE_LOADER.h"

// Module initialised data, in reference .data order.
static long  g_extraHandle = -1;
static int   g_dead3000a = 3000;
static int   g_dead3000b = 3000;
static float g_scaleX = 1.0f;
static float g_scaleY = 1.0f;
static long  g_currentNode = -1;

// Module BSS.
static ABORDAGE_NODE_SERVICE * g_nodeApi;
static long g_handles[0x400];
static int  g_handleCount;

int __fastcall InitNodes(ABORDAGE_NODE_SERVICE * service)
{
    g_nodeApi = service;
    for (int i = 0; i < 0x400; ++i)
        g_handles[i] = -1234;
    return -1234;
}

void __fastcall SetCurrentNode(long handle)
{
    g_currentNode = handle;
}

void __stdcall SetScale(float sx, float sy)
{
    g_scaleX = sx;
    g_scaleY = sy;
}

BOOL __fastcall GetCursorPoint(LPPOINT lpPoint)
{
    return GetCursorPos(lpPoint);
}

void ReleaseNodes()
{
    for (int i = 0; i < g_handleCount; ++i)
    {
        if (g_handles[i] >= 0)
            g_nodeApi->ReleaseNode(g_handles[i]);
    }
    if (g_extraHandle >= 0)
        g_nodeApi->ReleaseNode(g_extraHandle);
    g_handleCount = 0;
}

long __fastcall AllocateNode(void * desc)
{
    long handle = g_nodeApi->CreateNode(desc);
    if (handle >= 0)
    {
        g_handles[g_handleCount] = handle;
        ++g_handleCount;
    }
    return handle;
}

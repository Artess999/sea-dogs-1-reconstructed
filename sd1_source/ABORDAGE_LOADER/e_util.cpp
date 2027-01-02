#include <windows.h>
#include "ABORDAGE_LOADER.h"

static long g_extraNodeHandle = -1;
static int unk_3000a = 3000;
static int unk_3000b = 3000;
static float g_scaleX = 1.0f;
static float g_scaleY = 1.0f;
static long g_currentNode = -1;

static API2D *g_nodeApi;

enum
{
    ABORDAGE_HANDLE_CAPACITY = 1024
};

static long g_handles[ABORDAGE_HANDLE_CAPACITY];
static int g_handleCount;

int __fastcall InitNodes(API2D *nodeApi)
{
    g_nodeApi = nodeApi;
    g_handleCount = 0;
    for (int handleIndex = 0; handleIndex < (int)(ABORDAGE_HANDLE_CAPACITY); ++handleIndex)
        g_handles[handleIndex] = -1234;
    return -1234;
}

void __fastcall SetCurrentNode(long handle)
{
    g_currentNode = handle;
}

void __stdcall SetScale(float scaleX, float scaleY)
{
    g_scaleX = scaleX;
    g_scaleY = scaleY;
}

BOOL __fastcall GetCursorPoint(LPPOINT cursorPoint)
{
    return GetCursorPos(cursorPoint);
}

void ReleaseNodes()
{
    if (g_nodeApi)
    {
        for (int handleIndex = 0; handleIndex < g_handleCount; ++handleIndex)
        {
            if (g_handles[handleIndex] >= 0)
            {
                g_nodeApi->ReleaseSprite((dword)g_handles[handleIndex]);
            }
        }
        if (g_extraNodeHandle >= 0)
        {
            g_nodeApi->ReleaseSprite((dword)g_extraNodeHandle);
        }
    }
    g_handleCount = 0;
}

long __fastcall AllocateNode(void *rect)
{
    if (!g_nodeApi)
    {
        return -1;
    }

    long handle = g_nodeApi->CreateSprite((RECT *)rect);
    if (handle >= 0)
    {
        if (g_handleCount >= (int)(ABORDAGE_HANDLE_CAPACITY))
        {
            g_nodeApi->ReleaseSprite((dword)handle);
            return -1;
        }
        g_handles[g_handleCount] = handle;
        ++g_handleCount;
    }
    return handle;
}

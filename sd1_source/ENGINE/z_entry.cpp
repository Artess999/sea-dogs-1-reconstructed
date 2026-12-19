#include <windows.h>
#include "ENGINE.h"

// Global indexed data file reader.  In the reference this subobject lives
// inside the engine server object; the partial scaffold keeps it as a global
// so the reconstructed methods are linked while the server is still pending.
ENGINE_IDF g_engineIdf;
ENGINE_API_OBJECT g_apiObject;
ENGINE_FONT_MANAGER g_fontManager;
ENGINE_CACHE g_geometryCache;
ENGINE_INI_NAME g_iniName("engine.ini");
ENGINE_MCI_VIDEO g_mciVideo;

// The reference WinMain is not reconstructed yet.  This placeholder only
// supplies the CRT entry root for the partial scaffold; it is not marked in
// the catalogue and must be replaced by the real ENGINE WinMain.
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine, int nCmdShow)
{
    return 0;
}

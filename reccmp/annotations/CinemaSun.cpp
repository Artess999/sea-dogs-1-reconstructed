// reccmp catalogue for CinemaSun.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py: the export, the CINEMASUN entity bodies, the
// folded Entity base bodies, the weather loader/apply helpers, and the CRT
// strtoul wrapper pulled into the module reachability set.

// FUNCTION: CinemaSun 0x10001000 SYMBOL
// ?CreateEntity@@YAPAVEntity@@XZ
// FUNCTION: CinemaSun 0x10001020 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: CinemaSun 0x10001030 SYMBOL
// ??_ECINEMASUN@@UAEPAXI@Z
// FUNCTION: CinemaSun 0x10001050 SYMBOL
// _DllMain@12
// FUNCTION: CinemaSun 0x10001070 SYMBOL
// ?Init@CINEMASUN@@UAEKPAX@Z
// FUNCTION: CinemaSun 0x10001100 SYMBOL
// ??1CINEMASUN@@UAE@XZ
// FUNCTION: CinemaSun 0x10001110 SYMBOL
// ?Init@Entity@@UAEKPAX@Z
// FUNCTION: CinemaSun 0x10001120 SYMBOL
// ?Execute@Entity@@UAEKK@Z
// FUNCTION: CinemaSun 0x10001130 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z
// FUNCTION: CinemaSun 0x10001140 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: CinemaSun 0x10001160 SYMBOL
// ?ProcessMessage@CINEMASUN@@UAEKPAE@Z
// FUNCTION: CinemaSun 0x100013f0 SYMBOL
// ?ProcessMessage@CINEMASUN@@UAEKKKK@Z
// FUNCTION: CinemaSun 0x10001400 SYMBOL
// ?Apply@CINEMASUN@@QAEXXZ
// FUNCTION: CinemaSun 0x10001920 SYMBOL
// ?Realize@CINEMASUN@@UAEJKJ@Z
// FUNCTION: CinemaSun 0x100019e0 SYMBOL
// ?Execute@CINEMASUN@@UAEKK@Z
// FUNCTION: CinemaSun 0x100019f0 SYMBOL
// ?LoadWeatherIni@CINEMASUN@@QAEXXZ
// FUNCTION: CinemaSun 0x10002ec5 SYMBOL
// _strtoul

// LIBRARY: CinemaSun 0x10002b90 SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: CinemaSun 0x10002b9e SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: CinemaSun 0x10002ba9 SYMBOL
// __fpmath
// LIBRARY: CinemaSun 0x10002bc1 SYMBOL
// __cfltcvt_init
// LIBRARY: CinemaSun 0x10002bfc SYMBOL
// __ftol
// LIBRARY: CinemaSun 0x10002c23 SYMBOL
// _strtod
// LIBRARY: CinemaSun 0x10002cbd SYMBOL
// _strtoxl
// LIBRARY: CinemaSun 0x10002edc SYMBOL
// __CRT_INIT@12
// LIBRARY: CinemaSun 0x10002f94 SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: CinemaSun 0x10003750 SYMBOL
// _strlen

// GLOBAL: CinemaSun 0x10008030
char g_coordinatorClass[12];
// GLOBAL: CinemaSun 0x1000803c
char g_coordinatorType[12];
// GLOBAL: CinemaSun 0x10008048
char g_sky[4];
// GLOBAL: CinemaSun 0x1000804c
char g_skyFormat[11];
// GLOBAL: CinemaSun 0x10008058
char g_skyAgain[4];
// GLOBAL: CinemaSun 0x1000805c
char g_sea[4];
// GLOBAL: CinemaSun 0x10008060
char g_model[6];
// GLOBAL: CinemaSun 0x10008068
char g_modelFormat[14];
// GLOBAL: CinemaSun 0x10008218
char g_weatherIni[21];
// GLOBAL: CinemaSun 0x100089c0
void * g_hInstance;
// GLOBAL: CinemaSun 0x100089c8
void * g_cinemaSun;
// GLOBAL: CinemaSun 0x100089cc
char g_defaultTexture[1];

// VTABLE: CinemaSun 0x100070a8
class CINEMASUN {};
// VTABLE: CinemaSun 0x100070cc
class Entity {};

// reccmp catalogue for SUN.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py plus the folded Entity base bodies and the CRT
// strtoul wrapper pulled into the module reachability set.

// FUNCTION: SUN 0x10001000 SYMBOL
// ?CreateEntity@@YAPAVEntity@@XZ
// FUNCTION: SUN 0x10001060 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z
// FUNCTION: SUN 0x10001070 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: SUN 0x10001080 SYMBOL
// ??_GEntity@@UAEPAXI@Z
// FUNCTION: SUN 0x100010a0 SYMBOL
// ?Init@Entity@@UAEKPAX@Z
// FUNCTION: SUN 0x100010b0 SYMBOL
// ?LoadState@Entity@@UAEKK@Z
// FUNCTION: SUN 0x100010c0 SYMBOL
// ?Init@SUN@@UAEKPAX@Z
// FUNCTION: SUN 0x100011e0 SYMBOL
// ?Realize@SUN@@UAEJKJ@Z
// FUNCTION: SUN 0x10001f00 SYMBOL
// ?Execute@SUN@@UAEKK@Z
// FUNCTION: SUN 0x10001fc0 SYMBOL
// ?LoadWeatherIni@SUN@@QAEXXZ
// FUNCTION: SUN 0x100031f0 SYMBOL
// ?UpdateWeather@SUN@@QAEXXZ
// FUNCTION: SUN 0x10003300 SYMBOL
// ?ProcessMessage@SUN@@UAEKPAE@Z
// FUNCTION: SUN 0x10003a71 SYMBOL
// _strtoul

// LIBRARY: SUN 0x10003600 SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: SUN 0x1000365e SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: SUN 0x1000360e SYMBOL
// __fpmath
// LIBRARY: SUN 0x10003669 SYMBOL
// _sprintf
// LIBRARY: SUN 0x100036bb SYMBOL
// _floor
// LIBRARY: SUN 0x1000378a SYMBOL
// _rand
// LIBRARY: SUN 0x100037a8 SYMBOL
// __ftol
// LIBRARY: SUN 0x100037cf SYMBOL
// _strtod
// LIBRARY: SUN 0x10003869 SYMBOL
// _strtoxl
// LIBRARY: SUN 0x10003a88 SYMBOL
// _ceil
// LIBRARY: SUN 0x10003b57 SYMBOL
// __CRT_INIT@12
// LIBRARY: SUN 0x10003c0f SYMBOL
// __DllMainCRTStartup@12
// LIBRARY: SUN 0x10005590 SYMBOL
// _strlen
// LIBRARY: SUN 0x10005e03 SYMBOL
// _DllMain@12
// LIBRARY: SUN 0x10006e30 SYMBOL
// _strcpy
// LIBRARY: SUN 0x10006e40 SYMBOL
// _strcat
// LIBRARY: SUN 0x100070c0 SYMBOL
// _memset

// STRING: SUN 0x1000b030
// "coordinator"
// STRING: SUN 0x1000b03c
// "coordinator"
// STRING: SUN 0x1000b048
// "sky"
// STRING: SUN 0x1000b04c
// "ffllllffff"
// STRING: SUN 0x1000b058
// "sky"
// STRING: SUN 0x1000b05c
// "sea"
// STRING: SUN 0x1000b060
// "l_flare"
// STRING: SUN 0x1000b068
// "lfff"
// STRING: SUN 0x1000b070
// "day:%lu, time:%f"
// STRING: SUN 0x1000b084
// "funder"
// STRING: SUN 0x1000b08c
// "__THE__NEXT__TIME__PERIOD__"
// STRING: SUN 0x1000b0a8
// "angle"
// STRING: SUN 0x1000b0b0
// "fog_color"
// STRING: SUN 0x1000b0bc
// "fog_max"
// STRING: SUN 0x1000b0c4
// "fog_density"
// STRING: SUN 0x1000b0d0
// "ambient"
// STRING: SUN 0x1000b0d8
// "ambient_spectrum"
// STRING: SUN 0x1000b0ec
// "sky_bright_area"
// STRING: SUN 0x1000b0fc
// "direct_spectrum"
// STRING: SUN 0x1000b10c
// "specular"
// STRING: SUN 0x1000b118
// "contrast"
// STRING: SUN 0x1000b124
// "sky_speed"
// STRING: SUN 0x1000b130
// "sky_fog_near"
// STRING: SUN 0x1000b140
// "sky_specular"
// STRING: SUN 0x1000b150
// "sky_fog_far"
// STRING: SUN 0x1000b15c
// "sky_color"
// STRING: SUN 0x1000b168
// "sky_tile"
// STRING: SUN 0x1000b174
// "sea_speed"
// STRING: SUN 0x1000b180
// "sea_amplitude"
// STRING: SUN 0x1000b190
// "sea_frequency"
// STRING: SUN 0x1000b1a0
// "water_transparency"
// STRING: SUN 0x1000b1b4
// "sea_tile"
// STRING: SUN 0x1000b1c0
// "sun_size"
// STRING: SUN 0x1000b1cc
// "moon_size"
// STRING: SUN 0x1000b1d8
// "moon_angle"
// STRING: SUN 0x1000b1e4
// "flags"
// STRING: SUN 0x1000b1ec
// "texture_sun"
// STRING: SUN 0x1000b1f8
// "texture_moon"
// STRING: SUN 0x1000b208
// "texture_sky"
// STRING: SUN 0x1000b214
// "texture_sea"
// STRING: SUN 0x1000b220
// "wind_speed"
// STRING: SUN 0x1000b22c
// "RESOURCE\\weather.ini"
// STRING: SUN 0x1000b244
// "sea_sector"
// GLOBAL: SUN 0x1000bef8
dword g_funderTime;
// GLOBAL: SUN 0x1000befc
char g_defaultTexture[1];

// VTABLE: SUN 0x1000a0c0
class SUN {};
// VTABLE: SUN 0x1000a0e4
class Entity {};

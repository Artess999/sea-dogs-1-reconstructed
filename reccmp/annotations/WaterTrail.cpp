// reccmp catalogue for WaterTrail.
// Nameref markers only: not compiled and in no project, so line data is untouched.
// Addresses are the reference image's. The module function set comes from
// tools/recon/ref_inventory.py (45 module bodies) plus the three scalar
// deleting destructors that IDA names with the CRT facet signature and the
// IDA-merged WATER_TRAIL constructor at 0x10003160 (split from CreateEntity).

// FUNCTION: WaterTrail 0x10001000 SYMBOL
// ??0WATER_TRAIL_BASE@@QAE@XZ
// FUNCTION: WaterTrail 0x10001050 SYMBOL
// ??_EWATER_TRAIL_BASE@@UAEPAXI@Z
// FUNCTION: WaterTrail 0x10001070 SYMBOL
// ?Init@Entity@@UAEKPAX@Z
// FUNCTION: WaterTrail 0x10001080 SYMBOL
// ?Realize@Entity@@UAEJKJ@Z
// FUNCTION: WaterTrail 0x10001090 SYMBOL
// ?ProcessMessage@Entity@@UAEKPAE@Z
// FUNCTION: WaterTrail 0x100010a0 SYMBOL
// ?ProcessMessage@Entity@@UAEKKKK@Z
// FUNCTION: WaterTrail 0x100010b0 SYMBOL
// ?Init@WATER_TRAIL_BASE@@UAEKPAX@Z
// FUNCTION: WaterTrail 0x100010c0 SYMBOL
// ?SetAllValues@WATER_TRAIL_BASE@@UAEKMMMMMM@Z
// FUNCTION: WaterTrail 0x10001110 SYMBOL
// ?SetValue@WATER_TRAIL_BASE@@UAEKKM@Z
// FUNCTION: WaterTrail 0x10001130 SYMBOL
// ?Execute@WATER_TRAIL_BASE@@UAEKK@Z
// FUNCTION: WaterTrail 0x10001140 SYMBOL
// ?Realize@WATER_TRAIL_BASE@@UAEJKJ@Z
// FUNCTION: WaterTrail 0x10001150 SYMBOL
// ??0WATER_TRAIL_CORE@@QAE@XZ
// FUNCTION: WaterTrail 0x100011a0 SYMBOL
// ??_GWATER_TRAIL_CORE@@UAEPAXI@Z
// FUNCTION: WaterTrail 0x100011e0 SYMBOL
// ??1WATER_TRAIL_CORE@@UAE@XZ
// FUNCTION: WaterTrail 0x10001210 SYMBOL
// ?Update@WATER_TRAIL_CORE@@QAEXKPAM0MMM@Z
// FUNCTION: WaterTrail 0x100015f0 SYMBOL
// ?Spawn@WATER_TRAIL_CORE@@QAEHHMMMMMMMM@Z
// FUNCTION: WaterTrail 0x10001690 SYMBOL
// ?Render@WATER_TRAIL_CORE@@QAEXPAVSERVICE@@MPAM@Z
// FUNCTION: WaterTrail 0x10001730 SYMBOL
// ?SetTrailOffset@WATER_TRAIL_CORE@@QAEXM@Z
// FUNCTION: WaterTrail 0x10001750 SYMBOL
// ?SetBaseSize@WATER_TRAIL_CORE@@QAEXM@Z
// FUNCTION: WaterTrail 0x10001780 SYMBOL
// ??0TRAIL_POINT@@QAE@XZ
// FUNCTION: WaterTrail 0x100017a0 SYMBOL
// ??_GTRAIL_POINT@@UAEPAXI@Z
// FUNCTION: WaterTrail 0x100017c0 SYMBOL
// ??1TRAIL_POINT@@UAE@XZ
// FUNCTION: WaterTrail 0x100017d0 SYMBOL
// ?Reset@TRAIL_POINT@@QAEHHMMMMMMMM@Z
// FUNCTION: WaterTrail 0x10001a80 SYMBOL
// ?Update@TRAIL_POINT@@QAEXM@Z
// FUNCTION: WaterTrail 0x10001ac0 SYMBOL
// ?Append@TRAIL_POINT@@QAEXPAVTRAIL_CORE_VERTEX@@PAHMPAM@Z
// FUNCTION: WaterTrail 0x10001c10 SYMBOL
// ??0TRAIL_PARTICLE@@QAE@XZ
// FUNCTION: WaterTrail 0x10001c40 SYMBOL
// ??_GTRAIL_PARTICLE@@UAEPAXI@Z
// FUNCTION: WaterTrail 0x10001c60 SYMBOL
// ??1TRAIL_PARTICLE@@UAE@XZ
// FUNCTION: WaterTrail 0x10001c70 SYMBOL
// ?Update@TRAIL_PARTICLE@@QAEXH@Z
// FUNCTION: WaterTrail 0x10001db0 SYMBOL
// ?Render@TRAIL_PARTICLE@@QAEXPAVSERVICE@@MPAM@Z
// FUNCTION: WaterTrail 0x10002130 SYMBOL
// ?BuildStrip@@YIHPAVTRAIL_PARTICLE@@0PAUTRAIL_MESH_VERTEX@@PAUTRAIL_FACE@@M@Z
// FUNCTION: WaterTrail 0x10002c50 SYMBOL
// ?CopyXYZ@TRAIL_CLIP_VERTEX@@QAEXABV1@@Z
// FUNCTION: WaterTrail 0x10002c70 SYMBOL
// ?Eval@TRAIL_LINE@@QBEMABVTRAIL_CLIP_VERTEX@@@Z
// FUNCTION: WaterTrail 0x10002c90 SYMBOL
// ?Eval@TRAIL_LINE@@QBEMMM@Z
// FUNCTION: WaterTrail 0x10002cb0 SYMBOL
// ?IntersectClipVertices@@YIXPBVTRAIL_CLIP_VERTEX@@0PAV1@@Z
// FUNCTION: WaterTrail 0x10002d10 SYMBOL
// ?ProjectVertexToLines@@YIXPBUTRAIL_MESH_VERTEX@@PAM111PBUTRAIL_LINE@@2@Z
// FUNCTION: WaterTrail 0x10002e00 SYMBOL
// ?ProjectVertexToEdges@@YIXPAUTRAIL_MESH_VERTEX@@PAVTRAIL_PARTICLE@@1@Z
// FUNCTION: WaterTrail 0x10002fa0 SYMBOL
// ?FinishVertexUV@@YIXPAUTRAIL_MESH_VERTEX@@PAVTRAIL_PARTICLE@@1@Z
// FUNCTION: WaterTrail 0x10002fe0 SYMBOL
// ?ClipPolygon@@YIEPAUTRAIL_LINE@@@Z
// FUNCTION: WaterTrail 0x10003140 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z
// FUNCTION: WaterTrail 0x10003160 SYMBOL
// ??0WATER_TRAIL@@QAE@XZ
// FUNCTION: WaterTrail 0x100031f0 SYMBOL
// ??_GWATER_TRAIL@@UAEPAXI@Z
// LIBRARY: WaterTrail 0x100040dd SYMBOL
// ??2@YAPAXI@Z
// LIBRARY: WaterTrail 0x100041a3 SYMBOL
// __DllMainCRTStartup@12
// FUNCTION: WaterTrail 0x10003240 SYMBOL
// ?Init@WATER_TRAIL@@UAEKPAX@Z
// FUNCTION: WaterTrail 0x10003330 SYMBOL
// ?ProcessMessage@WATER_TRAIL@@UAEKPAE@Z
// FUNCTION: WaterTrail 0x100034d0 SYMBOL
// ?Realize@WATER_TRAIL@@UAEJKJ@Z
// FUNCTION: WaterTrail 0x10003740 SYMBOL
// ?Execute@WATER_TRAIL@@UAEKK@Z
// FUNCTION: WaterTrail 0x100038a0 SYMBOL
// ?UpdateTrail@WATER_TRAIL@@QAEXK@Z
// FUNCTION: WaterTrail 0x10003d10 SYMBOL
// ?ResetTrail@WATER_TRAIL@@QAEXXZ

// LIBRARY: WaterTrail 0x10003e10 SYMBOL
// ??3@YAXPAX@Z
// LIBRARY: WaterTrail 0x10003e6b SYMBOL
// _rand
// LIBRARY: WaterTrail 0x10003e8c SYMBOL
// __ftol
// LIBRARY: WaterTrail 0x10003ec0 SYMBOL
// __CIpow
// LIBRARY: WaterTrail 0x10003ed9 SYMBOL
// _pow

// GLOBAL: WaterTrail 0x1000b030
int g_frothTexture;
// GLOBAL: WaterTrail 0x1000b034
char g_frothTextureName[9];
// GLOBAL: WaterTrail 0x1000b040
int g_trailTexture;
// GLOBAL: WaterTrail 0x1000b044
void * g_polyCur;
// GLOBAL: WaterTrail 0x1000b048
void * g_polyOut;
// GLOBAL: WaterTrail 0x1000b04c
char g_trailTextureName[9];
// GLOBAL: WaterTrail 0x1000b058
char g_coordinatorType[12];
// GLOBAL: WaterTrail 0x1000b064
char g_coordinatorClass[12];
// GLOBAL: WaterTrail 0x1000b070
char g_seaName[4];
// GLOBAL: WaterTrail 0x1000bb20
SEA_API *g_sea;
// GLOBAL: WaterTrail 0x1000bb24
dword g_unk_bb24;
// GLOBAL: WaterTrail 0x1000bb28
float g_lineB[3];
// GLOBAL: WaterTrail 0x1000bb34
int g_polyCount;
// GLOBAL: WaterTrail 0x1000bb38
char g_renderTriangles[0x3c000];
// GLOBAL: WaterTrail 0x10047b38
float g_edge2Line[3];
// GLOBAL: WaterTrail 0x10047b44
dword g_unk_47B44;
// GLOBAL: WaterTrail 0x10047b48
char g_indices[0x8000];
// GLOBAL: WaterTrail 0x1004fb48
float g_edge1Line[3];
// GLOBAL: WaterTrail 0x1004fb54
int g_candidates[8096];
// GLOBAL: WaterTrail 0x100579d4
float g_centerDistanceB;
// GLOBAL: WaterTrail 0x100579d8
float g_edgeLengthScale;
// GLOBAL: WaterTrail 0x100579dc
dword g_projectionMode;
// GLOBAL: WaterTrail 0x100579e0
float g_centerDistanceA;
// GLOBAL: WaterTrail 0x100579e4
dword g_unk_579E4;
// GLOBAL: WaterTrail 0x100579e8
char g_polyBufferA[0x140];
// GLOBAL: WaterTrail 0x10057b28
char g_polyBufferB[0x140];
// GLOBAL: WaterTrail 0x10057c68
float g_centerX;
// GLOBAL: WaterTrail 0x10057c6c
float g_centerZ;
// GLOBAL: WaterTrail 0x10057c70
float g_lineA[3];
// GLOBAL: WaterTrail 0x10057c7c
dword g_unk_57C7C;
// GLOBAL: WaterTrail 0x10057c80
char g_renderDesc[0x20];
// GLOBAL: WaterTrail 0x10057ca0
float g_trailMatrix[16];
// GLOBAL: WaterTrail 0x10057ce0
SEA_API *g_seaObject;
// GLOBAL: WaterTrail 0x10057ce4
void * g_colorPtr;
// GLOBAL: WaterTrail 0x10057ce8
char g_unk_57CE8[0x204];
// GLOBAL: WaterTrail 0x10057eec
char g_dropCandidate[1];

// VTABLE: WaterTrail 0x1000a0a0
// class WATER_TRAIL_BASE {};
// VTABLE: WaterTrail 0x1000a0cc
// class Entity {};
// VTABLE: WaterTrail 0x1000a0f0
// class WATER_TRAIL_CORE {};
// VTABLE: WaterTrail 0x1000a10c
// class TRAIL_POINT {};
// VTABLE: WaterTrail 0x1000a168
// class TRAIL_PARTICLE {};
// VTABLE: WaterTrail 0x1000a180
// class WATER_TRAIL {};

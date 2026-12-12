# Toolchain fingerprint (Rich header)

Local toolchain: c1/c1xx/c2 12.00.8168 (VS6 RTM), RTM VC98\LIB, link 6.00.8447, /ML.

Verdicts: `COMPILER-MATCH` (dominant compiler products 0x0a/0x0b, or 0x30/0x31 for
the Processor Pack, identical), `LIB-DIFF` (some library/build-step ids differ),
`MISMATCH` (a dominant compiler id is missing).
`entries` is the number of distinct comp.id keys; `ref-only`/`ours-only` list the
keys that are not shared. `no-build` means the analysis build does not exist yet.

| target | verdict | ref entries | ours entries | ref-only | ours-only |
|---|---|---:|---:|---|---|
| `ABORDAGE_LOADER` | no-build |  |  |  |  |
| `ACTION_EDITOR` | no-build |  |  |  |  |
| `ADDRESS_MAKER` | no-build |  |  |  |  |
| `AlphaBlender` | no-build |  |  |  |  |
| `animal` | no-build |  |  |  |  |
| `BALLISTIC` | no-build |  |  |  |  |
| `Binokular` | no-build |  |  |  |  |
| `Blood` | no-build |  |  |  |  |
| `Boarding` | no-build |  |  |  |  |
| `cam_twn` | no-build |  |  |  |  |
| `CAMERA_FOLLOW` | no-build |  |  |  |  |
| `CANCLOUDS` | no-build |  |  |  |  |
| `CANNON` | no-build |  |  |  |  |
| `CHARACTER_EDITOR` | no-build |  |  |  |  |
| `Cinema` | no-build |  |  |  |  |
| `CinemaSun` | no-build |  |  |  |  |
| `coordinator` | no-build |  |  |  |  |
| `CORE` | no-build |  |  |  |  |
| `DAMAGE` | no-build |  |  |  |  |
| `DemoLogic` | no-build |  |  |  |  |
| `DIALOG_EDITOR` | no-build |  |  |  |  |
| `DIALOG_TERMINAL` | no-build |  |  |  |  |
| `drunkard` | no-build |  |  |  |  |
| `exp_piece` | no-build |  |  |  |  |
| `EXPLOSION` | no-build |  |  |  |  |
| `EXPLOSION_X` | no-build |  |  |  |  |
| `Fakel` | no-build |  |  |  |  |
| `Fakel2` | no-build |  |  |  |  |
| `Fakels_Group` | no-build |  |  |  |  |
| `FALL` | no-build |  |  |  |  |
| `FANTOMS` | no-build |  |  |  |  |
| `FIRE` | no-build |  |  |  |  |
| `FIRE1` | no-build |  |  |  |  |
| `Fire2` | no-build |  |  |  |  |
| `Fire_Candle2` | no-build |  |  |  |  |
| `FirePlace2` | no-build |  |  |  |  |
| `Fish` | no-build |  |  |  |  |
| `FLAG` | no-build |  |  |  |  |
| `Fly` | no-build |  |  |  |  |
| `FORT` | no-build |  |  |  |  |
| `FORT_CANNON` | no-build |  |  |  |  |
| `FOUNTAIN` | no-build |  |  |  |  |
| `INTRODUCTION` | no-build |  |  |  |  |
| `INTRODUCTION_NEW` | no-build |  |  |  |  |
| `ISLAND` | no-build |  |  |  |  |
| `ITEM` | no-build |  |  |  |  |
| `l_flare` | no-build |  |  |  |  |
| `land_sector` | no-build |  |  |  |  |
| `Lightning` | no-build |  |  |  |  |
| `Linker` | no-build |  |  |  |  |
| `Make_Light` | no-build |  |  |  |  |
| `MAN` | no-build |  |  |  |  |
| `MAP` | no-build |  |  |  |  |
| `Marker` | no-build |  |  |  |  |
| `MENU` | no-build |  |  |  |  |
| `MESSAGE_TERMINAL` | no-build |  |  |  |  |
| `MODEL` | no-build |  |  |  |  |
| `MODULE_LOADER` | no-build |  |  |  |  |
| `NAVIGATOR` | no-build |  |  |  |  |
| `nsea` | no-build |  |  |  |  |
| `PLANE` | no-build |  |  |  |  |
| `PLAYER` | no-build |  |  |  |  |
| `QUEST_EDITOR` | no-build |  |  |  |  |
| `Rain` | no-build |  |  |  |  |
| `RANSACK` | no-build |  |  |  |  |
| `SAIL` | no-build |  |  |  |  |
| `sea` | no-build |  |  |  |  |
| `sea_sector` | no-build |  |  |  |  |
| `SHADER` | no-build |  |  |  |  |
| `Shadow` | no-build |  |  |  |  |
| `shelf` | no-build |  |  |  |  |
| `SHIP` | no-build |  |  |  |  |
| `SKIP_TIME` | no-build |  |  |  |  |
| `sky` | no-build |  |  |  |  |
| `Smoke` | no-build |  |  |  |  |
| `SPYGLASS` | no-build |  |  |  |  |
| `SQUAD_CONTROL` | no-build |  |  |  |  |
| `STATUS` | no-build |  |  |  |  |
| `SUN` | no-build |  |  |  |  |
| `tacticlogic` | no-build |  |  |  |  |
| `TARGET` | no-build |  |  |  |  |
| `TOOLS_LAUNCHER` | no-build |  |  |  |  |
| `TOOLS_SHIPEDITOR` | no-build |  |  |  |  |
| `TOOLS_TACTIC` | no-build |  |  |  |  |
| `Tornado` | no-build |  |  |  |  |
| `TOUCH` | LIB-DIFF | 7 | 6 | 0xb20ff | - |
| `TOWN` | no-build |  |  |  |  |
| `twn_fontoms` | no-build |  |  |  |  |
| `VideoCamera` | no-build |  |  |  |  |
| `WaterTrail` | no-build |  |  |  |  |
| `WS_BACKGROUND` | no-build |  |  |  |  |
| `WS_BUTTON` | no-build |  |  |  |  |
| `WS_EDITSTRING` | no-build |  |  |  |  |
| `WS_HMENU` | no-build |  |  |  |  |
| `WS_LIST` | no-build |  |  |  |  |
| `WS_PROGRESS` | no-build |  |  |  |  |
| `WS_SLIDER` | no-build |  |  |  |  |
| `WS_SPIN` | no-build |  |  |  |  |
| `WS_VCHECK` | no-build |  |  |  |  |
| `WS_VMENU` | no-build |  |  |  |  |
| `WS_VRADIO` | no-build |  |  |  |  |
| `WSPOPUP` | no-build |  |  |  |  |
| `XWINDOWS` | no-build |  |  |  |  |
| `zombi` | no-build |  |  |  |  |
| `ENGINE` | no-build |  |  |  |  |

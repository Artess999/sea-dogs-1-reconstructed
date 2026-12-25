# Toolchain fingerprint (Rich header)

Local toolchain: VS6 SP3 command line (c2 12.00.8447, c1/c1xx 12.00.8472)
+ RTM VC98\LIB, link 6.00.8447, /ML. `SD1_TC=rtm` selects the RTM
triplet for ENGINE/NAVIGATOR/RANSACK.

Verdicts: `COMPILER-MATCH` (dominant compiler products 0x0a/0x0b, or 0x30/0x31 for
the Processor Pack, identical), `LIB-DIFF` (some library/build-step ids differ),
`MISMATCH` (a dominant compiler id is missing).
`ref compiler` is every compiler build per compiler product in the reference
(`0x0a`/`0x0b` = VS98 C/C++, `0x30`/`0x31` = Processor Pack). `entries` is the
number of distinct comp.id keys; `ref-only`/`ours-only` list the keys that are not
shared, `count diffs` the keys linked a different number of times (the CRT object a
custom `DllMain` replaces shows up here, not above). `COUNT-DIFF` means the same
keys with different object counts. `no-build` means the analysis build does not
exist yet, so only the reference side is measured.

| target | verdict | ref compiler | ref entries | ours entries | ref-only | ours-only | count diffs (ref/ours) |
|---|---|---|---:|---:|---|---|---|
| `ABORDAGE_LOADER` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 63/50, 0xa1fe8 81/65, 0xb20ff 14/13, 0xc1c7b 3/0, 0x131f62 7/5 |
| `ACTION_EDITOR` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 49/48, 0xa1fe8 48/40, 0xc1c7b 1/0 |
| `ADDRESS_MAKER` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 43/42, 0xa1fe8 48/39, 0xc1c7b 1/0 |
| `AlphaBlender` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `animal` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `BALLISTIC` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 43/39, 0xa1fe8 46/43, 0xc1c7b 1/0 |
| `Binokular` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `Blood` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0xc1c7b 1/0 |
| `Boarding` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 55/53, 0xa1fe8 82/74, 0xc1c7b 1/0 |
| `cam_twn` | COUNT-DIFF | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | 0x10000 50/48, 0xa1fe8 66/53 |
| `CAMERA_FOLLOW` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 52/49, 0xa1fe8 71/58, 0xc1c7b 1/0 |
| `CANCLOUDS` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `CANNON` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 53/51, 0xa1fe8 74/72, 0xb20ff 7/6, 0xc1c7b 2/0, 0x131f62 5/3 |
| `CHARACTER_EDITOR` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 49/48, 0xa1fe8 51/43, 0xc1c7b 1/0 |
| `Cinema` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `CinemaSun` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 8 | 8 | - | - | - |
| `coordinator` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `CORE` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 66/65, 0xa1fe8 72/70, 0xb20ff 9/11, 0xc1c7b 1/0 |
| `DAMAGE` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 7 | 6 | 0xb20ff | - | 0xb1fe8 10/12, 0xb20ff 2/0 |
| `DemoLogic` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 9 | 8 | 0xc1c7b | - | 0x10000 50/49, 0xc1c7b 1/0, 0x131f62 5/3 |
| `DIALOG_EDITOR` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 48/42, 0xa1fe8 46/39, 0xc1c7b 1/0 |
| `DIALOG_TERMINAL` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 52/50, 0xa1fe8 73/64, 0xb20ff 5/6, 0xc1c7b 1/0 |
| `drunkard` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 48/47, 0xa1fe8 68/65, 0xc1c7b 1/0 |
| `exp_piece` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `EXPLOSION` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `EXPLOSION_X` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `Fakel` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `Fakel2` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `Fakels_Group` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `FALL` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `FANTOMS` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 50/49, 0xa1fe8 78/74, 0xc1c7b 2/0 |
| `FIRE` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `FIRE1` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `Fire2` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `Fire_Candle2` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `FirePlace2` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `Fish` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `FLAG` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `Fly` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `FORT` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 45/44, 0xc1c7b 1/0, 0x131f62 5/3 |
| `FORT_CANNON` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 49/46, 0xa1fe8 70/63, 0xc1c7b 1/0, 0x131f62 5/3 |
| `FOUNTAIN` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `INTRODUCTION` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 65/61, 0xa1fe8 81/67, 0xb20ff 14/10, 0xc1c7b 3/0 |
| `INTRODUCTION_NEW` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 65/61, 0xa1fe8 81/67, 0xb20ff 14/10, 0xc1c7b 3/0 |
| `ISLAND` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 50/48, 0xa1fe8 68/58, 0xc1c7b 1/0, 0x131f62 7/5 |
| `ITEM` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `l_flare` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `land_sector` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 60/56, 0xa1fe8 80/79, 0xb20ff 5/7, 0xc1c7b 1/0 |
| `Lightning` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `Linker` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `Make_Light` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `MAN` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 50/48, 0xa1fe8 77/74, 0xc1c7b 1/0 |
| `MAP` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 72/70, 0xa1fe8 86/82, 0xb20ff 17/22, 0xc1c7b 3/0 |
| `Marker` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `MENU` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 72/70, 0xa1fe8 84/80, 0xb20ff 23/31, 0xc1c7b 3/0 |
| `MESSAGE_TERMINAL` | COUNT-DIFF | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | 0x10000 76/74, 0xa1fe8 95/82 |
| `MODEL` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `MODULE_LOADER` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | 0xa1fe8 39/43 |
| `NAVIGATOR` | NO-RICH | 0x0a/8168, 0x0b/8168 | 7 | 0 | 0x10000, 0x41fe8, 0xa1fe8, 0xb1fe8, 0xc1c7b, 0xe1c83, 0x131f62 | - | 0x10000 58/0, 0x41fe8 1/0, 0xa1fe8 87/0, 0xb1fe8 16/0, 0xc1c7b 4/0, 0xe1c83 17/0, 0x131f62 5/0 |
| `nsea` | NO-RICH | 0x0a/8168, 0x0b/8168+8447 | 7 | 0 | 0x10000, 0x420ff, 0xa1fe8, 0xb1fe8, 0xb20ff, 0xe1c83, 0x131f62 | - | 0x10000 38/0, 0x420ff 1/0, 0xa1fe8 40/0, 0xb1fe8 3/0, 0xb20ff 3/0, 0xe1c83 10/0, 0x131f62 3/0 |
| `PLANE` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 46/45, 0xa1fe8 68/60, 0xc1c7b 1/0, 0x131f62 5/3 |
| `PLAYER` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 7 | 6 | 0xc1c7b | - | 0x10000 39/38, 0xa1fe8 39/43, 0xb1fe8 2/1, 0xc1c7b 1/0, 0x131f62 5/3 |
| `QUEST_EDITOR` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 50/49, 0xa1fe8 51/43, 0xc1c7b 1/0 |
| `Rain` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `RANSACK` | LIB-DIFF | 0x0a/8168, 0x0b/8168 | 7 | 6 | 0x41fe8, 0xc1c7b | 0x420ff | 0x10000 66/63, 0x41fe8 1/0, 0x420ff 0/1, 0xa1fe8 84/79, 0xc1c7b 3/0 |
| `SAIL` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 52/51, 0xc1c7b 1/0, 0x131f62 5/3 |
| `sea` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `sea_sector` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 47/46, 0xc1c7b 1/0, 0x131f62 5/3 |
| `SHADER` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `Shadow` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `shelf` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `SHIP` | NO-RICH | 0x0a/8168, 0x0b/8168+8447 | 8 | 0 | 0x10000, 0x420ff, 0xa1fe8, 0xb1fe8, 0xb20ff, 0xc1c7b, 0xe1c83, 0x131f62 | - | 0x10000 57/0, 0x420ff 1/0, 0xa1fe8 92/0, 0xb1fe8 10/0, 0xb20ff 9/0, 0xc1c7b 2/0, 0xe1c83 26/0, 0x131f62 5/0 |
| `SKIP_TIME` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 48/47, 0xa1fe8 69/60, 0xb20ff 4/6, 0xc1c7b 2/0, 0x131f62 5/3 |
| `sky` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `Smoke` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `SPYGLASS` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `SQUAD_CONTROL` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 55/54, 0xa1fe8 69/59, 0xb20ff 11/18, 0xc1c7b 1/0 |
| `STATUS` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 73/70, 0xa1fe8 86/81, 0xb20ff 20/17, 0xc1c7b 3/0 |
| `SUN` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `tacticlogic` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0xa1fe8 75/71, 0xc1c7b 1/0 |
| `TARGET` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 53/51, 0xa1fe8 81/76, 0xc1c7b 2/0 |
| `TOOLS_LAUNCHER` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `TOOLS_SHIPEDITOR` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 54/53, 0xa1fe8 91/86, 0xc1c7b 2/0, 0x131f62 5/3 |
| `TOOLS_TACTIC` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 51/49, 0xa1fe8 85/75, 0xc1c7b 2/0 |
| `Tornado` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `TOUCH` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `TOWN` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 66/63, 0xa1fe8 85/80, 0xb20ff 19/20, 0xc1c7b 3/0 |
| `twn_fontoms` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0xa1fe8 63/60, 0xc1c7b 1/0 |
| `VideoCamera` | COUNT-DIFF | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | 0x10000 68/64 |
| `WaterTrail` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `WS_BACKGROUND` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `WS_BUTTON` | COUNT-DIFF | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | 0x10000 40/39, 0xa1fe8 45/39 |
| `WS_EDITSTRING` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `WS_HMENU` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `WS_LIST` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `WS_PROGRESS` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `WS_SLIDER` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `WS_SPIN` | COUNT-DIFF | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | 0x10000 40/39, 0xa1fe8 45/39 |
| `WS_VCHECK` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `WS_VMENU` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `WS_VRADIO` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `WSPOPUP` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 61/51, 0xa1fe8 85/70, 0xc1c7b 2/0 |
| `XWINDOWS` | COMPILER-MATCH | 0x0a/8168, 0x0b/8168+8447 | 7 | 7 | - | - | - |
| `zombi` | LIB-DIFF | 0x0a/8168, 0x0b/8168+8447 | 8 | 7 | 0xc1c7b | - | 0x10000 49/48, 0xa1fe8 77/74, 0xc1c7b 1/0 |
| `ENGINE` | LIB-DIFF | 0x0a/8168, 0x0b/8168 | 10 | 7 | 0x0, 0x606b8, 0xc1c7b, 0x1d227e, 0x252233 | 0x606c7, 0x1923fa | 0x00000 5/0, 0x10000 119/116, 0x606b8 1/0, 0x606c7 0/1, 0xa1fe8 96/94, 0xb1fe8 44/52, 0xc1c7b 6/0, 0x1923fa 0/4, 0x1d227e 1/0, 0x252233 5/0 |

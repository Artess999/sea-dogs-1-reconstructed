# Reference blind-spot audit

Every reference procedure that is neither annotated nor already documented is
listed here and in `blind-spots.csv` (same directory).  A **blind spot** is an
IDA procedure start that no catalogue marker covers and no catalogue text
mentions; most are CRT/library residues or IDA fragments, but it is the
population that could hide a real function.

Re-run the audit with

```powershell
.venv-reccmp\Scripts\python.exe tools\recon\blindspots.py --all
```

which rewrites `reports/reccmp/blind-spots.{csv,md}` and this document.

# Reference blind-spot audit

This audit checks every procedure in `ref/rea/ida/<module>/procedures.json` against the markers and prose of `reccmp/annotations/<module>.cpp`. A procedure is **annotated** when a marker address lies in `[addr, addr+size)`; it is **documented-unannotated** when its address or IDA `sub_` name occurs anywhere in the catalogue text; everything else is a **blind spot**. The same report carries the Ghidra provider crosscheck, a neutral PE structural sweep, and an RTTI class-name crosscheck. Coverage gaps are checked separately.

## Totals

- Inventory procedures: **20669**
- Annotated: **10267** at the procedure start, **19** only through an interior marker
- Documented-unannotated: **137**
- Blind procedures: **10246** (**1468914** bytes) in 85 modules
- Coverage gaps that pass the literal filter: **94** (0 contain non-padding bytes)
- Modules with no blind procedure: **20** of 105

## Witnesses

- **IDA inventory:** 20,669 starts in `ref/rea/ida/<module>/procedures.json`.
- **Ghidra crosscheck:** 17,174 Ghidra procedures, 16,553 `same_start`, 3,748 IDA-only, **0 Ghidra-only** (asserted zero). The provider's IDA side has 31,825 rows; the extra rows are not used by the blind audit.
- **Exact IDA/Ghidra intersection:** 16,678 of 20,669 inventory starts (the provider `same_start` is 16,553; its IDA side includes a few thunks outside `procedures.json`).
- **IDA/Ghidra union:** 21,165 exact starts; 496 Ghidra starts are not exact IDA starts but lie inside IDA bodies, so the provider `ghidra_only` (a Ghidra start no IDA procedure covers) is zero.
- **Neutral PE structural sweep:** 3,915,776 `.text` bytes, 3,558,426 walked as instructions; 74,247 starts, 19,386 IDA starts reached at an instruction boundary, 19,146 IDA starts confirmed as structural starts; 249 starts outside every IDA interval (0 strong / 249 weak), 181 of them not mentioned in the catalogue and emitted as `structure-only` CSV rows; 306,651 unexplained `.text` bytes in 3,973 spans.
- **RTTI/type_info class witness:** 34 class names found in `.rdata`/`.data` descriptors; 9 have no catalogue mention.
- **Confirmed by four sources:** 7,719 inventory starts are listed by IDA, share the exact start with Ghidra, are reached as structural starts by the PE sweep, and are covered by a catalogue marker. The four records are independent: IDA, Ghidra, the format-only decoder, and the catalogue. The blind rows below fail the catalogue test by definition; 10,267 of 20,669 starts pass it, 16,678 pass the IDA+Ghidra test, and 19,146 pass the structural-start test.

## Per-module summary

| module | inventory | ann@start | ann@interior | documented | blind | blind bytes | gap rows | gap real |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| ABORDAGE_LOADER | 206 | 169 | 0 | 0 | 37 | 3257 | 1 | 0 |
| ACTION_EDITOR | 158 | 158 | 0 | 0 | 0 | 0 | 1 | 0 |
| ADDRESS_MAKER | 134 | 39 | 0 | 0 | 95 | 14754 | 1 | 0 |
| AlphaBlender | 146 | 44 | 0 | 0 | 102 | 16596 | 1 | 0 |
| BALLISTIC | 142 | 30 | 0 | 0 | 112 | 17399 | 2 | 0 |
| Binokular | 117 | 13 | 0 | 0 | 104 | 15964 | 0 | 0 |
| Blood | 131 | 29 | 0 | 0 | 102 | 16666 | 2 | 0 |
| Boarding | 330 | 315 | 0 | 15 | 0 | 0 | 0 | 0 |
| CAMERA_FOLLOW | 238 | 34 | 0 | 1 | 203 | 24125 | 2 | 0 |
| CANCLOUDS | 120 | 20 | 0 | 0 | 100 | 15852 | 0 | 0 |
| CANNON | 296 | 215 | 0 | 0 | 81 | 6019 | 3 | 0 |
| CHARACTER_EDITOR | 162 | 64 | 0 | 0 | 98 | 15625 | 1 | 0 |
| CORE | 319 | 253 | 0 | 0 | 66 | 5532 | 0 | 0 |
| Cinema | 268 | 258 | 0 | 1 | 9 | 119 | 0 | 0 |
| CinemaSun | 129 | 27 | 0 | 0 | 102 | 16079 | 1 | 0 |
| DAMAGE | 186 | 34 | 0 | 0 | 152 | 19789 | 1 | 0 |
| DIALOG_EDITOR | 122 | 25 | 0 | 0 | 97 | 15213 | 0 | 0 |
| DIALOG_TERMINAL | 201 | 61 | 0 | 1 | 139 | 23100 | 2 | 0 |
| DemoLogic | 249 | 32 | 0 | 0 | 217 | 26524 | 2 | 0 |
| ENGINE | 944 | 932 | 3 | 9 | 0 | 0 | 0 | 0 |
| EXPLOSION | 120 | 16 | 0 | 0 | 104 | 15964 | 0 | 0 |
| EXPLOSION_X | 139 | 33 | 0 | 0 | 106 | 16840 | 0 | 0 |
| FALL | 220 | 24 | 0 | 0 | 196 | 23810 | 1 | 0 |
| FANTOMS | 207 | 59 | 0 | 0 | 148 | 26185 | 2 | 0 |
| FIRE | 126 | 22 | 0 | 0 | 104 | 15964 | 0 | 0 |
| FIRE1 | 126 | 22 | 0 | 0 | 104 | 15964 | 1 | 0 |
| FLAG | 232 | 39 | 0 | 3 | 190 | 23505 | 0 | 0 |
| FORT | 174 | 32 | 0 | 0 | 142 | 19751 | 2 | 0 |
| FORT_CANNON | 225 | 50 | 0 | 0 | 175 | 23885 | 2 | 0 |
| FOUNTAIN | 140 | 38 | 0 | 0 | 102 | 16651 | 1 | 0 |
| Fakel | 125 | 22 | 0 | 0 | 103 | 15932 | 0 | 0 |
| Fakel2 | 125 | 21 | 0 | 0 | 104 | 15964 | 1 | 0 |
| Fakels_Group | 127 | 26 | 0 | 0 | 101 | 15853 | 1 | 0 |
| Fire2 | 125 | 21 | 0 | 0 | 104 | 15964 | 0 | 0 |
| FirePlace2 | 127 | 23 | 0 | 0 | 104 | 15964 | 1 | 0 |
| Fire_Candle2 | 128 | 24 | 0 | 0 | 104 | 15964 | 1 | 0 |
| Fish | 136 | 33 | 0 | 0 | 103 | 15932 | 2 | 0 |
| Fly | 126 | 23 | 0 | 0 | 103 | 15932 | 0 | 0 |
| INTRODUCTION | 246 | 243 | 1 | 2 | 0 | 0 | 0 | 0 |
| INTRODUCTION_NEW | 242 | 240 | 1 | 1 | 0 | 0 | 2 | 0 |
| ISLAND | 185 | 53 | 0 | 0 | 132 | 20577 | 2 | 0 |
| ITEM | 124 | 22 | 0 | 0 | 102 | 15909 | 1 | 0 |
| Lightning | 131 | 28 | 0 | 0 | 103 | 15941 | 1 | 0 |
| Linker | 124 | 21 | 0 | 0 | 103 | 15932 | 0 | 0 |
| MAN | 198 | 194 | 2 | 2 | 0 | 0 | 0 | 0 |
| MAP | 466 | 414 | 1 | 51 | 0 | 0 | 0 | 0 |
| MENU | 425 | 418 | 1 | 6 | 0 | 0 | 0 | 0 |
| MESSAGE_TERMINAL | 239 | 33 | 0 | 0 | 206 | 23110 | 4 | 0 |
| MODEL | 123 | 19 | 0 | 0 | 104 | 15964 | 0 | 0 |
| MODULE_LOADER | 119 | 16 | 0 | 0 | 103 | 15932 | 0 | 0 |
| Make_Light | 123 | 21 | 0 | 0 | 102 | 15909 | 0 | 0 |
| Marker | 129 | 26 | 0 | 0 | 103 | 15932 | 0 | 0 |
| NAVIGATOR | 278 | 276 | 1 | 1 | 0 | 0 | 0 | 0 |
| PLANE | 187 | 62 | 0 | 0 | 125 | 21606 | 1 | 0 |
| PLAYER | 108 | 108 | 0 | 0 | 0 | 0 | 0 | 0 |
| QUEST_EDITOR | 166 | 166 | 0 | 0 | 0 | 0 | 2 | 0 |
| RANSACK | 378 | 371 | 1 | 6 | 0 | 0 | 0 | 0 |
| Rain | 133 | 26 | 0 | 0 | 107 | 17152 | 1 | 0 |
| SAIL | 351 | 342 | 0 | 9 | 0 | 0 | 0 | 0 |
| SHADER | 126 | 23 | 0 | 0 | 103 | 15932 | 1 | 0 |
| SHIP | 396 | 387 | 0 | 9 | 0 | 0 | 0 | 0 |
| SKIP_TIME | 181 | 151 | 0 | 0 | 30 | 3084 | 2 | 0 |
| SPYGLASS | 126 | 24 | 0 | 0 | 102 | 15909 | 1 | 0 |
| SQUAD_CONTROL | 282 | 96 | 0 | 2 | 184 | 24698 | 0 | 0 |
| STATUS | 533 | 442 | 2 | 6 | 83 | 846 | 0 | 0 |
| SUN | 177 | 30 | 0 | 0 | 147 | 22693 | 0 | 0 |
| Shadow | 120 | 17 | 0 | 0 | 103 | 15932 | 0 | 0 |
| Smoke | 185 | 45 | 0 | 0 | 140 | 19647 | 3 | 0 |
| TARGET | 227 | 227 | 0 | 0 | 0 | 0 | 2 | 0 |
| TOOLS_LAUNCHER | 122 | 25 | 0 | 0 | 97 | 14814 | 0 | 0 |
| TOOLS_SHIPEDITOR | 321 | 321 | 0 | 0 | 0 | 0 | 2 | 0 |
| TOOLS_TACTIC | 207 | 207 | 0 | 0 | 0 | 0 | 1 | 0 |
| TOUCH | 117 | 20 | 0 | 0 | 97 | 14415 | 0 | 0 |
| TOWN | 392 | 386 | 1 | 5 | 0 | 0 | 0 | 0 |
| Tornado | 233 | 33 | 0 | 0 | 200 | 24105 | 3 | 0 |
| VideoCamera | 223 | 53 | 1 | 1 | 168 | 23211 | 3 | 0 |
| WSPOPUP | 212 | 57 | 0 | 0 | 155 | 25614 | 1 | 0 |
| WS_BACKGROUND | 145 | 30 | 0 | 1 | 114 | 16627 | 0 | 0 |
| WS_BUTTON | 123 | 26 | 0 | 0 | 97 | 14415 | 0 | 0 |
| WS_EDITSTRING | 146 | 29 | 1 | 1 | 115 | 16834 | 0 | 0 |
| WS_HMENU | 141 | 27 | 0 | 0 | 114 | 16627 | 1 | 0 |
| WS_LIST | 145 | 27 | 1 | 0 | 117 | 17112 | 2 | 0 |
| WS_PROGRESS | 142 | 25 | 0 | 0 | 117 | 17112 | 0 | 0 |
| WS_SLIDER | 146 | 29 | 0 | 0 | 117 | 17112 | 0 | 0 |
| WS_SPIN | 121 | 21 | 0 | 0 | 100 | 14900 | 0 | 0 |
| WS_VCHECK | 139 | 25 | 0 | 0 | 114 | 16627 | 0 | 0 |
| WS_VMENU | 139 | 24 | 1 | 0 | 114 | 16627 | 0 | 0 |
| WS_VRADIO | 139 | 25 | 0 | 0 | 114 | 16627 | 0 | 0 |
| WaterTrail | 255 | 54 | 0 | 0 | 201 | 24106 | 1 | 0 |
| XWINDOWS | 166 | 48 | 1 | 1 | 116 | 17105 | 2 | 0 |
| animal | 124 | 20 | 0 | 0 | 104 | 15964 | 0 | 0 |
| cam_twn | 196 | 32 | 0 | 0 | 164 | 21026 | 2 | 0 |
| coordinator | 223 | 28 | 0 | 0 | 195 | 23809 | 1 | 0 |
| drunkard | 183 | 41 | 0 | 0 | 142 | 24381 | 2 | 0 |
| exp_piece | 125 | 23 | 0 | 0 | 102 | 15909 | 0 | 0 |
| l_flare | 126 | 23 | 0 | 0 | 103 | 15932 | 0 | 0 |
| land_sector | 268 | 196 | 0 | 2 | 70 | 5857 | 3 | 0 |
| nsea | 177 | 177 | 0 | 0 | 0 | 0 | 1 | 0 |
| sea | 238 | 36 | 0 | 0 | 202 | 24254 | 2 | 0 |
| sea_sector | 167 | 23 | 0 | 0 | 144 | 23300 | 1 | 0 |
| shelf | 122 | 21 | 0 | 0 | 101 | 15853 | 1 | 0 |
| sky | 216 | 21 | 0 | 0 | 195 | 23809 | 1 | 0 |
| tacticlogic | 199 | 62 | 0 | 0 | 137 | 22851 | 3 | 0 |
| twn_fontoms | 173 | 48 | 0 | 0 | 125 | 20637 | 1 | 0 |
| zombi | 204 | 203 | 0 | 1 | 0 | 0 | 2 | 0 |
| **total** | **20669** | **10267** | **19** | **137** | **10246** | **1468914** | **94** | **0** |

### Ghidra and structural witnesses

| module | IDA inv | Ghidra | G-confirmed | G-IDA-only | G-Ghidra-only | .text | walked | struct starts | struct reached IDA | struct-only strong/weak | unexplained | spans |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| ABORDAGE_LOADER | 206 | 178 | 177 | 29 | 0 | 36864 | 34583 | 809 | 199 | 0/2 | 1727 | 39 |
| ACTION_EDITOR | 158 | 137 | 137 | 21 | 0 | 32768 | 31353 | 558 | 154 | 0/2 | 910 | 36 |
| ADDRESS_MAKER | 134 | 113 | 113 | 21 | 0 | 20480 | 19386 | 487 | 129 | 0/1 | 803 | 33 |
| AlphaBlender | 146 | 115 | 115 | 31 | 0 | 28672 | 23949 | 519 | 143 | 0/2 | 4297 | 32 |
| BALLISTIC | 142 | 112 | 112 | 30 | 0 | 24576 | 21648 | 508 | 136 | 0/2 | 2606 | 34 |
| Binokular | 117 | 101 | 101 | 16 | 0 | 20480 | 16878 | 449 | 113 | 0/1 | 3460 | 34 |
| Blood | 131 | 115 | 115 | 16 | 0 | 20480 | 19493 | 495 | 127 | 0/1 | 751 | 33 |
| Boarding | 330 | 300 | 273 | 57 | 0 | 57344 | 54923 | 1142 | 324 | 0/8 | 1346 | 40 |
| CAMERA_FOLLOW | 238 | 191 | 180 | 58 | 0 | 45056 | 42803 | 748 | 208 | 0/3 | 1904 | 51 |
| CANCLOUDS | 120 | 102 | 102 | 18 | 0 | 20480 | 18081 | 450 | 116 | 0/1 | 2233 | 33 |
| CANNON | 296 | 298 | 245 | 51 | 0 | 65536 | 60876 | 1106 | 293 | 0/2 | 3953 | 34 |
| CHARACTER_EDITOR | 162 | 134 | 134 | 28 | 0 | 32768 | 29732 | 570 | 157 | 0/1 | 2614 | 34 |
| CORE | 319 | 313 | 287 | 32 | 0 | 90112 | 86498 | 1449 | 315 | 0/12 | 2479 | 42 |
| Cinema | 268 | 232 | 231 | 37 | 0 | 45056 | 40844 | 936 | 266 | 0/3 | 3796 | 42 |
| CinemaSun | 129 | 111 | 111 | 18 | 0 | 24576 | 24098 | 529 | 125 | 0/2 | 321 | 32 |
| DAMAGE | 186 | 178 | 153 | 33 | 0 | 28672 | 27936 | 598 | 183 | 0/1 | 461 | 33 |
| DIALOG_EDITOR | 122 | 104 | 104 | 18 | 0 | 20480 | 18331 | 448 | 118 | 0/1 | 1932 | 34 |
| DIALOG_TERMINAL | 201 | 185 | 181 | 20 | 0 | 45056 | 41204 | 870 | 197 | 0/4 | 3330 | 36 |
| DemoLogic | 249 | 210 | 209 | 40 | 0 | 32768 | 31279 | 787 | 245 | 0/1 | 1255 | 35 |
| ENGINE | 944 | 653 | 576 | 0 | 0 | 196608 | 177537 | 2823 | 750 | 0/0 | 12796 | 163 |
| EXPLOSION | 120 | 102 | 102 | 18 | 0 | 20480 | 17114 | 436 | 117 | 0/1 | 3189 | 40 |
| EXPLOSION_X | 139 | 129 | 115 | 24 | 0 | 24576 | 21461 | 528 | 135 | 0/1 | 2692 | 33 |
| FALL | 220 | 130 | 128 | 92 | 0 | 32768 | 26633 | 638 | 154 | 0/1 | 5891 | 48 |
| FANTOMS | 207 | 184 | 183 | 24 | 0 | 45056 | 43289 | 920 | 204 | 0/2 | 1305 | 38 |
| FIRE | 126 | 103 | 103 | 23 | 0 | 20480 | 18144 | 455 | 123 | 0/1 | 2104 | 34 |
| FIRE1 | 126 | 104 | 104 | 22 | 0 | 20480 | 18389 | 465 | 123 | 0/1 | 1864 | 35 |
| FLAG | 232 | 142 | 140 | 92 | 0 | 36864 | 31073 | 666 | 167 | 0/3 | 5460 | 52 |
| FORT | 174 | 156 | 149 | 25 | 0 | 28672 | 24054 | 579 | 170 | 0/2 | 4357 | 37 |
| FORT_CANNON | 225 | 173 | 173 | 52 | 0 | 36864 | 33053 | 758 | 195 | 0/2 | 3394 | 42 |
| FOUNTAIN | 140 | 114 | 114 | 26 | 0 | 24576 | 20256 | 503 | 137 | 0/1 | 4050 | 35 |
| Fakel | 125 | 102 | 102 | 23 | 0 | 20480 | 17078 | 459 | 121 | 0/1 | 3185 | 32 |
| Fakel2 | 125 | 102 | 102 | 23 | 0 | 20480 | 17751 | 448 | 122 | 0/1 | 2477 | 33 |
| Fakels_Group | 127 | 105 | 105 | 22 | 0 | 20480 | 18130 | 455 | 123 | 0/1 | 2135 | 31 |
| Fire2 | 125 | 101 | 101 | 24 | 0 | 20480 | 17452 | 460 | 122 | 0/1 | 2823 | 35 |
| FirePlace2 | 127 | 104 | 104 | 23 | 0 | 20480 | 18431 | 458 | 124 | 0/1 | 1832 | 33 |
| Fire_Candle2 | 128 | 107 | 107 | 21 | 0 | 20480 | 17678 | 453 | 124 | 0/1 | 2571 | 33 |
| Fish | 136 | 119 | 119 | 17 | 0 | 20480 | 19392 | 475 | 132 | 0/1 | 872 | 32 |
| Fly | 126 | 104 | 104 | 22 | 0 | 20480 | 17724 | 448 | 122 | 0/1 | 2532 | 30 |
| INTRODUCTION | 246 | 210 | 209 | 37 | 0 | 49152 | 48021 | 947 | 241 | 0/3 | 315 | 33 |
| INTRODUCTION_NEW | 242 | 207 | 206 | 36 | 0 | 49152 | 47387 | 944 | 238 | 0/3 | 951 | 35 |
| ISLAND | 185 | 155 | 155 | 30 | 0 | 32768 | 29353 | 698 | 179 | 0/3 | 2929 | 39 |
| ITEM | 124 | 103 | 103 | 21 | 0 | 20480 | 17193 | 441 | 120 | 0/1 | 3063 | 31 |
| Lightning | 131 | 110 | 110 | 21 | 0 | 24576 | 20731 | 463 | 128 | 0/1 | 3607 | 33 |
| Linker | 124 | 102 | 102 | 22 | 0 | 20480 | 17057 | 457 | 120 | 0/1 | 3214 | 32 |
| MAN | 198 | 171 | 169 | 29 | 0 | 45056 | 41846 | 879 | 194 | 0/6 | 2794 | 36 |
| MAP | 466 | 462 | 361 | 105 | 0 | 106496 | 100840 | 1595 | 463 | 0/7 | 4026 | 39 |
| MENU | 425 | 327 | 327 | 98 | 0 | 102400 | 99715 | 1503 | 422 | 0/11 | 535 | 44 |
| MESSAGE_TERMINAL | 239 | 211 | 202 | 37 | 0 | 32768 | 28015 | 665 | 223 | 0/1 | 4420 | 45 |
| MODEL | 123 | 101 | 101 | 22 | 0 | 20480 | 16833 | 461 | 119 | 0/1 | 3468 | 34 |
| MODULE_LOADER | 119 | 100 | 100 | 19 | 0 | 20480 | 16825 | 451 | 115 | 0/1 | 3480 | 33 |
| Make_Light | 123 | 103 | 103 | 20 | 0 | 20480 | 17310 | 456 | 119 | 0/1 | 2967 | 33 |
| Marker | 129 | 111 | 111 | 18 | 0 | 20480 | 17437 | 461 | 126 | 0/1 | 2811 | 34 |
| NAVIGATOR | 278 | 235 | 234 | 44 | 0 | 77824 | 73911 | 1161 | 269 | 0/5 | 2998 | 38 |
| PLANE | 187 | 159 | 159 | 28 | 0 | 36864 | 32493 | 755 | 179 | 0/5 | 3912 | 39 |
| PLAYER | 108 | 98 | 98 | 10 | 0 | 20480 | 16038 | 434 | 103 | 0/1 | 4350 | 36 |
| QUEST_EDITOR | 166 | 140 | 140 | 26 | 0 | 36864 | 34337 | 627 | 162 | 0/2 | 2028 | 38 |
| RANSACK | 378 | 300 | 300 | 78 | 0 | 90112 | 85357 | 1339 | 374 | 0/6 | 3044 | 38 |
| Rain | 133 | 108 | 108 | 25 | 0 | 24576 | 20905 | 485 | 129 | 0/1 | 3440 | 30 |
| SAIL | 351 | 270 | 269 | 82 | 0 | 61440 | 57141 | 1015 | 325 | 0/3 | 3564 | 41 |
| SHADER | 126 | 102 | 102 | 24 | 0 | 20480 | 17814 | 460 | 122 | 0/1 | 2455 | 33 |
| SHIP | 396 | 296 | 275 | 121 | 0 | 106496 | 100570 | 1457 | 323 | 0/6 | 5265 | 53 |
| SKIP_TIME | 181 | 155 | 155 | 26 | 0 | 36864 | 35050 | 740 | 175 | 0/1 | 1409 | 37 |
| SPYGLASS | 126 | 103 | 103 | 23 | 0 | 20480 | 18603 | 467 | 122 | 0/1 | 1666 | 31 |
| SQUAD_CONTROL | 282 | 274 | 247 | 35 | 0 | 53248 | 49125 | 961 | 276 | 0/9 | 3334 | 44 |
| STATUS | 533 | 540 | 412 | 121 | 0 | 114688 | 108845 | 1696 | 531 | 0/6 | 3697 | 37 |
| SUN | 177 | 157 | 157 | 20 | 0 | 36864 | 34306 | 748 | 173 | 0/4 | 2372 | 35 |
| Shadow | 120 | 102 | 102 | 18 | 0 | 20480 | 17291 | 451 | 117 | 0/1 | 3014 | 34 |
| Smoke | 185 | 163 | 160 | 25 | 0 | 28672 | 25078 | 576 | 182 | 0/2 | 3230 | 35 |
| TARGET | 227 | 193 | 193 | 34 | 0 | 49152 | 44985 | 954 | 224 | 0/3 | 3582 | 34 |
| TOOLS_LAUNCHER | 122 | 103 | 103 | 19 | 0 | 20480 | 17822 | 461 | 118 | 0/4 | 2476 | 34 |
| TOOLS_SHIPEDITOR | 321 | 222 | 220 | 101 | 0 | 57344 | 50189 | 1117 | 254 | 0/2 | 6529 | 52 |
| TOOLS_TACTIC | 207 | 185 | 185 | 22 | 0 | 49152 | 44526 | 909 | 203 | 0/3 | 4069 | 34 |
| TOUCH | 117 | 100 | 100 | 17 | 0 | 20480 | 16786 | 445 | 113 | 0/1 | 3529 | 32 |
| TOWN | 392 | 314 | 314 | 78 | 0 | 102400 | 97495 | 1423 | 389 | 0/7 | 2948 | 37 |
| Tornado | 233 | 144 | 142 | 91 | 0 | 32768 | 25248 | 636 | 167 | 0/1 | 7196 | 48 |
| VideoCamera | 223 | 165 | 165 | 58 | 0 | 36864 | 34889 | 762 | 198 | 0/4 | 1576 | 41 |
| WSPOPUP | 212 | 189 | 189 | 23 | 0 | 36864 | 34171 | 850 | 207 | 0/3 | 2244 | 35 |
| WS_BACKGROUND | 145 | 127 | 127 | 18 | 0 | 24576 | 22970 | 560 | 141 | 0/4 | 1355 | 35 |
| WS_BUTTON | 123 | 104 | 104 | 19 | 0 | 20480 | 18829 | 454 | 120 | 0/2 | 1446 | 32 |
| WS_EDITSTRING | 146 | 125 | 125 | 21 | 0 | 24576 | 22483 | 558 | 143 | 0/3 | 1855 | 36 |
| WS_HMENU | 141 | 122 | 122 | 19 | 0 | 24576 | 21364 | 531 | 137 | 0/2 | 3018 | 34 |
| WS_LIST | 145 | 128 | 127 | 18 | 0 | 28672 | 24837 | 575 | 141 | 0/2 | 3617 | 34 |
| WS_PROGRESS | 142 | 123 | 123 | 19 | 0 | 24576 | 20803 | 513 | 138 | 0/1 | 3539 | 29 |
| WS_SLIDER | 146 | 127 | 127 | 19 | 0 | 24576 | 21800 | 528 | 143 | 0/1 | 2522 | 32 |
| WS_SPIN | 121 | 103 | 103 | 18 | 0 | 20480 | 18395 | 451 | 117 | 0/1 | 1910 | 31 |
| WS_VCHECK | 139 | 121 | 121 | 18 | 0 | 24576 | 21472 | 523 | 135 | 0/2 | 2933 | 32 |
| WS_VMENU | 139 | 121 | 120 | 19 | 0 | 24576 | 21376 | 532 | 136 | 0/2 | 3021 | 34 |
| WS_VRADIO | 139 | 121 | 121 | 18 | 0 | 24576 | 21397 | 522 | 136 | 0/2 | 2970 | 32 |
| WaterTrail | 255 | 162 | 160 | 95 | 0 | 36864 | 32736 | 724 | 189 | 0/1 | 3609 | 48 |
| XWINDOWS | 166 | 142 | 141 | 25 | 0 | 32768 | 29852 | 645 | 162 | 0/5 | 2517 | 37 |
| animal | 124 | 102 | 102 | 22 | 0 | 20480 | 17595 | 449 | 120 | 0/1 | 2684 | 32 |
| cam_twn | 196 | 175 | 160 | 36 | 0 | 32768 | 28329 | 634 | 189 | 0/1 | 4156 | 38 |
| coordinator | 223 | 134 | 130 | 93 | 0 | 28672 | 23489 | 666 | 158 | 0/1 | 4812 | 54 |
| drunkard | 183 | 155 | 155 | 28 | 0 | 32768 | 31332 | 755 | 178 | 0/2 | 1059 | 38 |
| exp_piece | 125 | 103 | 103 | 22 | 0 | 20480 | 18879 | 449 | 121 | 0/1 | 1426 | 32 |
| l_flare | 126 | 102 | 102 | 24 | 0 | 20480 | 19151 | 466 | 123 | 0/1 | 1103 | 36 |
| land_sector | 268 | 260 | 230 | 38 | 0 | 53248 | 48019 | 1050 | 264 | 0/6 | 4737 | 42 |
| nsea | 177 | 140 | 140 | 37 | 0 | 36864 | 35019 | 597 | 174 | 0/1 | 1212 | 33 |
| sea | 238 | 144 | 142 | 96 | 0 | 36864 | 31164 | 686 | 173 | 0/1 | 5384 | 47 |
| sea_sector | 167 | 144 | 144 | 23 | 0 | 28672 | 25865 | 693 | 162 | 0/2 | 2564 | 35 |
| shelf | 122 | 106 | 104 | 18 | 0 | 24576 | 20985 | 476 | 119 | 0/1 | 3391 | 33 |
| sky | 216 | 133 | 129 | 87 | 0 | 28672 | 24173 | 629 | 151 | 0/1 | 4269 | 56 |
| tacticlogic | 199 | 167 | 167 | 32 | 0 | 36864 | 33410 | 781 | 191 | 0/2 | 3010 | 34 |
| twn_fontoms | 173 | 150 | 146 | 27 | 0 | 32768 | 29637 | 675 | 169 | 0/1 | 2753 | 32 |
| zombi | 204 | 180 | 176 | 28 | 0 | 45056 | 42993 | 890 | 201 | 0/3 | 1565 | 35 |
| **total** | **20669** | **17174** | **16553** | **3748** | **0** | **3915776** | **3558426** | **74247** | **19386** | **0/249** | **306651** | **3973** |

### Unexplained span classes

| module | padding B/S | data B/S | code B/S | unclassified B/S |
|---|---:|---:|---:|---:|
| ABORDAGE_LOADER | 1328/21 | 92/4 | 27/1 | 280/13 |
| ACTION_EDITOR | 719/24 | 54/2 | 27/1 | 110/9 |
| ADDRESS_MAKER | 585/21 | 112/4 | 27/1 | 79/7 |
| AlphaBlender | 4188/23 | 54/2 | 27/1 | 28/6 |
| BALLISTIC | 125/23 | 62/2 | 27/1 | 2392/8 |
| Binokular | 3299/21 | 81/3 | 27/1 | 53/9 |
| Blood | 592/21 | 93/3 | 27/1 | 39/8 |
| Boarding | 1112/27 | 98/4 | 27/1 | 109/8 |
| CAMERA_FOLLOW | 555/26 | 54/2 | 146/2 | 1149/21 |
| CANCLOUDS | 2060/20 | 85/3 | 27/1 | 61/9 |
| CANNON | 3782/22 | 85/3 | 27/1 | 59/8 |
| CHARACTER_EDITOR | 2384/21 | 112/4 | 27/1 | 91/8 |
| CORE | 2316/27 | 93/3 | 27/1 | 43/11 |
| Cinema | 3600/25 | 116/4 | 27/1 | 53/12 |
| CinemaSun | 138/20 | 97/3 | 38/2 | 48/7 |
| DAMAGE | 315/23 | 93/3 | 27/1 | 26/6 |
| DIALOG_EDITOR | 1732/22 | 69/3 | 27/1 | 104/8 |
| DIALOG_TERMINAL | 3128/25 | 93/3 | 27/1 | 82/7 |
| DemoLogic | 1103/23 | 61/3 | 27/1 | 64/8 |
| ENGINE | 102/21 | 3409/71 | 1968/12 | 7317/59 |
| EXPLOSION | 2456/23 | 69/3 | 27/1 | 637/13 |
| EXPLOSION_X | 2538/21 | 81/3 | 27/1 | 46/8 |
| FALL | 3044/29 | 93/3 | 2024/4 | 730/12 |
| FANTOMS | 1198/23 | 31/1 | 27/1 | 49/13 |
| FIRE | 1951/21 | 76/4 | 27/1 | 50/8 |
| FIRE1 | 1718/22 | 81/3 | 27/1 | 38/9 |
| FLAG | 2643/31 | 54/2 | 2024/4 | 739/15 |
| FORT | 4012/23 | 97/3 | 30/2 | 218/9 |
| FORT_CANNON | 99/21 | 97/3 | 210/2 | 2988/16 |
| FOUNTAIN | 3899/22 | 81/3 | 27/1 | 43/9 |
| Fakel | 3018/21 | 104/4 | 27/1 | 36/6 |
| Fakel2 | 2349/22 | 62/2 | 27/1 | 39/8 |
| Fakels_Group | 2008/21 | 62/2 | 27/1 | 38/7 |
| Fire2 | 2703/24 | 54/2 | 27/1 | 39/8 |
| FirePlace2 | 1681/21 | 76/4 | 27/1 | 48/7 |
| Fire_Candle2 | 2398/20 | 89/3 | 27/1 | 57/9 |
| Fish | 714/21 | 93/3 | 27/1 | 38/7 |
| Fly | 2417/21 | 62/2 | 27/1 | 26/6 |
| INTRODUCTION | 164/22 | 97/3 | 27/1 | 27/7 |
| INTRODUCTION_NEW | 835/25 | 62/2 | 27/1 | 27/7 |
| ISLAND | 2705/23 | 54/2 | 27/1 | 143/13 |
| ITEM | 2936/21 | 62/2 | 27/1 | 38/7 |
| Lightning | 3466/21 | 76/4 | 27/1 | 38/7 |
| Linker | 3059/21 | 81/3 | 27/1 | 47/7 |
| MAN | 2666/22 | 31/1 | 27/1 | 70/12 |
| MAP | 3909/28 | 62/2 | 27/1 | 28/8 |
| MENU | 434/31 | 31/1 | 27/1 | 43/11 |
| MESSAGE_TERMINAL | 3163/23 | 54/2 | 27/1 | 1176/19 |
| MODEL | 3317/22 | 62/2 | 27/1 | 62/9 |
| MODULE_LOADER | 3333/22 | 62/2 | 27/1 | 58/8 |
| Make_Light | 2775/20 | 124/4 | 27/1 | 41/8 |
| Marker | 2671/21 | 54/2 | 27/1 | 59/10 |
| NAVIGATOR | 2694/22 | 92/4 | 27/1 | 185/11 |
| PLANE | 3514/22 | 54/2 | 43/2 | 301/13 |
| PLAYER | 80/19 | 124/4 | 43/2 | 4103/11 |
| QUEST_EDITOR | 1819/22 | 85/3 | 27/1 | 97/12 |
| RANSACK | 2900/25 | 77/3 | 27/1 | 40/9 |
| Rain | 3315/21 | 62/2 | 27/1 | 36/6 |
| SAIL | 2699/25 | 61/3 | 210/2 | 594/11 |
| SHADER | 2263/20 | 124/4 | 27/1 | 41/8 |
| SHIP | 2456/30 | 53/3 | 986/5 | 1770/15 |
| SKIP_TIME | 1013/21 | 93/3 | 27/1 | 276/12 |
| SPYGLASS | 1488/20 | 124/4 | 27/1 | 27/6 |
| SQUAD_CONTROL | 3114/27 | 62/2 | 27/1 | 131/14 |
| STATUS | 3551/26 | 93/3 | 27/1 | 26/7 |
| SUN | 2266/20 | 30/2 | 27/1 | 49/12 |
| Shadow | 2817/21 | 89/3 | 27/1 | 81/9 |
| Smoke | 3092/24 | 62/2 | 27/1 | 49/8 |
| TARGET | 3454/23 | 62/2 | 27/1 | 39/8 |
| TOOLS_LAUNCHER | 2302/20 | 85/3 | 27/1 | 62/10 |
| TOOLS_SHIPEDITOR | 3687/28 | 86/3 | 2024/4 | 732/17 |
| TOOLS_TACTIC | 3957/24 | 54/2 | 27/1 | 31/7 |
| TOUCH | 3395/21 | 61/3 | 27/1 | 46/7 |
| TOWN | 2817/23 | 61/3 | 27/1 | 43/10 |
| Tornado | 4380/30 | 62/2 | 2024/4 | 730/12 |
| VideoCamera | 678/23 | 62/2 | 210/2 | 626/14 |
| WSPOPUP | 1781/21 | 93/3 | 27/1 | 343/10 |
| WS_BACKGROUND | 1194/21 | 81/3 | 38/2 | 42/9 |
| WS_BUTTON | 1338/22 | 53/3 | 27/1 | 28/6 |
| WS_EDITSTRING | 1707/24 | 81/3 | 27/1 | 40/8 |
| WS_HMENU | 2890/21 | 53/3 | 27/1 | 48/9 |
| WS_LIST | 3466/23 | 77/3 | 27/1 | 47/7 |
| WS_PROGRESS | 3427/21 | 62/2 | 27/1 | 23/5 |
| WS_SLIDER | 2394/21 | 54/2 | 27/1 | 47/8 |
| WS_SPIN | 1754/21 | 93/3 | 27/1 | 36/6 |
| WS_VCHECK | 2796/22 | 62/2 | 27/1 | 48/7 |
| WS_VMENU | 2817/21 | 97/3 | 27/1 | 80/9 |
| WS_VRADIO | 2861/23 | 54/2 | 27/1 | 28/6 |
| WaterTrail | 803/30 | 62/2 | 2024/4 | 720/12 |
| XWINDOWS | 2337/22 | 97/3 | 27/1 | 56/11 |
| animal | 2554/21 | 62/2 | 27/1 | 41/8 |
| cam_twn | 3737/23 | 61/3 | 27/1 | 331/11 |
| coordinator | 2048/33 | 62/2 | 2024/4 | 678/15 |
| drunkard | 852/22 | 71/3 | 27/1 | 109/12 |
| exp_piece | 1255/20 | 85/3 | 27/1 | 59/8 |
| l_flare | 957/23 | 81/3 | 27/1 | 38/9 |
| land_sector | 3488/24 | 97/3 | 27/1 | 1125/14 |
| nsea | 1083/22 | 62/2 | 27/1 | 40/8 |
| sea | 2578/29 | 62/2 | 2024/4 | 720/12 |
| sea_sector | 159/21 | 81/3 | 27/1 | 2297/10 |
| shelf | 3254/22 | 81/3 | 27/1 | 29/7 |
| sky | 1484/31 | 100/4 | 2024/4 | 661/17 |
| tacticlogic | 2795/22 | 62/2 | 27/1 | 126/9 |
| twn_fontoms | 2616/22 | 62/2 | 27/1 | 48/7 |
| zombi | 1431/23 | 68/3 | 27/1 | 39/8 |
| **total** | **235049/2413** | **11221/355** | **22436/153** | **37945/1052** |

### Byte statistics and reachability by class

Histogram is over all bytes in the class; entropy is Shannon bits/byte. A span counts as prologue-shaped when its first instructions match a normal frame or push run; `full ret` means a valid instruction sequence from the span start reaches `ret` before the span end.

| class | bytes | spans | 0xCC | 0x90 | 0x00 | other | entropy | prologue | prologue % | full ret | ret % |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| padding | 235,049 | 2,413 | 0 | 0 | 224,650 | 10,399 | 0.50 | 18 | 0.7% | 132 | 5.5% |
| data | 11,221 | 355 | 0 | 0 | 3,857 | 7,364 | 4.74 | 0 | 0.0% | 13 | 3.7% |
| code | 22,436 | 153 | 0 | 0 | 2,575 | 19,861 | 5.99 | 45 | 29.4% | 136 | 88.9% |
| unclassified | 37,945 | 1,052 | 0 | 0 | 12,321 | 25,624 | 5.45 | 29 | 2.8% | 136 | 12.9% |

### IDA size and our-PDB cross-check

`inside IDA` means the span is wholly inside an IDA procedure's declared interval; `undersized` means it starts inside a body and runs past the declared end, or begins within 16 bytes after a declared end; `outside IDA` means it touches no IDA interval at all. `inside our fn` means the span is wholly inside one of our own PDB S_GPROC32 intervals (data/padding inside a matched body).

| class | inside IDA | undersized | outside IDA | inside our fn | outside our fn | candidate |
|---|---:|---:|---:|---:|---:|---:|
| padding | 7,464/2,012 | 227,530/382 | 55/19 | 170/42 | 234,879/2,371 | 0/0 |
| data | 8,934/350 | 1,872/1 | 415/4 | 992/31 | 10,229/324 | 0/0 |
| code | 4,640/129 | 17,796/24 | 0/0 | 40/1 | 22,396/152 | 0/0 |
| unclassified | 12,007/844 | 25,460/178 | 478/30 | 909/44 | 37,036/1,008 | 25,324/181 |

**Bound:** at most **25,324 bytes / 181 spans** remain candidates for hidden code. Criterion: class `unclassified` + not wholly inside an IDA declared body (undersized tail gaps remain candidates) + outside every one of our own PDB function intervals. Everything else is padding, referenced data, reachable code, wholly inside an IDA body, or inside one of our matched function bodies.

Largest surviving candidates:

| module | start | size | evidence |
|---|---:|---:|---|
| PLAYER | `0x10005060` | 4000 | no reference, table, string or prologue evidence |
| ENGINE | `0x42df2a` | 2337 | no reference, table, string or prologue evidence |
| BALLISTIC | `0x10006700` | 2304 | no reference, table, string or prologue evidence |
| FORT_CANNON | `0x10009730` | 2256 | no reference, table, string or prologue evidence |
| sea_sector | `0x10007750` | 2224 | no reference, table, string or prologue evidence |
| ENGINE | `0x428084` | 953 | no reference, table, string or prologue evidence |
| ENGINE | `0x42dac0` | 833 | no reference, table, string or prologue evidence |
| SHIP | `0x10018e7a` | 695 | no reference, table, string or prologue evidence |
| ENGINE | `0x42ace5` | 466 | no reference, table, string or prologue evidence |
| ENGINE | `0x4292c0` | 458 | no reference, table, string or prologue evidence |

### RTTI class names with no catalogue mention

| module | class |
|---|---|
| CAMERA_FOLLOW | `type_info` |
| DAMAGE | `type_info` |
| DemoLogic | `streambuf` |
| DemoLogic | `type_info` |
| FORT | `type_info` |
| MESSAGE_TERMINAL | `type_info` |
| SQUAD_CONTROL | `type_info` |
| Smoke | `type_info` |
| cam_twn | `type_info` |

## 30 largest blind procedures

| rank | module | ref addr | size | IDA name | judgement |
|---:|---|---:|---:|---|---|
| 1 | DIALOG_TERMINAL | `0x1000637e` | 2597 | `__input` | CRT/library or startup helper; not game code. |
| 2 | FANTOMS | `0x10006771` | 2597 | `__input` | CRT/library or startup helper; not game code. |
| 3 | PLANE | `0x10004b9b` | 2597 | `__input` | CRT/library or startup helper; not game code. |
| 4 | WSPOPUP | `0x100047d9` | 2597 | `__input` | CRT/library or startup helper; not game code. |
| 5 | drunkard | `0x10003afe` | 2597 | `__input` | CRT/library or startup helper; not game code. |
| 6 | twn_fontoms | `0x10003feb` | 2597 | `__input` | CRT/library or startup helper; not game code. |
| 7 | DIALOG_TERMINAL | `0x10005b74` | 1825 | `__output` | CRT/library or startup helper; not game code. |
| 8 | FANTOMS | `0x10005f67` | 1825 | `__output` | CRT/library or startup helper; not game code. |
| 9 | FORT_CANNON | `0x10004561` | 1825 | `__output` | CRT/library or startup helper; not game code. |
| 10 | ISLAND | `0x10003ad1` | 1825 | `__output` | CRT/library or startup helper; not game code. |
| 11 | SQUAD_CONTROL | `0x10007940` | 1825 | `__output` | CRT/library or startup helper; not game code. |
| 12 | SUN | `0x1000434b` | 1825 | `__output` | CRT/library or startup helper; not game code. |
| 13 | VideoCamera | `0x10004d68` | 1825 | `__output` | CRT/library or startup helper; not game code. |
| 14 | WSPOPUP | `0x10003fcf` | 1825 | `__output` | CRT/library or startup helper; not game code. |
| 15 | drunkard | `0x100032f4` | 1825 | `__output` | CRT/library or startup helper; not game code. |
| 16 | sea_sector | `0x10002dc5` | 1825 | `__output` | CRT/library or startup helper; not game code. |
| 17 | tacticlogic | `0x10004bf9` | 1825 | `__output` | CRT/library or startup helper; not game code. |
| 18 | ADDRESS_MAKER | `0x10004517` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |
| 19 | AlphaBlender | `0x10006407` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |
| 20 | BALLISTIC | `0x1000517e` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |
| 21 | Binokular | `0x10004777` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |
| 22 | Blood | `0x10005177` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |
| 23 | CAMERA_FOLLOW | `0x1000a6b7` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |
| 24 | CANCLOUDS | `0x10004c67` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |
| 25 | CHARACTER_EDITOR | `0x1000714e` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |
| 26 | CinemaSun | `0x100055fe` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |
| 27 | DAMAGE | `0x10007297` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |
| 28 | DIALOG_EDITOR | `0x10004dd7` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |
| 29 | DIALOG_TERMINAL | `0x100095df` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |
| 30 | DemoLogic | `0x10005517` | 1185 | `___strgtold12` | CRT/library or startup helper; not game code. |

## Coverage gaps

The literal filter (status not padding/data/jump-table, start not a procedure start, start not in the catalogue) yields **94** rows. **0** contain non-padding bytes that no inventory row covers; the rest are alignment fill (0xCC/0x90 and multi-byte NOPs) or pointer-table-like runs before a known procedure or documented address.

The largest sampled gaps are jump/pointer tables (runs of 4-byte addresses such as `0x43033a`, `0x10023b12`), not normal function prologues. They are still listed because `coverage.json` calls them `unexplained`; reclassifying them as `jump-table`/`data` would remove most of this residue without changing any procedure. The largest ranges are worth inspecting first:

| module | start | size | evidence |
|---|---:|---:|---|

## Structure-only candidates

These starts are outside every IDA procedure interval and are not in the IDA inventory. They are emitted as `structure-only` CSV rows; the `strong` label is the neutral plausibility check described below.

| module | start | body size | source |
|---|---:|---:|---|

## Unexplained structural spans by class

Every span is classified from its own evidence. `padding` is alignment fill or the gap immediately after a walked body; `data` is a referenced pointer/table/string; `code` is a reachable prologue-shaped start; `unclassified` is the explicit residual that could still hide something. All 3,973 runs (including 1-3 byte fragments) are classified; the earlier 5,850 figure counted only runs of at least 4 bytes. Full span data is in `structure-spans.csv` and `structure-audit.json`.

Every code span start is added to the structural start set: 153 code spans, 0 of them outside every IDA interval and therefore new outside-IDA findings; the rest are interior code already covered by an IDA procedure.

### padding / alignment — 235,049 bytes, 2,413 spans

| module | start | size | evidence |
|---|---:|---:|---|
| Tornado | `0x10008002` | 4094 | 0xCC/0x90/0x00 or known NOP fill |
| AlphaBlender | `0x10007012` | 4078 | 0xCC/0x90/0x00 or known NOP fill |
| FORT | `0x100070ba` | 3910 | 0xCC/0x90/0x00 or known NOP fill |
| TOOLS_TACTIC | `0x1000c0fc` | 3844 | 0xCC/0x90/0x00 or known NOP fill |
| MAP | `0x1001a12a` | 3798 | 0xCC/0x90/0x00 or known NOP fill |
| FOUNTAIN | `0x10006142` | 3774 | 0xCC/0x90/0x00 or known NOP fill |
| CANNON | `0x1001018a` | 3702 | 0xCC/0x90/0x00 or known NOP fill |
| cam_twn | `0x100081ba` | 3654 | 0xCC/0x90/0x00 or known NOP fill |
| Cinema | `0x1000b250` | 3504 | 0xCC/0x90/0x00 or known NOP fill |
| STATUS | `0x1001c285` | 3451 | 0xCC/0x90/0x00 or known NOP fill |

### data referenced by code — 11,221 bytes, 355 spans

| module | start | size | evidence |
|---|---:|---:|---|
| ENGINE | `0x4308b0` | 1872 | span start is an absolute code/data reference |
| ENGINE | `0x40828c` | 211 | span start is an absolute code/data reference |
| ENGINE | `0x40a010` | 130 | span start is an absolute code/data reference |
| ENGINE | `0x4083cc` | 127 | span start is an absolute code/data reference |
| ENGINE | `0x41eac0` | 107 | span start is an absolute code/data reference |
| ENGINE | `0x4081b8` | 104 | span start is an absolute code/data reference |
| ENGINE | `0x408130` | 84 | span start is an absolute code/data reference |
| ENGINE | `0x402360` | 54 | span start is an absolute code/data reference |
| ENGINE | `0x4026d8` | 54 | span start is an absolute code/data reference |
| ENGINE | `0x408498` | 43 | span start is an absolute code/data reference |

### code — 22,436 bytes, 153 spans

| module | start | size | evidence |
|---|---:|---:|---|
| FALL | `0x10005d66` | 1413 | plausible prologue and reachable from a body/target; start added to structural starts |
| FLAG | `0x10006f16` | 1413 | plausible prologue and reachable from a body/target; start added to structural starts |
| TOOLS_SHIPEDITOR | `0x1000bc06` | 1413 | plausible prologue and reachable from a body/target; start added to structural starts |
| Tornado | `0x10005836` | 1413 | plausible prologue and reachable from a body/target; start added to structural starts |
| WaterTrail | `0x10007646` | 1413 | plausible prologue and reachable from a body/target; start added to structural starts |
| coordinator | `0x10005196` | 1413 | plausible prologue and reachable from a body/target; start added to structural starts |
| sea | `0x10007636` | 1413 | plausible prologue and reachable from a body/target; start added to structural starts |
| sky | `0x100053a6` | 1413 | plausible prologue and reachable from a body/target; start added to structural starts |
| FALL | `0x10005b16` | 571 | plausible prologue and reachable from a body/target; start added to structural starts |
| FLAG | `0x10006cc6` | 571 | plausible prologue and reachable from a body/target; start added to structural starts |

### unclassified residual — 37,945 bytes, 1,052 spans

| module | start | size | evidence |
|---|---:|---:|---|
| PLAYER | `0x10005060` | 4000 | no reference, table, string or prologue evidence; residual that could hide code |
| ENGINE | `0x42df2a` | 2337 | no reference, table, string or prologue evidence; residual that could hide code |
| BALLISTIC | `0x10006700` | 2304 | no reference, table, string or prologue evidence; residual that could hide code |
| FORT_CANNON | `0x10009730` | 2256 | no reference, table, string or prologue evidence; residual that could hide code |
| sea_sector | `0x10007750` | 2224 | no reference, table, string or prologue evidence; residual that could hide code |
| ENGINE | `0x428084` | 953 | no reference, table, string or prologue evidence; residual that could hide code |
| ENGINE | `0x42dac0` | 833 | no reference, table, string or prologue evidence; residual that could hide code |
| SHIP | `0x10018e7a` | 695 | no reference, table, string or prologue evidence; residual that could hide code |
| EXPLOSION | `0x10004ff1` | 586 | no reference, table, string or prologue evidence; residual that could hide code |
| ENGINE | `0x42ace5` | 466 | no reference, table, string or prologue evidence; residual that could hide code |

## Concrete examples of real, unmarked functions

These are not thunks or interior labels: each has a normal entry, returns, and/or call edges to annotated code.

No blind row passed the game-body judgement in this run.

## Method notes and limits

- Markers are parsed only from `// FUNCTION|LIBRARY|STUB|VTABLE|GLOBAL|STRING: <target> 0xADDR`. `UNCOVERED` lines are documentation, not markers; WEATHER's 58 `UNCOVERED` rows are therefore documented rather than blind.
- `documented` means the address or `sub_` name occurs anywhere in the catalogue, including prose and aggregate counts. A row covered only by a count such as '61 remain' is still emitted as blind, with that fact in its evidence; the report separates those from rows with no mention at all.
- The `interior-start` kind is defined but empty: no blind procedure starts inside another inventory procedure. The 19 interior-marker cases are annotated and counted in `ann@interior`.
- Ghidra columns are the provider `crosscheck.json` (`same_start`, `ida_only`, `ghidra_only`). `ghidra_only` is zero in every module today; a non-zero value is emitted as a `ghidra-only` row and a warning. The provider's IDA side counts a few thunks not present in `procedures.json`, so `G-confirmed + G-IDA-only` can exceed `IDA inv`.
- The structural witness uses only the PE format: entry point, exports, HIGHLOW relocation values in `.text`, aligned code pointers in `.rdata`, code-like function pointers in `.data`, in-text immediates/displacements built in code, and direct call/jmp targets found by recursive capstone decoding. `.data` and code-built pointers must decode as a plausible entry (or a pointer-table callback whose target decodes as a short body ending in `ret`/`jmp`) and may not land in an already-walked body. Arbitrary data words are filtered by these plausibility gates; the pointer-table short-body rule is heuristic, not a proof. `seed_counts` counts accepted enqueue attempts/edges, not unique starts; `starts`/`start_sources` are the unique-seed columns. The full spans are in `structure-spans.csv`.
- `structure-only` rows are structural starts outside every IDA interval and not mentioned in the catalogue. `strong` means an entry/export, a recognized prologue, a tail-call thunk, or a push-bodied return; `weak` means a relocation/data-pointer target without that shape. Classification does not change the start set.
- Disassembly evidence is from the shipped reference binary; sizes and call edges are the IDA inventory's. This is an audit, not a reconstruction.

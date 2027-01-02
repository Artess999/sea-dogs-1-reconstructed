# MESSAGE_TERMINAL - reconstruction record

Status: **CLOSED** (2026-12-26). Current final `reccmp --nolib`:
Accuracy **100.00%**, Progress **100.00%**, Implemented **100.00% (20 / 20)**;
both vtables 100%; `datacmp` **7 variables / 0 issues**; `verexp` empty. `Realize` closed by
using the original `RECT_F` local (left/right/bottom/top at offsets 0/4/8/C)
for the float rectangle: its 16-byte object shares the dead `flags` slot and
places the three stored fields at the reference offsets `-0x20`/`-0x18`/`-0x14`
(`right` stays on the x87 stack), together with function-scope locals and
element-wise array initialization. The toolchain fingerprint says SP3
(`0x0b/8447` x3 module objects; Rich COUNT-DIFF `0x10000` 76/74, `0xa1fe8`
95/82) and the reference **links the C++ exception runtime**, so this target is
the one exception to plan decision 8 (`/GX-`): it needs `/GX`. The pass history
below is retained as residue evidence.

Current annotations: **20 FUNCTION**, **13 LIBRARY**, **7 GLOBAL**,
**5 STRING**, **2 VTABLE** markers (`annotations_lint --strict` clean). PE
`.text`: ref `0x73ea`, accepted/analysis `0x749a` (+`0xb0`; analysis parity
equal).

## Toolchain discovery

`MESSAGE_TERMINAL.dll`'s library bodies include `___CxxFrameHandler`,
`?__CxxThrowException@8`, `?_CallSETranslator`, `?_JumpToContinuation`,
`?_CallCatchBlock2`, `?_UnwindNestedFrames`, `?CatchGuardHandler`,
`?TranslatorGuardHandler`, `__local_unwind2`, and `??1type_info@@UAE@XZ` plus the
`".?AVtype_info@@"` descriptor. Every big handler starts with the MSVC SEH
prologue (`push -1; push SEH_...; mov eax, fs:0; ...`), and the catch blocks log
through the object at `dword_1000C0A4` and rethrow with `__CxxThrowException`.
`Init`, `ProcessMessage`, the catch funclets and `Realize` all pass their
`__FUNCTION__`-style names to that log object:

- `MESSAGE_TERMINAL::Init(void * _API)`
- `MESSAGE_TERMINAL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)`
- `MESSAGE_TERMINAL::ProcessMessage(LPBYTE pMData)`
- `MESSAGE_TERMINAL::Realize(DWORD DeltaTime,long viewport_code)`

Decision recorded in `plan.md`: `targets.json` carries `"cflags": ["/GX"]` for
this target and the other 104 keep the SP3 `/GX-` default. `build.ps1` appends
the row's flags after `/GX-`, so the later `/GX` wins. Verified: a `/GX` probe
TU links `___CxxFrameHandler`, `?__CxxThrowException@8`, `?_CallSETranslator`
and `?_JumpToContinuation`, which the `/GX-` modules never pull.

## Object and vtables

Export `?CreateEntity@@YAPAVEntity@@PAD@Z` at `0x100013c0`, `new 0x7AC`.
CreateEntity constructs four `0xF8`-byte panels at **+0x98, +0x190, +0x288,
+0x380** through `sub_10001030` (zeroes +0x00, +0xC4 and the `RECT` at +0xC8),
then swaps the vptr from `0x100091f8` (the Entity base table it set first) to
`0x100091d4` (derived). The base table is exactly `+0x24` later — the same 9+9
arrangement the other WS modules show; IDA reports it as one 18-slot table.

| vtable | slot | function | body |
|---|---|---|---|
| derived `0x100091d4` | 0 | deleting destructor | `0x100020b0` |
| | 1 | `Init` | `0x100014c0` (1225 B, SEH) |
| | 2 | stub `xor eax,eax; ret 4` | `0x10002050` |
| | 3 | stub `xor eax,eax; ret 4` | `0x10001c60` |
| | 4 | draw | `0x10001c70` (959 B) |
| | 5 | pointer/message | `0x10001990` (250 B, SEH, catch logs `ProcessMessage(DWORD,...)`) |
| | 6 | draw/message | `0x10001a90` (452 B, SEH) |
| | 7 | stub | `0x10002050` |
| | 8 | stub `ret 8` | `0x10002070` |
| Entity `0x100091f8` | 0 | `??_GEntity` | `0x10002080` |
| | 1 | `mov eax,1; ret 4` | `0x10002040` |
| | 2,3,6,7 | stub `ret 4` | `0x10002050` |
| | 4,8 | stub `ret 8` | `0x10002070` |
| | 5 | stub `ret 0Ch` | `0x10002060` |

Other bodies in the module range: `0x10001000` (47 B, a 0x60-entry search with
stride `0x110` comparing a dword and one of two dwords), `0x10001030` (38 B,
panel initializer), `0x10001060` and `0x100011b0` (334 B each, two panel/text
helpers), `0x10001300` (136 B, rect -> panel geometry, calls `0x10001390`),
`0x10001390` (45 B, two `vapi 0x30` draws from +0x04 and +0x64), `0x10001460`
(90 B, destructor body: releases `+0x94` through `vapi 0x164`), `0x10002030`
(7 B, vptr store), `0x100020b0` (30 B, scalar deleting destructor).

Each of the three SEH functions carries three **EH funclets** after its main
body (`0x10001927`/`0x1000195b`, `0x10001a3d`/`0x10001a71`,
`0x10001bf2`/`0x10001c26`, `0x10001fcd`/`0x10002001`) — they are part of the
function extent, not separate module bodies.

## Field sketch (from Init and the helpers)

| offset | use |
|---|---|
| +0x004 | floats of the first panel copy (`0x10001300`) |
| +0x00c | flags (`or 1` in Init) |
| +0x050 | dword from the `0xB8` command, mirrored at +0x7a0 |
| +0x084 | `VAPI *` |
| +0x088 | object from `vapi 0xF0` |
| +0x08c, +0x090 | services from `vapi 0xEC(2)`/`(3)` |
| +0x094 | released in the destructor through `vapi 0x164` |
| +0x098..+0x477 | four panels of `0xF8` |
| +0x478 | `RECT` handed to `OffsetRect` in Init |
| +0x488, +0x498, +0x598 | rect/text fields used by draw and ProcessMessage |
| +0x798, +0x79c, +0x7a0, +0x7a4, +0x7a8 | state dwords |

Module globals: `dword_1000C0A4` (the log object the catch blocks call
`v04(string)` on), `dword_1000C0A8` (the object `0x10001000` searches, from the
`0xB8` command `0xBD4`).

Textures loaded in Init: `icons\message_terminal.tf`,
`icons\message_terminal_ext.tf`, `icons\time_a.tf`,
`icons\uskorenie_frame1.tf`; font `arial`.

## Panel layer

The panel layout is resolved: `PANEL` is `{ SERVICE *m_owner; TEXTURED_FACE
m_face[6]; long m_handle; RECT m_rectA, m_rectB, m_rectC; }` = 0xF8, with
`TEXTURED_FACE` exactly the `WS_FACE` shape (`x,y,u,v,color,back,a,b`). The six faces
are two triangles at +0x04 and +0x64 — the two `service v12` calls in `Draw`
pass `&m_face[0]` and `&m_face[3]`, and the geometry writes at +0x1C/+0x20
(face0 a/b), +0x24/+0x28 (face1 x/y), … fit that structure with no overlap.

Historical incremental note (2026-12-13; superseded by CLOSED status above):
`KEY_TABLE::Find` (94.44% - links now that f5 calls it), `PANEL::Setup`
(`0x10001060`), `PANEL::SetRect` (`0x10001300`) and `PANEL::Draw`
(`0x10001390`) - the last three are dropped by `/OPT:REF` until `Init`
constructs the panels, so they had no row yet. `f5`
(`ProcessMessage(DWORD,DWORD,DWORD)`) is implemented with the key-table logic
(34.78%; the residue is the try/catch EH shape and the catch block's
`g_log->v01` calls, which still need the reference's log interface).

Gradient constants in `.rdata`: `0x100090f4` = 0.4, `0x100090f0` = 1.0; the
faces use `k = 0.4 / (bottom - left)`, with `k`/`k+1` alternating per face.

Historical pass status (2026-12-13; superseded by CLOSED 2026-12-26): All 21
catalogue rows were implemented and matched at that pass - `Implemented 21/21`,
Accuracy **77.35%**, Progress **77.35%**; `datacmp` 0 issues (2 variables);
`verexp` empty; `blindspots` `gap-unexplained: 4` (0 with non-padding bytes),
`0 strong` outside IDA (1 weak at `0x100077e6`); `structure_audit`
`structure_only_strong` empty.

Residues at that pass: `PANEL::PANEL` 0.3158, `Init` 0.4478, `f5` 0.3478,
`Setup` 0.5699, `SetupTextured` 0.5363, `CreateEntity` 0.5424, `f4` 0.5163,
`ProcessMessage` 0.9206, `SetRect` 0.8581, `~MESSAGE_TERMINAL` 0.8571,
`Entity::scalar deleting destructor` 0.9167, `__DllMainCRTStartup` 0.9178,
`Find` 0.9444, `Draw` 1.0000, Entity stubs/vtables 1.0000. The derived vtable
is 0.7778 because two slots still resolve to folded stub names.

The big residues come from the reconstructed bodies: `Init`, `f4` and `f5`
were transcribed from the asm without the reference's exact FPU/vapi
scheduling, and the two catch blocks need the reference's typed-catch shape
(`__C1H` exception object plus the `__FUNCTION__` string). `CreateEntity` still
lacks the ctor-unwind frame, and `PANEL::PANEL` is one `mov` short.
(`reports/reccmp/MESSAGE_TERMINAL.json`). Remaining bodies: `SetupTextured`
(`0x100011b0`, 334 B), `Init` (`0x100014c0`, 1225 B), `ProcessMessage`
(`0x10001a90`, 452 B), `f4` (`0x10001c70`, 959 B), plus the f5 catch block and
the `CreateEntity` ctor-unwind frame.

`vapi.h` gained slots 65..89 (`v89(dword)` for the destructor's `0x164`
release) and `v12`/`v60` return/argument types for `Init`; no other target
calls them.

## Frame and CreateEntity

The class is `MESSAGE_TERMINAL` with four separate `PANEL` members at
+0x98/+0x190/+0x288/+0x380 (an array makes VC6 emit a construction loop instead
of the reference's four unrolled `lea ecx`/`call` pairs).

| ref address | body | our build |
|---|---|---|
| 0x10001030 | `PANEL::PANEL` (38 B) | 37 B, byte-identical stores, one `mov` shorter |
| 0x100013c0 | `CreateEntity` (146 B) | 84 B — the reference passes `new` through the ctor unwind frame (state byte + `SEH_*`), ours inlines the implicit ctor without it |
| 0x10001460 | `~MESSAGE_TERMINAL` (90 B) | 90 B |
| 0x100020b0 | scalar deleting destructor (30 B) | compiler-generated, calls the dtor |

Open frame question at that pass (later resolved by the TU split below): the
reference's `CreateEntity` keeps the ctor EH frame (`mov [esp+var_10],esi`,
state byte 1..4 per panel, `SEH_*`), which VC6 emits when a member of the
constructed object is unwindable. A user-defined empty `MESSAGE_TERMINAL()`
instead emits a separate ctor body (the reference has none); a non-trivial
`PANEL` destructor was tried and did not trigger it.

Gotcha: helper bodies that no linked body calls are dropped by `/OPT:REF`, so
they are absent from the PDB until their callers exist — do not read that as
missing source.



## Historical reconstruction notes for the four handlers (all closed)

These are the decoded shapes kept as residue evidence; all four rows are now
1.0000. The reference asm is in `ref/rea/ida/MESSAGE_TERMINAL/asm/`.

### `ProcessMessage(LPBYTE)` 0x10001a90 (452 B)

Head copy, `if (head.type != 0x0E) return 0`. Text pointer = `(char *)msg + 0x14`.
If `m_798 < 3`: `strcpy(&m_498[m_798 << 8], text); ++m_798;` else shift lines 0
and 1 up (`strcpy(&m_498[i<<8], &m_498[(i+1)<<8])` for i=0,1) and
`strcpy(&m_498[2<<8], text)`. Then `m_7A8 = 0;` and for each of `m_798` lines:
`api v17(m_94, line)` (slot 0x44), `api v88(m_94)` (0x160), `h = api v93(line)`
(0x174) `+ 2`, `m_7A8 = max(m_7A8, h)`. Catch logs
`MESSAGE_TERMINAL::ProcessMessage(LPBYTE ...` and rethrows (typed + `...`).

### `Realize(DWORD,long)` 0x10001c70 (959 B)

`if (m_7A4) return 0;` then `api slot 0x84(-1.0f, &f)`; when `m_79C == 0` and
`f != dbl_10009228`, return 0. Four texture ids {0x17,0x1B,0x12,0x11} are
switched on with `v28(id,&old)`/`v27(id,flag)` for flags {8,0,1,1}, then
`v27(0x17,8)`. If `f > 1.0` draw panel3, if `f == flt_10009224` draw panel2.
When `m_79C` is set, the clip state of `m_7A0+0x94` decides an `OffsetRect(&rect,
0x42, 0)` shift, `panel0.SetRect(&m_rect)`, then panel1 at `m_488` with the
`0xFA`/`0x172` height thresholds and a second `0x78` shift. The text loop uses
`v17`, `v88`, `v93` per line (slot 0x178 for the draw, 0x170 for the line
height), then the texture states are restored (slot 0x6C) and the clip is
published with `v58` (0x58) / `v88` (0x160) / slot 0x168. Catch logs
`MESSAGE_TERMINAL::Realize(DWORD DeltaTime,long viewport_code)`.

### `Init(void *)` 0x100014c0 (1225 B)

`g_log = api v12()` (slot 0x30); `m_88 = api v60(-1)` (0xF0); `g_keytable =
Event(m_88, 0xBD4, 3, 0, 0)` (cdecl slot 0xB8); `m_serviceA = v59(v50(), 2)`,
`m_serviceB = v59(v50(), 3)` (0xC8/0xEC, two-argument form); `m_flags |= 1`;
`m_50 = m_7A0 = Event(m_88, 0xBC5, 5, m_id, 0)`; `v29(&size)`; then four
`SetupTextured` calls with `v06` textures "icons\message_terminal.tf",
"icons\message_terminal_ext.tf", "icons\time_a.tf",
"icons\uskorenie_frame1.tf"; `m_94 = api slot 0x15C(3, 0xA, "arial")`;
`memset(m_498, 0, 0x300)`; `m_79C = 1; m_798 = 0`; `v62(1, m_id, 0)`. Rects via
`OffsetRect` on the screen size. Two catches: typed (logs the exception object
then the name) and `...` (name only), both rethrow.


## TU split is what produces the EH frames (2026-12-13)

The module has three translation units, and that structure is load-bearing for
codegen: with `Find` in the same object as the slot-5 handler, VC6 proved the
call could not throw and **removed the try/catch entirely** (no SEH prologue,
no funclets, `f5` 0.3478). Splitting the key table into `MT_KEYS.cpp` made the
call external and the frame appeared (`f5` 0.5370), and rewriting the body as
`switch (msg)` finished it (`f5` 0.9815).

The same applies to the constructor unwind frame: with the panel members
compiled in the same object as `CreateEntity`, `new MESSAGE_TERMINAL` inlined
the constructors without any unwind state (`CreateEntity` 0.5424). Moving the
panel methods to `MT_PANEL.cpp` (three TUs: `MESSAGE_TERMINAL.cpp`,
`MT_KEYS.cpp`, `MT_PANEL.cpp`) made them external calls and produced the
reference's state machine (`CreateEntity` 0.9722).

Historical measured state (2026-12-13; superseded by CLOSED 100.00% status):
Accuracy **86.03%**, Progress 69.65; the remaining rows were `Init` 0.4544,
`f4` 0.5163, `SetupTextured` 0.5363, `Setup` 0.5856, `ProcessMessage` 0.9365,
`SetRect` 0.8642, `Entity::scalar deleting destructor` 0.9167,
`__DllMainCRTStartup` 0.9178, `Find` 0.9444. They are
register-allocation/FPU-scheduling differences in the reconstructed bodies
(the reference keeps `this` in `edi` in `f4`/`Init`, ours picks `ebx`), plus
the two catch blocks' typed shape.

## ICF alias names: how the vtable rows were closed (2026-12-13)

At that pass both tables read 100% and the module was 20/20 (Accuracy = Progress
= 90.30; later closed at 100.00%). Two things were needed, both visible in the K3 `sea_ai` sources
(`D:\\sea-dogs-sources\\eddy_files\\Sources\\k3_source\\Sea_ai`):

1. **The module overrides the inherited stub.** The reference's derived table
   slot 3 (`Realize`) points at a *module* body (`0x10001c60`), not at the
   base class's inline stub. Declaring `virtual dword Realize(dword);` and
   defining it in `MESSAGE_TERMINAL.cpp` produces that module-level
   `xor eax,eax; ret 4` body; the catalogue names it
   `?Realize@MESSAGE_TERMINAL@@UAEKK@Z`.
2. **Name each reference slot target with the name reccmp actually resolves**
   (`D:\\sea-dogs-3-dmc-reconstructed\\docs\\vtables-audit.md`, "slot targets
   annotated by exact slot order"). With `/OPT:ICF` the base stubs fold into
   one body and only one name survives:

   | reference address | slot meaning | name reccmp resolves |
   |---|---|---|
   | 0x10002050 | Execute / ProcessMessage / LoadState | `?LoadState@Entity@@UAEKK@Z` |
   | 0x10002070 | f4 / CreateState (ret 8) | `?CreateState@Entity@@UAEKKK@Z` |
   | 0x100020b0 | derived scalar deleting destructor | `??_EMESSAGE_TERMINAL@@UAEPAXI@Z` |

   The catalogue must use those folded names, not the conceptual slot names.

`tools/recon/vtables_full.py` was adapted to the SD1 build tree
(`BUILD_ROOT = sd1_source/BUILD`, analysis subdir) and `MESSAGE_TERMINAL` now
links with `/MAP`; the audit reports `tables 6, markers 2, hidden 0,
mismatch_tables 0, mismatched_slots 0, length_suspect 0`.

## RECT is Win32 left/top/right/bottom (2026-12-13)

The panel layer had been decoded against `d_types.h`'s `RECT_F`
(`left, right, bottom, top`), so every field read of a Win32 `RECT` was off by
one slot. The reference proves the Win32 order and the axis each field feeds:

- `Setup` (0x10001060): `k = 0.4 / ([m_rectA+0xD0] - [m_rectA+0xC8])` is
  `right - left` (the width), and the six vertices are `(left,top)`,
  `(left,bottom)`, `(right,top)`, `(right,top)`, `(left,bottom)`,
  `(right,bottom)` - a plain quad, the same shape `WS_VMENU::Layout` builds.
- `SetRect` writes `x` from `left`/`right` and `y` from `top`/`bottom`.
- `f4` clip is `{(long)(left+10), (long)(top+3), (long)right, (long)bottom}`.

Effects: `Setup` 0.5856 -> 1.0000, `SetRect` 0.8642 -> 1.0000. `Setup` also
needs the `0.4` as a **literal**: a named `static const float` renders the
operand as a data symbol where the reference has
`fdivr dword ptr [0.4000000059604645 (FLOAT)]`.

## Panel and text geometry that only the asm shows (2026-12-13)

- `SetupTextured` writes **all twelve** `a`/`b` face fields; `m_face[4].a`
  (`+0x9C = k + u1`) had been dropped. With it, 0.7889 -> **1.0000**.
- `Init` passes a *pair* of uv rects to every `SetupTextured`, as the 4th
  (m_rectB) and 5th (m_rectC) argument, and they differ per panel:
  `{0,1,w,0x40}` / `{0,1,w,0x34}` for panels 0-1 (`w` = 0x100, 0x80),
  `{0,0,0x40,0x40}` / `{0,0,0x40,0x33}` for panel 2 and
  `{0,0,0x40,0x40}` / `{0,0,0x40,0x34}` for panel 3. The first uv rect is the
  *higher* stack block (last parameter); passing the pair swapped flips the
  texture mapping.
- `Init` also zeroes `m_7A8` and `m_7A4` right after `m_7A0 = m_50`
  (`[esi+7A8]=0; [esi+7A4]=0`), and builds the small panel rect before the
  `time_a.tf` lookup, not after.
- `f4`'s text origin is `top + 3.0`, stored back into `top` before the loop and
  before `clip.top = (long)top`; the loop then advances that same variable by
  `v92()`. The clip's `right` comes from the *panel1* rect in use
  (`panelRect.right`, reassigned past 0x172), not from `m_rect.right`; VC6 keeps
  that one value on the x87 stack across the two branches (`fstp st(0)` pops
  it when a branch overwrites it). 0.7038 -> 0.8175.
- `Find`'s loop counter is signed (`jl`, not `jb`): `for (long i = 0; ...)`.
- Slot `0x15C` takes the **font name first**: the reference pushes `2`, then
  `0x0A`, then `"arial"`, so the argument at the lowest address (and therefore
  the first parameter) is the string: `v87("arial", 0x0A, 2)`. The header had
  been declared `(dword, dword, char *)` to fit our call, which made the module
  pass `2` as the name pointer. `Init` 0.5249 -> 0.5308.

## Historical residue notes (2026-12-25; superseded by CLOSED 2026-12-26)

At that pass Accuracy = Progress = **98.86%**, `Implemented 20/20`, both vtables
100; every row is now 1.0000 (100.00%).

`Init` 0x100014c0 is exact (1.0000). Its RECT construction follows the
WSPOPUP pattern: a zeroed `base` RECT with field assignments in
`right`, `bottom`, `top` order, an `uvA` copy with changed `bottom`, and the
destination `rect` copy with `bottom` then `top` changed before `OffsetRect`;
the panel-2/3 uv literals are declared after `OffsetRect` and before the
texture lookup. The catch literals match the reference exactly (no leading
`>`), and the catalogue resolves the EH operands with `GLOBAL 0x10009970
void * _TI1H` and `LIBRARY 0x10002553 __CxxThrowException@8`.

| row | similarity | residue |
|---|---|---|
| `f4` 0x10001c70 | 1.0000 | Closed: the float rectangle is a `RECT_F` local (`left`/`right`/`bottom`/`top` at +0/+4/+8/+C), so its 16-byte stack object shares the dead `flags` slot; the stored fields land at `-0x20`/`-0x18`/`-0x14` and `right` stays in x87, giving the reference frame `0x8c` and exact slot pairing. |

`ProcessMessage` 0x10001990 (three-argument overload) is exact: the typed
catch logs the caught value `(void *)e` (not `&e`) and rethrows `throw 0`; its
4-byte exception-object temporary is the reference's extra frame slot
(`sub esp,0xc`). Full body and both catch funclets match the reference.

`ProcessMessage(LPBYTE)` 0x10001a90 is exact: its `try` block covers the
leading null and `head.type` checks, so VC6 emits the EH try-level store
(`[ebp-4] = 0`) in the entry block; the rest of the body and both catch
funclets already matched.

Everything else is 1.0000: `Find`, `PANEL::PANEL`, `Setup`,
`SetupTextured`, `SetRect`, `Draw`, `CreateEntity`, `~MESSAGE_TERMINAL`,
`ProcessMessage(LPBYTE)`, the folded `Entity` bodies and both tables.

## Multithreaded CRT + missing code closure (2026-12-18)

The reference links the multithreaded static CRT (`__getptd`, `__lock`, `__unlock`, `__mtinitlocks`, `__mtdeletelocks`, `__lock_file`, `__unlock_file`), not single-thread `LIBC`. `targets.json` now overrides `/ML` with `/MT` (keeping `/GX`) and adds `/INCLUDE:` for the remaining 11 LIBCMT members missing from `.text` (dosmap, llshl, close, commit, lseek, write, _file, _freebuf, closeall, fclose, fflush). Imports are now identical to the reference (57 KERNEL32 + USER32 `GetCursorPos`, including the critical-section/TLS APIs); `.text` is `0x749a` accepted/analysis vs ref `0x73ea`. ICF folded marker symbols `0x10002050` -> `?ProcessMessage@Entity` and `0x10002070` -> `?f4@Entity`; that pass restored `reccmp` 96.33 / 20/20 and both vtables 100% (later passes closed all rows at 100.00%). Missing code-member scan is clean; remaining Rich COUNT-DIFF (`0x10000` 76/74, `0xa1fe8` 95/82) is data-only/unmarked closure counts.

## Parser boundary audit (2026-12-26)

The independent boundary audit (`docs/parser-boundary-audit-2026-12-26.md`; full per-project report `reports/reccmp/parser-boundary-audit-2026-12-26.md`) confirms **4** repaired function boundary/instruction-set row(s) in this target; all now match the independent oracle (`ok`, or adjudicated `eh_outside_limit` warning only).

- EH funclets: 4

Changed rows: `0x100014c0` MESSAGE_TERMINAL::Init, `0x10001990` MESSAGE_TERMINAL::ProcessMessage(unsigned long, unsigned long, unsigned long), `0x10001a90` MESSAGE_TERMINAL::ProcessMessage(unsigned char *), `0x10001c70` MESSAGE_TERMINAL::Realize.

Canonical `--nolib` and `_full` reports were regenerated after the parser boundary fix.

## Player state owner (P4, 2026-12-31)

The object returned by event `0xBC5` (`MSG_CORE_GET_PLAYER = 3013`) at
`+0x050`/`+0x7A0` is the current `PLAYER *`; the partial `MT_WIDGET_STATE`
view and its padding are removed. `Init` stores the result in
`PLAYER *m_player` (`+0x050`) and copies it to `PLAYER *m_statePlayer`
(`+0x7A0`), matching the reference two stores from one call. `Realize` reads
`m_statePlayer->m_pointers.m_stateFlags` at `+0x94` (flags `2`/`4`/`0x10`/
`0x40`), the same ship-state word `NAVIGATOR::Realize` uses for the city,
boarding and assault map buttons that shift the message panel. A VC6 layout
probe confirms `sizeof(MESSAGE_TERMINAL)=0x7AC`, `m_player=0x50`,
`m_statePlayer=0x7A0`, `m_keyDown=0x7A4`, `m_textHeight=0x7A8`, and
`PLAYER_POINTERS::m_stateFlags=+0x08` (`+0x94` absolute in `PLAYER`);
reccmp `--nolib` rows are unchanged
(20/20, 100.00%).

## Array-offset cleanup H3 (2026-12-30)

- `MESSAGE_TERMINAL::m_textLines` (A16): typed `char m_textLines[3][0x100]` (same 0x300
  bytes); all `<< 8` flat indexing replaced by row indexing, `memset` uses
  `sizeof(m_textLines)`.
- Build: MESSAGE_TERMINAL analysis rebuilt; reccmp --nolib all rows unchanged
  vs baseline-batchH.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `MT_KEYS.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.


## P5 named constants

- Touched files: `MESSAGE_TERMINAL.cpp`, `MT_PANEL.cpp`.
- Replaced literal loop bounds and fixed-array capacities with `sizeof(array)/sizeof(array[0])` and named capacities where applicable; no layout or behavior change and all 105 reccmp rows remain at baseline.

## Style-rule audit (MESSAGE_TERMINAL)

- Tree state: branch `main`, HEAD `fa18cd7f`; unstaged batch S-2 edits (SM-04).
- Scanner: `python tools\recon\style_rules_scan.py --module MESSAGE_TERMINAL --include-exempt --json %TEMP%\opencode\style-audit-after-s2.json`
- Summary: before candidate=8 (r6 8) -> after candidate=0; fixed 8, retained 0. Final global scan candidate 468; MESSAGE_TERMINAL candidate 0.

| Rule | Candidate | Triaged | Verdict/action | Evidence |
|---|---:|---|---|---|
| 1-5, 7-8 | 0 | 0 | - | - |
| 6 names | 8 | 8 | fixed 8 | `MESSAGE_TERMINAL.cpp:122-123,129-130` `uvA2/uvB2/uvA3/uvB3` -> `timeImageRegion/timeSourceSpan/speedImageRect/speedSourceRegion` (buckets 4/8/5/9 preserved); `:139,298,337,393` `catch (int e)` -> `catch (int errorValue)` (bucket 5 preserved; AppendTrace uses updated) |

- Retained exceptions: none.
- Original-engine bug references: none new; GOG patches: none.
- Cross-module checks: `MESSAGE_TERMINAL.h` unchanged and included only by MESSAGE_TERMINAL sources; only MESSAGE_TERMINAL rebuilt.
- Mandatory checks after edits:
  - build.ps1: accepted+analysis OK; build_debug_vc6.py --skip-build parity `.text 0x749a` bytes on both sides.
  - reccmp --nolib: 20/20 implemented, Accuracy/Progress 100.00% (all rows exact; equal baseline).
  - datacmp: 7 variables, 0 issues; verexp: empty; reccmp-vtable: 2/2 100%; annotations_lint --strict: clean; pytest: 177 passed; git diff --check: clean; EOL C/C++ CRLF, docs/notes LF.
- Open questions/residues: none (100.00%).

## Original bug fixes (2027-01-02)

- #380: Copy payload text into line buffers with bounded strncpy plus explicit terminators for both append and shift paths.
- #403: Add MESSAGE_TERMINAL constructor initializing m_font=INVALID_FONT and m_api/service pointers; guard destructor ReleaseFontPage on both.
- #404: Guard g_keytable lookups and route catch-handler trace logging through a NULL-checked helper.
- #526: `ProcessMessage(LPBYTE)` removes the dead NULL check on the `char[1]` payload text array and rejects nonzero `head.id < sizeof(MESSAGE_HEAD) + sizeof(dword)` (legacy `id == 0` preserved) before reading payload; bounded line copies remain; covered by `message_terminal_process_message_truncates_long_lines` short-packet case; `MESSAGE_TERMINAL` built clean.

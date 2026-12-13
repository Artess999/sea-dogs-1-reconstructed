# MESSAGE_TERMINAL — first pass (recon + skeleton)

Status: **IN PROGRESS** (2026-12-13). First pass started: the toolchain
fingerprint says SP3 (`0x0b/8447` x3 module objects, 76 CRT entries) but the
reference **links the C++ exception runtime**, so this target is the one
exception to plan decision 8 (`/GX-`): it needs `/GX`. The source directory
currently holds only a build probe, so no reccmp row is measured yet.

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

The panel layout is resolved: `MT_PANEL` is `{ SERVICE *m_owner; MT_FACE
m_face[6]; long m_handle; RECT m_rectA, m_rectB, m_rectC; }` = 0xF8, with
`MT_FACE` exactly the `WS_FACE` shape (`x,y,u,v,color,back,a,b`). The six faces
are two triangles at +0x04 and +0x64 — the two `service v12` calls in `Draw`
pass `&m_face[0]` and `&m_face[3]`, and the geometry writes at +0x1C/+0x20
(face0 a/b), +0x24/+0x28 (face1 x/y), … fit that structure with no overlap.

Implemented in this increment: `MT_KEYTABLE::Find` (94.44% — links now that f5
calls it), `MT_PANEL::Setup` (`0x10001060`), `MT_PANEL::SetRect` (`0x10001300`)
and `MT_PANEL::Draw` (`0x10001390`) — the last three are dropped by `/OPT:REF`
until `Init` constructs the panels, so they have no row yet. `f5`
(`ProcessMessage(DWORD,DWORD,DWORD)`) is implemented with the key-table logic
(34.78%; the residue is the try/catch EH shape and the catch block's
`g_log->v01` calls, which still need the reference's log interface).

Gradient constants in `.rdata`: `0x100090f4` = 0.4, `0x100090f0` = 1.0; the
faces use `k = 0.4 / (bottom - left)`, with `k`/`k+1` alternating per face.

Current measured state after the panel-layer commit: 14/21 rows at 70.49% (the numbers move with ICF alias flips while the big handlers are still stubs). SetupTextured is now implemented too but unlinked.
(`reports/reccmp/MESSAGE_TERMINAL.json`). Remaining bodies: `SetupTextured`
(`0x100011b0`, 334 B), `Init` (`0x100014c0`, 1225 B), `ProcessMessage`
(`0x10001a90`, 452 B), `f4` (`0x10001c70`, 959 B), plus the f5 catch block and
the `CreateEntity` ctor-unwind frame.

`vapi.h` gained slots 65..89 (`v89(dword)` for the destructor's `0x164`
release) and `v12`/`v60` return/argument types for `Init`; no other target
calls them.

## Frame and CreateEntity

The class is `MESSAGE_TERMINAL` with four separate `MT_PANEL` members at
+0x98/+0x190/+0x288/+0x380 (an array makes VC6 emit a construction loop instead
of the reference's four unrolled `lea ecx`/`call` pairs).

| ref address | body | our build |
|---|---|---|
| 0x10001030 | `MT_PANEL::MT_PANEL` (38 B) | 37 B, byte-identical stores, one `mov` shorter |
| 0x100013c0 | `CreateEntity` (146 B) | 84 B — the reference passes `new` through the ctor unwind frame (state byte + `SEH_*`), ours inlines the implicit ctor without it |
| 0x10001460 | `~MESSAGE_TERMINAL` (90 B) | 90 B |
| 0x100020b0 | scalar deleting destructor (30 B) | compiler-generated, calls the dtor |

Open frame question: the reference's `CreateEntity` keeps the ctor EH frame
(`mov [esp+var_10],esi`, state byte 1..4 per panel, `SEH_*`), which VC6 emits
when a member of the constructed object is unwindable. A user-defined empty
`MESSAGE_TERMINAL()` instead emits a separate ctor body (the reference has
none); a non-trivial `MT_PANEL` destructor was tried and did not trigger it.

Gotcha: helper bodies that no linked body calls are dropped by `/OPT:REF`, so
they are absent from the PDB until their callers exist — do not read that as
missing source.



# Documentation index — the single map

> **Status: ACTIVE MAP (2026-12-12).** This page is the only map of the
> documentation. It never overrides `plan.md`. **Goal of record:** reproduce
> `ref/` (104 DLLs + `ENGINE.exe`) function by function, measured by
> `reccmp --nolib` at `Accuracy 100.00%` / `Progress 100.00%`.

## Current state (2026-12-18)

Target count: 104 DLLs + `ENGINE.exe` = **105**. Twenty-six targets are in progress:
`FIRE` 16/16 at 96.80%, `WS_BACKGROUND` 19/19 at 90.75%, `WS_HMENU` 15/15 at 99.63%, `WS_EDITSTRING` 18/18 at 97.58%, `MESSAGE_TERMINAL` 20/20 at 96.33%, `exp_piece` 15/15 at 96.86%, `sky` 11/11 at 94.43%, `FOUNTAIN` 23/23 at 95.98%, `l_flare` 17/17 at 95.91%, `Fish` 26/26 at 97.16%, `WS_SLIDER` 19/19 at 99.22%, `DemoLogic` 20/20 at 97.09%, `BALLISTIC` 24/24 at 96.83%, `Lightning` 20/20 at 93.21%, `EXPLOSION_X` 46/46 at 99.68%, `shelf` 13/13 at 92.56%, `FORT` 21/21 at 95.41%. The finished first passes have `datacmp` 0 issues, all vtables at 100% and a clean PE structural missed-method audit (`gap-unexplained` 0, no strong structure-only start; four documented jump-table spans, in `WS_VMENU`, `WS_BACKGROUND`, `WS_HMENU` and `WS_EDITSTRING`). `FIRE` has its first pass complete as well (16/16, `datacmp` 0, `verexp` empty, three vtables at 100%, audit clean); its open rows are residues. Per-row
detail and residues live in `notes/`. `TOUCH` (pilot) is **closed**: 9/9, `reccmp --nolib` 100.00 / 100.00,
`datacmp` 5 variables / 0 issues, `verexp` empty, both vtables 100, audit clean
(`gap-unexplained` 0, 0 strong structure-only starts), Rich set identical
including counts (`COMPILER-MATCH`); `.text` `0x4322`, `.rdata` `0x85e` and
`.data` `0xd00` equal the reference, `.reloc` is `0x53c` against `0x540`.
`ProcessMessage` is exact after the single-guard/single-return source shape
restored the shrink-wrapped `push edi` (`notes/touch.md`).
`MODULE_LOADER` is **closed**: 11/11,
`reccmp --nolib` 100.00 / 100.00 effective, `datacmp` 0, `verexp` empty, both
vtables 100, audit clean; its folded-body link order is the one documented
difference (`notes/module_loader.md`). `Fakel` is **closed**: 16/16, `reccmp --nolib` 100.00 / 100.00 effective
(all 16 rows raw exact, raw sum 16.0000; target flag `/Ow`, typed
`FAKEL_MESSAGE_CURSOR` payload union, and `m_170` used for both `v50`/`v59`),
`datacmp` 0, `verexp` empty, three vtables 100, audit clean, all four section
sizes and the Rich counts equal the reference (`notes/fakel.md`). `Binokular` is
**closed** as well: 9/9 at 100.00 / 100.00, `datacmp` 0, `verexp` empty, both
vtables 100, audit clean, all four section sizes and the Rich counts equal the
reference; `SetQuad` is a non-static member (`__thiscall` `mov ecx, ebx`) and
`Init` calls both `v50`/`v59` through `m_api` (`notes/binokular.md`).
`Shadow` is **closed** as well: 10/10, 100.00 / 100.00 effective (raw sum
9.6340; `ProcessMessage` and `f4` differ only in schedule and register roles),
`datacmp` 1 variable / 0 issues, `verexp` empty, both vtables 100, audit clean,
`.text`/`.rdata` and the Rich counts equal the reference; `.data`/`.reloc` carry
one fewer copy of the `"coordinator"` literal (`notes/shadow.md`).
`Marker` is **closed**: 21/21 at 100.00 / 100.00 (all rows raw exact),
`datacmp` 1 variable / 0 issues, `verexp` empty, three vtables 100, audit clean
(`gap-unexplained` 0), and all four section sizes plus the Rich counts equal the
reference. The count is 21 because IDA merged `CreateEntity` and `??0MARKER`
into one body (a tail `jmp`); catalogued separately, both are exact.
`ProcessMessage` closed by advancing `message` to the payload view and reading
`MESSAGE_PAYLOAD_WORD` fields with `id == m_entries[i].m_target` comparand
order; element `Realize` closed via a function-local `#pragma optimize("w",
on)` (module-wide `/Ow` or `/Oa` breaks `MARKER::Init` in the other TU)
(`notes/marker.md`).
`Fly` is **closed**: 17/17, `reccmp --nolib` 100.00 / 100.00 (all 17 function
rows and all 3 vtables raw exact), `datacmp` 0, `verexp` empty, audit clean,
`.text` `0x4702`, accepted `.rdata` `0x8b9` and `.data` `0xd20` equal to the
reference, Rich `COMPILER-MATCH`. The second pass closed `ProcessMessage`
0.8916 -> 100 via the hoisted payload cursor and `FLY_VEC3` float constructor,
and `Realize` 0.7243 -> 100 via the same constructor, local computed
`y`/`z`/`x` values stored `x`/`y`/`z`, and the `0.1f` literal (`notes/fly.md`).
`Fire2` is **closed**: 16/16, `reccmp --nolib` 100.00 / 100.00 effective
(15 rows raw exact; `ProcessMessage` raw 0.98684 / effective 100), `datacmp` 0,
`verexp` empty, three vtables 100, audit clean; `.text` `0x45f2` on both sides,
`.rdata`/`.data` equal the reference. `ProcessMessage` uses the typed
`FIRE2_MESSAGE_CURSOR` union and target flag `/Ow`; only the placement of
`mov ecx,3` in the constant-size `memcmp` expansion remains raw
(`notes/fire2.md`).
`EXPLOSION` had its first pass: 10/10 at 92.79, `datacmp` 2 variables / 0
issues, `verexp` empty, both vtables 100, audit clean; `.rdata`/`.data`/`.reloc`
and `.text` (`0x46e2`) equal the reference, with the three open rows being
scheduling/slot tie-breaks; `/Ow` raised `f4` to 0.7750 (`notes/explosion.md`).
`Fire_Candle2` is **closed**: 18/18, `reccmp --nolib` 100.00 / 100.00 effective
(17 rows raw exact; `ProcessMessage` raw 0.97546 / effective 100), `datacmp` 0,
`verexp` empty, three vtables 100, audit clean (one padding-only gap);
`.text` `0x4712`, `.rdata`/`.data`/`.reloc` equal the reference. `Init` is
exact via the explicit `m_handles` fill loop, and `ProcessMessage` uses the
typed `FIRE_CANDLE2_MESSAGE_CURSOR` union (`float *`/`dword *`) idiom for the
type-0x0E payload, replacing the rejected raw `dword *` + `bits[]` shortcut;
the remaining raw difference is scheduler placement only
(`notes/fire_candle2.md`).
`animal` is **closed**: 15/15, `reccmp --nolib` 100.00 / 100.00 effective
(raw sum 14.9915; `Init` differs only in one store slot), `datacmp` 0,
`verexp` empty, three vtables 100, audit clean; `.text` `0x4672`, `.rdata`
`0x8bf` and `.data` `0xd20` equal the reference, `.reloc` `0x584` against
`0x588` (`notes/animal.md`).
`Fakel2` is **closed**: 17/17, `reccmp --nolib` 100.00 / 100.00 (all 17 rows raw
exact), `datacmp` 0, `verexp` empty, all three vtables 100, Rich
`COMPILER-MATCH`, audit clean (one padding-only gap); `.text` `0x4742`, accepted
`.rdata` `0x88c` and `.data` `0xd20` equal the reference, `.reloc` `0x564`
against `0x568`. Target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` keep the
base ctor and Entity stubs out of line; `strcmp(frame->name, "fkl")` expands to
the reference direct 4-byte `repe cmpsb`, the `for`/`found` loop matches the
control flow, and `FAKEL2_NODE::m_pos = pos` with `m_34` before `m_30` closes
the found-block schedule (`notes/fakel2.md`).
`TOOLS_LAUNCHER` had its first pass: 13/13 at 97.04, `datacmp` 1 variable / 0
issues, `verexp` empty, both vtables 100, audit clean; `.text` is `0x4772` on
both sides and `.rdata` is equal, `.data` is `0x40` short (two literals the
reference keeps and nothing references), the Rich set is identical, and the two
open rows are the out-of-line helpers `BuildMenu` 0.8804 and `Load` 0.7349
(zero-iota register choice and instruction order only); `/Ow` raised Accuracy
96.77 -> 97.04 (`notes/tools_launcher.md`).
`SHADER` is **closed**: 17/17, `reccmp --nolib` 100.00 / 100.00 (16 rows raw
exact; `Init` aligned raw 96.90 / effective 100), `datacmp` 3 variables /
0 issues, `verexp` empty, all three vtables 100, audit clean (no span in the
module's own range that is not padding); `.text` `0x4792`, `.rdata` `0x89f`
and `.data` `0xec0` match the reference, `.reloc` is `0x5bc` against `0x5c2`
(same 593 entries), Rich identical including counts (`COMPILER-MATCH`).
Target flag `/Ow` aligns `ProcessMessage` register allocation and `Init`
scheduling; the typed `SHADER_MESSAGE_CURSOR` union, 0x0D-first switch and
explicit zero-initialized `.data` globals make `ProcessMessage` and `f4` raw
100 (`notes/shader.md`).
`Linker` is **closed**: 16/16, `reccmp --nolib` 100.00 / 100.00 (15 rows raw
exact; `Realize` aligned raw 88.06 / effective 100), `datacmp` 0, `verexp`
empty, all three vtables 100, audit clean; `.text` `0x4472`, `.rdata` `0x88f`,
`.data` `0xd00` and `.reloc` `0x558` all equal the reference, Rich identical
including counts (`COMPILER-MATCH`). Target flag `/Ow` aligns `ProcessMessage`
scheduling; the typed `LINKER_MESSAGE_CURSOR` union restores its pointer walk,
and calling both `Init` helpers through `m_170` removes the extra `mov eax,edi`,
making both rows raw 100 (`notes/linker.md`).
`MODEL` is **closed**: 15/15, `reccmp --nolib` 100.00 / 100.00 (all 15 rows
raw exact), `datacmp` 0, `verexp` empty, all three vtables 100, audit clean;
`.text` `0x4382`, `.rdata` `0x88e`, `.data` `0xd00` and `.reloc` `0x558` all
equal the reference, Rich identical including counts (`COMPILER-MATCH`). Target
flag `/Ow` plus the typed `MODEL_MESSAGE_CURSOR` cursor (with the increments
placed on either side of the `pos`/`dir` copies) makes `ProcessMessage` raw
100; `Init` calls both helpers through `m_158` (`notes/model.md`).
`WS_VCHECK` is **closed**: 13/13, `reccmp --nolib` 100.00 / 100.00 (all rows
raw exact), `datacmp` 0, `verexp` empty, both vtables 100, audit clean;
`.text` `0x5582` and accepted `.rdata` `0x932` equal the reference, Rich
identical including counts (`COMPILER-MATCH`). Target flag `/Ow`; declaring
`long size[2]` before `head` at function scope puts the 4-byte temporary slot
before the header copy and fixes the frame shift plus both x87 row-height
orders, while a named `dword flag` in `0x38F` matches the `edx`/`bl`/`ecx`
register roles (`notes/ws_vcheck.md`).
`WS_VRADIO` is **closed**: 13/13, `reccmp --nolib` 100.00 / 100.00 (all rows
raw exact), `datacmp` 0, `verexp` empty, both vtables 100, audit clean;
`.text` `0x5542`, accepted `.rdata` `0x932` and `.data` `0xee0` equal the
reference, `.reloc` `0x60e` against `0x610`, Rich identical including counts
(`COMPILER-MATCH`). Target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`
disable `/Gf` string pooling (`/Ow` closes `Init`; `long size[2]` and
`MESSAGE_HEAD msg` at function scope before `text`, typed `cursor.rect` and
`m_rowHeight + m_area.left` close `ProcessMessage`) (`notes/ws_vradio.md`).
`CANCLOUDS` had its first pass: 10/10 at 95.87, `datacmp` 3 variables / 0
issues, `verexp` empty, both vtables 100, audit clean (`gap-unexplained` 0,
0 strong structure-only starts); `.rdata` (accepted) and `.reloc` equal the
reference, `.text` is `0x4862` against `0x4872` and `.data` `0xd20` against
`0xd40`. Eight rows are exact; the two open rows are compiler tie-breaks
(`ProcessMessage` 84.72, `Realize` 73.93) (`notes/canclouds.md`).
`Fakels_Group` had its first pass: 18/18 at 97.57, `datacmp` 0 variables /
0 issues, `verexp` empty, all three vtables 100, audit clean (module range has
no unexplained span; the one gap-unexplained is padding only, 0 strong
structure-only starts); `.rdata` (accepted), `.data` and `.reloc` equal the
reference and `.text` is `0x4892` against `0x48a2`. Fifteen rows are exact; the
three open rows are compiler tie-breaks (`Init` 96.97, `ProcessMessage` 66.24,
`Realize` 93.12); `/Ow` raised Accuracy 96.10 -> 97.57 (`notes/fakels_group.md`).
`FIRE1` had its first pass: 17/17 at 97.25, `datacmp` 0 variables / 0 issues,
`verexp` empty, all three vtables 100, audit clean (`gap-unexplained` 1 with 0
non-padding bytes, 0 strong structure-only starts); `.rdata` and `.data` equal
the reference, `.text` is `0x49a2` against `0x49b2` and `.reloc` `0x588` against
`0x58c`. Fourteen bodies are exact; `Init` is effective-only (raw 0.9853), and
the two open rows are compiler tie-breaks (`f4` 93.43, `ProcessMessage` 59.78)
(`notes/fire1.md`).
`FirePlace2` had its first pass: 18/18 at 95.03, `datacmp` 0 variables / 0
issues, `verexp` empty, all three vtables 100, audit clean (`gap-unexplained` 1
with 0 non-padding bytes, 0 strong structure-only starts); `.rdata` (accepted),
`.data` and `.reloc` equal the reference and `.text` is `0x49b2` against
`0x49e2`. Fourteen bodies are exact; `Init` is effective-only (raw 0.9861), and
the three effective open rows are compiler tie-breaks (`f4` 70.35,
`ProcessMessage` 43.19, `Realize` 97.06) (`notes/fireplace2.md`).
`DIALOG_EDITOR` is **closed**: 13/13, `reccmp --nolib` 100.00 / 100.00
effective (12 rows raw exact; `BuildMenu` raw 98.02 / effective 100), `datacmp`
3 variables / 0 issues, `verexp` empty, both vtables 100, audit clean
(`gap-unexplained` 0, 0 strong structure-only starts); `.text` `0x49a2` against
`0x49b6`, `.rdata` `0x906` against `0x996` and `.data` `0xef8` against `0x1e18`
(dead-TU literals). `Init` and `ProcessMessage` are raw exact (target flag
`/Ow`; `Init` uses the parenthesized float height and earlier `m_5D4`
assignment; `ProcessMessage` uses the `switch (reserved)` case-1 dispatch);
`BuildMenu` is the only effective-only row (`notes/dialog_editor.md`).
`coordinator` is **closed**: 24/24, `reccmp --nolib` 100.00 / 100.00 effective
(raw sum 23.991150; only `Realize` is effective-only at raw 99.12), `datacmp`
10 variables / 0 issues, `verexp` empty, both vtables 100, audit clean
(`gap-unexplained` 1 with 0 non-padding bytes, 0 strong structure-only starts);
`.text` (`0x6952`), `.rdata` (`0xa74`) and `.data` (`0x1080`) equal the
reference, `.reloc` is `0x72a` against `0x72e`, and the Rich set is identical
(`COMPILER-MATCH`). `Init` is exact after both nested `v50`/`v59` calls go
through `m_api`; `f5` is exact after restoring the shared cleanup/failure label
layout (`notes/coordinator.md`).
`sea_sector` had its first pass: 14/14 at 99.72, `datacmp` 0 variables / 0
issues, `verexp` empty, both vtables 100, audit clean (`gap-unexplained` 1 with
0 non-padding bytes, 0 strong structure-only starts; all spans in the module
range are padding/data); `.text` is `0x6702` against `0x67dc`, `.data` `0x2220`
against `0x2378` (dead month/date literals plus pooled copies) and the Rich set
is `LIB-DIFF` from the dead TU's CRT closure (the three module objects match).
Twelve bodies are exact; the target flag `/Ow` raised `Init` 92.46 -> 94.84 and
clean statement order (`m_0C = 1` before `v29`, view fields `left`, `right`,
`mode`, `top`, `bottom`, `scale`, `handle`, `flag`) raised it to 96.03, the one
open effective row, while `~SEA_SECTOR` (raw 98.18) and `ProcessMessage` (raw
99.69) are effective 100; all compiler scheduling/zero-register tie-breaks
(`notes/sea_sector.md`).
`Blood` had its first pass: 19/19 at 97.11 (the inventory's 18 module bodies
plus `0x10001020 BLOOD::BLOOD`, which IDA merged into `CreateEntity` via the
tail `jmp`), `datacmp` 1 variable / 0 issues, `verexp` empty, all three vtables
100, audit clean (`gap-unexplained` 2 with 0 non-padding bytes, 0 strong
structure-only starts; all unexplained spans are in the CRT range); `.text` is
`0x4df0` against `0x4e1c`, `.data` `0xd58` against `0xd38`, `.rdata` and
`.reloc` equal, Rich `LIB-DIFF` (module objects match; reference carries one
MASM object). The target flag `/Ow` closed `~BLOOD` and `ProcessMessage`;
sixteen bodies are exact and the three open rows are compiler
x87/frame-layout tie-breaks (`notes/blood.md`).
`SPYGLASS` is **closed**: 18/18, `reccmp --nolib` 100.00 / 100.00 (all 18 rows
raw exact), `datacmp` 0 variables / 0 issues, `verexp` empty, all three vtables
100, audit clean (`gap-unexplained` 1 with 0 non-padding bytes, 0 strong
structure-only starts); `.text`, `.rdata` and `.data` sizes equal the reference
(`0x4a92`, `0x8e1`, `0xd40`, `.data` blocks in the reference order and bytes),
`.reloc` `0x580` against `0x584` and Rich `COMPILER-MATCH`. `Init` is exact
after matching the reference's independent `view`/zoom-limit assignment order
(fixing the `edi`/`ebx` roles and descriptor store schedule), and `BuildOcean`
is exact after indexing `m_ocean[i][j].field` directly instead of through a
local `face` pointer (restoring the reference store schedule); target flags
`/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` replace `/O2`'s `/Gf` string pooling so
the four `"f"` literals and f5 branches stay separate, and `/Ow` matches the
reference's alias-allowing scheduling (`f4` 100, `f5` 100, inline destructor
100); folded Entity stub link order is permuted (`notes/spyglass.md`).
`ITEM` is **closed**: 16/16, `reccmp --nolib` 100.00 / 100.00, `datacmp` 0
variables / 0 issues, `verexp` empty, all three vtables 100, audit clean
(`gap-unexplained` 1 with 0 non-padding bytes, 0 strong structure-only starts);
`.text` (`0x4502`), `.rdata` (`0x88d`) and `.data` (`0xde0`) sizes match the
reference and module string blocks equal, `.reloc` `0x57a` against `0x580`,
Rich `COMPILER-MATCH`. All 16 bodies are exact; the `switch`/vector-struct
ProcessMessage form reproduces the reference body, while the folded Entity
stub link order is permuted (link-order diagnostic only). Target flags
`/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` keep the repeated model-name literals
separate (`notes/item.md`).

`exp_piece` had its first pass: 15/15 at 96.86, `datacmp` 0 variables / 0
issues, `verexp` empty, all three vtables 100, audit clean (`gap-unexplained`
0 with 0 non-padding bytes, 0 strong structure-only starts; all unexplained
spans and the single code span are in the CRT range); `.data` matches the
reference (`0xda0`, module string blocks equal), `.rdata` is `0x8b2` on both
sides but its constant pool order/duplicate differs, `.text` is `0x4b92`
against `0x4b82`, `.reloc` `0x5bc` against `0x5c0`, Rich `COMPILER-MATCH`.
Twelve bodies are exact; the open rows are `Init` 95.79, `ProcessMessage`
96.21 and `Realize` 60.83 (inline `EXP_VEC` struct/operator form, 337 vs 337
instructions; frame `0x7c` vs `0x6c` from extra temp vector slots and a
separate factor slot, plus x87/compare scheduling), all compiler generation
residuals. `.text` is `0x4b92` against `0x4b82` (`.reloc` `0x5bc` against
`0x5c0`). Target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` keep the
repeated string literals separate; folded Entity stub link order is permuted
(`notes/exp_piece.md`).

`Make_Light` is **closed**: 15/15, `reccmp --nolib` 100.00 / 100.00,
`datacmp` 1 variable / 0 issues, `verexp` empty, all three vtables 100, Rich
`COMPILER-MATCH`, audit clean (`gap-unexplained` 0 with 0 non-padding bytes,
0 strong structure-only starts); `.text` (`0x4592`) and `.rdata` (`0x890`,
accepted) sizes match the reference, all `.data` bytes match up to the
shorter size (`0xd20` against `0xd40`; the reference has a 0x20 zero tail)
and `.reloc` is `0x566` against `0x56c`. All 15 bodies are exact; target flags
`/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` keep the two `"fff"` literals separate
and reproduce the 0x12C frame (a `char name[MAX_PATH]` local, not 256 bytes)
(`notes/make_light.md`).

`sky` had its first pass: 11/11 at 94.43, `datacmp` 0 variables / 0 issues,
`verexp` empty, both vtables 100, Rich `COMPILER-MATCH`, audit clean in the
module range (`gap-unexplained` 1 CRT padding, 0 strong structure-only starts);
accepted `.rdata` (`0x9a9`) and `.data` (`0x1040`) sizes match, `.text` is
`0x6b72` against `0x6b62` and `.reloc` `0x72a` against `0x72c`. Seven bodies
and both 9-slot vtables are exact; the four raw open rows / three effective
rows are compiler tie-breaks (`SKY::SKY` 0.9167 raw / 100 effective aligned,
`f4` 77.74 with frame `0xE0` matching reference after REA verification and
outer-loop restructuring, `Realize` 78.05, `ProcessMessage` 82.98; `/Ow` raised
84.05 -> 85.16, volatile `m_C8` pairing raised it to 85.37, inlining the `f4`
shade expression raised it to 86.52, the `SKY_VEC3 m_light` constructor
grouping raised it to 92.15, the REA colour-store fix raised it to 92.37, and
moving the ring setup under `cols > 0` raised it to 94.32, and making the loop
accumulator `total` volatile raised it to 94.43) (`notes/sky.md`).

`FOUNTAIN` had its first pass: 23/23 at 95.98, `datacmp` 3 variables / 0 issues
(`g_tex1`, `g_tex2`, `g_mesh` all MATCH), `verexp` empty, both vtables 100,
Rich `COMPILER-MATCH`, audit clean in the module range (`gap-unexplained` 1
padding, 0 strong structure-only starts); accepted `.rdata` (`0x8ce`) and
`.data` (`0x1778`) sizes match, `.text` is `0x5132` against `0x5142`, `.reloc`
`0x60c` against `0x612`. Nineteen bodies and both 9-slot vtables are exact;
the four open rows are compiler tie-breaks (`Setup` 61.97, `FOUNTAIN_MESH`
ctor 66.46, `Render` 96.24, `ProcessMessage` 82.76; target flags
`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`) (`notes/fountain.md`).

`l_flare` had its first pass: 17/17 at 95.91, `datacmp` 1 variable / 0 issues
(`g_records` MATCH), `verexp` empty, all three vtables 100, Rich
`COMPILER-MATCH`, audit clean in the module range (`gap-unexplained` 0, 0 strong
structure-only starts); accepted `.rdata` (`0x8e0`) and `.data` (`0xf00`) sizes
match, `.text` is `0x4c72` against `0x4cb2`, `.reloc` `0x586` against `0x58a`.
With target flag `/Ow` fifteen bodies and all three 11/9-slot vtables are
exact; the two open rows are compiler tie-breaks (`f4` 61.29, `DrawQuad`
69.23). Reconstructing the vector-operator source shape raised `f4` from
43.66 to 61.29 (`notes/l_flare.md`).

`Fish` had its first pass: 26/26 at 97.16, `datacmp` 1 variable / 0 issues
(`__pRawDllMain` MATCH), `verexp` empty, all four vtables 100, Rich
`COMPILER-MATCH`, audit clean in the module range (`gap-unexplained` 2 CRT
padding, 0 strong structure-only starts); accepted `.rdata` (`0x90d`), `.data`
(`0xd20`) and `.reloc` (`0x5e8`) sizes match the reference, `.text` is `0x4db2`
against `0x4da2`. With target flag `/Ow`, 22 bodies and all four vtables are
exact; `FISH_UNIT::Update` is raw 96.81 / effective 100, and the three
effective open rows are compiler stack-slot/register tie-breaks
(`MakeMatrix` 70.75, `CreateEntity` 61.36, `FISH_GROUP::Update` 94.12)
(`notes/fish.md`).

`WS_SLIDER` is at 19/19, 99.22 / 99.22: `datacmp` 2 variables / 0
issues (`g_widget` and `g_height` MATCH), `verexp` empty, both vtables 100,
Rich `COMPILER-MATCH`, audit clean in the module range (`gap-unexplained` 0,
0 strong structure-only starts); `.text` (`0x5712`), `.rdata` (`0x992`) and
`.data` (`0xe60`) equal the reference, `.reloc` is `0x5fe` against `0x604`.
With target flag `/Ow`, 17 bodies and both vtables are exact; the two open
rows are compiler tie-breaks (`Draw` 96.64, `Realize` 88.57 after the preamble reorder) (`notes/ws_slider.md`).

`WS_SPIN` is **closed**: 13/13, `reccmp --nolib` 100.00 / 100.00 (all 13 rows
raw exact), `datacmp` 1 variable / 0 issues (`g_height` MATCH), `verexp` empty,
both vtables 100, audit clean in the module range (`gap-unexplained` 0, 0
strong structure-only starts); `.text` `0x49a2` against `0x4992`, `.rdata`
`0x8a0` against `0x950`, `.data` `0xd80` against `0xec0`, `.reloc` `0x57e`
against `0x5fa`, Rich `COUNT-DIFF` (module objects match; 6 fewer CRT C
objects, reference keeps the CRT math-error strings). Target flags
`/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` stop `/O2` `/Gf` string pooling and
match the reference literal layout at `0x10007030..0x100070ac`;
`ProcessMessage` is raw exact via the typed `WS_SPIN_MESSAGE_CURSOR` union,
`break`-shared notification tail and `0x38B` length/condition ordering
(`notes/ws_spin.md`).

`Tornado` is **closed**: 27/27, `reccmp --nolib` 100.00 / 100.00 effective
(raw sum 26.9817; 26 rows raw exact and `Init` raw 98.17 / effective 100),
`datacmp` 2 variables / 0 issues (`g_tornadoTex`, `g_smokeTex` MATCH),
`verexp` empty, all four vtables 100, Rich `COMPILER-MATCH`, audit clean in
the module range (`gap-unexplained` 3 CRT padding, 0 strong structure-only
starts). The catalogue splits IDA's merged `CreateEntity` and out-of-line
`??0TORNADO@@QAE@XZ` at `0x10001a00` (tail `jmp`), giving 27 rows.
`TORNADO_SMOKE::TORNADO_SMOKE` is exact via a clean nested `for (int j = 0;
j < 16; j++, k++)` loop over `row + j`, and `TORNADO_SMOKE::Update` is exact
via the flat `m_vertices[k]` index. Target flags
`/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy` avoid `/Gf` string pooling and keep the
two `"coordinator"` literals separate, reproducing `.data` `0x1080` in size
and bytes; `.text` `0x7002`, `.data` `0x1080` and `.reloc` `0x7fc` equal the
reference, `.rdata` is `0xa7d` against `0xa8d` (`notes/tornado.md`).

`DemoLogic` had its first pass: 20/20 at 97.09, `datacmp` 2 variables / 0
issues (`filebuf::openprot`, `__pRawDllMain` MATCH), `verexp` empty, all four vtables 100, Rich
`LIB-DIFF` (module objects match), audit clean in the module range
(`gap-unexplained` 2, 0 non-padding bytes, 0 strong structure-only starts).
Sixteen bodies are exact; the four open rows are compiler tie-breaks (`Init`
82.83, `Load` 79.00, `Realize` 98.68, `DEMOLOGIC_INNER::DEMOLOGIC_INNER`
80.00). Target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy` disable `/Gf` string
pooling; `.text` `0x7bd6` against `0x7bf6`, `.rdata` analysis `0xd32` / accepted
`0xd12` against `0xd32`, `.data` `0x2340` against `0x23f8`, reference `.rsrc`
absent (`notes/demologic.md`).

`BALLISTIC` had its first pass: 24/24 at 96.83, `datacmp` 2 variables / 0
issues (`g_textures`, `g_resource` both MATCH), `verexp` empty, all four
vtables 100, Rich `LIB-DIFF` (five module objects match; missing product 12
build 7291 object and CRT closure), audit clean in the module range
(`gap-unexplained` 2, 0 non-padding bytes, 0 strong structure-only starts).
Twenty-one bodies and all four vtables are exact; the three open rows are
compiler stack/scheduling/register tie-breaks (`ProcessMessage` 65.94,
`Realize` 71.78, `BALLISTIC_CLOUD::BALLISTIC_CLOUD` 86.14). Target flags
`/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` disable `/Gf` string pooling and add
`/Ow`; `.text` `0x5622` against `0x578c`, `.rdata` accepted `0x8e2` against
`0x8e2`, `.data` `0xdc0` against `0xdf8`, `.reloc` `0x62a` against `0x676`
(`notes/BALLISTIC.md`).

`Lightning` had its first pass: 20/20 at 93.21, `datacmp` 0 variables / 0
issues, `verexp` empty, all three vtables 100, Rich `COMPILER-MATCH`
(identical 7-entry set and counts, 2 TUs), audit clean in the module range
(`gap-unexplained` 1 with 0 non-padding bytes, 0 strong structure-only
starts; all 33 audit spans are CRT/library at or above `0x10004237`).
Sixteen bodies and all three vtables are exact; the four open rows are
compiler tie-breaks (`LIGHTNING::f4` 91.72, `GenerateStrike` 43.32,
`AddSegment` 44.48, `DrawThunder` 84.75). Target flag `/Ow`; `.text` `0x5272`
against `0x52e2`, `.rdata` accepted `0x8df` against `0x8df`, `.data` `0xd20`
equal, `.reloc` `0x5c2` against `0x5c0`. The inventory's `0x100022b9` is the
CRT `_srand` body, catalogued as LIBRARY (`notes/Lightning.md`).

`EXPLOSION_X` had its first pass: 46/46 at 99.68, `datacmp` 9 variables / 0
issues (`g_texture`, `s_particle_names`, `g_particle0..4`, `g_manager`,
`g_registry` MATCH), `verexp` empty, all seven vtables 100, Rich
`COMPILER-MATCH` (7 TUs), audit clean in the module range (`gap-unexplained`
0, 0 strong; all audit spans are CRT at or above `0x100037fc`); `.text`
`0x5682` equal, `.rdata` accepted `0x904` equal (analysis `0x924`), `.data`
`0xe18` equal and module block byte-identical to reference (table
`0x10008048`, forward strings `0x1000805c..0x1000809c`), `.reloc` `0x644`
against `0x650`. Forty-four rows are exact / effective 100 (including
raw-effective `Activate` 0.9730 and `Remove` 0.9545); the one open row is the
compiler tie-break `ProcessMessage` 0.8537 (clean `for (;;)` search with
local `groups`/`size`; residual VC6 register/schedule ordering).
`EnsureTextures` is 100 after replacing the pointer-bound loop with
`while (count < 5)` and `s_particle_names[count]`, which restores the
reference signed `jl`; `ITEM::Realize` is 100 after moving initialization
into the `slot < 64` loop with `if (ratio >= 1.0f) { ...; break; }`,
removing the extra `cmp ebx,0x40; jge` guard; `SPARK::Init` is 100 via
`m_api->v59(m_api->v50(2))` and `(-sa) * radius`, matching the register roles
and `fchs`/`fmul` order; `MANAGER::Add` is 100 after switching the loop bound
to field `m_count`, testing `index >= m_count`, and replacing the manual
16-pointer clear with `memset(&m_slots[index], 0, 0x10 * sizeof(EXPLOSION_X_ITEM *))`;
target flag `/Ob2` (`notes/EXPLOSION_X.md`).

`shelf` had its first pass on the reworked source: 13/13 at 92.56,
`datacmp` 2 variables / 0 issues (`g_zero`, `g_height` MATCH), `verexp`
empty, both vtables 100, Rich `COMPILER-MATCH` (1 TU), audit clean in the
module range (`gap-unexplained` 1 with 0 non-padding bytes, 0 strong; all
audit spans are CRT at or above `0x10004317`); `.text` `0x53a2` against
`0x53b2`, `.rdata` accepted `0x88b` equal (analysis `0x8ab`), `.data`
`0xd40` equal, `.reloc` `0x5a4` against `0x5a8`. Ten rows exact; the three
open rows are compiler tie-breaks: `SHELF` scalar deleting destructor 0.9130,
`SHELF::f4` 0.4172, `GenerateHeights` 0.7031. Target flag `/Ob2`
(`notes/shelf.md`).

`FORT` had its first pass: 21/21 at 95.41, `datacmp` 17 variables / 0 issues
(all module strings/globals plus `_TI2PAD` MATCH), `verexp` empty, all three
vtables 100, Rich `LIB-DIFF` (3 module TUs `0x0b/8447` match), audit clean in
the module range (`gap-unexplained` 2 with 0 non-padding bytes, 0 strong; all
audit spans are CRT at or above `0x10002127`). Seventeen rows are exact
(plus the three vtables) and four are compiler tie-breaks: `ProcessMessage`
0.6215, `FindTarget` 0.5996, `ReleaseTargets` 0.8160, `UpdateTarget` 0.9928
(one `movsx`/`movsx` order pair; console rounds it to 100.00%*). `.text`
`0x5f7a` against `0x60ba`, `.rdata` accepted `0xc2d`/analysis `0xc5d` against
`0xc3d`, `.data` `0xe40` against `0xef8`, `.reloc` `0x726` against `0x794`;
target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/FORT.md`).

`Smoke` had its first pass: 35/35 at 96.74, `datacmp` 4 variables / 0 issues
(`s_firePhaseSpeed`, `g_fireFortTexture`, `g_service3`, `g_log` MATCH),
`verexp` empty, all five vtables 100, Rich `COMPILER-MATCH`, audit clean in the
module range (`gap-unexplained` 3 with 0 non-padding bytes, 0 strong; the only
module-range span is `0x10001722` padding). Twenty-seven rows are exact and two
more are effective 100; the six open rows are compiler tie-breaks: `CFireFort::Init`
0.8636, `CFireFort::Prepare` 0.8853, `CSmoke::Init` 0.8875, `CSmoke::Update`
0.9227, `CSmokeContainer::Init` 0.8246, `CSmokeContainer::ProcessMessage`
0.4762 (common `MESSAGE*` signature with a local typed `SMOKE_FIELD*` cursor;
the reference updates `[ebp+8]` in place). `.text` `0x643a` against `0x644a`;
target flag `/Ob2` (`notes/smoke.md`).

`Rain` had its first pass: 18/18 at 94.26, `datacmp` 1 variable / 0 issues (local-static guard MATCH; `RAIN_DRAW_BUFFER buffer` GLOBAL annotated), `verexp` empty, all three vtables 100, Rich `COMPILER-MATCH`, audit clean in the module range (`gap-unexplained` 1 with 0 non-padding bytes, 0 strong). Fourteen rows are exact; `RAIN::Init` is effective 100 (raw 0.9921); the open rows are `RAIN::f4` 0.8276, `RAIN::DrawDrops` 0.3422 (318 vs 319 instructions, matching FP/op multiset; remaining register/spill/frame tie-breaks) and `RAIN::Realize` 0.7968. `.text` `0x5352` against `0x5382`, `.data` `0x42740` equal (`notes/rain.md`).

`FALL` had its first pass: 15/15 at 95.92, `datacmp` 6 variables / 0 issues (all string arrays MATCH), `verexp` empty, all three vtables 100, Rich `COMPILER-MATCH`, target flag `/Ow`, audit clean in the module range (`gap-unexplained` 1 with 0 non-padding bytes, 0 strong). Fourteen rows are exact; the only open row is `FALL::Realize` 0.3873 (1125 vs 1141 instructions, same 21 call sites/offsets and all operations present; stack-slot/x87 temporary materialisation and scheduling tie-break, frame `0x554` vs `0x558`). `.text` `0x7502` against `0x7522`, `.rdata`/`.data` equal (`notes/fall.md`).

`WS_LIST` is **closed**: 18/18, `reccmp --nolib` 100.00 / 100.00, `datacmp` 15 variables / 0 issues (all named string globals MATCH), `verexp` empty, both vtables 100, Rich `COMPILER-MATCH`, target flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`, audit clean in the module range (`gap-unexplained` 2 with 0 non-padding bytes, 0 strong; switch table `0x10001db0` documented, real `f5` body at `0x10001dd0`). Sixteen rows and both vtables are raw exact; `Init` and `ProcessMessage` are effective 100 with one scheduler instruction each. `f5` closed 91.46 -> 100 raw via function-scope `x`/`y`/`count`/`i`, shared `done:` exits for 0x201-final/0x204, and the `const long & visibleRows` alias restoring the exact wheel-clamp register schedule (557 instructions). `LayoutArrows` closed 71.34 -> 100 raw via local `float downTop`/`downBottom` reproducing the reference x87 copies and 4-byte spill slot (332 B / 78 instructions). `.text` `0x62f2` equal, `.rdata` equal (`notes/ws_list.md`).

`drunkard` had its first pass: 28/28 at 96.87, `datacmp` 25 variables / 0 issues (module string arrays and CRT guard MATCH; module `.data` block 502 B byte-identical to ref), `verexp` empty, all five vtables 100, Rich `LIB-DIFF` (only the linker Rich entry and library counts), audit clean in the module range. Twenty-three rows are exact; the open rows are `DRUNKARD::Init` 0.9875, `DRUNKARD::ProcessMessage` 0.6855, `DRUNKARD::Realize` 0.6676, `DRUNKARD::LoadAnimSet` 0.8399 and `DRUNKARD_FILE::Open` 0.9444 (compiler register/scheduling/stack tie-breaks). `.data` `0x2338` against `0x2418` is CRT date-string closure; `.text` `0x7d2c` against `0x7d1c`. Target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/drunkard.md`).

`CinemaSun` had its first pass: 17/17 at 94.81 (16 inventory module bodies plus the reference's own module-defined `_DllMain@12`, as in `DemoLogic`), `datacmp` 12 variables / 0 issues, `verexp` empty, both vtables 100, Rich `LIB-DIFF` (one reference-only library entry), audit clean in the module range. Fourteen rows are exact; open rows are `CINEMASUN::ProcessMessage` 0.6513, `CINEMASUN::Apply` 0.7924 and `CINEMASUN::LoadWeatherIni` 0.6739 (compiler register/slot/frame tie-breaks). `.text` `0x5f86` against `0x5fe6`, `.rdata`/`.data` equal; flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (`notes/cinemasun.md`).

`WSPOPUP` had its first pass: 39/39 at 99.15 (including `RECT_F::Floor` and the font helpers), `datacmp` 44 variables / 0 issues (plus the `0x1000b030` `"\\"` string marker), `verexp` empty, all four vtables 100, Rich `LIB-DIFF` (reference-only linker entries), audit clean in the module range. Thirty-eight rows are exact; `WSPOPUP_PATH::WSPOPUP_PATH` is 100 via literal `strcat(m_path, "\\")` and the `STRING` marker, `WSPOPUP_IDF::Open` is 100 via the standard error-exit `goto fail`, `WSPOPUP::ProcessMessage` is 100 via the type-14 `return 0;` early exit and the `__chkstk` library marker, and `WSPOPUP::CheckScroll` is 100 via combined `||` conditions with case braces; the open row is `WSPOPUP::Init` 0.6667 (reference retains dead local RECT initializer stack slots; reproducing them would need dummy locals). Module initialized `.data` block is byte-identical; `.text` `0x8810` against `0x898c` (`notes/wspopup.md`).

`cam_twn` had its first pass: 21/21 at 88.12, `datacmp` 27 variables / 0 issues (including the restored dead module strings `.PAD`, `controls.ini`, `control%d`, `Controls`, `%d,%d,%d,%d,%d` and the two dead `.rdata` function-name strings), `verexp` empty, all three vtables 100, Rich `COUNT-DIFF` (CRT closure only), audit clean in the module range. Thirteen rows are exact; the eight open rows are stack-slot/scheduling/branch tie-breaks (`chaek_free_pos` 0.3532, `xyztoaxay` 0.5200, `Realize` 0.6029, `f5` 0.6644, `CheckZombi` 0.6733, `Find` 0.7778, `ProcessMessage` 0.9144, `Init` 0.9484). Module `.data` and `.rdata` blocks match ref (`notes/cam_twn.md`).

`twn_fontoms` had its first pass: 36/36 at 96.52, `datacmp` 12 variables / 0 issues (all float/double constants MATCH), `verexp` empty, all four vtables 100, Rich `LIB-DIFF` (CRT/LNK closure only), audit clean in the module range. Twenty-eight rows are exact, `UpdateDirection` is effective 100 (raw 0.9661); the seven open rows are `Init` 0.9913 (reference `rep stosd` 17 dwords incl. adjacent slots; kept clean 15-entry queue init), `ProcessMessage` 0.8000, `CheckZombi`/`CheckMan` 0.7731, `CheckTrace` 0.8045, `Realize` 0.7317 and `LoadActions` 0.8738 (compiler stack/register/scheduling tie-breaks). 51 module strings annotated `STRING`; `.data`/`.rdata` module blocks identical (`notes/twn_fontoms.md`).

`ISLAND` had its first pass: 40/40 at 90.63 (39 inventory module bodies plus the empty `ISLAND_PATH` destructor and the CRT `_srand` wrapper), `datacmp` 51 variables / 0 issues, `verexp` empty, all six vtables 100, Rich `LIB-DIFF` (LNK/CRT closure), audit clean in the module range. Twenty-seven rows are exact; thirteen rows are compiler register/slot/branch/inline tie-breaks (`FindMarker` 0.5276, `Init` 0.5561, `LoadModels` 0.5641, `LoadContext` 0.5183, `ProcessMessage` 0.5845, `ResolveIni` 0.6294, `FortYouCanEnter` 0.6824, `FortAssault` 0.7129, `ISLAND_FORT_TIME` 0.7901, `GetValue` 0.8000, `Open` 0.9444, `ISLAND_PATH` 0.9663, `LoadIndex` 0.9744). `.rdata` equal, module `.data` block identical; flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy` + `winmm.lib` (`notes/island.md`).

`tacticlogic` had its first pass: 38/38 at 97.37 (36 inventory module bodies plus the compiler static-init `$E4` and atexit `$E2` helpers), `datacmp` 160 variables / 0 issues, `verexp` empty, all five vtables 100, Rich `LIB-DIFF` (LNK/CRT closure only), audit clean in the module range. Thirty-one rows are exact; seven rows are compiler codegen tie-breaks (`TACTIC_IDF::Open` 0.9444, `TACTIC_SHIP_TIME` 0.7901, `AddLink` 0.8667, `ShowResult` 0.8457, `ProcessMessage` 0.7164, `LoadNames` 0.9823 effective 100, `LoadShips` 0.8359). Module `.data` block `0x660` B identical, `.rdata` equal; flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/tacticlogic.md`).

`DAMAGE` had its first pass: 25/25 at 95.22, `datacmp` 14 variables / 0 issues, `verexp` empty, all three vtables 100, Rich `COMPILER-MATCH`, audit clean in the module range. Nineteen rows are exact (including slot4 `f4` and `MoveByNormal` at 100 via inline `MakeEdge`/`MakeCross`/`Normalize`/`AddNormal` helpers); six are compiler codegen/source-form tie-breaks (`CreateEntity` 0.9722, `ProcessMessage` 0.7973 (typed cursor, aligned type-14 tail), `SetStain` 0.6312, `FreeStain` 0.7459, `FindFreeStain` 0.9659 (aligned return-branch layout), `RestoreStain` 0.6654). `.rdata`/`.data` sizes equal, `.text` `0x6efa` against `0x6f0a`; flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/damage.md`).

`AlphaBlender` had its first pass: 36/36 at 94.04, `datacmp` 1 variable / 0 issues (`g_service` MATCH), `verexp` empty, all four vtables 100, Rich `COMPILER-MATCH`, audit clean in the module range. Twenty-seven rows exact; nine are compiler codegen/register/FPU tie-breaks (`CreateEntity` 0.5789, `ProcessMessage` 0.9694 (shared item/tail, direct `message->reserved` loop conditions; remaining case-0x10002 preheader and inlined `EnsureItemCapacity` realloc scheduling ties), `f4` 0.7113, `AddSegment` 0.9303, `Load` 0.9831 effective 100, `SetMatrix` 0.6897, `AddRecord` 0.7218, `BuildRenderList` 0.7313, `SortEntries` 0.5231). `.rdata` equal, `.data` `0xd18` vs `0xd38` (CRT closure); flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/alphablender.md`).

`sea` had its first pass: 24/24 at 96.33, `datacmp` 15 variables / 0 issues, `verexp` empty, all three vtables 100, Rich `COMPILER-MATCH`, audit clean in the module range. Seventeen rows exact; seven residues are `Init` 0.9645, `f4` 0.5183 (dead `rdtsc` read omitted; stack-slot/FPU scheduling and register roles), `Realize` 0.9684, `BuildWaveTables` 0.8203, `WaveHeight` 0.9630, `ProcessMessage` 0.8677, `SEA_MATRIX::Build` 0.9790. `.rdata` equal; `/Ow` target flag, 3 TUs (`notes/sea.md`).

`FORT_CANNON` had its first pass: 35/35 at 89.13, `datacmp` 45 variables / 0 issues, `verexp` empty, all four vtables 100, Rich `LIB-DIFF` (LNK/CRT closure), audit clean in the module range. Twenty rows exact; fifteen residues are compiler codegen tie-breaks (register/stack colouring, address/scheduling form, FP constant reassociation; path helper rows match the ISLAND-family scores). Module data block matches ref; flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy` (`notes/fort_cannon.md`).

`ABORDAGE_LOADER` had its first pass: 50/50 at 96.62 (`CalcAngle` closed via `ratio = (y1 - y2) / dx` + `atan(ratio)`; `ResolveIni` closed as `void`, the inlined `strcpy` leaves `eax` and callers ignore it; `FindMarker` is byte-exact with the documented C4700 dead-path local `n`), `datacmp` 167 variables / 0 issues (all globals/strings including dead ones MATCH), `verexp` empty, all three vtables 100, Rich `LIB-DIFF` (verified benign discarded-TU closure: 3 `AliasObj60` old-name weak aliases, 14/6 module objects, same code-bearing CRT members plus uncalled `strchr.obj`), audit clean in the module range. Forty-two rows are exact; eight rows are compiler codegen tie-breaks (`NormalizeAngle` 0.7119, `InitFace` 0.7500, `Init` 0.9833, `Realize` 0.6809, `f4` 0.9839, `ProcessMessage` 0.6667, `ExtractToken` 0.5510, path ctor 0.9663). Module data block matches ref; flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (`notes/abordage_loader.md`).

`SUN` had its first pass and a rework pass: 13/13 at 87.25 (rework raised `LoadWeatherIni` 52.33->79.02, `ProcessMessage` 35.08->55.86, `f4` 41.52->49.30), `datacmp` 2 variables / 0 issues, 43 STRING markers, `verexp` empty, both vtables 100, Rich `COMPILER-MATCH`, module `.data`/`.rdata` blocks byte-identical to ref, audit clean (`gap-unexplained: 0`, 0 strong). Eight rows are exact; five rows remain source-shape / register / stack-slot residues (`f4` 0.4930, `Realize` 0.6055, `LoadWeatherIni` 0.7902, `UpdateWeather` 0.8953, `ProcessMessage` 0.5586). Flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (`notes/sun.md`).

`FLAG` had its first pass: 24/24 at 91.03, `datacmp` 1 variable (`g_waveBase`) / 0 issues plus 2 STRING markers, `verexp` empty, all three vtables 100, Rich `COMPILER-MATCH`, module `.data` block byte-identical, audit clean in the module range (`gap-unexplained: 0`, 0 strong). Eighteen rows are exact; six rows are register/stack-slot/scheduling/source-shape residues (`Init` 0.7586, `RebuildMesh` 0.6644, `f4` 0.7020, `Render` 0.4341, `FLAG_AddVectors` 0.7308, `ProcessMessage` 0.5581). Flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (`notes/flag.md`).

`PLANE` had its first pass: 43/43 at 93.08, `datacmp` 26 variables / 0 issues, `verexp` empty, all four vtables 100, Rich `LIB-DIFF` (CRT closure), module `.data` block byte-identical, audit clean in the module range. Twenty-eight rows plus `HandleCommand2000` (effective 100) are exact; fourteen rows are compiler allocation/order/scheduling tie-breaks (`AdvanceGroupOrder` 0.4588, `IsHostile` 0.5041, `SetShipOrder` 0.5277, `UpdateFleetOrders` 0.7294, `GetGroupRatio` 0.7703, etc.). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/plane.md`).

`WaterTrail`: 47/47 at 92.51, `datacmp` 35 variables / 0 issues, `verexp` empty, all six vtables 100, Rich `COMPILER-MATCH`, audit clean in the module range (sole in-range span is the reference `BuildStrip` `int3` padding gap, documented; no inline asm). Thirty-one rows exact; sixteen rows are source-form/scheduling/register residues (`WATER_TRAIL_CORE::Update` 0.3130, `BuildStrip` 0.4804, `CreateEntity` 0.5647, `UpdateTrail` 0.6120, etc.). The three scalar deleting destructors are exact after adding `/Ob2` and restoring the reference five-TU split; flags `/Ow /Ob2` (`notes/watertrail.md`).

`XWINDOWS` had its first pass: 38/38 at 95.49, `datacmp` 21 variables / 0 issues, `verexp` empty, all four vtables 100, Rich `COMPILER-MATCH`, module `.data` block byte-identical, audit clean in the module range. Twenty-nine rows exact; nine rows are compiler tie-breaks (`WS_BACKGROUND::QuadBand` 0.5135, `QuadInit` 0.6403, `XWINDOWS::ProcessMessage` 0.6423, `WS_LIST::f5` 0.8508, `MoveItem` 0.8571, `WS_BACKGROUND::Faces` 0.9130, `WS_LIST::ProcessMessage` 0.9248, `WS_BACKGROUND::ProcessMessage` 0.9443, `WS_LIST::Init` 0.9949 effective 1.0; `MoveItem` notes the reference's unreachable dead guard). Flags `/O2` plus `/Ow` (`notes/xwindows.md`).

`VideoCamera` had its first pass and a rework pass: 32/32 at 91.39 (rework closed `VIDEO_AVI::Open` 57.62->100, `ProcessMessage` 52.43->59.28, `Frame` 11.33->31.52, `Realize` 29.32->32.86, `f5` 65.39->66.11), `datacmp` 27 variables / 0 issues, `verexp` empty, all five vtables 100, Rich `COUNT-DIFF` (unmarked CRT closure only), module `.data` block byte-identical, audit clean. Twenty-seven rows exact; five source-shape residues (`VIDEO_AVI::Frame` 0.3152 — reference `Frame` is inline asm copied from PotC/DR8 `VideoWriter.cpp`, forbidden to reproduce; `Realize` 0.3286, `Collide` 0.3462, `ProcessMessage` 0.5928, `f5` 0.6611). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`, `vfw32.lib` (`notes/videocamera.md`).

`CHARACTER_EDITOR` had its first pass: 44/44 at 99.82 (Init closed to 100 via explicit fill loops for the three 21-entry handle arrays, matching the reference `rep stosd`/`lea edi` order; SaveCharacter closed to 100 via the literal `strcmp` chain, with the two NPC strings annotated `STRING`; DeserializeData closed to 100 via the signed `m_class` loop bound; `CHARACTER_TIME` ctor closed to 100 via ascending `m_1C`/day source order; SerializeData closed to 100 via the `*size` store after the copy blocks), `datacmp` 183 variables / 0 issues, `verexp` empty, all five vtables 100, Rich `LIB-DIFF` (ref-only CRT product 12/7291), audit clean in the module range. Forty-three rows exact; one compiler tie-break (`CalcExperience` 0.9189). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/character_editor.md`).

`SKIP_TIME` had its first pass: 37/37 at 96.90, `datacmp` 191 variables / 0 issues, `verexp` empty, all three vtables 100, Rich `LIB-DIFF` (CRT closure), module `.data`/`.rdata` blocks byte-identical, audit clean in the module range. Twenty-nine rows effective-exact; eight compiler tie-breaks (`SelectBehavior7` 0.6705, `Realize` 0.7195, `SelectBehavior8` 0.7832, `Init` 0.8504, `Open` 0.9444, `ProcessMessage` 0.9464, `SelectBehaviorDefault` 0.9655, `LoadIndex` 0.9744). Flags `/Ob2` (`notes/skip_time.md`).

`MAN` had its first pass and a second pass: 32/32 at 95.67 (second pass 91.99 -> 95.67 fixed real logic/source errors: `m_22EFC` field, `m_positions[]` indices, switch/branch shapes), `datacmp` 20 variables / 0 issues (33 `.rdata` constants moved to compiler literal pool; 87 STRING markers), `verexp` empty, all five vtables 100, Rich `LIB-DIFF` (CRT closure), module `.data` block byte-identical, audit clean. Twenty-four rows exact + `LoadActions` effective 1.0; seven compiler tie-breaks (`CheckCollision` 0.6292, `f5` 0.6308, `Update` 0.8092, `ProcessMessage` 0.8202, `Realize` 0.8315, `Open` 0.9444, `Init` 0.9501). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/man.md`).

`ACTION_EDITOR` had a first pass and two rework passes: 47/47 at 98.88 (second pass fixed real issues: `m_buffer` 0x4097, signed `m_fieldIndex`, `BuildActionList` return, missing `m_mode=1`, loop bounds, quest ctor memset order; third pass closed `BuildCommands`, `BuildItems`, `BuildGoods`, `BuildDialogLinks`, `ACTION_IDF::Open`, `ACTION_QUEST_FILE::LoadRecord` and `GetRecordName` to 100, raised `FormatAction` 91.45 -> 98.31, `BuildActionContent` 90.86 -> 95.63, `ReadHeader` 80.29 -> 90.65 and `LoadActionRecord` 65.95 -> 74.29), `datacmp` 285 variables / 0 issues, `verexp` empty, all three vtables 100, Rich `LIB-DIFF` (CRT closure), audit clean. Forty-two rows exact; five compiler/layout residues (`ProcessMessage` 0.8839, `ReadHeader` 0.9065, `BuildActionContent` 0.9563, `FormatAction` 0.9831, `LoadActionRecord` 0.7429). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/action_editor.md`).

`DIALOG_TERMINAL` had a first pass and two rework passes: 50/50 at 90.14 (`98148e7` 82.00 -> `721783b` 86.45 -> `ebecf69` 90.14; third pass modelled `v66` as cdecl, closed `DT_QUAD::Setup` and `FindMarker` to 100, raised `WrapText` 62.28 -> 88.69, `SelectLink` 84.21 -> 99.19, `GetLink` 79.44 -> 97.20, `f5` 77.34 -> 85.20), `datacmp` 84 variables / 0 issues, `verexp` empty, all four vtables 100, Rich `LIB-DIFF` (CRT closure), audit clean. Thirty rows exact; twenty compiler/layout residues (`DT_TEXT::FindTag` 0.4335, `SelectRecord` 0.4734, `Render` 0.4869, `IsLinkOne` 0.5526, `Layout` 0.6106, `ResolveAt` 0.6112, `ResolveIni` 0.6431, etc.). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/dialog_terminal.md`). Work paused after this module per user request; next fully open row is `zombi`.

`zombi` had a first pass and two rework passes: 42/42 at 96.13 (`7cb706c` 93.08 -> `d4599b8` 95.11 -> `427c5ee` 96.13), `datacmp` 14 variables / 0 issues, `verexp` empty, all five vtables 100, Rich `LIB-DIFF` (module objects 4/4 match; ref-only math CRT entry), audit clean, module `.data` block byte-identical and accepted `.rdata` size `0xb0e` matching ref. Passes restored real side effects and shape: `ProcessMessage` payload scratch union `m_22D48`/`m_22D48f`, loop counters and slash scan; `CheckPathPoint` local slots/accumulators; `AvoidCollisions` function-scope locals and verified `v32` probes; `f4` probe/base order and scratch slots; `UpdateAI` frame/slots; `Realize` expression/type shapes; `LoadActions` goto replaced by a clean loop. Thirty-two of 42 rows exact; ten compiler/layout residues (`AvoidCollisions` 0.6673, `f4` 0.7228, `ScanZombies/ScanMen` 0.8216, `ProcessMessage` 0.8422, `Realize` 0.8686, `CheckPathPoint` 0.8846, `LoadActions` 0.9012, `UpdateAI` 0.9118, `Init` 0.9349). Flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (`notes/zombi.md`).

`TARGET` had a first pass and three rework passes: 56/56 at 98.75 (`0dd3fc6` 91.90 -> `b1caee6` 98.33 -> `4c740a8` 98.43 -> this pass 98.75), `datacmp` 205 variables / 0 issues, `verexp` empty, all four vtables 100, Rich `LIB-DIFF` (ref-only math CRT entries, 8/8 module objects match), audit clean, `.rdata` `0xaaf` equal to ref, `.text` `0xb300` accepted/analysis (ref `0xb2fc`). The second pass fixed all seven `TARGET_DATA` loaders to 100 (recast to the `ABORDAGE_LOADER`/`SKIP_TIME_WORLD` `SetString` + inline `GetField` form), `FindMarker` (goto fail/found shape), `TARGET_IDF::Open`, `SetupFace` (store order) and `TARGET::Realize` (step split). The third pass closed `TARGET_MATRIX::Build` 97.90 -> 100 by keeping `(float)sin(a7)` as an inline expression (x87 `fst` temporary; 206 B / 71 instructions exact) and closed `TARGET_PATH::TARGET_PATH` 96.63 -> 100 with a literal backslash append (`STRING` marker at `0x1000e040`). The fourth pass raised `Init` 81.73 -> 88.00 (`int size[4]` with second `v29(size + 2)` and panel RECT declarations hoisted before `OffsetRect`), `UpdateGeometry` 94.53 -> 95.18 (removed the `fE2` copy), and `ResolveIni` 67.14 -> 78.26 (self-contained token extraction loop, marker in `edi`, frame `0xc04`). Fifty-two of 56 rows exact; four compiler/layout residues (`ResolveIni` 0.7826, `f4` 0.6846, `Init` 0.8800, `UpdateGeometry` 0.9518). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/target.md`).

`Cinema` had a first pass and three rework passes: 39/39 at 99.38 (`b60d59f` 92.65 -> `15ac698` 95.89 -> `8cead4a` 97.58 -> this pass 99.38), `datacmp` 100 variables / 0 issues, `verexp` empty, all four vtables 100, Rich `COMPILER-MATCH` (7/7 entries), audit clean (`gap-unexplained` 0), `.text` `0xa270` accepted/analysis (ref `0xa250`, +0x20), accepted `.rdata` `0xd6f` equal to ref. The first pass had raw pointer arithmetic; the second pass typed record/payload/header/track/model fields in `CINEMA.h`, fixed the `ApplyEvent` case-4 guard/signed compare and `.text` parity; the third pass raised `ParseRecords` 54.97 -> 92.86 and `LoadModel` 68.09 -> 94.43. The fourth pass closed `f5` (removed bogus `_DllMain@12_1` marker), `Load`/`Dispatch` (`.ani` STRING markers), `StartEffect`, `CreateFrameA`, `OpenFile` (`CINEMA_TRACK_FRAME()` + `new[]` artifact, folded survivor names updated), `GetRatio` and `??1ifstream`, and corrected the `CINEMA_VIEW` angle offset. Four compiler/scheduling residues remain (`ParseRecords` 0.9286, `ApplyEvent` 0.886, `LoadModel` 0.9443, `Realize` 0.954). Flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (`notes/cinema.md`).

`FANTOMS` had a first pass and two rework passes: 42/42 at 99.41 (`29cd888` 90.59 -> `dafff05` 97.96 -> this commit 99.41), `datacmp` 7 variables / 0 issues, `verexp` empty, all five vtables 100, Rich `LIB-DIFF` (5/5 module objects match; CRT closure differs), audit clean, `.data` module block byte-identical, `.rdata` `0xa30` exact, `.text` `0xaba0` accepted/analysis vs ref `0xabcc` (-0x2c). The second pass recast all seven `Check*` loaders to the accepted `SetString` + inline `Field` form, closed `IDF::Open` (goto fail), `LoadShipNames`, `CreateEntity` (0xFF memset scheduling) and `CalcWeight`/`LoadGoods` to 100, removed a dummy `v6`/`(void)` in `GetShipName`, and restored `ProcessMessage` to 21 inlined `CalcWeight` + 23 calls. The third pass closed `FantomCargo` ctor 81.48 -> 100 (assignment order `60000`, float, block04 constants, block1C field order 0/1/0/1/1/0, then negs/zeros; 40 insns), `AddGood` 75.00 -> 100, `RemoveGood` 94.34 -> 100, `AddSpecial` 93.48 -> 100 (explicit `i`/`offset` while counters and direct `(char *)m_tableA/B + offset` expression in both the null guard and `_strcmpi` call, CSE into `eax`), closed `__DllMainCRTStartup@12` 98.63 -> 100 (moved `GLOBAL __adjust_fdiv` from `0x1000e40c` to its real reference address `0x1000e408`; reference `0x1000e40c` is dllcrt0 static `___proc_attached`, left unannotated so both sides render `<OFFSET1>`), and raised `GetShipName` 85.87 -> 89.66 (reference is a single-scan fallthrough `strcpy`, 87 insns exact; remaining `eax`/`ecx`/`edx` temp order and epilogue-target tie-breaks). `ProcessMessage` stays 85.63: frame `0x288` vs ref `0x284`, pointer-setup folding and stack/register layout residue; coalescing `hpScale`/`crewScale` matched the frame but dropped the row to 77.26 and was reverted. Forty of 42 rows exact; two residues (`GetShipName` 0.8966, `ProcessMessage` 0.8563). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/fantoms.md`).

`WS_BUTTON` is **closed**: 16/16, `reccmp --nolib` 100.00 / 100.00 (14 rows raw exact; `Init` raw 96.81 / effective 100, `SetText` raw 98.65 / effective 100), `datacmp` 3 variables / 0 issues, `verexp` empty, both vtables 100, audit clean in the module range (`gap-unexplained` 0, 0 strong structure-only starts), Rich SP3 `LIB-DIFF`, `.text` `0x4b32` on both sides. `Realize`, `f4`, `f5` and `ProcessMessage` are raw exact: `Realize` via `(m_10A4 > 3000) ? 10 : 1`; `f4` via `box.top` before `box.bottom` and the free `__fastcall SetBox(RECT_F r, WS_BOX * box)` helper; `f5` via routing the `0x200` hover state through `inside` before `m_108C = inside`; `ProcessMessage` via `MESSAGE_HEAD msg` before `cursor` and `char text[0x104]` last, `break` on the three shared `SetText` tail cases, and shared `goto done` from `default`/0x38A/0x387 restoring shrink-wrapped `esi`/`edi` saves and the exact 7-entry jump table. Catalogue symbol `?SetBox@@YIXURECT_F@@PAUWS_BOX@@@Z` (`notes/ws_button.md`).

`TOOLS_SHIPEDITOR` is **closed**: 53/53, `reccmp --nolib` 100.00 / 100.00 (all 53 function rows and all five vtables raw exact), `datacmp` 326 variables / 0 issues, `verexp` empty, Rich `LIB-DIFF` (6/6 module objects match; CRT closure differs), audit clean, `.rdata` `0xb99` equal to ref, `.text` `0xd26a` accepted/analysis (ref `0xd29c`). The rework pass closed `ProcessMessage` 68.54 -> 100 (cursor aggregate init `{ &message->reserved }` and `*cursor.words++` restores the reference `edi` cursor) and `SHIP_EDITOR_TIME` ctor 79.01 -> 100 (`CHARACTER_TIME` interleaved assignment order). `BuildUI` closed 96.10 -> 100: the IDF failure-path layout is exact via the inline `LoadNationsInto` helper, and the remaining ~19 `mov edx`/float-push call-setup swaps closed by restoring the reference parameter order of `CreateEditControl` / `CreateBackgroundControl` (geometry before text/style) with matching call arguments; `__fastcall` ABI and both callee bodies are unchanged, and the catalogue names were updated to our PDB `?CreateEditControl@@YIHHMMMMPBDH@Z` / `?CreateBackgroundControl@@YIHHMMMMH@Z`. Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/tools_shipeditor.md`).

`QUEST_EDITOR` had a first pass and one review rework: 49/49 at 97.48 (`a94fac6` 97.40 -> `19ea471` 97.48), `datacmp` 314 variables / 0 issues, `verexp` empty, all three vtables 100, Rich `LIB-DIFF` (5/5 module objects match; CRT closure differs), audit clean, `.text` `0x89e6` accepted/analysis. The rework removed raw cast-deref pointer arithmetic on `m_buffer` through typed `AppendDword`/`AppendBytes`/`ReadDword` helpers (`FormatContent` 91.45 -> 93.16), dropped `(void)` lines in favour of unnamed parameters, and raised `Init` 92.63 -> 94.46; the `strcpy(m_name, m_name)` no-op was verified in reference asm and kept with a comment. Thirty-six of 49 rows exact; thirteen compiler/layout residues (`ReplaceRecord` 0.7776, `DeleteRecord` 0.7876, `ReadHeader` 0.8029, `ProcessMessage` 0.8439, `GetRecordName` 0.8904, `SaveRecord` 0.9063, `FormatContent` 0.9316, `QUEST_IDF::Open` 0.9444, `Init` 0.9446, `Create` 0.9524, `BuildItems`/`BuildGoods` 0.9928, `BuildRanks` 0.996). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/quest_editor.md`).

`TOOLS_TACTIC` had a first pass and two rework passes: 41/41 at 98.52 (`59b6a60` 97.98 -> `66fda90` 98.33 -> `90422d7` 98.45 -> this pass 98.52), `datacmp` 351 variables / 0 issues, `verexp` empty, all three vtables 100, Rich `LIB-DIFF` (5/5 module objects match; CRT closure differs), audit clean, `.text` `0xb0c0` accepted/analysis (ref `0xb0fc`). The first rework raised `DrawShips` 59.13 -> 71.35 (double intermediates, explicit `qpts[4]`, reference marker array order / Y-first transform), `f4` 86.46 -> 87.68 (corner orientation) and `ProcessMessage` 98.46 -> 99.39 (`reserved == 0 || reserved == 1` menu shape); `Realize`/`f4` switched to unnamed parameters. The second rework closed `BuildSaveBlock` and `LoadTactic` to 100 (implicit double assignments), `ProcessMessage` to 100 (`selName` local in both ship menus), `BuildUI` to 100 (geometry-first widget signatures with catalogue names updated, plus inline `LoadNationsInto` helper), and `LoadMap` to 100 (moved the post-`.dlt` data strings to `e_draw.cpp` so the `.dlt` literal lands at `0x1000ee48`; annotation is now `STRING`), and raised `Init` 87.73 -> 90.71 by reordering vertex field assignments. Four compiler/layout residues remain (`DrawShips` 0.7135, `f4` 0.8768, `Init` 0.9071, `OnMouseMove` 0.8951). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/tools_tactic.md`).

`land_sector` had a first pass and two rework passes: 41/41 at 97.48 (`393d5cf` 90.36 -> `47ccb0b` 97.53 -> `c82cf17` 97.48), `datacmp` 199 variables / 0 issues, `verexp` empty, all three vtables 100, Rich `LIB-DIFF` (7/7 module objects match; CRT closure differs), audit clean with a documented `LoadLocation` switch-table/EH span exception (`structure_audit` IDA mis-split; Ghidra and reccmp match the full body), `.text` `0xc25a` accepted/analysis (ref `0xc2ba`; the clean source omits reference dead stores and pointer-cursor updates), `.rdata` accepted `0x1524` equal to ref. The first rework recovered frame locals/source shape (`LoadLocation` 49.76 -> 94.81, `setzombie` 66.80 -> 91.15, `ProcessMessage` 68.58 -> 91.04, `Realize` 70.77 -> 83.39, plus `LoadLocatinFile`/`LoadLocSound`/`CheckModelType`/`loadpoint`/`setfantom` to 100). The second rework removed the raw `dword *payloadCode` cursor, dummy `firstVal`, dead `ev = 0`/`playerPtr = m_player` stores and `LAND_VECTOR3_VALUE` derived helper, replacing them with typed `LAND_MESSAGE_FULL` fields, `SetVector` and role-named locals (`ProcessMessage` 91.04 -> 86.52, `Realize` 83.39 -> 85.83); `ResolveIni` keeps the reference's `marker && keyName && g_hashB` condition (no `g_hashB[0]` guard in ref asm). Twenty-seven rows + three vtables exact, `Check_exit` effective 100 (raw 96.95); eleven compiler/layout residues (`ResolveIni` 0.6944, `Realize` 0.8583, `f5` 0.8621, `ProcessMessage` 0.8652, `Check_dlg` 0.8947, `setzombie` 0.9115, `LoadLocation` 0.9481, `LAND_SECTOR_PATH` ctor 0.9663, `Check_exit` 0.9695, `Init` 0.9760, `LoadGoodsWeight` 0.9884). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/land_sector.md`).

`CAMERA_FOLLOW` had three passes: 21/21 at 87.69 (`bc610e5` 80.14 -> `d8b81d2` 81.82 -> `6cb4564` 87.69), `datacmp` 27 variables / 0 issues, `verexp` empty, all three vtables 100, Rich `LIB-DIFF` (4/4 module objects match; CRT closure differs), audit clean with the documented 1-byte `0xf5` jump-table edge (`0x10003cdb`), `.text` `0x99ca` accepted/analysis (ref `0xae4a`), `.text` parity accepted/analysis equal. The first pass left five rows below 50% (`Move` 7.94, `trace` 9.44, `Realize` 22.92, `ProcessMessage` 39.14, `f5` 49.44). The second pass replaced the `Vertex3DF` fields with a typed `CVECTOR pos` and rewrote `trace`/`Move` around `CVECTOR` operators (`trace` 45.44). The third pass removed the per-TU `CAMERA_FOLLOW_VEC_OUTOFLINE` macro, restored one clean `CVECTOR` definition (PotC `Cvector.h`-style inline single/double/3-arg ctors and operators returning temporaries; the single non-inlined ctor call at `norm` in `Move` uses a scoped `#pragma inline_depth(0)`), closed `Init` and `Find` to 100 and raised `trace` to 96.69 and `Move` to 33.52. Sixteen of 21 function rows + three vtables are exact; five source-shape/stack-slot residues remain (`Realize` 0.2274, `Move` 0.3352, `ProcessMessage` 0.3914, `f5` 0.4944, `trace` 0.9669). Accepted under the 2-3-pass rule: review is clean (`Implemented` 21/21, `datacmp` 0, vtables 100, audit clean) and the remaining gaps are reference CVECTOR temporary/stack-slot layout in the large functions. Flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow` (`notes/camera_follow.md`).

`nsea` is the ocean/terrain wave entity (0x304 object, three TUs: `a_base` `NSEA_BASE` + globals, `b_nsea` quadtree/patch builder, `c_noise` spectrum/FFT/wave update). Three passes: 69/69 at 85.19 (`e74299b` 79.61 -> `dcbb0ec` 84.61 -> `751e895` 85.19), `datacmp` 6 variables / 0 issues, `verexp` empty, all four vtables 100, Rich `COMPILER-MATCH` (3/3 module objects 0x0b/8447 + RTM CRT), audit clean in the module range `0x10001000..0x10005bb0` (0 blind, 0 strong outside-IDA starts; only CRT weak start `0x100094d8`), `.text` `0x87d2` accepted/analysis. The first pass had `NSEA_MID::vftable` 92.86% because `#pragma inline_depth(1)` around `#include "NSEA.h"` prevented the implicit deleting destructor from folding onto `Entity::scalar deleting destructor`; the second pass moved the constructor body into `NSEA_InitLods` with a scoped `inline_depth(1)` around only that helper, which keeps the `??_H`/`??_I` array helpers out-of-line in `NSEA::NSEA`/`NSEA::~NSEA` and makes the destructor fold, so all four vtables are 100% and `~NSEA`/`Init`/`NeighborA-E`/`NeighborH` closed to 100. The third pass raised the pointer-walk rows (`BuildPatch` 8.69 -> 15.67, `GeneratePatch` 22.66 -> 36.80, `AddColumnCorrection` 16.19 -> 23.50, `AddCornerVertex` 15.30 -> 23.08, `FFT1D` 20.57 -> 23.30, `NSEA_LOD::Update` 22.93 -> 23.95). 48/69 function rows and four vtables are exact; 21 source-shape/stack-slot residues remain (`BuildPatch` 0.1567, `AddRowCorrection` 0.1934, `AddCornerVertex` 0.2308, `FFT1D` 0.2330, `AddColumnCorrection` 0.2350, `NSEA_LOD::Update` 0.2395, `UpdateTransform` 0.2584, `FillPatchVertices` 0.2895, `GeneratePatch` 0.3680, `BuildQuadtree` 0.4589, `CalcDistanceFactor` 0.4706, `ColorizeVertices` 0.4975, `GenerateSpectrum` 0.6080, `NSEA::NSEA` 0.6438, `TestPoint` 0.6705, `NeighborG` 0.7174, `NeighborF` 0.7609, `UpdateLodLevels` 0.8222, `NSEA_COMPLEX::Copy` 0.8571, `NSEA_VEC3::Copy` 0.8889, `TestBox` 0.9259). Accepted under the 2-3-pass rule: review is clean (`Implemented` 69/69, `datacmp` 0, vtables 100, audit clean). Flags `/Od /Og /Oi /Ot /Ob1 /Oy /Gs /Gy` (`notes/nsea.md`).

`INTRODUCTION_NEW` is the 14-unit intro entity (biggest data module so far: 225 globals, ~151.9 KB `.data`, 10 source TUs): `INTRODUCTION` ctor/Init/Realize/f4/ProcessMessage/LoadConfig/LoadRecord/LoadTextResource, `INTRO_IDF`, `INTRO_DATA` loaders, `INTRO_ELEMENT`/`INTRO_TEXTBOX`, `INTRO_FONT` + API2D wrapper, `INTRO_PATH` resolver and `IntroDrawText`. First pass 90.03 (`829d5cd`); second pass 90.07 (`84028dc`): 79/79, 50 function rows + 5 vtables exact, `datacmp` 225 variables / 0 issues, `verexp` empty, Rich `LIB-DIFF` (all module objects `0x0b/8447`; CRT closure and 10 vs 14 TU count differ), audit clean (0 blind, 0 strong outside-IDA, documented `0x10004be3` 1-byte `HandleKey` switch-table edge and `0x10004c26` interior label of `OnNotify`), `.text` `0xbde0` accepted/analysis (ref `0xbd5a`). The second pass removed the first-pass style-guide violations: raw pointer arithmetic (`*(int *)((char *)&scrW + 4)`, raw view writes at `+52/+60/+16`, byte-pitch casts in `BlendSurfaces`) was replaced by `INTRO_SIZE`/`INTRO_VIEW` typed structs and element-sized pitches, and the `Layout`/`InputChar` goto flow was restructured (FindMarker keeps standard fail/found labels). 29 compiler/source-shape residues remain (`BlendSurfaces` 0.2564, `Layout` 0.4073, `IntroDrawText` 0.4132, `ClipRects` 0.4885, `ResolveAt` 0.5657, `LoadRecord` 0.5863, `ResolveIni` 0.6154, `ProcessMessage` 0.6618, `LoadConfig` 0.6983, `Init` 0.7107, `f4` 0.7036, `INTRO_ELEMENT` ctor 0.6957, `GetFont` 0.6983, `INTRO_FONT` ctor 0.7027, `ClipBlit` 0.7053, and 14 higher rows). Accepted under the 2-3-pass rule: review is clean (`Implemented` 79/79, `datacmp` 0, vtables 100, audit clean). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/introduction_new.md`).

`INTRODUCTION` is the old-version sibling (10 source TUs, 14 reference module objects, ~151.9 KB `.data`, 228 globals): same intro entity/IDF/loaders/textbox/font/path stack plus OLD-only `LoadCachedImage`, `ClipScreenRects` and `BlitImage`; OLD has no `aNavigator`/`aLl` strings, has its own `aImage` at `0x1000e138`, a different `.data` layout, no `free(m_textBuffer)` in the deleting destructor, and simpler `Init`/`Realize`/`f5` (no `m_navId`/`m_surfaceId`, `v45(0xBBE,...)`/`3002` paths). First pass 89.43 (`ed38396`): 82/82, 49 function rows + 5 vtables exact, `datacmp` 228 variables / 0 issues, `verexp` empty, Rich `LIB-DIFF` (all module objects `0x0b/8447`; CRT closure and 10 vs 14 TU count differ), audit clean (0 blind, 0 gap-unexplained, 0 strong outside-IDA, module range only `0x10004b4d` 3-byte padding; documented `0x10004ba6` interior label of `OnNotify`), `.text` `0xc030` accepted/analysis (ref `0xbfda`). Source is clean under the style guide (no raw pointer arithmetic or goto spaghetti; FindMarker keeps fail/found labels). 33 compiler/source-shape residues remain (`BlendSurfaces` 0.2564, `Layout` 0.4073, `IntroDrawText` 0.4132, `ClipScreenRects` 0.4476, `ClipRects` 0.4885, `ResolveAt` 0.5657, `ResolveIni` 0.6154, `ProcessMessage` 0.6618, `INTRO_ELEMENT` ctor 0.6957, `GetFont`/`LoadConfig` 0.6983, `Init` 0.7050, and 22 higher rows). Review notes accepted: `LoadRecord` keeps the reference's uninitialized `image` read on the no-image branch (original UB documented in notes) and the folded 1-byte `ret` at `0x10004250` is catalogued under the source-level `INTRO_ELEMENT::OnNotify` name (our PDB public is `@NullSub1@8`, friendly `INTRO_ELEMENT::OnNotify`; lint and vtables pass). Accepted: `Implemented` 82/82, `datacmp` 0, vtables 100, audit clean. Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/introduction.md`).

`SQUAD_CONTROL` is the squadron HUD/squad-control entity (0x66844 object, 11 reference module objects, 16 source TUs, 137 globals; 13 EH functions with try/catch around SDL/log handlers). Three passes: 84/84 at 84.63 (`a50aec1` 77.89 -> `cc1dfc7` 83.21 -> `996d297` 84.63; 84.78 under PowerShell 7 object ordering for one ICF partner), `datacmp` 137 variables / 0 issues, `verexp` empty, all three vtables 100, Rich `LIB-DIFF` (11/11 module `0x0b/8447` objects; CRT closure differs), audit clean (0 gap-unexplained, 0 strong outside-IDA; one documented 1-byte `SQC_SHIP_INFO::Draw` switch-table tail `0x100027ab`), `.text` `0xc00a` accepted/analysis. The first pass added erroneous `/GX` and `#pragma optimize("g", off)` around three functions to keep SEH frames; the second pass showed the reference was built with `/GX-` (C4530 warning, still emits SEH frames/funclets), removed both pragmas and raised SetState 96.15, Flash 96.88, DelAllShips 97.44, CreateEntity 98.08, but swapped the folded Entity annotation names and broke two rows/vtable slots. The third pass restored the PDB ICF names `Execute`/`f4`, renamed `j_entity.cpp` to `e_entity.cpp` for deterministic object order, and raised `f4` 3.33 -> 37.31 and `ICON_HP::ICON_HP` to 100. 34/84 function rows + three vtables are exact; 50 compiler/source-shape residues remain (`f5` 0.3420, `f4` 0.3731, `SQC_SHIP_DATA::Init` 0.3822, `SQC_SHIP_INFO::Init` 0.4229, `Realize` 0.4471, `ICON_HP::Update` 0.4529, `ProcessMessage` 0.4672, `SQC_SkipToChar` 0.4742, `CycleCommandNext` 0.50, and 41 higher rows). Accepted under the 2-3-pass rule: review is clean (`Implemented` 84/84, `datacmp` 0, vtables 100, audit clean, no pragmas/raw pointer/goto spaghetti). Flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`notes/squad_control.md`).

`Boarding` is the boarding-combat entity (MI `CBoarding : CBOARDING_IFACE, CBOARDING_BASE` with `Entity` at `+4`, actor/player/fighter/hud/camera/hook/idf classes, 115 module bodies, 12 vtables, 129 globals, try/catch SDL handlers; `winmm.lib`, flags `/Od /Og /Oi /Ot /Oy /Ob1 /Gs /Gy /Ow`). Two passes 87.88 (`d55ddc0`) -> 89.53 (`20e033e`): 115/115, 61 function rows + 12 vtables exact, `datacmp` 129 variables / 0 issues, `verexp` empty, Rich `LIB-DIFF` (10 TUs vs 11 module objects; CRT closure differs), audit clean (0 blind, 0 gap-unexplained, 0 strong outside-IDA; module range spans padding only), `.text` `0xd89a` accepted/analysis (ref `0xdbfa`). The second pass replaced raw pointer arithmetic/type-punning with clean forms: `CreateEntity` uses `static_cast<Entity *>(obj)` (69.23 -> 100), the `"none"` checks use `memcmp` instead of `*(dword *)s`, and `LoadMan` is structured without goto (43.47 -> 71.27). It also raised `OnKeyDown` 26.55 -> 57.23, `OnKeyUp` 53.33 -> 100, `OnEvent` 51.24 -> 65.95, `EndBoarding` 55.02 -> 74.55, `StartAction` 58.20 -> 74.40, `Advance` 49.45 -> 52.43. Residues (54 compiler/source-shape rows: `Advance` 0.5243, `HUD::SetPosition` 0.5246, `LoadActionFile` 0.5438, `Realize` 0.5706, `Fighter::Update` 0.5755, `OnKeyDown` 0.5723, `InitPlayers` 0.5901, and higher). Accepted: review is clean (`Implemented` 115/115, `datacmp` 0, vtables 100, audit clean, no raw pointer/goto/pragma hacks) (`notes/boarding.md`).

`SAIL` is the player's sail-cloth cloth/mesh entity (SAIL_BASE/SAIL entity hierarchy, SAIL_CLOTH wind/blocking, SAIL_MESH + LOD0/LOD1/LOD1_LOW dynamic mesh classes, 84 inventory module bodies, 8 vtables, 21 globals, flags `["/Ow"]`). Two passes 91.60 (`b0318ff`) -> 93.76 (`7ef960c`): 85/85 implemented (84 inventory bodies plus the documented split of the IDA-merged `CreateEntity` body at the out-of-line constructor entry `0x100012d0`; tail-jump `CreateEntity` 100, `SAIL::SAIL` 93.33), 56 function rows + 8 vtables exact, `datacmp` 21 variables / 0 issues, `verexp` empty, Rich `LIB-DIFF` (8 reference module objects vs 3 TUs; CRT closure differs), audit clean (0 blind, 0 gap-unexplained, 9 documented-unannotated, 0 strong outside), `.text` `0xe30e` accepted/analysis. The second pass raised `LoadResource` 34.60 -> 99.69 (stack frame `0x1ac`, `memcpy` path assembly, `peek` loop, typed `new[]`), `ProcessMessage` 33.37 -> 79.25 (payload overlay, signed subcommand, case order), `CreateEntity` 36.14 -> 100, and refreshed folded ICF catalogue names. 29 compiler/source-shape residues remain (`BuildVertex` 0.5933 / LOD1 0.5501, `ApplyColors` 0.6579, `LOD1_LOW::Advance` 0.6369, `LOD0::Advance` 0.7268, `MoveVertexToward` 0.7407, `CommitVertex` 0.72, `Realize` 0.7131, `f4` 0.8765, and higher). Accepted: review is clean (no raw pointer arithmetic/type-punning, no goto/pragma codegen hacks; `#pragma pack` only for binary record structs) (`notes/sail.md`).

`CANNON` is the ship cannon control entity (CANNON_BASE/CANNON entity hierarchy, CANNON_IDF loader, CANNON_WORLD composition with ship/cannon/nation/island/officer/item/skill tables, CANNON_LIGHT, fire/aim/ballistic logic, 70 module bodies, 5 vtables, 212 globals, flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`, `/GX-`). Two passes 85.36 (`300d2ef`) -> 91.82 (`8201744`): 70/70, 41 function rows + 5 vtables exact, `datacmp` 212 variables / 0 issues, `verexp` empty, `.text` `0xed2a` accepted/analysis (ref `0xf18a`), Rich `LIB-DIFF` (6 TUs vs 7 module objects; CRT closure differs), audit clean (0 blind gap issues, 0 strong outside-IDA). The second pass rebuilt all `CANNON_WORLD` loaders/`LoadAll` on the `GetField`/`SetString` helper pattern (all to 100%), restored 14 missing GLOBAL string markers (198 -> 212 datacmp), closed `CANNON_IDF::FindRecord`/`GetField`/`LoadRecord` and `FindSkill`, and raised `CalculateAngle*` 55.86 -> 80.00, `Del_Object` 71.88 -> 95.24, `LoadCannon` 89.36 -> 97.84, `AddCannon` 75.38 -> 90.91, `UnloadCannons` 78.95 -> 87.56, `isEnemy` 35.22 -> 44.04, `ProcessMessage` 35.27 -> 45.08. 29 compiler/source-shape residues remain (`Fire` 0.3827, `isEnemy` 0.4404, `ProcessMessage` 0.4508, `FireSingleCannon` 0.4513, `isCanFire` 0.5950, `GetMaximumDistance` 0.6289/0.6514, `Realize` 0.6377, `AddLight` 0.6877, `f5` 0.7018, `CalculateAngle*` 0.80, `Init` 0.9214, and higher). Accepted: review is clean (no raw pointer/type-punning, no goto/pragma hacks; typed `CANNON_HIT_RECORD` view) (`notes/cannon.md`).

`NAVIGATOR` is the large navigation/map entity (RTM `0x0b/8168` module objects, ~47 KB, 13 reference module objects, 97 reccmp rows, 6 vtables, 363 globals: NAVIGATOR_BASE/NAVIGATOR, IDF/world/clock manager, map/pathfinding, compass/UI panels, target tracking and message processing). Fourteen passes 67.22 (`f247953`) -> 73.94 (`4c5b309`) -> 77.61 (`e0597ac`) -> 77.99 -> 78.05 -> 78.13 -> 78.62 -> 78.73 -> 78.89 -> 79.08 -> 79.29 -> 79.50 -> 79.72 -> 79.94: 97/97 implemented, 56 function rows + 6 vtables exact, `datacmp` 363 variables / 0 issues, `verexp` empty, `.text` `0x123d0` accepted/analysis (ref `0x1260c`), RTM build, Rich `LIB-DIFF` (link 8447 vs ref 8168, CRT closure differs), audit clean (0 blind, 0 gap-unexplained, 5 outside-IDA 0 strong, module range only padding `0x100076d1`). Pass 4 made `NAVIGATOR_WORLD` a composition of `NAVIGATOR_IDF m_idf` (no WORLD vtable; same shape as `ABORDAGE_LOADER_WORLD`), closing `NAVIGATOR_WORLD::NAVIGATOR_WORLD` 96.30 -> 100 and `~NAVIGATOR_WORLD` 66.67 -> 100, and re-pointed the folded ICF catalogue names at `0x10001050`/`0x10001090`/`0x10009CF0` to our PDB's names. Pass 7 moved `NAVIGATOR_UI::~NAVIGATOR_UI` to `zz_ui.cpp` (out-of-line call restored; new 100% row, reference `0x1000B500` reclassified from `LIBRARY nullsub_1` to `FUNCTION ??1NAVIGATOR_UI@@QAE@XZ`) and gave NAVIGATOR the full VC6 reference flag list `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` (`/Ow` reproduces the reference vptr-store schedule, `NAVIGATOR::~NAVIGATOR` 90.32 -> 100). Pass 8 removed the duplicate explicit `m_shipCount <= 0` pre-checks in `NAVIGATOR_WORLD::RandomShip` (only the `for` loop guard remains, `m_shipCount` loaded per branch; 89.26 -> 100). Pass 9 rewrote `NAVIGATOR_SHIP_DATA::GetItemCount` as a bounded `for (offset = 0; offset < 4096; offset += 32)` loop (reloads `m_itemNames` each iteration instead of the rotated constant loop; 84.34 -> 100). Pass 10 moved the `InitMapTexture` marker to the real 0x10007750 start, used the literal `".dlt"` (fixed 5-byte copy; `0x10015AF4` catalogued as STRING, fake global removed), and dropped the three zero-initialized `s03` out-params (restores `test eax,eax` and stack slots; 81.36 -> 100). Pass 11 changed `NAVIGATOR_SHIP_DATA::GetSkill` negative-result clamp to `if (result < 0) result = 0; return result;` (reference branch `jns`/`xor eax,eax` instead of branchless `sets/dec/and`; 80.00 -> 100). Pass 12 removed the local `current` cache in `NAVIGATOR::IsFriendlyTarget` (reference keeps `this` in `esi` and reloads `m_ui.m_currentShip` after `a40`; 79.49 -> 100). Pass 13 ordered `NAV_CLOCK::NAV_CLOCK` assignments so VC6 keeps `eax=0` from the memset fill, uses `ecx` for the `1`/`-1` stores, and reproduces the reference schedule (79.01 -> 100). Pass 14 changed `MarkPath`/`AtTarget`/`Offscreen` parameters from `char` to `int` (zero-extended `0xFE`/`0xFF` pushes; decorated names updated: `?MarkPath@@QAEHH@Z`, `?AtTarget@@QAEHHHH@Z`, `?Offscreen@@QAEHHPAH@Z`) and bound `BuildMapMask` start-X temp as `const int & startX = pt[0] - 1;` so the arg push keeps `pt[0]` live and VC6 emits the reference `lea ecx,[eax-1]` sequence (78.00 -> 100). Pass 5 closed `NAVIGATOR_IDF::Open` 94.44 -> 100 by using the standard shared error-exit `goto fail; return 0;` block for the null-handle and `ReadFile` failures (same shape as `TARGET_IDF::Open`; the reference keeps one `xor eax,eax` tail instead of per-check inline epilogues). Pass 6 closed `NAVIGATOR_IDF::FindKey` 92.31 -> 100 by matching the identical `DT_IDF::FindRecord`/`INTRO_IDF::FindRecord` sibling form (`while (key[i])` hash loop plus a single counted search loop; the separate early `if (count <= 0)` guard had scheduled the loop counter's `xor eax,eax` after the test). The first pass was flagged by the user for AGENTS.md violations; pass 2 replaced offset-named `m_o*` fields and byte blobs with typed structures/fields, typed message overlays (`NAV_MSG_*`), removed raw casts/pointer arithmetic (only standard `goto found` in `FindNearbyPoint`), and raised BuildQuad family to ~95-100%, FindKey 92%, ReduceMip 76.8%. Pass 3 added `/Ob2` (CRT initializer rows 0/60 -> 100/100, IDF scalar deleting dtor 37.5 -> 100, g_clockManager marker) and fixed real logic bugs in `SelectAmmo` (ammo-count array indexing) and `BuildMapMask` (return value and pointer walk), raised CanTarget 39 -> 72, RemoveTarget 40.5 -> 70.5, LoadMap 46.7 -> 66.8, UpdateCompassUV -> 100. 33 compiler/source-shape residues remain (`FindPath3` 0.1414, `AtTarget` 0.2645, `CheckPoint` 0.2112, `StepDir` 0.4038, `PrunePath` 0.2877, `MarkPath` 0.3077, `ScanBlock` 0.3197, `BuildRotatedQuad` 0.3354, `FindNearbyPoint` 0.3429, `StepToClear` 0.3644, `FindPath2` 0.3675, `f4` 0.3771, `LineClearTarget` 0.3774, `LineClear` 0.3840, `NextDir` 0.3966, `Offscreen` 0.4262, `BuildMapData` 0.4301, `f5` 0.4606, `DrawMap` 0.4644, `ProcessMessage` 0.4887, `UpdateGame` 0.4832, `Realize` 0.5560, `Init` 0.5584, `BuildPath` 0.5765, `UpdateCompass` 0.5771, `CheckTargets` 0.5967, `UpdateTargets` 0.623, `SendTargetEvent` 0.6354, `NavParse*` 0.6475, `SelectAmmo` 0.6552, `AddTarget` 0.6667, `LoadMap` 0.6679). Accepted under the 2-3-pass rule: review is clean (`Implemented` 97/97, `datacmp` 0, vtables 100, audit clean, style guide violations fixed) and the remaining gaps are documented per row in `notes/navigator.md`. Flags `["/Od","/Og","/Oi","/Ot","/Oy","/Ob2","/Gs","/Gy","/Ow"]` with RTM (`SD1_TC=rtm`).

`ADDRESS_MAKER` is **closed**: 24/24, `reccmp --nolib` 100.00 / 100.00,
`datacmp` 2 variables / 0 issues (`g_addrTypes`, `g_widget` both MATCH),
`verexp` empty, all three vtables 100, Rich `LIB-DIFF` (module objects match;
the wider reference CRT closure is missing), audit clean in the module range
(`gap-unexplained` 1 with 0 non-padding bytes, 0 strong structure-only starts);
`.text` is `0x4dee` against `0x4e1c`, `.rdata` `0x8b6` against `0x976`,
`.data` `0xe98` against `0xfd8`, `.reloc` `0x5ae` against `0x660`. All 24
bodies are exact with target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`
(`notes/address_maker.md`).

`PLAYER` is the one shipped module with **no export directory and no module
body**: its two module objects were COMDATs that the original `/OPT:REF` link
dropped, leaving a `.text` that is 100% static VC6 CRT. `ref_inventory` reports
108 bodies, **0 module**, 108 library, so `reccmp --nolib` reads `0 / 0` by
construction; the CRT closure the discarded code pulled in is reproduced in
`sd1_source/PLAYER`. It is **closed** under decision 10 (empty targets are
closed structurally); evidence in [`../notes/player.md`](../notes/player.md).

The table below is the ledger.

| measure | value |
|---|---|
| targets | 105 |
| closed | 28 (`TOUCH`, pilot, 100.00 / 100.00; `PLAYER`, empty target; `MODULE_LOADER`, 100.00 / 100.00; `Binokular`, 100.00 / 100.00; `Fakel`, 100.00 / 100.00; `Shadow`, 100.00 / 100.00; `animal`, 100.00 / 100.00; `coordinator`, 100.00 / 100.00; `ITEM`, 100.00 / 100.00; `Make_Light`, 100.00 / 100.00; `ADDRESS_MAKER`, 100.00 / 100.00; `Tornado`, 100.00 / 100.00; `Fire_Candle2`, 100.00 / 100.00; `Fire2`, 100.00 / 100.00; `DIALOG_EDITOR`, 100.00 / 100.00; `WS_SPIN`, 100.00 / 100.00; `SHADER`, 100.00 / 100.00; `Linker`, 100.00 / 100.00; `MODEL`, 100.00 / 100.00; `WS_VCHECK`, 100.00 / 100.00; `SPYGLASS`, 100.00 / 100.00; `WS_VRADIO`, 100.00 / 100.00; `WS_PROGRESS`, 100.00 / 100.00; `WS_VMENU`, 100.00 / 100.00; `Marker`, 100.00 / 100.00; `Fakel2`, 100.00 / 100.00; `WS_BUTTON`, 100.00 / 100.00; `Fly`, 100.00 / 100.00) |
| in progress | 25 (`FIRE` 96.80, `WS_BACKGROUND` 90.75, `WS_HMENU` 99.63, `WS_EDITSTRING` 97.58, `MESSAGE_TERMINAL` 96.33, `EXPLOSION` 92.79, `TOOLS_LAUNCHER` 97.04, `CANCLOUDS` 95.87, `Fakels_Group` 97.57, `FIRE1` 97.25, `FirePlace2` 95.03, `sea_sector` 99.72, `Blood` 97.11, `exp_piece` 96.86, `sky` 94.43, `FOUNTAIN` 95.98, `l_flare` 95.91, `Fish` 97.16, `WS_SLIDER` 99.22, `DemoLogic` 97.09, `BALLISTIC` 96.83, `Lightning` 93.21, `EXPLOSION_X` 99.68, `shelf` 92.56, `FORT` 95.41) |
| open | 52 |
| pilot | `TOUCH` |

The ledger is one command:

```powershell
python tools\recon\project_totals.py
```

## Documents

| Document | Role |
|---|---|
| [`plan.md`](../plan.md) | goal, acceptance, rules, queue, decisions, residues |
| [`INDEX.md`](INDEX.md) | this map |
| [`TOOLS.md`](TOOLS.md) | what each tool decides and when |
| [`unmarked-debt.md`](unmarked-debt.md) | markers without a recompiled counterpart |
| [`../notes/touch.md`](../notes/touch.md) | pilot record (closed): contract facts, exact `.text`/Rich closure, `ProcessMessage` guard/return shape |
| [`../notes/ws_vcheck.md`](../notes/ws_vcheck.md) | second target (closed): field map, vapi slots, frame/register facts |
| [`../notes/ws_vradio.md`](../notes/ws_vradio.md) | third target (closed): radio variant, source/flags record |
| [`../notes/ws_vmenu.md`](../notes/ws_vmenu.md) | fourth target: menu variant, IDA jump-table trap |
| [`../notes/ws_background.md`](../notes/ws_background.md) | fifth target: background/panel, 0xA18 object, 48-quad bands |
| [`../notes/ws_button.md`](../notes/ws_button.md) | sixth target (closed): button, 0x10F4 object, free `__fastcall` box helper, shrink-wrapped `ProcessMessage` with shared `done:` exit |
| [`../notes/ws_progress.md`](../notes/ws_progress.md) | seventh target: progress bar, 0x1F4 object, child edit control |
| [`../notes/model.md`](../notes/model.md) | eighth target (closed): model instance, 0x160 object, two class tables, empty second TU |
| [`../notes/linker.md`](../notes/linker.md) | ninth target (closed): node linker, 0x178 object, matrix transform through service slot 0x54 |
| [`../notes/fire.md`](../notes/fire.md) | tenth target (WIP): particle fire, 0x880 object, 50 emitters at +0x170, no-arg export |
| [`../notes/ws_hmenu.md`](../notes/ws_hmenu.md) | eleventh target: horizontal menu bar, 0x2204 object, 32 rows of 0x108, six-vertex box builder |
| [`../notes/ws_editstring.md`](../notes/ws_editstring.md) | twelfth target: single-line edit box, 0x1100 object, 0x1000 text buffer, two switch tables |
| [`../notes/message_terminal.md`](../notes/message_terminal.md) | thirteenth target: message terminal, 0x7AC object, 4 panels, C++ EH/RTTI (`/GX`) |
| [`../notes/player.md`](../notes/player.md) | `PLAYER`: empty module (no export, no module body, all-CRT `.text`), CRT closure, open acceptance question |
| [`../notes/module_loader.md`](../notes/module_loader.md) | fourteenth target (closed): world loader, 0x90 object, v51/v60 world pair, discarded float-parser CRT closure, folded-body link order |
| [`../notes/binokular.md`](../notes/binokular.md) | fifteenth target (closed): binocular overlay, 0x134 object, 4 quads + camera-rect build, non-static member SetQuad (`__thiscall`), exact section sizes |
| [`../notes/fakel.md`](../notes/fakel.md) | sixteenth target (closed): flame billboard, 0x178 object, 4x4 frame clock, 0.07f quad offset, exact section sizes |
| [`../notes/shadow.md`](../notes/shadow.md) | seventeenth target (closed): ground shadow, 0x9C object, palette ramp shade, 4 corners / 2 draws, inlined constructor |
| [`../notes/marker.md`](../notes/marker.md) | eighteenth target: sixteen pointer markers, 0x50C object / 0x48 elements, circle rise + fade, one-slot element vtable |
| [`../notes/fly.md`](../notes/fly.md) | nineteenth target (closed): 32-particle swarm, 0x47C object, 0x18-element strides, two services, phase-oscillation update, `FLY_VEC3` constructor |
| [`../notes/fire2.md`](../notes/fire2.md) | twentieth target: candle flame, 0x184 object, 16-frame texture cycle, `memcmp` "up" frame lookup, `bool` pick polarities |
| [`../notes/explosion.md`](../notes/explosion.md) | twenty-first target: 20-particle burst, 0x384 object, spherical launch, two services, unsigned counter/limit, cached texture global |
| [`../notes/fire_candle2.md`](../notes/fire_candle2.md) | twenty-second target: 64 "LS" candles, 0x670 object, state byte records, own destructor, `v38`/`v39`/`v40` service slots |
| [`../notes/animal.md`](../notes/animal.md) | twenty-third target: sea animal, 0x1C0 object, `FIRE2_BASE` prefix, two services, `"seal"` spawn, by-value vector constructor, ICF stub names |
| [`../notes/fakel2.md`](../notes/fakel2.md) | twenty-fourth target: barrel flash, 0x194 object, own destructor, "fkl" frame search, matrix/view transform kept in x87 by `const` locals |
| [`../notes/tools_launcher.md`](../notes/tools_launcher.md) | twenty-fifth target: tools menu, 0xBC object, `ws_vmenu` child, nine rows, `core` descriptor rename |
| [`../notes/shader.md`](../notes/shader.md) | twenty-sixth target (closed): screen veil, 0x198 object, two TUs, five faces, grey-level fade, shared `ret 4` base body |
| [`../notes/canclouds.md`](../notes/canclouds.md) | twenty-seventh target: 20-particle smoke cloud, 0x47C object, `smoke.tf`, coordinator node slot 0x2C, 5-argument release event |
| [`../notes/fakels_group.md`](../notes/fakels_group.md) | twenty-eighth target: animated 64-billboard group, 0x600 object, frame-matrix transform, per-point mesh nodes, 2 TUs (second empty) |
| [`../notes/fire1.md`](../notes/fire1.md) | twenty-ninth target: two-triangle flame, 0x1A0 object, `fire2.tf` texture + `fire_tn` sound, two mesh nodes, 2 TUs (second empty) |
| [`../notes/fireplace2.md`](../notes/fireplace2.md) | thirtieth target: rotated two-triangle flame with fade/scale, 0x1A4 object, `fire2.tf`, angle at `m_dir.y`, 2 TUs (second empty) |
| [`../notes/dialog_editor.md`](../notes/dialog_editor.md) | thirty-first target: dialog list editor, 0x640 object, ws_hmenu/ws_list controls, five normalized rects, two TUs |
| [`../notes/coordinator.md`](../notes/coordinator.md) | thirty-second target (closed): weather/parameter coordinator, 0x338 object, palette texture, 9 encoded cheat strings, 18-slot vtable |
| [`../notes/sea_sector.md`](../notes/sea_sector.md) | thirty-third target: world session entity, 0xC4 object, 0x64 view descriptor, child entity chain, sea/ship event routing |
| [`../notes/blood.md`](../notes/blood.md) | thirty-fourth target: blood splat entity, 0x94 object, two TUs, 0x588 dynamic items, `"sab2"` frame matrix product, `"blood.tf"`, 32-vertex fall/blend draw |
| [`../notes/spyglass.md`](../notes/spyglass.md) | thirty-fifth target: spyglass ocean overlay, 0xE40 object, SHADER-like 11-slot base, 32-segment fan, A/D/G zoom keys, view descriptor |
| [`../notes/item.md`](../notes/item.md) | thirty-sixth target: inventory / event-driven item model entity, 0x170 object, 19-entry model-name table, `"fall"` handle, API event 0x0E spawn, message type 0x15 query |
| [`../notes/exp_piece.md`](../notes/exp_piece.md) | thirty-seventh target: flying explosion piece, 0x19C object, five `particleN.clf` models, collision trace/reflection, `fire`/`fountain` events |
| [`../notes/make_light.md`](../notes/make_light.md) | thirty-eighth target (closed): light spawner, 0x380 object, 64 `fakel`/`fly` entries, `"lm"` frame match, `SERVICE` v38/v39/v40 light handle, `"fff"` events |
| [`../notes/sky.md`](../notes/sky.md) | thirty-ninth target: procedural sky dome, 0xD8 object, six-ring quad grid, `v10` triangle draw, message 0x0E light/exponent/colour setup |
| [`../notes/fountain.md`](../notes/fountain.md) | fortieth target: sea fountain emitter, 0xE0 object, 44-byte particle pool, 3 texture groups, 25-vertex/16-triangle mesh, message 0x0E spawn |
| [`../notes/l_flare.md`](../notes/l_flare.md) | forty-first target: lens-flare entity, 0x39C object, 17-entry layout table, sun projection + trace + fade, four textures, clipped quad |
| [`../notes/address_maker.md`](../notes/address_maker.md) | forty-second target (closed): address/island selection tool, 0xFC object, 9-row address-type list, islands_x.idf reader (0x222C0 local, 32-record cache), 3 TUs |
| [`../notes/fish.md`](../notes/fish.md) | forty-third target: shark school entity, 0x6A4 object, 16 group/unit slots, `"shark.cff"`, sea height render, 3 TUs |
| [`../notes/ws_slider.md`](../notes/ws_slider.md) | forty-fourth target: slider widget, 0x10C object, two `RECT_F` box builder, track/knob draw, drag snap/track, 2 TUs |
| [`../notes/ws_spin.md`](../notes/ws_spin.md) | forty-fifth target: spin widget, 0x104 object, two `ws_button` children, lazy `ws_editstring`, normalised layout flags 0x200/0x400, 2 TUs (second empty) |
| [`../notes/tornado.md`](../notes/tornado.md) | forty-sixth target: wind-driven particle veil and smoke mesh entity, 0x3D88 object, particle subsystem (256 records), smoke mesh (17 rings / 24 radials / 23x16 cells), 4 TUs |
| [`../notes/demologic.md`](../notes/demologic.md) | forty-seventh target: `.dem` demo scenario loader, 0x278 object, 0xA60 ship logic + 0x78 inner, `ifstream` reader, 3 TUs |
| [`../notes/BALLISTIC.md`](../notes/BALLISTIC.md) | forty-eighth target: cannonball projectile, 0x2B8 object, 0x58 trail + 0xC0 four-record cloud, trace/collision events, 5 TUs |
| [`../notes/Lightning.md`](../notes/Lightning.md) | forty-ninth target: procedural lightning strike entity, 0xC7AC object, 2 TUs, 128 path points + 1024 vertices + 512 triangles, view + renderer/sound services |
| [`../notes/EXPLOSION_X.md`](../notes/EXPLOSION_X.md) | fiftieth target: nested fountain/explosion entity, 0x168 object + group (64 sparks, 0x1B08) + sprite item (0x92C) + manager/registry singletons, 7 TUs |
| [`../notes/shelf.md`](../notes/shelf.md) | fifty-first target: procedural shelf terrain entity, 0xD0 object, 256x256 height map, 17x17 grid + four skirts (357 vertices / 640 triangles), billboard fallback, 1 TU |
| [`../notes/FORT.md`](../notes/FORT.md) | fifty-second target: fort entity, 0x422C object, 16 target records, fort_cannon/fsll/ss/ll_fff/fhit events, 3 TUs |
| [`superpowers/specs/2026-12-12-sd1-reconstruction-design.md`](superpowers/specs/2026-12-12-sd1-reconstruction-design.md) | design |
| [`superpowers/plans/2026-12-12-sd1-foundation-and-touch-pilot.md`](superpowers/plans/2026-12-12-sd1-foundation-and-touch-pilot.md) | foundation + pilot plan |

## Rules for documents

1. **Current only.** Round logs and superseded plans live in git history.
2. **One status banner** per document: ACTIVE, DIAGNOSTIC or REFERENCE, with a
   date.
3. **Every number names its source** (report, build, commit). Otherwise it is
   an estimate.
4. **Reports win** over prose, then `plan.md`, then this page.
5. Do not describe a measured residue as a wall that must not be retried; state
   the score, the evidence and what a new witness would have to show.

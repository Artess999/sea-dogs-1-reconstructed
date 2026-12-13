# WS_VRADIO — first round record

Status: **IN PROGRESS** (2026-12-13). 13 module functions, all implemented,
Accuracy **98.33%**, Progress **98.33%**; `datacmp` 0 issues (1 variable,
matched); both vtables 100; `.text` `0x5542`, equal to the reference; Rich set
identical including counts (`COMPILER-MATCH`). `DrawList`, `f5` and `Layout` are
exact. Residues: `Init` 0.9527 and `ProcessMessage` 0.8308.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **98.33%**, Progress **98.33%**, Implemented 13/13 |
| `datacmp --all` | 0 issues, 1 variable (`g_widget`, matched) |
| analysis vs accepted `.text` | `0x5542` both, and `0x5542` in the reference |
| toolchain | VS6 SP3 (`C2` 12.00.8447, `C1`/`C1XX` 12.00.8472) + RTM `VC98\LIB`, `/ML`; Rich identical including counts (39 / 1 / 45 / 3 / **2** / 9 / 3) |

## Inventory

`python tools/recon/ref_inventory.py --target WS_VRADIO`: 139 bodies, **13
module**, 126 library, **0 unknown**; export `0x10001050`. Same 13-body shape as
`WS_VCHECK` (Floor, CreateEntity, four folded stubs, Delete, Init, draw, f4,
ProcessMessage, slot 5, Layout), so the port is a diff of the two modules.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `RECT_F::Floor` | `?Floor@RECT_F@@QAEXXZ` | 100 |
| 0x10001050 | `CreateEntity` (`new 0x1598`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001090 | `ret 4` (folded) | `?ProcessMessage@Entity@@UAEKPAUMESSAGE@@@Z` | 100 |
| 0x100010a0 | `ret 8` (folded) | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x100010b0 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | 100 |
| 0x100010c0 | `ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | 100 |
| 0x100010d0 | `Delete` | `?Delete@Entity@@UAEKK@Z` | 100 |
| 0x100010f0 | `Init` (545 B) | `?Init@WS_VRADIO@@UAEKPAX@Z` | 95.27 |
| 0x10001320 | draw list (401 B) | `?DrawList@WS_VRADIO@@QAEXXZ` | 100 |
| 0x100014c0 | slot 4 | `?f4@WS_VRADIO@@UAEKKK@Z` | 100 |
| 0x100014d0 | `ProcessMessage` (1228 B) | `?ProcessMessage@WS_VRADIO@@UAEKPAUMESSAGE@@@Z` | 83.08 |
| 0x100019d0 | slot 5, click select (224 B) | `?f5@WS_VRADIO@@UAEKKKK@Z` | 100 |
| 0x10001ab0 | layout of row `index` (215 B) | `?Layout@WS_VRADIO@@QAEXJ@Z` | 100 |

## What differs from WS_VCHECK

- **No per-row state array.** `WS_VCHECK` has `byte m_checked[64]` between
  `m_pos[]` and `m_area`; `WS_VRADIO` does not, which is the whole 0x40 size
  difference (`new 0x1598` against `0x15D8`) and why every field from `m_area`
  on sits 0x40 lower.
- The selection is `m_current` (a `long`), so `DrawList` tests `i == m_current`
  instead of `m_checked[i]`, and the selected branch has no `Layout(i)` call.
- Slot 5 **selects** instead of toggling: it sets `m_current`, calls
  `Layout(m_current)` and, if `m_handle` is set, sends `0x38D` to it with
  `(m_target, id, "ll", m_current, api)`.
- The command set is `0x385, 0x387, 0x388, 0x38A, 0x38B, 0x38D, 0x38E` (no
  `0x38F`). `0x38D` sets `m_current` from the payload and calls `Layout`;
  `0x38E` re-sends `0x38D` to `m_handle` and returns `m_current` (the other
  cases return 0).
- Emission order in `.text`: `0x38D, 0x38E, 0x38A, 0x385, 0x387, 0x388, 0x38B`;
  only `0x38B` falls through to the shared `Layout(m_current)` tail.
- The row rectangle is again the same stack local as the `vapi 0x5C` argument
  (`RECT_F rect = m_area;` hoisted to function scope), which alone took
  `DrawList` from 0.8642 to 1.0000.

## Residues

1. **`WS_VRADIO::ProcessMessage` 0.8308.** Same class as `WS_VCHECK`'s: the
   local frame sits 4 bytes low (header copy at `esp+0x0C`/`0x18`/`0x1C` where
   the reference has `0x10`/`0x1C`/`0x20`, and `size[2]` at `0x0C` against
   `0x10`), and `0x38B` shows the scheduler differences already documented for
   `WS_VCHECK` (the `len >= 0x40` clamp against the `memset`, the `g_widget`
   load, the `m_flags` byte/dword choice). Shapes tried: the string buffer
   declared after the header copy (no change), `long len` hoisted to function
   scope (no change). The same residue is unsolved in `WS_VCHECK`.
2. **`WS_VRADIO::Init` 0.9527.** The three call-setup hoists documented for
   `WS_VCHECK::Init`; the rest of the body matches.

## CRT rows

`__DllMainCRTStartup@12` (0x10001d80) is a `LIBRARY` row: the reference resolves
it through the markers for `_DllMain@12` and the `__osver`/`__winver`/
`__winmajor`/`__winminor`/`__pRawDllMain` globals, and it scores 100. Without
its marker the row was counted as implemented and dragged `--nolib` down to
97.87 with 14 rows. `__CRT_INIT@12` (0x10001cc8) still sits at 0.7333: its
remaining differences are the CRT callees (`__ioinit`, `__setargv`,
`__setenvp`, `__cinit`, `__cexit`, `__ioterm`, `___crtGetEnvironmentStringsA`)
and two .data globals, none of them catalogued yet. `--nolib` excludes both
rows.

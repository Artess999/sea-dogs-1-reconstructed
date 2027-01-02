# DIALOG_EDITOR — dialog editor

Status: **CLOSED** (2027-01-01). 13/13 module bodies implemented and matched,
`reccmp --nolib` Accuracy **100.00%** / Progress **100.00%**, `datacmp` 0
issues (3 variables), `verexp` empty, both vtables 100%, PE audit clean in the
module range. All 13 function rows are raw exact. Original-engine bug
recorded: #240 (behavior preserved).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 13/13 (13 raw exact) |
| `datacmp --all` | 3 variables, 0 issues (`g_exit`, `g_widget`, `g_status` all MATCH) |
| `verexp` | empty |
| `vtable` | 2 tables, 100% |
| `.text` | ref `0x49b6`, ours `0x49a2` (20 bytes short) |
| `.rdata` | ref `0x996`, analysis `0x906` (accepted `0x8e6`) |
| `.data` | ref `0x1e18`, ours `0xf18` |
| `.reloc` | ref `0x83e`, ours `0x598` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **two** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`, target flag `/Ow`; `LIB-DIFF` (see below) |

## Inventory

`ref_inventory`: 122 bodies, **13 module**, 109 library, 0 unknown; export
`0x10001000` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). The module's own code is the
prefix `0x10001000..0x1000191a`; `0x10001920` is `operator new`.

| ref address | body | catalogue symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity` — `new DIALOG_EDITOR` (0x640) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001020 | folded `ret 4` return-0 group | `?ProcessMessage@Entity@@UAEJPAE@Z` | 100 |
| 0x10001030 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001040 | folded `ret 8` return-0 group | `?Realize@Entity@@UAEJKJ@Z` | 100 |
| 0x10001050 | `ret 0C`, returns 0 | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001060 | shared scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001080 | `Init(api)` (619 B) | `?Init@DIALOG_EDITOR@@UAEHPAX@Z` | 100 |
| 0x100012f0 | `Execute(delta)` — rebuild list flag (92 B) | `?Execute@DIALOG_EDITOR@@UAEJK@Z` | 100 |
| 0x10001350 | `ProcessMessage(unsigned long, unsigned long, unsigned long)` — ESC closes (53 B) | `?ProcessMessage@DIALOG_EDITOR@@UAEJKKK@Z` | 100 |
| 0x10001390 | `ProcessMessage(unsigned char *)` (330 B) | `?ProcessMessage@DIALOG_EDITOR@@UAEJPAE@Z` | 100 |
| 0x100014e0 | `Realize` — return 0 | `?Realize@DIALOG_EDITOR@@UAEJKJ@Z` | 100 |
| 0x100014f0 | `BuildMenu` — ws_hmenu create/fill (353 B) | `?BuildMenu@DIALOG_EDITOR@@QAEHXZ` | 100 |
| 0x10001660 | `BuildList` — ws_list + file scan (699 B) | `?BuildList@DIALOG_EDITOR@@QAEJJURECT_F@@PAD1@Z` | 100 |

The second translation unit (`DIALOG_EDITOR_TU2.cpp`) is a dead helper: its
body is discarded by `/OPT:REF`, but the object keeps the second `0x0b/8447`
Rich entry and its CRT references pull `malloc`/`free`/`strncmp`, matching the
library closure the reference has. The reference's dead TU also left ~0x527
bytes of string literals in `.data` (`DIALOGS\%s`, `*.dlg`, `*.mtx`,
`CHARACTERS`, the dialog-node/link/action/state labels, `ws_editstring`, etc.)
from the discarded old editor implementation; those literals are not
reproduced, which is the bulk of the `.data`/`.rdata` size difference.

## Object layout (0x640)

```
+0x004  m_04                 entity id used in events and message routing
+0x008  m_08
+0x00C  m_0C
+0x010  m_pad10[0x74]
+0x084  VAPI * m_api
+0x088  void * m_extra       api->v60(-1) event interface
+0x08C  long   m_hmenu       ws_hmenu handle, init -1
+0x090  long   m_list        ws_list handle, init -1
+0x094  long   m_94          init -1 (unused)
+0x098  long   m_98          init -1 (unused)
+0x09C  long   m_9C          init -1 (unused)
+0x0A0  long   m_terminal    dialog_terminal handle, init -1
+0x0A4  long   m_A4          init -1 (unused)
+0x0A8  long   m_A8          init -1 (unused)
+0x0B4  char   m_file[MAX_PATH] current dialog file / name
+0x1B8  0x208 untyped pad
+0x3C0  char   m_captainName[0x104] "Capitan Jack"
+0x4C4  char   m_overlordName[0x104] "Overlord", then first byte cleared to 0
+0x5D0  long   m_fontHeight  *(long *)(g_widget + 0x1314)
+0x5D4  long   m_5D4         init -1
+0x5DC  long   m_5DC         0
+0x5E0  long   m_5E0         0
+0x5E4  long   m_5E4         0
+0x5E8  RECT_F m_rect[5]     5 * 16 bytes
+0x638  long   m_638         0
+0x63C  long   m_rebuild     set by message type 0x394, consumed by Execute
```

`m_rect[0]` is `{0, 1, 0.76f, lineH}` (`left/right/bottom/top`), `m_rect[1]`
`{0.25f, 0.625f, 0.76f, lineH}`, `mid = (0.76 - lineH) * 0.5 + lineH`,
`m_rect[2]` `{0.625f, 1, mid, lineH}`, `m_rect[3]` `{0.625f, 1, 0.76f, mid}`,
`m_rect[4]` `{0, 1, 1, 0.76f}`. `lineH = (float)fontHeight * 2.0 / size[1]`
(screen height); `mid` is computed in double.

Globals: `g_exit` (`char *` at 0x10007030, `" Exit "`), `g_widget`
(0x10007F04, `api->v13(0)`), `g_status` (0x10007F08, 0x104-byte wsprintf
buffer).

## Interface slots this module proves

| offset | slot | use |
|---|---|---|
| VAPI 0x34 | v13 | global widget pointer (font height at `+0x1314`) |
| VAPI 0x74 | v29 | screen size (`long size[2]`) |
| VAPI 0x78 | v30 | `v30(2)` mode/context setup |
| VAPI 0x8C | v35 | create control/entity: `"ws_hmenu"` 0x41, `"ws_list"` 0x80, `"dialog_terminal"` 0x80 |
| VAPI 0x94 | v37 | release a control handle (`old` list/hmenu) |
| VAPI 0xA0 | v40 | test/check handle by id |
| VAPI 0xB8 | event | `cdecl(iface, cmd, target, id, fmt, ...)`; cmds 8, 0x385, 0x387, 0x388, 0x38A, 0x38B, 0x391 |
| VAPI 0xF0 | v60 | `v60(-1)` returns the event interface `m_extra` |

## Behaviour

- `Init`: stores `m_api`, returns 0 on null, sets `m_0C = 1`, calls
  `v30(2)`, takes `m_extra = v60(-1)` and bails on null; copies
  `"Capitan Jack"` and `"Overlord"` into the two name buffers and clears the
  first byte of the second; sets the handle block to -1, three counters and
  `m_rebuild` to 0; `g_widget = v13(0)` (bail on null), reads its font height,
  calls `v29(size)`, computes `lineH`, copies `"none"` into `m_file`, calls
  `BuildMenu`, fills the five rectangles and `m_638`, creates the dialog list
  with `BuildList(m_list, m_rect[0], "DIALOGS", "*.d")`, sets `m_5D4 = -1` and
  returns 1.
- `BuildMenu`: releases `m_hmenu` if positive through `v37`; creates
  `"ws_hmenu"` with 0x41; sends 0x385 `"l"` 0x83, 0x387 `"s"` 16-byte rect
  `{0, 1, 0.025f, 0}`, 0x38A `"ll"` `(m_04, m_api)`; formats
  `g_status = " [ %s ] "` from `m_file`; sends two 0x38B `"s"` entries
  (`g_status` and `" Exit "`). Returns 1.
- `BuildList(old, rect, group, filter)`: releases `old` when positive, copies
  the by-value rect to a local, creates `"ws_list"` with 0x80, sends 0x385
  `"l"` 7, 0x387 `"s"` 16-byte rect, 0x388 `"s"` `"%s\\%s"` of group/filter,
  0x38A `"ll"` `(m_04, m_api)`; computes `trim = strlen(filter) - 1`; formats
  `FileName = "RESOURCE\\ini\\%s\\%s"`, calls `FindFirstFileA`; for the first
  match and every `FindNextFileA` hit, copies `cFileName` into `FileName`,
  truncates it at `strlen - trim`, and sends 0x38B `"s"` with the name; closes
  the handle and returns the list handle.
- `Execute`: when `m_rebuild` is set, rebuilds the list with the default rect
  `m_rect[0]`, `"DIALOGS"`, `"*.d"`, and clears `m_rebuild`; returns 0.
- `ProcessMessage(unsigned long, unsigned long, unsigned long)`: on
  `msg == 0x100 && wparam == 0x1B` sends event 0x391 `(3, m_04, 0)`
  through `m_extra`; returns 0.
- `ProcessMessage(unsigned char *)`: returns 0 on null; copies the head and caches `m_list` and
  `reserved`. Type 0x38D: if `command == m_list`, formats `m_file = "%s.d"`
  from the message string at `+0x1C`, creates `"dialog_terminal"` (0x80)
  through `v35` when `v40(m_terminal)` is null, formats the path
  `"resource\\ini\\dialogs\\%s"`, sends event 8 `"s"` to `m_terminal` with
  `m_04`, calls `BuildMenu`, returns 0; otherwise if `command == m_hmenu`,
  switches on `reserved` and for case 1 sends event 0x391 through `m_extra`,
  returns 0. Type 0x394 sets `m_rebuild = 1`, returns 0. Other types return 0.
- `Realize`: returns 0.

## Residues

1. **`Init` 100 (2026-12-17).** Enabling `/Ow` fixed the prologue/API load
   order and v13 block. Parenthesizing the float height formula as
   `((float)m_fontHeight * 2.0f) / size[1]` fixes the `repne scasb`/`fidiv`
   scheduling, and moving `m_5D4 = -1;` ahead of the `m_rect[1..3]` assignments
   aligns the tail store order. Every instruction matches raw 100.00.
2. **`ProcessMessage` 100 (2026-12-17).** The remaining instruction pair was
   the `reserved == 1` test: the reference emits `mov eax, ecx; dec eax; jnz`,
   while a plain equality comparison emitted `cmp ecx, 1; jne`. Writing it as
   an `if (command == m_hmenu)` block with `switch (reserved) { case 1: ... }`
   produces the reference switch-dispatch sequence exactly; the whole row is
   raw 100.00.
3. **Dead second TU.**
   - Reference `.data` carries ~0x527 bytes of dead string literals from
     discarded old editor code; ours has only the live literals. `.data` is
     `0xf18` vs `0x1e18`.
   - Reference Rich has `0x0c/7291` x1 (one older LIBC object; `LIB-DIFF`);
     ours does not pull it. Our dead helper pulls `malloc`/`free`/`strncmp`
     so `.text` is `0x49a2` vs `0x49b6` (20 bytes short) and `.reloc` is
     `0x598` vs `0x83e`. No live module body is affected.
   - The missing `.rdata`/`.data` mass is the dead literals and their CRT
     data; `datacmp` still matches every annotated global.

## Missed-method audit

`blindspots --module DIALOG_EDITOR`: 122 reference procedures, annotated 25 at
start, 0 interior-only, documented-unannotated 0, `gap-unexplained: 0`
(**0 with non-padding bytes**), 1 outside-IDA start (**0 strong**, CRT).
`structure_audit`: all 34 unexplained spans lie in the library range
(`0x10001a30` and above); the module range `0x10001000..0x1000191f` has no
span of class `code` or `unclassified` and no strong structure-only start. All
13 module bodies carry `FUNCTION` markers on their real starts.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `DIALOG_EDITOR.cpp`, `DIALOG_EDITOR_TU2.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.

## Original bug fixes (2027-01-02)

- #240: Replaced unbounded wsprintfA into m_file, path and g_status with bounded _snprintf and explicit NUL termination.

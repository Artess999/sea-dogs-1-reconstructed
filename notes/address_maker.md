# ADDRESS_MAKER - address / island selection tool

Status: **CLOSED** (2027-01-01). `reccmp --nolib` is **100.00% / 100.00%**,
Implemented **24/24**, `datacmp` 2 variables / 0 issues, `verexp` empty, all
three vtables 100%, and the PE audit is clean in the module range. Every module
body is exact. The remaining differences are CRT closure / link-order
diagnostics outside acceptance (see below). Original-engine bugs recorded:
#145, #467, #471 (behavior preserved).

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **100.00%**, Progress **100.00%**, Implemented 24/24 (raw sum 24.000000, effective sum 24.000000) |
| `datacmp --all` | 2 variables, 0 issues (`g_addrTypes`, `g_widget` both MATCH) |
| `verexp` | empty |
| `vtable` | 3 tables, 100% |
| `.text` | ref `0x4e1c`, accepted/analysis `0x4e1e` (+0x02) |
| `.rdata` | ref `0x976`, accepted `0x8b6` |
| `.data` | ref `0xfd8`, accepted `0xe98` |
| `.reloc` | ref `0x660`, ours `0x5ae` |
| toolchain | VS6 **SP3** (`0x0b/8447` module objects, **three** TUs) + RTM `VC98\LIB`, `/ML`, `/GX-`; target flags `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow`; Rich counts `LIB-DIFF` (module objects match, CRT closure differs, see below) |
| analysis parity | `.text` `0x4e1e` on both accepted and analysis builds |

## Inventory

`ref_inventory`: 134 bodies, **24 module**, 110 library, **0 unknown**; export
`0x10001000` (`?CreateEntity@@YAPAVEntity@@PAD@Z`). The module's own code is the
prefix `0x10001000..0x10001cf8`; `0x10001d00` is `??2` (operator new).

| ref address | body | catalogue symbol / our symbol | row |
|---|---|---|---|
| 0x10001000 | `CreateEntity`: `new ADDRESS_MAKER` (0xFC), two fields -1 | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 100 |
| 0x10001030 | `mov eax,1; ret 4` | `?Init@Entity@@UAEHPAX@Z` | 100 |
| 0x10001040 | folded `ret 4` zero body | `?Execute@Entity@@UAEJK@Z` (PDB survivor) | 100 |
| 0x10001050 | folded `ret 8` zero body | `?Realize@Entity@@UAEJKJ@Z` (PDB survivor) | 100 |
| 0x10001060 | `xor eax,eax; ret 0Ch` | `?ProcessMessage@Entity@@UAEJKKK@Z` | 100 |
| 0x10001070 | shared Entity scalar deleting destructor | `??_GEntity@@UAEPAXI@Z` | 100 |
| 0x10001090 | ADDRESS_MAKER scalar deleting destructor (inline dtor) | `??_GADDRESS_MAKER@@UAEPAXI@Z` | 100 |
| 0x10001100 | `Init(api)` (463 B) | `?Init@ADDRESS_MAKER@@UAEHPAX@Z` | 100 |
| 0x100012d0 | `Execute(delta)` - return 0 | `?Execute@ADDRESS_MAKER@@UAEJK@Z` | 100 |
| 0x100012e0 | `ProcessMessage(dword, dword, dword)` - return 0 | `?ProcessMessage@ADDRESS_MAKER@@UAEJKKK@Z` | 100 |
| 0x100012f0 | `ProcessMessage(unsigned char *)` (316 B) | `?ProcessMessage@ADDRESS_MAKER@@UAEJPAE@Z` | 100 |
| 0x10001430 | `UpdateAddress()` (195 B) | `?UpdateAddress@ADDRESS_MAKER@@QAEXXZ` | 100 |
| 0x10001500 | `Realize(a, b)` - return 0 | `?Realize@ADDRESS_MAKER@@UAEJKJ@Z` | 100 |
| 0x10001510 | `CreateList(title)` (314 B) | `?CreateList@ADDRESS_MAKER@@QAEJPAD@Z` | 100 |
| 0x10001650 | `LoadIslands()` (238 B) | `?LoadIslands@ADDRESS_MAKER@@QAEKXZ` | 100 |
| 0x10001740 | `RECT_F::Offset(dx, dy)` (41 B) | `?Offset@RECT_F@@QAEXMM@Z` | 100 |
| 0x10001770 | `IDF::IDF` (67 B) | `??0IDF@@QAE@XZ` | 100 |
| 0x100017c0 | IDF scalar deleting destructor (inline dtor) | `??_GIDF@@UAEPAXI@Z` | 100 |
| 0x10001840 | `IDF::~IDF` (100 B) | `??1IDF@@UAE@XZ` | 100 |
| 0x100018b0 | `IDF::Open(fileName)` (198 B) | `?Open@IDF@@UAEHPBD@Z` | 100 |
| 0x10001980 | `IDF::Close()` (94 B) | `?Close@IDF@@QAEXXZ` | 100 |
| 0x100019e0 | `IDF::LoadIndex()` (208 B) | `?LoadIndex@IDF@@QAEHXZ` | 100 |
| 0x10001ab0 | `IDF::LoadRecord(index)` (466 B) | `?LoadRecord@IDF@@QAEHH@Z` | 100 |
| 0x10001c90 | `IDF::FindField(index, name)` (104 B) | `?FindField@IDF@@QAEPBDHPBD@Z` | 100 |

Three tables: ADDRESS_MAKER (9 slots) at `0x100060a8`, Entity (9 slots) at
`0x100060cc`, IDF (2 slots: virtual destructor, `Open`) at `0x100060f8`.
All three are 100%.

Three translation units (`0x0b/8447` x3): `a_address_maker.cpp` (main class
`0x10001000..0x1000173e`), `b_rect.cpp` (`RECT_F::Offset` at `0x10001740`), and
`c_idf.cpp` (IDF reader `0x10001770..0x10001cf8`).

## Object layout (ADDRESS_MAKER, 0xFC)

```
+0x004  m_04              entity id passed to the API events
+0x008  m_08
+0x00C  m_0C              set to 1 by Init
+0x010  m_pad10[0x74]
+0x084  VAPI *m_api
+0x088  void *m_extra     api->v60(-1), used when the address type is 5
+0x08C  RECT_F m_rect     list rectangle
+0x09C  m_9C              state: 0 address types, 1 islands
+0x0A0  long m_A0         ws_list handle
+0x0A4  m_A4              event 0x0E value (address type; 5 = special iface)
+0x0A8  4-byte pad
+0x0AC  long m_AC         xwindows child handle
+0x0B0  m_B0              echo-3010 flag
+0x0B4  ADDRESS_MAKER_DATA m_data  72 bytes: char text[0x40], dword index, dword spare
```

`IDF` is a 0x222C0-byte local object in `LoadIslands`: header dwords at
`+0x04/+0x08/+0x0C`, current record field count `+0x10`, up to 32 132-byte
fields `+0x14..+0x1093` (`dword id; char name[0x40]; char value[0x40]`), cache
enabled `+0x1094`, cache count/next `+0x1098/+0x109C`, cache indices at
`+0x10A0`, 32 cache entries of `{dword count; IDF_FIELD fields[32];}` at
`+0x1120`, file handle `+0x221A0`, current record `+0x221A4`, filename
`+0x221AC[0x104]`, offset/id arrays at `+0x222B0/+0x222B4`, and last field
index `+0x222BC`.

## Interface slots this module proves

| offset | slot | use |
|---|---|---|
| VAPI 0x34 | v13 | `v13(0)` global widget; font height at `+0x1314` |
| VAPI 0x40 | v16 | two 12pt font pairs |
| VAPI 0x74 | v29 | screen size (`long size[2]`) |
| VAPI 0x8C | v35 | create `"xwindows"` (0x200) / `"ws_list"` etc. |
| VAPI 0xA8 | v42 | look up `"xwindows"` |
| VAPI 0xB4 | cmd | cdecl `(api, cmd, target, id, arg)`: cmd 0x0C |
| VAPI 0xB8 | event | cdecl `(api, cmd, target, id, fmt, ...)`: cmds 0x0C, 0x1F40, 0x3010/0xBC2, 0x20, 0x21, 0x385, 0x387, 0x388, 0x38A, 0x38B |
| VAPI 0xF0 | v60 | `v60(-1)` returns `m_extra` |
| VAPI 0xF8 | v62 | `v62(1, m_04, 0)` |
| VAPI 0xFC | v63 | `v63(1)` in Init, `v63(-1)` in destructor; `vapi.h` gained the dword argument |
| VAPI 0x134 | v77 | `v77(1, 0)` |

## Behaviour

- **CreateEntity**: `operator new(0xFC)`, sets `m_A4 = -1`, `m_AC = -1`.
- **Destructor** (inline, scalar deleting destructor): if `(long)m_A0 >= 0`
  sends API event `0x0C` `(m_AC, m_A0, "l", m_A0)`, calls `m_api->v63(-1)`,
  restores the Entity vtable, deletes on flag bit 0.
- **Init**: stores api, rejects null; `m_extra = v60(-1)` rejects null; sets
  `m_0C = 1`, clears `m_data.text[0]`, `m_data.index`, `m_data.spare`; calls
  `v16` twice; clears `m_B0`; `g_widget = v13(0)` rejects null; calls `v29`;
  computes `lineH = 11 * (*(long *)(g_widget + 0x1314) + 4) / size[1]`;
  `memset(&m_rect, 0, 16)`, `m_rect.right = 0.4f`, `m_rect.bottom = lineH`,
  `m_rect.Offset(0.3f, (1.0f - lineH) * 0.5f)`; calls `v62(1, m_04, 0)`,
  `v63(1)`, `v77(1, 0)`; sets `m_A0 = -1`, creates `"Specify address"` list,
  appends the nine `g_addrTypes` rows through event 0x38B; sets `m_9C = 0`,
  returns 1.
- **ProcessMessage**: copies the 16-byte head; switch on `head.type`:
  type 0x0E stores `message->reserved` in `m_A4` and returns 0; type 0xBC2 sets
  `m_B0 = 1` and returns 0; type 0x38D switches state `m_9C`: state 0 stores
  `reserved` in `m_data.index`; zero calls `UpdateAddress` and returns 0;
  otherwise destroys the old list with event 0x0C, calls `LoadIslands`, sets
  state 1, and falls to event 0x20 `(0, m_04, 0)`; state 1 copies the string at
  `message + 0x1C` to `m_data.text`, calls `UpdateAddress` and returns 0; other
  states fall through to event 0x20.
- **UpdateAddress**: if `m_A4 == 5`, sends event 0x1F40 `(5, m_04, "s", 0x48,
  m_data.text)` through `m_extra`, else through `m_api` with target `m_A4`;
  when `m_B0` is set sends event 0xBC2 `(m_A4, m_04, 0)` through the same
  interface; finally sends `VAPI_SEND_COMMAND_OF(m_api)` command 0x0C (0, m_id, 0).
- **CreateList**: resolves/creates `"xwindows"`, sends event 0x21 `"ws_list"`
  `(m_AC, m_04, "s", strlen+1, "ws_list")` returning the list id, then events
  0x385 (`"l"`, 7), 0x387 (`"s"`, 16, `&m_rect`), 0x388 (`"s"`, strlen+1,
  title), 0x38A (`"ll"`, `m_04`, `m_api`); returns the list id or -1.
- **LoadIslands**: creates `"At Island:"` list, constructs the local `IDF`,
  `Load("resource\\worlds\\islands_x.idf")`; on `m_count <= 0` closes, updates,
  destroys and returns 0; otherwise for each record gets field `"name"` and
  appends it through event 0x38B; closes the file and returns 1; on load
  failure calls `UpdateAddress` and returns 1.
- **IDF**: constructor zeroes counts/pointers, `m_current = -1`,
  `m_cacheEnabled = 1`; destructor/Close close the handle, free the two index
  arrays and clear pointers/counts; `Open` opens with `CreateFileA`, seeks,
  reads the 12-byte header, calls `LoadIndex`, copies the filename, clears
  current/cache state; `LoadIndex` allocates and fills the offset/id arrays by
  reading each record; `LoadRecord` serves a 32-entry cache or seeks/reads the
  record (clamping field count to 32) and fills the cache; `FindField` scans
  the fields with `_strcmpi`, stores the found index and returns the field's
  value pointer.

## Data

- `g_addrTypes` (0x10007030, 9 pointers) matches the reference element by
  element; `g_widget` (0x10007a54) matches.
- `.data` contains the module strings; the duplicate `fonts\\_font12.tff` and
  `ws_list`/`xwindows` literals are kept separate by the target flags, which
  follow the `/Od /Og /Oi /Ot /Oy /Ob2 /Gs /Gy /Ow` shape of FOUNTAIN. The
  scalar deleting destructors for both classes are expanded because `/Ob2`
  inlines the out-of-line destructors; `ADDRESS_MAKER`'s own destructor is
  inline in the header.
- `IDF::Open` uses an explicit shared error label (`goto error`) so the
  two failure checks merge into the reference's single `xor eax,eax` return
  block; the compiler otherwise folds the zero return into a falling-through
  block.

## Differences outside acceptance

- **CRT closure (LIB-DIFF).** The reference links 48 C / 3 C++ / 3 module
  objects plus one MASM and eleven product-14 objects; ours links 39 C / 3 C++ /
  3 module plus ten product-14, so the reference's dead code pulls a wider CRT
  closure (`_strcpy`/`_strcat`/`_strncpy` float-format cluster etc.). The
  module objects and all 24 bodies match exactly; `.text` is 2 bytes longer
  (`0x4e1e` vs ref `0x4e1c`) and `.rdata`/`.data`/`.reloc` are smaller. This is link-closure
  diagnostic only and does not affect the `--nolib` acceptance.
- **Folded Entity stub names.** With these flags the catalogue keeps
  `0x10001040 ?Execute@Entity@@UAEJK@Z` for the folded `ret 4` zero body and
  `0x10001050 ?Realize@Entity@@UAEJKJ@Z` for the folded `ret 8` zero body. The derived `ADDRESS_MAKER`/`IDF` bodies are emitted around
  them in a different address order (link-order only), which is why the
  `ADDRESS_MAKER` scalar deleting destructor's recompiled address is
  `0x10001030` while the reference's is `0x10001090`.

## Missed-method audit

`blindspots --module ADDRESS_MAKER`: 134 procedures, annotated 39 at start, 0
interior-only, `gap-unexplained: 1` (**0 with non-padding bytes**), 0 strong
structure-only starts, 1 outside-IDA start (CRT, not game code).
`structure_audit`: no unexplained span lies in the module range
`0x10001000..0x10001cf8`; every unexplained span and the single outside-IDA
start is in the CRT range. All 24 module bodies carry markers on their real
starts.

## Missing CRT code closure restored (2026-12-18)

The reference's discarded closure member(s) `__allmul` (`llmul.obj`) were missing from our
`.text`. `tools/recon/targets.json` now passes the corresponding
`/INCLUDE:` linker flag(s), so LINK pulls the exact `LIBC.LIB` members without
changing module code. `.text` is now `0x4e1e` accepted/analysis vs ref
`0x4e1c`; the missing-member scan reports no reference code member absent from
ours; imports are unchanged.

## Batch I magic-number cleanup (I1-I6)

- Changed source files: `a_address_maker.cpp`, `c_idf.cpp`.
- Replaced hardcoded sizes/strides/offsets/capacities with `sizeof`, `sizeof(array)/sizeof(array[0])`, or named semantic constants while preserving layout/behavior; analysis build + reccmp --nolib verified 0 row/missing-report changes vs `baseline-batchI`.


## Develop cleanup (2027-01-02)

- Type table loop uses `ADDRESS_MAKER_TYPE_COUNT` (9) and typed indexing; `ADDRESS_MAKER` rebuilds clean.

## Original bug fixes (2027-01-02)

- #145: island name message copy is bounded with strncpy to sizeof(m_data.name)-1 and explicit NUL termination.
- #467: CreateEntity initializes m_api/m_specialApi/m_listHandle/m_echoEnabled; destructor returns early when m_api is null and only releases a valid list handle.
- #471: ADDRESS_MAKER IDF Open closes on failure, Close guards invalid handle, LoadIndex clears/frees pointers and cleans up on allocation failure, LoadRecord rejects negative indices and updates m_currentRecord on cache hits, filename copy bounded.

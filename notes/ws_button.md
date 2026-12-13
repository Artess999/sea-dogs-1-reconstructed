# WS_BUTTON — first round record

Status: **IN PROGRESS** (2026-12-13). 15 module bodies, 16 rows with the CRT
startup; Accuracy **65.21%**, Progress **35.21%**, Implemented 9/16 — the five
bodies that are not ported yet are the ones whose markers do not resolve, because
VC6 drops a member function nothing calls (same effect as `WS_BACKGROUND::Faces`
before `QuadBand` called it). `datacmp` and the vtable need a re-check after the
next round.

## Numbers

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **65.21%**, Progress **35.21%**, Implemented 9/16 |
| toolchain | reference has **two** module objects (0x0b/8447) and **5** LNK 5.12 entries (0x13/8034) against 3 in the other WS modules; fingerprint SP3 |

## Inventory

123 bodies: **15 module / 108 library / 0 unknown**. Export 0x10001040.

| ref address | body | our symbol | row |
|---|---|---|---|
| 0x10001000 | `RECT_F::IsInside(long, long)` (62 B) | `?IsInside@RECT_F@@QAEKJJ@Z` | not emitted yet |
| 0x10001040 | `CreateEntity` (`new 0x10F4`) | `?CreateEntity@@YAPAVEntity@@PAD@Z` | 91.67 |
| 0x10001070 | `Update` (207 B) | marker only | not ported |
| 0x10001140 | `mov eax,1; ret 4` | `?Init@Entity@@UAEKPAX@Z` | unlisted (perfect LIBRARY-style row) |
| 0x10001150 | `ret 4` | `?LoadState@Entity@@UAEKK@Z` | 100 |
| 0x10001160 | `ret 8` | `?CreateState@Entity@@UAEKKK@Z` | 100 |
| 0x10001170 | `ret 0Ch` | `?f5@Entity@@UAEKKKK@Z` | — |
| 0x10001180 | deleting `Delete` of `Entity` | `?Delete@Entity@@UAEKK@Z` | — |
| 0x100011a0 | `Delete` (73 B) | `?Delete@WS_BUTTON@@UAEKK@Z` | 85.11 |
| 0x100011f0 | `Init` (318 B) | `?Init@WS_BUTTON@@UAEKPAX@Z` | 93.62 |
| 0x10001330 | `Layout` (191 B) | marker only | not ported |
| 0x100013f0 | slot 4 (503 B) | `?f4@WS_BUTTON@@UAEKKK@Z` | 0.00 |
| 0x100015f0 | `SetText` (291 B) | marker only | not ported |
| 0x10001720 | `ProcessMessage` (503 B) | `?ProcessMessage@WS_BUTTON@@UAEKPAUMESSAGE@@@Z` | 1.26 |
| 0x10001940 | `Draw` (383 B) | `?Draw@WS_BUTTON@@QAEXXZ` | 0.00 |

Vtable at **0x100060a0** (Entity's at 0x100060c4): slot 0 = the deleting
destructor (0x100011a0), 1 = `Init`, 2/7 = `ret 4`, 3 = `Layout`, 4 = `f4`,
5 = `Draw`, 6 = `ProcessMessage`, 8 = `ret 8`.

## Object (0x10F4)

| offset | field |
|---|---|
| +0x004 | `m_id` (`v62(1, m_id, 2)` at the end of `Init`) |
| +0x00C | `m_visible` (1 in `Init`) |
| +0x084 | `m_api` |
| +0x088 | `m_service` (`v59(v50(2))`) |
| +0x08C | `char m_data[0x1000]` — zeroed by `Init` with `rep stosd` |
| +0x108C | zeroed in `Init` |
| +0x10A8 | zeroed after the `ws_background` registration |
| +0x10C0 / +0x10C4 | zeroed in `Init` |
| +0x10C8 | `long[2]` screen size (`v29`) |
| +0x10D0 | texture, `-1` in `CreateEntity`, then `v06("sline.tf")` |
| +0x10E4 | `1` |
| +0x10E8 | `-1` in `CreateEntity` |
| +0x10EC | `ws_background` handle (`v35("ws_background", 0x40, 0)`) |
| +0x10F0 | zeroed in `Init` |

`Init` also computes `*(float *)0x10007908 = (float)m_10C8[0] * 0.0027f` (the
caption height is a **module-level** float, not a member) and keeps
`*(void **)0x10007900 = m_api->v13(0)` (another module-level pointer).

`Delete` shows the v1 frame's derived deleting destructor: it resets the vptr to
the derived table first, unregisters the background through **vapi 0xB4**
(`(bg, 0x0C, 0, bgHandle, 0)`), then resets the vptr to the base table and frees
when bit 0 is set. Our `entity.h` model has no virtual destructor, so the two
vptr stores are missing from our body (that is most of the 0.8511).

## Addresses must be read per module, never copied

The first draft of the catalogue carried the CRT addresses of a *different*
module, which cost the startup row 8 points and hid the real `??2`/`??3`. The
addresses that belong to `WS_BUTTON` (all from `reports/inventory/WS_BUTTON.json`
and the reference's `_DllMainCRTStartup`):

| symbol | address |
|---|---|
| `??2@YAPAXI@Z` | 0x10001b30 |
| `??3@YAXPAX@Z` | 0x10001b3e |
| `__CRT_INIT@12` | 0x10001c4e |
| `_DllMain@12` | 0x10002ae4 |
| `__pRawDllMain` | 0x10007e5c |
| `g_widget` / `g_height` | 0x10007900 / 0x10007908 |

With `__pRawDllMain` and the two CRT calls marked, `__DllMainCRTStartup@12`
(0x10001d06) is **1.0000** and the module moved 62.60 -> 65.21.

## Vtable: the two non-Entity bodies are overrides

The vtable check says the reference's slot 3 is **0x10001330** and slot 5 is
**0x10001940**, i.e. `WS_BUTTON` overrides `Entity::Realize` and `Entity::f5`
(not two invented members). The header currently declares them as plain
`Layout()` / `Draw()`, so our slots 3 and 5 stay at the base bodies and the table
scores 77.78%. Rename them to `Realize(dword delta)` and `f5(dword, dword, dword)`
and both the rows and the table line up. `Update` (0x10001070) and `SetText`
(0x100015f0) stay plain members.

## Next

1. `Update` (0x10001070), `Layout` (0x10001330), `SetText` (0x100015f0),
   `f4` (0x100013f0), `ProcessMessage` (0x10001720) and `Draw` (0x10001940) —
   the six bodies still empty, 2.3 KB in total.
2. The unemitted markers resolve by themselves once something calls those
   bodies, as with `WS_BACKGROUND::Faces`.
3. `CreateEntity` 0.9167: the reference writes the vptr and the two `-1` fields
   with `or ecx,-1` held across all three stores; ours reloads the constant.

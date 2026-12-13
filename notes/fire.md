# FIRE - first round in progress

Status: **IN PROGRESS** (2026-12-13). 16 module functions, the frame and `Init`
are exact; the three large bodies are decoded but **not implemented yet**:
`ProcessMessage` (427 B, 0x10001350), `f4` (294 B, 0x10001220) and `Realize`
(850 B, 0x10001500). Accuracy **91.82%**, Progress **75.62%**, Implemented
14/17 (the three bodies are stubs).

## Numbers (current)

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **91.82%**, Progress **75.62%**, Implemented 14/17 |
| `.text` | ours `0x4272`, reference `0x48e2` (the three bodies are missing) |
| `.rdata` | ours `0x88a`, reference `0x8aa` (FIRE table: two stub entries) |
| `.data` / `.reloc` | `0xd00` / `0x57e` (reloc shorter while the bodies are stubs) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; two module objects (`0x0b/8447` x2) |

Rows at 100 so far: the constructor, `Entity::f4/Init/ProcessMessage/f5`,
`FIRE_BASE::Init/Set6/SetValue/f4`, `Realize@FIRE_BASE` (the folded base stub)
and `FIRE::Init`. `CreateEntity` is 93.75 (the `operator new` call name, same
reporting artefact MODEL/Linker had before the operator markers went in).

## Contract facts

- **The export takes no argument.** FIRE.dll exports
  `?CreateEntity@@YAPAVEntity@@XZ`, not the `PAD` form every other module uses,
  so the factory is `Entity * CreateEntity()` and the engine's call site differs
  here. Keep this when the caller side is reconstructed.
- **Object 0x880.** `+0x140`/`+0x14C` the two float[3] the base setters write
  (`m_pos`, `m_dir`), `+0x168` a timer (`0x2710` in `Init`), `+0x16C` a float
  accumulator, `+0x170` a 50-entry emitter array (stride `0x24`), `+0x878`
  `VAPI *`, `+0x87C` service.
- **Emitter record (0x24 bytes).** `+0x00` position (`x`,`y`,`z`), `+0x0C` kind
  (init 1), `+0x10` mode (init 2), `+0x14` life (init `2.0f`), `+0x18`/`+0x1C`
  velocity, `+0x20` age. `FIRE::Init` walks the array with a pointer advanced by
  `0x24` and stores `1`, `2`, `2.0f` at `+0x0C/+0x10/+0x14`.
- **`Init`** stores the api, takes the service with `api->0xEC(api->0xC8(2))`,
  then `m_flags = 0x11`, `m_timer = 0x2710`, `m_16C = 0`, and the 50-record
  loop. It returns 0 when the api is null, the service is null, or `m_handle`
  is `-1`.
- **`ProcessMessage` (decoded, not implemented).** Type `0x0E` only:
  `m_20 = values[0]`, `if (m_20 == -1) m_timer = m_20`, position from
  `values[1..3]`, then `v40(m_20)`; on a hit it builds sin/cos of the node's
  three angles (`+0x104`, `+0x108`, `+0x10C`), subtracts the node translation
  (`+0xB4`, `+0xB8`, `+0xBC`) from the position and rotates it back into
  `m_pos`; every path ends with `m_dir = (0, 1.0f, 0)`. The reference keeps the
  six sin/cos values on the FPU stack, so the expression order matters.
- **`f4` (decoded, not implemented).** Takes the service through slot `0x90`
  with the position (a transform), sets four device states through slot `0x6C`
  (`0x1B,1`, `0x13,0x0A`, `0x14,2`, `0x0E,0`), walks the emitter array backwards
  from the last record and draws each live one through slot `0x2C` with
  `(x, y, z, 0.07f, m_handle, 1.0f, 4, 4, (int)(life * k))`, then restores the
  two device states.
- **`Realize` (decoded, not implemented).** `step = delta * k`, the service
  transform through slot `0x90`, `m_timer -= delta`; while the timer is
  positive it spawns particles with `_rand()` (`(rand - 0x3FFF) * k` around the
  position, a normalised `m_dir` direction, `0x9C4 - (int)(...)` for the life),
  then updates all 50 records (`life -= step`, `pos += vel * step`, age ratio)
  and calls `api->0xB4(0x0C, 0, id, 0)` when no particle is alive and the timer
  is negative.

## Residues / next step

1. `CreateEntity` 93.75 and the CRT startup row: name the reference's operator
   new/delete addresses (the catalogue has `??3`/`??2` from another module's
   layout - re-point them at FIRE's own, then `__DllMainCRTStartup@12`).
2. The vtables are ~90% only because the three stubs point at the wrong
   bodies; they should reach 100 with the bodies in.
3. Implement `ProcessMessage`, `f4`, `Realize` from the decode above; the FPU
   order in `ProcessMessage` and the `_rand` scaling in `Realize` are the parts
   that will need build-measure rounds.

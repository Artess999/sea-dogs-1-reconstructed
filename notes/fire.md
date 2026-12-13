# FIRE - first round in progress

Status: **IN PROGRESS** (2026-12-13). 16 module functions. The frame, `Init`
and `ProcessMessage` (427 B) are exact to 100%; `f4` (294 B) is in at 0.6667;
`Realize` (850 B) is still a stub. Accuracy **96.41%**, Progress **90.39%**,
Implemented 15/16.

## Numbers (current)

| run | value |
|---|---|
| `reccmp --nolib` | Accuracy **96.41%**, Progress **90.39%**, Implemented 15/16 |
| vtables | `FIRE_BASE` and `Entity` 100%; `FIRE` 90.9% - slot 3 waits for `Realize` (a `return 0` stub folds with the base one, so `?Realize@FIRE` has no body of its own yet) |
| toolchain | VS6 SP3 (`C2` 12.00.8447) + RTM `VC98\LIB`, `/ML`, `/GX-`; two module objects (`0x0b/8447` x2) once `FIRE_TU2.cpp` is in |

Rows at 100: the constructor, both class tables, the Entity stubs,
`FIRE_BASE::Init/Set6/SetValue/f4`, the base `Realize` stub, the factory,
`FIRE::Init`, `FIRE::ProcessMessage` (0.7952) - and `f4` at 0.6667.

## Contract facts

- **The export takes no argument.** FIRE.dll exports
  `?CreateEntity@@YAPAVEntity@@XZ`, not the `PAD` form every other module uses,
  so the factory is `Entity * CreateEntity()` and the engine's call site differs
  here.
- **Object 0x880.** `+0x140`/`+0x14C` the two float[3] the base setters write
  (`m_pos`, `m_dir`), `+0x168` a timer (`0x2710` in `Init`), `+0x16C` a float
  accumulator, `+0x170` a 50-entry emitter array (stride `0x24`), `+0x878`
  `VAPI *`, `+0x87C` service.
- **Emitter record (0x24 bytes), derived from `Init`, `f4`, `Realize`:**
  `+0x00` position `x`, `+0x04` `y`, `+0x08` `z`; `+0x0C` an int counter (init
  1); `+0x10` an int (init 2, zeroed on spawn); `+0x14` the life ratio (init
  `2.0f`, zeroed on spawn, `1.0` means dead); `+0x18` velocity `x`; `+0x1C`
  `y`; `+0x20` `z`. A particle is *drawn* and *updated* while its ratio is
  **below** 1.0 (`fcomp 1.0; test ah,1; jz skip`), which is why `Init`'s `2.0f`
  parks every slot as dead.
- **`Init`** stores the api, takes the service with `api->0xEC(api->0xC8(2))`,
  then `m_flags = 0x11`, `m_timer = 0x2710`, `m_16C = 0`, and the 50-record
  loop (`kind = 1`, `mode = 2`, `life = 2.0f`). It returns 0 for a null api, a
  null service, or `m_handle == -1`.
- **`ProcessMessage`** (implemented, 0.7952). Type `0x0E` only; the payload is
  read with the dword cursor (`*values++`, the same shape MODEL and Linker
  needed), `m_20 = id`, `if (id == -1) m_timer = -1`, position from the next
  three dwords, then `v40(id)`. On a hit it takes sin/cos of the node's angles
  (`+0x104`, `+0x108`, `+0x10C`), subtracts the node translation
  (`+0xB4`, `+0xB8`, `+0xBC`) and rotates the difference into `m_pos` with the
  expression order IDA's pseudocode confirms:
  `(sz*sx*cy - cz*sy)*dz + (sz*sx*sy + cz*cy)*dx + sz*cx*dy` for `x`,
  `(cz*sx*cy + sz*sy)*dz + (cz*sx*sy - sz*cy)*dx + cz*cx*dy` for `y`,
  `cx*cy*dz + cx*sy*dx - sx*dy` for `z`. Every path ends with
  `m_dir = (0, 1.0f, 0)`.
- **`f4`** (implemented, 0.6667). Service transform through slot `0x90`, four
  device states through slot `0x6C` (`0x1B,1`, `0x13,0x0A`, `0x14,2`,
  `0x0E,0`), a backwards walk over the array from the last record, and for each
  live particle a draw through slot `0x2C` with
  `(x, y, z, 0.07f, m_handle, 1.0f, 4, 4, (int)(life * 12.0f))`, then the two
  restoring device states (`0x0E,1`, `0x1B,0`). Constants: `flt_10006114` 12.0,
  `flt_10006118` 1.0.
- **`Realize`** (decoded, stub). `step = delta * 0.001f`; service transform;
  `m_timer -= delta`; while positive, `count = (int)((rand - 0x3FFF) * 0.000153f
  + step * 8.0f + m_16C)` with `m_16C` keeping the fraction, then spawn that
  many into the first slot whose ratio is >= 1.0: position = `m_pos` +
  `(rand - 0x3FFF) * 1e-06f` per axis, velocity = `0.1f / |m_dir| * dir` +
  the same jitter, counter = `0x9C4 - (int)(...)`, mode = 0, ratio = 0. The
  update loop walks the array backwards: `pos += vel * step`, the counter +=
  delta, `ratio = counter / limit`, and finally
  `api->0xB4(0x0C, 0, id, 0)` when nothing is alive and the timer is negative.

## Next step

1. `f4` 0.6667: the draw call's argument schedule and the record walk.
2. `Realize` from the decode above (the `_rand` scaling and the two loops).
3. Then the audit: `datacmp`, `verexp`, blindspots/structure, notes, closure
   numbers.

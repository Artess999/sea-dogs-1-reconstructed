# Approved exceptions and retained source shapes

> **Status: ACTIVE (2027-01-02).** This list records only the exceptions and
> source shapes the user explicitly approved to keep during the develop
> cleanup. If a task does not explicitly ask to change an item here, leave it
> intact.

- **MAP `StartNewSector` RNG block** — `sd1_source/MAP/10_cmainmap3.cpp`
  (`CMainMap::StartNewSector`, `int roll = rand() % 2; ...` and the empty
  `for (int j = i; j < i + rand() % 4; ++j) {}` loop) stays verbatim at the
  user's request to keep the original behavior and `rand()` call sequence
  (R-011). Do not remove `roll`, collapse the loop, or reorder RNG calls.
- **ENGINE raw-word field-index contract** — `ENGINE_ENTITY::m_fields` /
  `m_words[ENGINE_ENTITY_WORD_COUNT]` (`sd1_source/ENGINE/g09_layer.h`) and
  `ENGINE_LAYER_NODE::m_fields` / `fields[ENGINE_LAYER_NODE_FIELD_COUNT]`
  (`sd1_source/ENGINE/g10_render3d.h`) stay as direct indexed unions. The user
  rejected `GetFieldValue`/`SetFieldValue` accessors as unnecessary; keep the
  compile-time size checks and `test/unit/test_engine_layout.cpp` guards.
- **Collision query direct fields** — `CollisionQueryState` keeps direct fields
  (`m_hitTriangleIndex`, `m_meshTable`, `m_activeGroupTable`, `m_bspTail`) in
  `sd1_source/ENGINE/ENGINE_SERVER_TYPES.h` without the temporary aliasing
  unions; do not re-add them.
- **`ENGINE_ENTITY_FIELDS` single variant union** — the user kept the
  `union { int m_resourceIndex; GeometryMesh *m_mesh; }` slot after removing
  the redundant `m_state` alias; do not split it into separate fields or
  re-add `m_state`. `test/unit/test_engine_layout.cpp` locks the layout.

## Changing this list

Only the user can approve removing or relaxing an item. When that happens,
update this file, the relevant `notes/<target>.md` entry and any related
status document, and add or update tests before changing behavior.

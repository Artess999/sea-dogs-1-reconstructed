# Transparency bug during cannon fire (`FOUNTAIN` / `ALPHAARG1`)

## Symptoms

During cannon fire (especially when enemy fire hits the player and water
splashes appear nearby):

- the shrouds (rope ladders on the masts) turn black — transparent gaps are
  drawn as black strips;
- holes in the sails are drawn black instead of transparent (sky/sea is no
  longer visible through them);
- the interior of the top-right compass turns black (only the gold rim
  remains);
- when there are no shots/splashes, transparency returns.

The bug reproduces in the original game as well, from
`C:\Program Files (x86)\1C\Sea Dogs\backup` (verified on the sea save
`Open sea. 14 June.sav` with `R` time acceleration and with zero cannon reload
time).

## Cause

A projectile hitting the water spawns a splashing `FOUNTAIN` entity
(`FOUNTAIN.dll`). `FOUNTAIN::Realize` calls `g_mesh.Submit(m_renderer)` →
`SERVICE::DrawMesh`, which draws the splash mesh using the splash textures
(`vsplesk*.tf`, `fountan.tf`). These textures use the 565 format
(`header.m_format == 0`).

When such a texture is bound, `ENGINE::BindTexture`
(`sd1_source/ENGINE/g03_texture.cpp`) sets the texture-stage state for format 0:

```cpp
m_device->SetRenderState(D3DRENDERSTATE_ALPHATESTENABLE, 0);
m_device->SetTextureStageState(stage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
m_device->SetTextureStageState(stage, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
```

That switches the alpha source from `D3DTA_TEXTURE` to `D3DTA_DIFFUSE`.
`FOUNTAIN::Realize` does not restore `ALPHAARG1` after drawing, so
`D3DTA_DIFFUSE` remains on stage 0 until the next draw that depends on the
texture alpha channel. The sail/shroud/compass vertices have diffuse alpha 0,
so transparent areas stop being transparent and are filled with black.

## Fix

At the end of `FOUNTAIN::Realize` (`sd1_source/FOUNTAIN/c_fountain.cpp`),
after restoring the other render states, restore the alpha source:

```cpp
    m_renderer->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
    // Splash textures use the 565 format, whose BindTexture path leaves stage 0
    // ALPHAARG1 as DIFFUSE. Restore texture alpha for the following draws.
    m_renderer->SetTextureStageState(0, TEXTURE_STAGE_ALPHAARG1, RENDER_TA_TEXTURE);
    return 0;
```

Full diff:

```diff
--- a/sd1_source/FOUNTAIN/c_fountain.cpp
+++ b/sd1_source/FOUNTAIN/c_fountain.cpp
@@ -125,5 +125,8 @@ long FOUNTAIN::Realize(dword delta, long viewIndex)
     m_renderer->SetRenderState(RENDER_STATE_ZWRITEENABLE, 1);
     m_renderer->SetRenderState(RENDER_STATE_TEXTUREADDRESSV, RENDER_TADDRESS_WRAP);
     m_renderer->SetRenderState(RENDER_STATE_CULLMODE, RENDER_CULL_CCW);
+    // Splash textures use the 565 format, whose BindTexture path leaves stage 0
+    // ALPHAARG1 as DIFFUSE. Restore texture alpha for the following draws.
+    m_renderer->SetTextureStageState(0, TEXTURE_STAGE_ALPHAARG1, RENDER_TA_TEXTURE);
     return 0;
 }
```

## Verification

- Build `FOUNTAIN` (`tools\recon\build.ps1 -Target FOUNTAIN`), then
  `NAVIGATOR`/`ENGINE` if needed, and copy the build into the game folder.
- Load `Open sea. 14 June.sav` and let the enemy fire (or temporarily zero the
  reload time in `CANNON::LoadWeaponTypes` to speed up the test).
- Expected behavior: the compass stays blue with its markings, the shrouds
  render normally, the holes in the sails are transparent (sky/sea/background
  shows through), and nothing goes black when the firing/splashes stop.

## State

The fixed build is left in the game folder
(`C:\Program Files (x86)\1C\Sea Dogs\MODULES\FOUNTAIN.dll` and the staged build
in `sd1_source\BUILD\game\`); the sources in git were reverted to their
original state (the fix is intentionally uncommitted).

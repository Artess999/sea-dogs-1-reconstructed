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

## Ctrl-held case (HUD hidden)

Holding Ctrl sets `NAVIGATOR::m_ui.m_hideInterface = 1` and also hides
`SQUAD_CONTROL`; the compass/HUD draw calls are skipped entirely.

With the FOUNTAIN fix alone, the holes/shrouds still turn black while Ctrl is
held. The remaining problem is that the 3D pass leaves texture-alpha render
state that only gets flushed/applied when a later draw uses an alpha texture
(the visible HUD normally performs such draws). With the interface hidden, no
such draw occurs after the 3D pass, so stage 0 alpha state is left in the wrong
state for the next frame.

Adding a zero-area texture draw in `NAVIGATOR::Realize` when
`m_ui.m_hideInterface` is set (using the already-loaded compass gear alpha
texture) restores the required state flush without drawing any visible pixels:

```cpp
    m_renderService->SetRenderState(RENDER_STATE_TEXTUREADDRESS, RENDER_TADDRESS_WRAP);
    m_renderService->SetRenderState(RENDER_STATE_ZFUNC, RENDER_COMPARE_GREATEREQUAL);
    if (m_ui.m_hideInterface)
    {
        BuildQuadColor(5.0f, 5.0f, 5.0f, 5.0f, 0.0062500001f, 1.0f, 0.7875000238f, 0.0062500001f, m_map.m_verts);
        m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[0], (dword)m_map.m_compassGearTextureA);
        m_renderService->DrawProjectedTriangles((dword)&m_map.m_verts[3], (dword)m_map.m_compassGearTextureA);
    }
```

Both fixes are needed: FOUNTAIN's alpha restore fixes normal HUD-visible
play, and NAVIGATOR's hidden-mode flush fixes the Ctrl-held case.

## Verification

- Build `FOUNTAIN` (`tools\recon\build.ps1 -Target FOUNTAIN`) and `NAVIGATOR`
  (`$env:SD1_TC='rtm'; tools\recon\build.ps1 -Target NAVIGATOR`), then copy the
  builds into the game folder.
- Load `Open sea. 14 June.sav` and let the enemy fire (or temporarily zero the
  reload time in `CANNON::LoadWeaponTypes` to speed up the test).
- Expected behavior: the compass stays blue with its markings, the shrouds
  render normally, the holes in the sails are transparent (sky/sea/background
  shows through), nothing goes black when the firing/splashes stop, and the
  same transparency remains correct while Ctrl is held (HUD hidden).

## State

The fixed build is left in the game folder
(`C:\Program Files (x86)\1C\Sea Dogs\MODULES\FOUNTAIN.dll`,
`MODULES\NAVIGATOR.dll`, and the staged build in `sd1_source\BUILD\game\`);
the sources in git were reverted to their original state (the fix is
intentionally uncommitted).

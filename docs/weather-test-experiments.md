# Weather test key and preset overlay experiments

> **Status: DIAGNOSTIC (2026-12-24).** Temporary local test harness; the code
> below is currently present in the working tree, **not committed and not part
> of the reference**. It intentionally changes behaviour of `coordinator.dll`,
> `SUN.dll` and `ENGINE.exe`, so reccmp closure for those targets is broken
> while the experiment is present.

## What this experiment does

The test harness adds two keys while sailing:

- **`M`** — next weather state.
- **`N`** — previous weather state.

The cycle is:

1. All presets loaded by `SUN` from `RESOURCE\weather.ini` (`m_presets[0..m_count-1]`).
   For these presets coordinator weather flags (`m_ints[11]`) are forced to `0`
   (no rain / `l_flare` / tornado / lightning).
2. The natural probabilistic coordinator flag states, in order:
   `0x0, 0x1, 0x2, 0x4, 0x5, 0x6, 0x9, 0xD`.
   Only combinations reachable by the engine rules are enumerated:
   - lightning (`0x8`) only together with rain (`0x1`);
   - `l_flare` (`0x2`) only without rain/lightning;
   - tornado (`0x4`) can be alone or combined with the above.
3. After the last flag state the cycle wraps back to preset `0`.

`M`/`N` do not interrupt cheat-code typing: when `m_cheatTimeout > 0` or Ctrl is
held, the keys are passed to the normal coordinator key handling.

### Base preset for probabilistic states

- States with `l_flare` (`0x2`, `0x6`) need the sun on screen. `SUN` searches
  for a calm daytime preset: `sea_amplitude <= 0.0006`, both sky and sea texture
  names contain `day`, and among those the smallest `fog_density`. With the
  installed `RESOURCE\weather.ini` this is period 14 (0-based index 14, shown
  as `15/19`), `angle=17.0`, `sky_day.tf` / `sea_day.tf` / `sun_day.tf`,
  `fog_density=0.2`.
- Other probabilistic states use the first storm preset with
  `0.0006 < sea_amplitude < 0.001`. With the installed file this is period 11
  (`12/19`), `angle=14.5`, `sky_r.tf` / `sea_r1.tf`, `sea_amplitude=0.0007`.
- If the selected base differs from current `m_presetIndex`, `SUN` sets
  `m_presetIndex`, `m_time = -preset.angle`, `m_fade = 10.0f` and
  `m_flags = 0xFFFFFFFF`, so the next `Realize` applies the preset.

### Tornado placement

When a state with tornado (`0x4`) is selected, before `coordinator->SetInt(11,
flags)` the harness finds the player ship by iterating `"ship"` entities and
checking `ship->m_player->m_profile.m_isPlayer == 1` (fallback: first ship) and
writes a point 25 units ahead of the ship into coordinator `vec3[3]`:

```cpp
float yaw = targetShip->m_value[4];
pos.x = targetShip->m_value[0] + (float)sin(yaw) * 25.0f;
pos.y = 0.0f;
pos.z = targetShip->m_value[2] + (float)cos(yaw) * 25.0f;
```

`Tornado::Init` reads coordinator `vec3[3]`, so the newly created funnel appears
near the player's ship.

### On-screen description

`SUN` builds the text lines and sends them to `ENGINE` as layer server message
`0x7E60`. `LAYER::ExecuteServerMessage` stores the text and arms a 30-second
timer. `SERVER::Realize_Layers` draws the lines at the very end of the frame,
after all layers/entities/HUD, using the `arial 10 style 2` font page with a
black shadow and pale-yellow fill, centered at the top (`y = 20`). The text is
rebuilt on every `M`/`N`, and the timer restarts at 30 seconds.

Overlay lines:

- standard preset:
  `Weather preset N/M angle wind`, fog density/max/ambient, sea
  speed/amplitude/frequency/transparency, sun/moon size;
- probabilistic state:
  `Probabilistic weather N/8 flags`, active effects list, base preset
  number/angle/flags value.

## Files changed by the experiment

Current uncommitted working-tree changes:

| File | Change |
|---|---|
| `sd1_source/coordinator/coordinator.cpp` | handle `M`/`N`, send `0x7E57`/`0x7E58` to `"sun"` |
| `sd1_source/SUN/SUN.cpp` | test state machine, text building, tornado placement, `0x7E57`/`0x7E58`/`0x7E60` handling |
| `sd1_source/ENGINE/g02_server.cpp` | overlay text/timer globals, end-of-frame overlay rendering |
| `sd1_source/ENGINE/g09_layer.cpp` | receive `0x7E60` layer server message and arm overlay timer |

No other source files were changed for the experiment.

## Exact code and insertion points

### 1. `sd1_source/coordinator/coordinator.cpp`

Insert the `M`/`N` block inside `COORDINATOR::ProcessMessage(dword msg, dword
wparam, dword lparam)`, directly after `if (msg == WM_KEYDOWN) {` and before the
existing `if (wparam == 'Z')` cheat handling:

```cpp
dword COORDINATOR::ProcessMessage(dword msg, dword wparam, dword lparam)
{
    if (msg == WM_KEYDOWN)
    {
        if ((wparam == 'M' || wparam == 'N') && m_cheatTimeout <= 0 && GetAsyncKeyState(VK_CONTROL) >= 0)
        {
            long sunHandle = m_api->FindEntityByName("sun", 0);
            if (sunHandle >= 0)
            {
                dword testMessage = (wparam == 'M') ? 0x7E57 : 0x7E58;
                (VAPI_SEND_MESSAGE_OF(m_api))(m_api, testMessage, sunHandle, 0, 0);
            }
            return 0;
        }

        // existing cheat parser follows: if (wparam == 'Z') { ... }
```

### 2. `sd1_source/SUN/SUN.cpp`

#### 2a. Includes

After `#include "engine_views.h"` near the top, add:

```cpp
#include "game_views.h"
#include "player_types.h"
```

These provide `SHIP_API` and `PLAYER::m_profile.m_isPlayer` for tornado
placement.

#### 2b. Test globals and helpers

Insert after the existing BSS declarations:

```cpp
static dword g_funderTime;
static char g_defaultTexture[] = "";

// Temporary test weather cycle (M forward, N backward): all weather.ini
// presets, then the natural probabilistic coordinator weather flag states.
static int g_testWeatherStep = -1;
static const dword g_testWeatherFlagStates[] = {0x0, 0x1, 0x2, 0x4, 0x5, 0x6, 0x9, 0xD};
static char g_testWeatherLines[4][256];
static char g_testWeatherOverlayText[1024];

static void SendTestWeatherOverlay(VAPI *api, int lineCount)
{
    g_testWeatherOverlayText[0] = 0;
    for (int lineIndex = 0; lineIndex < lineCount; ++lineIndex)
    {
        if (lineIndex > 0)
            strcat(g_testWeatherOverlayText, "\n");
        strcat(g_testWeatherOverlayText, g_testWeatherLines[lineIndex]);
    }
    (VAPI_SEND_MESSAGE_OF(api))(api, 0x7E60, 0, 0, "s", (dword)(strlen(g_testWeatherOverlayText) + 1),
                                 g_testWeatherOverlayText);
}

static void PlaceTestTornadoNearPlayer(VAPI *api, COORDINATOR_API *coordinator)
{
    SHIP_API *targetShip = 0;
    for (dword shipId = (dword)api->FindEntityByName("ship", 0); (long)shipId > 0;
         shipId = (dword)api->SelectNextEntity())
    {
        SHIP_API *ship = (SHIP_API *)api->GetEntity(shipId);
        if (!ship)
            continue;
        if (!targetShip)
            targetShip = ship;
        if (ship->m_player && ship->m_player->m_profile.m_isPlayer == 1)
        {
            targetShip = ship;
            break;
        }
    }
    if (!targetShip)
        return;

    float yaw = targetShip->m_value[4];
    CVECTOR pos;
    pos.x = targetShip->m_value[0] + (float)sin(yaw) * 25.0f;
    pos.y = 0.0f;
    pos.z = targetShip->m_value[2] + (float)cos(yaw) * 25.0f;
    coordinator->SetVec3(3, &pos);
}
```

#### 2c. `SUN::ProcessMessage(LPBYTE pData)` test branch

Insert at the top of `switch (messageHead.type)` in
`SUN::ProcessMessage(LPBYTE pData)`, before `case 14:`:

```cpp
    switch (messageHead.type)
    {
        case 0x7E57:
        case 0x7E58:
        {
            if (m_count <= 0)
                return 1;

            int stepDelta = (messageHead.type == 0x7E57) ? 1 : -1;
            int flagStateCount = sizeof(g_testWeatherFlagStates) / sizeof(g_testWeatherFlagStates[0]);
            int totalSteps = m_count + flagStateCount;
            g_testWeatherStep += stepDelta;
            if (g_testWeatherStep >= totalSteps)
                g_testWeatherStep = 0;
            else if (g_testWeatherStep < 0)
                g_testWeatherStep = totalSteps - 1;

            if (g_testWeatherStep < m_count)
            {
                int presetIndex = g_testWeatherStep;
                SUN_PRESET *preset = &m_presets[presetIndex];
                m_presetIndex = presetIndex;
                m_time = -preset->m_angle;
                m_fade = 10.0f;
                m_flags = 0xFFFFFFFF;
                if (m_coordinator)
                    m_coordinator->SetInt(11, 0);
                sprintf(g_testWeatherLines[0], "Weather preset %d/%d  angle=%.2f  wind=%.2f", presetIndex + 1, m_count,
                        preset->m_angle, preset->m_windSpeed);
                sprintf(g_testWeatherLines[1], "fog density=%.4f max=%d ambient=%.2f", preset->m_fogDensity,
                        preset->m_fogMax, preset->m_ambient);
                sprintf(g_testWeatherLines[2], "sea speed=%.5f amp=%.5f freq=%d transp=%.2f", preset->m_seaSpeed,
                        preset->m_seaAmplitude, preset->m_seaFrequency, preset->m_waterTransparency);
                sprintf(g_testWeatherLines[3], "sun size=%.1f moon size=%.1f flags=0 (forced)", preset->m_sunSize,
                        preset->m_moonSize);
                SendTestWeatherOverlay(m_api, 4);
            }
            else
            {
                int flagStateIndex = g_testWeatherStep - m_count;
                dword testWeatherFlags = g_testWeatherFlagStates[flagStateIndex];
                int basePresetIndex = m_count - 1;
                if (testWeatherFlags & 2)
                {
                    float bestFog = 1.0e9f;
                    for (int presetIndex = 0; presetIndex < m_count; ++presetIndex)
                    {
                        SUN_PRESET *preset = &m_presets[presetIndex];
                        if (preset->m_seaAmplitude <= 0.0006f && strstr(preset->m_textureSky, "day")
                            && strstr(preset->m_textureSea, "day") && preset->m_fogDensity < bestFog)
                        {
                            bestFog = preset->m_fogDensity;
                            basePresetIndex = presetIndex;
                        }
                    }
                }
                else
                {
                    for (int presetIndex = 0; presetIndex < m_count; ++presetIndex)
                    {
                        if (m_presets[presetIndex].m_seaAmplitude > 0.0006f
                            && m_presets[presetIndex].m_seaAmplitude < 0.001f)
                        {
                            basePresetIndex = presetIndex;
                            break;
                        }
                    }
                }
                if (m_presetIndex != basePresetIndex)
                {
                    SUN_PRESET *basePreset = &m_presets[basePresetIndex];
                    m_presetIndex = basePresetIndex;
                    m_time = -basePreset->m_angle;
                    m_fade = 10.0f;
                    m_flags = 0xFFFFFFFF;
                }
                if (m_coordinator && (testWeatherFlags & 4))
                    PlaceTestTornadoNearPlayer(m_api, m_coordinator);
                if (m_coordinator)
                    m_coordinator->SetInt(11, testWeatherFlags);
                sprintf(g_testWeatherLines[0], "Probabilistic weather %d/%d: flags=0x%X", flagStateIndex + 1,
                        flagStateCount, testWeatherFlags);
                strcpy(g_testWeatherLines[1], "effects:");
                if (testWeatherFlags & 1)
                    strcat(g_testWeatherLines[1], " rain");
                if (testWeatherFlags & 2)
                    strcat(g_testWeatherLines[1], " l_flare");
                if (testWeatherFlags & 4)
                    strcat(g_testWeatherLines[1], " tornado");
                if (testWeatherFlags & 8)
                    strcat(g_testWeatherLines[1], " lightning");
                if (testWeatherFlags == 0)
                    strcpy(g_testWeatherLines[1], "effects: none");
                sprintf(g_testWeatherLines[2], "Base preset %d/%d angle=%.2f  flags value=%d", basePresetIndex + 1,
                        m_count, m_presets[basePresetIndex].m_angle, testWeatherFlags);
                SendTestWeatherOverlay(m_api, 3);
            }
            return 1;
        }

        case 14:
        // existing weather-time handling
```

### 3. `sd1_source/ENGINE/g02_server.cpp`

#### 3a. Overlay state globals

After `int g_soundBufferCount;` near the top, add:

```cpp
char g_testWeatherOverlayText[1024];
dword g_testWeatherOverlayTimer;
static long g_testWeatherOverlayFont = -1;
```

#### 3b. End-of-frame drawing in `SERVER::Realize_Layers()`

Insert after the `if (g_cheatFlag && ... g_strStormEngineVersionFormat ...)`
block and before `if (m_api.m_endSceneCountdown > 0)`:

```cpp
        if (g_testWeatherOverlayTimer > 0)
        {
            if (g_testWeatherOverlayFont < 0)
                g_testWeatherOverlayFont = g_apiBaseCon.LoadFontPage("arial", 10, 2);
            if (g_testWeatherOverlayFont >= 0)
            {
                g_apiBaseCon.SetFontCacheClipRect(0);
                g_apiBaseCon.SetCurrentFontPage(g_testWeatherOverlayFont);
                int screenSize[2];
                g_apiBaseCon.GetScreenSize(screenSize);
                long lineHeight = (long)g_apiBaseCon.GetFontHeight();
                long overlayY = 20;
                char *line = g_testWeatherOverlayText;
                while (*line)
                {
                    char *lineEnd = strchr(line, '\n');
                    if (lineEnd)
                        *lineEnd = 0;
                    long width = (long)g_apiBaseCon.MeasureCurrentText(line);
                    long x = (screenSize[0] - width) / 2;
                    if (x < 10)
                        x = 10;
                    g_apiBaseCon.SetFontColor(0, 0, 0);
                    g_apiBaseCon.DrawCurrentPageText(x + 1, overlayY + 1, line);
                    g_apiBaseCon.SetFontColor(255, 255, 200);
                    g_apiBaseCon.DrawCurrentPageText(x, overlayY, line);
                    overlayY += lineHeight;
                    if (!lineEnd)
                        break;
                    *lineEnd = '\n';
                    line = lineEnd + 1;
                }
            }
            if (g_testWeatherOverlayTimer > m_delta)
                g_testWeatherOverlayTimer -= m_delta;
            else
                g_testWeatherOverlayTimer = 0;
        }
```

### 4. `sd1_source/ENGINE/g09_layer.cpp`

#### 4a. Extern declarations

After `dword g_engineTickSaved;`, add:

```cpp
extern char g_testWeatherOverlayText[1024];
extern dword g_testWeatherOverlayTimer;
```

#### 4b. Receive layer server message `0x7E60`

Insert in `LAYER::ExecuteServerMessage(ENGINE_SERVER_MESSAGE *pMData)` switch
after `case 41: return m_layerMode;` and before `default:`:

```cpp
            case 0x7E60:
            {
                dword length = pMData->m_length;
                if (length >= sizeof(g_testWeatherOverlayText))
                    length = sizeof(g_testWeatherOverlayText) - 1;
                memcpy(g_testWeatherOverlayText, pMData->m_payload.m_text, length);
                g_testWeatherOverlayText[length] = 0;
                g_testWeatherOverlayTimer = 30000;
                return 0;
            }
```

This message is produced by `SendTestWeatherOverlay` via
`Send_Message(0x7E60, destination=0, source=0, "s", length, text)`; target `0`
routes it through `LAYER::ExecuteServerMessage` instead of an entity.

## Build and deploy commands used

Run from the repository root, serially:

```powershell
powershell -ExecutionPolicy Bypass -File tools\recon\build.ps1 -Target SUN
powershell -ExecutionPolicy Bypass -File tools\recon\build.ps1 -Target coordinator
$env:SD1_TC='rtm'
powershell -ExecutionPolicy Bypass -File tools\recon\build.ps1 -Target ENGINE
```

`SD1_TC=rtm` is required for `ENGINE` (module objects `0x0b/8168`). The build
stages accepted files under `sd1_source\BUILD\game\`.

Local deployment used:

```powershell
$src = 'D:\sea-dogs-1-reconstructed\sd1_source\BUILD\game'
$dst = 'C:\Program Files (x86)\1C\Sea Dogs'
Copy-Item -Force "$src\ENGINE.exe" "$dst\ENGINE.exe"
Copy-Item -Force "$src\MODULES\SUN.dll" "$dst\MODULES\SUN.dll"
Copy-Item -Force "$src\MODULES\coordinator.dll" "$dst\MODULES\coordinator.dll"
```

## Removal (only when the experiment is no longer needed)

The experiment is isolated in the snippets above. To remove it from the working
tree either delete those blocks by hand or reset the four files (this would
also discard any unrelated edits in them):

```powershell
git checkout -- sd1_source/coordinator/coordinator.cpp sd1_source/SUN/SUN.cpp `
    sd1_source/ENGINE/g02_server.cpp sd1_source/ENGINE/g09_layer.cpp
```

Do not commit while the experiment is still wanted; do not revert the source
until the test run is finished.

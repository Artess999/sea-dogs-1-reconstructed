# Game function names from reference binaries (ref/)

> **Status: REFERENCE (2026-12-27).** Third version: only game function names that existed in the original source code. Sources: function signatures/calls in game strings (assert/debug messages) and the PE export table. Imports contain only system DLLs (KERNEL32, USER32, GDI32, WINMM, ole32, DDRAW, AVIFIL32), so there are no game functions there.

Names from strings are taken as `Class::Method` (including constructors/destructors), free functions and method calls (`->Method(`). For modules with an export, `CreateEntity` from `?CreateEntity@@YAPAVEntity@@...` is added (103 DLLs; PLAYER has no export). Service/CRT/DirectX strings and fragments from numeric tables are excluded. Each string entry shows the complete original string from the PE (including return type and parameters where present) at the VA of the string in `.rdata`/`.data`; distinct signatures/overloads of the same name are listed separately.

Modules: 105; unique names: 261; listed signatures/entries: 387.

## Contents

| Module | File | Entries |
|---|---|---:|
| `ENGINE.exe` | `ref/ENGINE.exe` | 34 |
| `ABORDAGE_LOADER.dll` | `ref/MODULES/ABORDAGE_LOADER.dll` | 1 |
| `ACTION_EDITOR.dll` | `ref/MODULES/ACTION_EDITOR.dll` | 1 |
| `ADDRESS_MAKER.dll` | `ref/MODULES/ADDRESS_MAKER.dll` | 1 |
| `AlphaBlender.dll` | `ref/MODULES/AlphaBlender.dll` | 1 |
| `animal.dll` | `ref/MODULES/animal.dll` | 1 |
| `BALLISTIC.dll` | `ref/MODULES/BALLISTIC.dll` | 1 |
| `Binokular.dll` | `ref/MODULES/Binokular.dll` | 1 |
| `Blood.dll` | `ref/MODULES/Blood.dll` | 1 |
| `Boarding.dll` | `ref/MODULES/Boarding.dll` | 14 |
| `cam_twn.dll` | `ref/MODULES/cam_twn.dll` | 10 |
| `CAMERA_FOLLOW.dll` | `ref/MODULES/CAMERA_FOLLOW.dll` | 6 |
| `CANCLOUDS.dll` | `ref/MODULES/CANCLOUDS.dll` | 1 |
| `CANNON.dll` | `ref/MODULES/CANNON.dll` | 24 |
| `CHARACTER_EDITOR.dll` | `ref/MODULES/CHARACTER_EDITOR.dll` | 1 |
| `Cinema.dll` | `ref/MODULES/Cinema.dll` | 1 |
| `CinemaSun.dll` | `ref/MODULES/CinemaSun.dll` | 1 |
| `coordinator.dll` | `ref/MODULES/coordinator.dll` | 1 |
| `CORE.dll` | `ref/MODULES/CORE.dll` | 11 |
| `DAMAGE.dll` | `ref/MODULES/DAMAGE.dll` | 13 |
| `DemoLogic.dll` | `ref/MODULES/DemoLogic.dll` | 1 |
| `DIALOG_EDITOR.dll` | `ref/MODULES/DIALOG_EDITOR.dll` | 1 |
| `DIALOG_TERMINAL.dll` | `ref/MODULES/DIALOG_TERMINAL.dll` | 1 |
| `drunkard.dll` | `ref/MODULES/drunkard.dll` | 1 |
| `exp_piece.dll` | `ref/MODULES/exp_piece.dll` | 1 |
| `EXPLOSION.dll` | `ref/MODULES/EXPLOSION.dll` | 1 |
| `EXPLOSION_X.dll` | `ref/MODULES/EXPLOSION_X.dll` | 1 |
| `Fakel.dll` | `ref/MODULES/Fakel.dll` | 1 |
| `Fakel2.dll` | `ref/MODULES/Fakel2.dll` | 1 |
| `Fakels_Group.dll` | `ref/MODULES/Fakels_Group.dll` | 1 |
| `FALL.dll` | `ref/MODULES/FALL.dll` | 1 |
| `FANTOMS.dll` | `ref/MODULES/FANTOMS.dll` | 1 |
| `FIRE.dll` | `ref/MODULES/FIRE.dll` | 1 |
| `FIRE1.dll` | `ref/MODULES/FIRE1.dll` | 1 |
| `Fire2.dll` | `ref/MODULES/Fire2.dll` | 1 |
| `Fire_Candle2.dll` | `ref/MODULES/Fire_Candle2.dll` | 1 |
| `FirePlace2.dll` | `ref/MODULES/FirePlace2.dll` | 1 |
| `Fish.dll` | `ref/MODULES/Fish.dll` | 1 |
| `FLAG.dll` | `ref/MODULES/FLAG.dll` | 1 |
| `Fly.dll` | `ref/MODULES/Fly.dll` | 1 |
| `FORT.dll` | `ref/MODULES/FORT.dll` | 5 |
| `FORT_CANNON.dll` | `ref/MODULES/FORT_CANNON.dll` | 1 |
| `FOUNTAIN.dll` | `ref/MODULES/FOUNTAIN.dll` | 1 |
| `INTRODUCTION.dll` | `ref/MODULES/INTRODUCTION.dll` | 1 |
| `INTRODUCTION_NEW.dll` | `ref/MODULES/INTRODUCTION_NEW.dll` | 1 |
| `ISLAND.dll` | `ref/MODULES/ISLAND.dll` | 1 |
| `ITEM.dll` | `ref/MODULES/ITEM.dll` | 1 |
| `l_flare.dll` | `ref/MODULES/l_flare.dll` | 1 |
| `land_sector.dll` | `ref/MODULES/land_sector.dll` | 15 |
| `Lightning.dll` | `ref/MODULES/Lightning.dll` | 1 |
| `Linker.dll` | `ref/MODULES/Linker.dll` | 1 |
| `Make_Light.dll` | `ref/MODULES/Make_Light.dll` | 1 |
| `MAN.dll` | `ref/MODULES/MAN.dll` | 1 |
| `MAP.dll` | `ref/MODULES/MAP.dll` | 52 |
| `Marker.dll` | `ref/MODULES/Marker.dll` | 1 |
| `MENU.dll` | `ref/MODULES/MENU.dll` | 1 |
| `MESSAGE_TERMINAL.dll` | `ref/MODULES/MESSAGE_TERMINAL.dll` | 5 |
| `MODEL.dll` | `ref/MODULES/MODEL.dll` | 1 |
| `MODULE_LOADER.dll` | `ref/MODULES/MODULE_LOADER.dll` | 1 |
| `NAVIGATOR.dll` | `ref/MODULES/NAVIGATOR.dll` | 1 |
| `nsea.dll` | `ref/MODULES/nsea.dll` | 1 |
| `PLANE.dll` | `ref/MODULES/PLANE.dll` | 1 |
| `PLAYER.dll` | `ref/MODULES/PLAYER.dll` | 0 |
| `QUEST_EDITOR.dll` | `ref/MODULES/QUEST_EDITOR.dll` | 1 |
| `Rain.dll` | `ref/MODULES/Rain.dll` | 1 |
| `RANSACK.dll` | `ref/MODULES/RANSACK.dll` | 1 |
| `SAIL.dll` | `ref/MODULES/SAIL.dll` | 1 |
| `sea.dll` | `ref/MODULES/sea.dll` | 1 |
| `sea_sector.dll` | `ref/MODULES/sea_sector.dll` | 1 |
| `SHADER.dll` | `ref/MODULES/SHADER.dll` | 1 |
| `Shadow.dll` | `ref/MODULES/Shadow.dll` | 1 |
| `shelf.dll` | `ref/MODULES/shelf.dll` | 1 |
| `SHIP.dll` | `ref/MODULES/SHIP.dll` | 11 |
| `SKIP_TIME.dll` | `ref/MODULES/SKIP_TIME.dll` | 1 |
| `sky.dll` | `ref/MODULES/sky.dll` | 1 |
| `Smoke.dll` | `ref/MODULES/Smoke.dll` | 2 |
| `SPYGLASS.dll` | `ref/MODULES/SPYGLASS.dll` | 1 |
| `SQUAD_CONTROL.dll` | `ref/MODULES/SQUAD_CONTROL.dll` | 14 |
| `STATUS.dll` | `ref/MODULES/STATUS.dll` | 82 |
| `SUN.dll` | `ref/MODULES/SUN.dll` | 1 |
| `tacticlogic.dll` | `ref/MODULES/tacticlogic.dll` | 1 |
| `TARGET.dll` | `ref/MODULES/TARGET.dll` | 1 |
| `TOOLS_LAUNCHER.dll` | `ref/MODULES/TOOLS_LAUNCHER.dll` | 1 |
| `TOOLS_SHIPEDITOR.dll` | `ref/MODULES/TOOLS_SHIPEDITOR.dll` | 1 |
| `TOOLS_TACTIC.dll` | `ref/MODULES/TOOLS_TACTIC.dll` | 1 |
| `Tornado.dll` | `ref/MODULES/Tornado.dll` | 1 |
| `TOUCH.dll` | `ref/MODULES/TOUCH.dll` | 1 |
| `TOWN.dll` | `ref/MODULES/TOWN.dll` | 1 |
| `twn_fontoms.dll` | `ref/MODULES/twn_fontoms.dll` | 1 |
| `VideoCamera.dll` | `ref/MODULES/VideoCamera.dll` | 1 |
| `WaterTrail.dll` | `ref/MODULES/WaterTrail.dll` | 1 |
| `WS_BACKGROUND.dll` | `ref/MODULES/WS_BACKGROUND.dll` | 1 |
| `WS_BUTTON.dll` | `ref/MODULES/WS_BUTTON.dll` | 1 |
| `WS_EDITSTRING.dll` | `ref/MODULES/WS_EDITSTRING.dll` | 1 |
| `WS_HMENU.dll` | `ref/MODULES/WS_HMENU.dll` | 1 |
| `WS_LIST.dll` | `ref/MODULES/WS_LIST.dll` | 1 |
| `WS_PROGRESS.dll` | `ref/MODULES/WS_PROGRESS.dll` | 1 |
| `WS_SLIDER.dll` | `ref/MODULES/WS_SLIDER.dll` | 1 |
| `WS_SPIN.dll` | `ref/MODULES/WS_SPIN.dll` | 1 |
| `WS_VCHECK.dll` | `ref/MODULES/WS_VCHECK.dll` | 1 |
| `WS_VMENU.dll` | `ref/MODULES/WS_VMENU.dll` | 1 |
| `WS_VRADIO.dll` | `ref/MODULES/WS_VRADIO.dll` | 1 |
| `WSPOPUP.dll` | `ref/MODULES/WSPOPUP.dll` | 1 |
| `XWINDOWS.dll` | `ref/MODULES/XWINDOWS.dll` | 1 |
| `zombi.dll` | `ref/MODULES/zombi.dll` | 1 |

## ENGINE.exe

`ref/ENGINE.exe` - entries: 34

- `API_BASE_CON::Send_Message` — `API_BASE_CON::Send_Message(long _Message,long _Destination,long _Source,char *_Data_Format,...)` (`0x00431240`, `.rdata`)
- `ENGINE::SpriteLock` — `ENGINE::SpriteLock(long id)` (`0x004312e8`, `.rdata`)
- `GEOMETRY::LoadFile` — `GEOMETRY::LoadFile(char *fname, long pos)` (`0x00431361`, `.rdata`)
- `_DeleteEntity` — `_DeleteEntity(long Id,BOOL free_entity_memory)` (`0x004313c8`, `.rdata`)
- `LAYER::ExecuteServerMessage` — `LAYER::ExecuteServerMessage(BYTE* pMData)` (`0x004313f8`, `.rdata`)
- `LAYER::ProcessMessages` — `LAYER::ProcessMessages()` (`0x00431424`, `.rdata`)
- `LAYER::Execute` — `LAYER::Execute(DWORD DeltaTime)` (`0x00431440`, `.rdata`)
- `LAYER::ExecuteExclusive` — `LAYER::ExecuteExclusive(DWORD DeltaTime)` (`0x00431460`, `.rdata`)
- `LAYER::ExecuteNormal` — `LAYER::ExecuteNormal(DWORD DeltaTime)` (`0x0043148c`, `.rdata`)
- `LAYER::ProcessEvent` — `LAYER::ProcessEvent(long event_code,long event_data_size,BYTE* event_data_PTR)` (`0x004314b4`, `.rdata`)
- `LAYER::Link` — `LAYER::Link(long child_id,long parent_id)` (`0x00431504`, `.rdata`)
- `LAYER::Unlink` — `LAYER::Unlink(long child_id)` (`0x00431530`, `.rdata`)
- `LAYER::Build_ChainList` — `LAYER::Build_ChainList(long root_id)` (`0x00431550`, `.rdata`)
- `LAYER::FindRoot` — `LAYER::FindRoot(long child_id)` (`0x00431578`, `.rdata`)
- `LAYER::Add_ChainNode` — `LAYER::Add_ChainNode(long root_id)` (`0x00431598`, `.rdata`)
- `RemoveLight` — `RemoveLight(long Layer_code, long id)` (`0x00431b0c`, `.rdata`)
- `SERVER::HardwareRestart` — `SERVER::HardwareRestart()` (`0x00431b8c`, `.rdata`)
- `SERVER::Realize` — `SERVER::Realize()` (`0x00431ba8`, `.rdata`)
- `SERVER::Realize_Core` — `SERVER::Realize_Core()` (`0x00431bbc`, `.rdata`)
- `SERVER::Realize_Layers` — `SERVER::Realize_Layers()` (`0x00431bd4`, `.rdata`)
- `SERVER::ProcessSystemMessages` — `SERVER::ProcessSystemMessages()` (`0x00431bf0`, `.rdata`)
- `SERVER::ProcessMessages` — `SERVER::ProcessMessages()` (`0x00431c10`, `.rdata`)
- `SERVER::Execute` — `SERVER::Execute(): Layers execute` (`0x00431c50`, `.rdata`)
- `ENGINE::CreateTexture` — `ENGINE::CreateTexture(char * uni_name)` (`0x00431ccc`, `.rdata`)
- `ENGINE::CreateTexture` — `ENGINE::CreateTexture(char *fname)` (`0x00431cf4`, `.rdata`)
- `LAYER::CreateEntity` — `LAYER::CreateEntity(%s)` (`0x00437188`, `.data`)
- `LAYER::Transfer_Message` — `LAYER::Transfer_Message(BYTE * pTemp) -> unk` (`0x00437244`, `.data`)
- `LAYER::Transfer_Message` — `LAYER::Transfer_Message(BYTE * pTemp) -> %s` (`0x00437274`, `.data`)
- `CreateEntity_By_LogicName` — `obsolete function call : CreateEntity_By_LogicName()` (`0x004372f8`, `.data`)
- `SERVER::AddSystemMessage` — `SERVER::AddSystemMessage(DWORD iMSG,DWORD wParam,DWORD lParam)` (`0x004374a8`, `.data`)
- `SERVER::Init` — `SERVER::Init()` (`0x0043755c`, `.data`)
- `SERVER::ProcessSystemMessages_Direct` — `SERVER::ProcessSystemMessages_Direct(DWORD Msg,DWORD wParam,DWORD lParam)` (`0x00437758`, `.data`)
- `SERVER::Transfer_Message` — `Exception: SERVER::Transfer_Message(...)` (`0x004377c0`, `.data`)
- `SERVER::Execute` — `SERVER::Execute()` (`0x004377ec`, `.data`)

## ABORDAGE_LOADER.dll

`ref/MODULES/ABORDAGE_LOADER.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## ACTION_EDITOR.dll

`ref/MODULES/ACTION_EDITOR.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## ADDRESS_MAKER.dll

`ref/MODULES/ADDRESS_MAKER.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## AlphaBlender.dll

`ref/MODULES/AlphaBlender.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## animal.dll

`ref/MODULES/animal.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## BALLISTIC.dll

`ref/MODULES/BALLISTIC.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Binokular.dll

`ref/MODULES/Binokular.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Blood.dll

`ref/MODULES/Blood.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Boarding.dll

`ref/MODULES/Boarding.dll` - entries: 14

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`
- `CBoarding::Init` — `CBoarding::Init(void * _api)` (`0x1000f178`, `.rdata`)
- `CBoarding::ProcessMessage` — `CBoarding::ProcessMessage(LPBYTE data)` (`0x1000f198`, `.rdata`)
- `CBoarding::ProcessMessage` — `CBoarding::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)` (`0x1000f1c0`, `.rdata`)
- `CBoarding::Realize` — `CBoarding::Realize(DWORD DeltaTime,long viewport_code)` (`0x1000f200`, `.rdata`)
- `CBoarding::Execute` — `CBoarding::Execute(DWORD DeltaTime)` (`0x1000f238`, `.rdata`)
- `CBoarding::Init` — `CBoarding::Init(PLAYER * RealPlayer, PLAYER * RivalPlayer)` (`0x1000f25c`, `.rdata`)
- `CBoarding::LoadDecoration` — `CBoarding::LoadDecoration(PLAYER * RealPlayer, PLAYER * RivalPlayer, BRD_PREDEF_MANS_POSITION * pdef)` (`0x1000f298`, `.rdata`)
- `CBoarding::LoadMan` — `CBoarding::LoadMan(PLAYER * player, char * name)` (`0x1000f300`, `.rdata`)
- `CBoarding::LoadActions` — `CBoarding::LoadActions(char * name, CActorController * ac)` (`0x1000f334`, `.rdata`)
- `CBoarding::Release` — `CBoarding::Release()` (`0x1000f370`, `.rdata`)
- `CBoarding::CreateLight` — `CBoarding::CreateLight(CVECTOR & pos, CVECTOR & spect, long flags, float intensity, float attenuation)` (`0x1000f388`, `.rdata`)
- `CBoarding::EndBoarding` — `CBoarding::EndBoarding()` (`0x1000f3f0`, `.rdata`)
- `CBoarding::PlayMovie` — `CBoarding::PlayMovie(char * actionName)` (`0x1000f40c`, `.rdata`)

## cam_twn.dll

`ref/MODULES/cam_twn.dll` - entries: 10

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `CAM_TWN::Init` — `BOOL CAM_TWN::Init(void * _API)` (`0x10009110`, `.rdata`)
- `CAM_TWN::CheckZombi` — `int CAM_TWN::CheckZombi()` (`0x10009130`, `.rdata`)
- `CAM_TWN::Execute` — `long CAM_TWN::Execute(DWORD time)` (`0x1000914c`, `.rdata`)
- `CAM_TWN::xyztoaxay` — `void CAM_TWN::xyztoaxay(float x,float y,float z,float x1,float y1,float z1,float* ax,float* ay)` (`0x10009170`, `.rdata`)
- `CAM_TWN::SetVertByaXaY` — `void CAM_TWN::SetVertByaXaY(CVECTOR *a,float ax,float ay,float _rad,float _ht,float dx,float dz)` (`0x100091d0`, `.rdata`)
- `CAM_TWN::ProcessMessage` — `long CAM_TWN::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)` (`0x10009234`, `.rdata`)
- `CAM_TWN::check_pozition` — `float CAM_TWN::check_pozition(float angle)` (`0x10009278`, `.rdata`)
- `CAM_TWN::chaek_free_pos` — `float CAM_TWN::chaek_free_pos(int id1,int id2)` (`0x100092a4`, `.rdata`)
- `CAM_TWN::ProcessMessage` — `long CAM_TWN::ProcessMessage(BYTE* pData)` (`0x100092d4`, `.rdata`)

## CAMERA_FOLLOW.dll

`ref/MODULES/CAMERA_FOLLOW.dll` - entries: 6

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `Camera::Execute` — `Camera::Execute(DWORD time)` (`0x1000c120`, `.rdata`)
- `Camera::ProcessMessage` — `Camera::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)` (`0x1000c13c`, `.rdata`)
- `Camera::ProcessMessage` — `Camera::ProcessMessage(BYTE* pData)` (`0x1000c178`, `.rdata`)
- `Camera::Move` — `Camera::Move(CVECTOR prev_pos, CVECTOR pos)` (`0x1000c19c`, `.rdata`)
- `Camera::trace` — `Camera::trace(long geoid, Vertex3DF** _vrt, Triangle3DF** _trg, CVECTOR *pos)` (`0x1000c1c8`, `.rdata`)

## CANCLOUDS.dll

`ref/MODULES/CANCLOUDS.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## CANNON.dll

`ref/MODULES/CANNON.dll` - entries: 24

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `CANNON::CheckAngleX` — `CANNON::CheckAngleX(long bort,float angle_x)` (`0x1001115c`, `.rdata`)
- `CANNON::GetFirstCannonIdxFromBort` — `CANNON::GetFirstCannonIdxFromBort(long bort)` (`0x1001118c`, `.rdata`)
- `CANNON::Execute` — `CANNON::Execute(DWORD dtime)` (`0x100111bc`, `.rdata`)
- `CANNON::FireSingleCannon` — `CANNON::FireSingleCannon(long idx)` (`0x100111dc`, `.rdata`)
- `CANNON::ProcessMessage` — `CANNON::ProcessMessage(LPBYTE pMData)` (`0x10011200`, `.rdata`)
- `CANNON::AcceptStateChanges` — `CANNON::AcceptStateChanges()` (`0x10011228`, `.rdata`)
- `CANNON::LoadWeaponTypes` — `CANNON::LoadWeaponTypes()` (`0x10011248`, `.rdata`)
- `CANNON::AddCannon` — `CANNON::AddCannon(CVECTOR v1,CVECTOR v2,long direction, long wtype, float dispers, float rtime)` (`0x10011264`, `.rdata`)
- `CANNON::Add_Object` — `CANNON::Add_Object(long id)` (`0x100112c4`, `.rdata`)
- `CANNON::Del_Object` — `CANNON::Del_Object(long id)` (`0x100112e0`, `.rdata`)
- `CANNON::UnloadCannons` — `CANNON::UnloadCannons()` (`0x100112fc`, `.rdata`)
- `CANNON::LoadCannon` — `CANNON::LoadCannon(long idx)` (`0x10011314`, `.rdata`)
- `CANNON::isFriend` — `CANNON::isFriend(long id)` (`0x10011334`, `.rdata`)
- `CANNON::isEnemy` — `CANNON::isEnemy(long id)` (`0x10011350`, `.rdata`)
- `CANNON::GetBortFromAngle` — `CANNON::GetBortFromAngle(float angle)` (`0x1001136c`, `.rdata`)
- `CANNON::GetBortFromAngleForShip` — `CANNON::GetBortFromAngleForShip(float angle)` (`0x10011394`, `.rdata`)
- `CANNON::GetMaximumDistance` — `CANNON::GetMaximumDistance()` (`0x100113c4`, `.rdata`)
- `CANNON::GetMaximumDistance` — `CANNON::GetMaximumDistance(long bort)` (`0x100113e4`, `.rdata`)
- `CANNON::isCanFire` — `CANNON::isCanFire(long bort, CVECTOR *v_src, CVECTOR *v_dst)` (`0x1001140c`, `.rdata`)
- `CANNON::CalculateAllSkills` — `CANNON::CalculateAllSkills()` (`0x1001144c`, `.rdata`)
- `CANNON::Fire` — `CANNON::Fire()` (`0x1001146c`, `.rdata`)
- `CANNON::ProcessMessage` — `CANNON::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1001147c`, `.rdata`)
- `CANNON::AddLight` — `CANNON::AddLight(float x, float y, float z, float vx, float vy, float vz, float angle)` (`0x100114bc`, `.rdata`)

## CHARACTER_EDITOR.dll

`ref/MODULES/CHARACTER_EDITOR.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Cinema.dll

`ref/MODULES/Cinema.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## CinemaSun.dll

`ref/MODULES/CinemaSun.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## coordinator.dll

`ref/MODULES/coordinator.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## CORE.dll

`ref/MODULES/CORE.dll` - entries: 11

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `LCORE::Init` — `LCORE::Init(void* _API)` (`0x1001710c`, `.rdata`)
- `LCORE::Execute` — `LCORE::Execute(DWORD DeltaTime)` (`0x10017124`, `.rdata`)
- `LCORE::ProcessMessage` — `LCORE::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x10017144`, `.rdata`)
- `LCORE::ProcessMessage` — `LCORE::ProcessMessage(LPBYTE pMData)` (`0x10017180`, `.rdata`)
- `LCORE::LoadInterface` — `LCORE::LoadInterface(char * logic_name,char * sub_name)` (`0x100171a8`, `.rdata`)
- `LCORE::LoadMain` — `LCORE::LoadMain(char * logic_name,char * sub_name)` (`0x100171e8`, `.rdata`)
- `LCORE::LoadSublevel` — `LCORE::LoadSublevel(char * logic_name,PLAYER * sub_PTR)` (`0x1001721c`, `.rdata`)
- `LCORE::LoadCharacters` — `LCORE::LoadCharacters()` (`0x10017254`, `.rdata`)
- `LCORE::AdvanceStoryLine` — `LCORE::AdvanceStoryLine(long sl_index)` (`0x1001726c`, `.rdata`)
- `LCORE::SetStoryLineQuest` — `LCORE::SetStoryLineQuest(char * story_name, char * quest_name)` (`0x10017294`, `.rdata`)

## DAMAGE.dll

`ref/MODULES/DAMAGE.dll` - entries: 13

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `DAMAGE::Init` — `BOOL DAMAGE::Init(void * _API)` (`0x10008100`, `.rdata`)
- `DAMAGE::ProcessMessage` — `long DAMAGE::ProcessMessage(BYTE* pData)` (`0x10008120`, `.rdata`)
- `DAMAGE::Execute` — `long DAMAGE::Execute(DWORD DeltaTime)` (`0x1000814c`, `.rdata`)
- `DAMAGE::Realize` — `long DAMAGE::Realize(DWORD DeltaTime, long vp_ind)` (`0x10008174`, `.rdata`)
- `DAMAGE::CodeDamageState` — `DWORD DAMAGE::CodeDamageState(int trg, float tx, float ty)` (`0x100081a8`, `.rdata`)
- `DAMAGE::DecodeDamageState` — `bool DAMAGE::DecodeDamageState(DWORD data, int &trg, float &tx, float &ty)` (`0x100081e4`, `.rdata`)
- `DAMAGE::SetStain` — `void DAMAGE::SetStain(long geoID, long sobj, long trg, float x, float y, float z)` (`0x10008230`, `.rdata`)
- `DAMAGE::FreeStain` — `void DAMAGE::FreeStain(UINT i)` (`0x10008284`, `.rdata`)
- `DAMAGE::FindFreeStain` — `int DAMAGE::FindFreeStain()` (`0x100082a4`, `.rdata`)
- `DAMAGE::RestoreStain` — `void DAMAGE::RestoreStain(long geoID, DWORD state)` (`0x100082c0`, `.rdata`)
- `DAMAGE::MoveByNormal` — `void DAMAGE::MoveByNormal(UINT iTrg)` (`0x100082f4`, `.rdata`)
- `DAMAGE::CopyVertex` — `void DAMAGE::CopyVertex(TSET_VERTEX & vd, Vertex3DF & vs)` (`0x1000831c`, `.rdata`)

## DemoLogic.dll

`ref/MODULES/DemoLogic.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## DIALOG_EDITOR.dll

`ref/MODULES/DIALOG_EDITOR.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## DIALOG_TERMINAL.dll

`ref/MODULES/DIALOG_TERMINAL.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## drunkard.dll

`ref/MODULES/drunkard.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## exp_piece.dll

`ref/MODULES/exp_piece.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## EXPLOSION.dll

`ref/MODULES/EXPLOSION.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## EXPLOSION_X.dll

`ref/MODULES/EXPLOSION_X.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Fakel.dll

`ref/MODULES/Fakel.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Fakel2.dll

`ref/MODULES/Fakel2.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Fakels_Group.dll

`ref/MODULES/Fakels_Group.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## FALL.dll

`ref/MODULES/FALL.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## FANTOMS.dll

`ref/MODULES/FANTOMS.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## FIRE.dll

`ref/MODULES/FIRE.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## FIRE1.dll

`ref/MODULES/FIRE1.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Fire2.dll

`ref/MODULES/Fire2.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Fire_Candle2.dll

`ref/MODULES/Fire_Candle2.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## FirePlace2.dll

`ref/MODULES/FirePlace2.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Fish.dll

`ref/MODULES/Fish.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## FLAG.dll

`ref/MODULES/FLAG.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Fly.dll

`ref/MODULES/Fly.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## FORT.dll

`ref/MODULES/FORT.dll` - entries: 5

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `FORT::Init` — `FORT::Init(void * _API)` (`0x100080f8`, `.rdata`)
- `FORT::ProcessMessage` — `FORT::ProcessMessage(LPBYTE pData)` (`0x10008110`, `.rdata`)
- `FORT::Execute` — `FORT::Execute(DWORD Time)` (`0x10008134`, `.rdata`)
- `FORT::Execute` — `FORT::Execute(SystemData[LOGIC_POINTER] == 0)` (`0x10009078`, `.data`)

## FORT_CANNON.dll

`ref/MODULES/FORT_CANNON.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## FOUNTAIN.dll

`ref/MODULES/FOUNTAIN.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## INTRODUCTION.dll

`ref/MODULES/INTRODUCTION.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## INTRODUCTION_NEW.dll

`ref/MODULES/INTRODUCTION_NEW.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## ISLAND.dll

`ref/MODULES/ISLAND.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## ITEM.dll

`ref/MODULES/ITEM.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## l_flare.dll

`ref/MODULES/l_flare.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## land_sector.dll

`ref/MODULES/land_sector.dll` - entries: 15

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `LAND_SECTOR::Init` — `BOOL LAND_SECTOR::Init(void* _API)` (`0x1000e10c`, `.rdata`)
- `LAND_SECTOR::Execute` — `long LAND_SECTOR::Execute(DWORD DeltaTime)` (`0x1000e130`, `.rdata`)
- `LAND_SECTOR::ProcessMessage` — `long LAND_SECTOR::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1000e15c`, `.rdata`)
- `LAND_SECTOR::Check_dlg` — `int LAND_SECTOR::Check_dlg(float x,float z,float ay)` (`0x1000e1ec`, `.rdata`)
- `LAND_SECTOR::Check_exit` — `int LAND_SECTOR::Check_exit(float x,float z,float ay,int mode)` (`0x1000e224`, `.rdata`)
- `LAND_SECTOR::setfantom` — `void LAND_SECTOR::setfantom()` (`0x1000e264`, `.rdata`)
- `LAND_SECTOR::setzombie` — `int LAND_SECTOR::setzombie(long entity_id1,PLAYER* pl_ptr)` (`0x1000e284`, `.rdata`)
- `LAND_SECTOR::LoadLocation` — `int LAND_SECTOR::LoadLocation(void)` (`0x1000e2c0`, `.rdata`)
- `LAND_SECTOR::loadpoint` — `void LAND_SECTOR::loadpoint(FILE * f_id,int i)` (`0x1000e2e4`, `.rdata`)
- `LAND_SECTOR::LoadLocatinFile` — `int LAND_SECTOR::LoadLocatinFile(char *name)` (`0x1000e314`, `.rdata`)
- `LAND_SECTOR::LoadLocSound` — `void LAND_SECTOR::LoadLocSound(char *filename)` (`0x1000e344`, `.rdata`)
- `LAND_SECTOR::CheckModelType` — `int LAND_SECTOR::CheckModelType(char *name)` (`0x1000e374`, `.rdata`)
- `LAND_SECTOR::LoadGoodsWeight` — `void LAND_SECTOR::LoadGoodsWeight()` (`0x1000e3a0`, `.rdata`)
- `LAND_SECTOR::CalculateVirtualWeight` — `long LAND_SECTOR::CalculateVirtualWeight(PLAYER *p)` (`0x1000e3c4`, `.rdata`)

## Lightning.dll

`ref/MODULES/Lightning.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Linker.dll

`ref/MODULES/Linker.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Make_Light.dll

`ref/MODULES/Make_Light.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## MAN.dll

`ref/MODULES/MAN.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## MAP.dll

`ref/MODULES/MAP.dll` - entries: 52

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `CMainMap::CMainMap` — `CMainMap::CMainMap()` (`0x1001b14c`, `.rdata`)
- `CMainMap::SaveAllFiles` — `void CMainMap::SaveAllFiles()` (`0x1001b164`, `.rdata`)
- `CMainMap::~CMainMap` — `CMainMap::~CMainMap()` (`0x1001b184`, `.rdata`)
- `CMainMap::LoadFlags` — `void CMainMap::LoadFlags()` (`0x1001b19c`, `.rdata`)
- `CMainMap::Init` — `void CMainMap::Init()` (`0x1001b1b8`, `.rdata`)
- `CMainMap::UpdateIslandsLayer` — `void CMainMap::UpdateIslandsLayer()` (`0x1001b1d0`, `.rdata`)
- `CMainMap::LoadPatterns` — `void CMainMap::LoadPatterns()` (`0x1001b1f4`, `.rdata`)
- `CMainMap::LoadMessages` — `void CMainMap::LoadMessages()` (`0x1001b214`, `.rdata`)
- `CMainMap::LoadSprites` — `void CMainMap::LoadSprites()` (`0x1001b234`, `.rdata`)
- `CMainMap::LoadIslands` — `void CMainMap::LoadIslands()` (`0x1001b254`, `.rdata`)
- `CMainMap::LoadAnchors` — `void CMainMap::LoadAnchors()` (`0x1001b274`, `.rdata`)
- `CMainMap::ShowIslandCell` — `BOOL CMainMap::ShowIslandCell(long x, long y, long flag, long sprite)` (`0x1001b294`, `.rdata`)
- `CMainMap::ShowCell` — `BOOL CMainMap::ShowCell(long x, long y, long flag, long sprite)` (`0x1001b2dc`, `.rdata`)
- `CMainMap::Start` — `void CMainMap::Start()` (`0x1001b31c`, `.rdata`)
- `CMainMap::Stop` — `BOOL CMainMap::Stop()` (`0x1001b334`, `.rdata`)
- `CMainMap::Realize` — `BOOL CMainMap::Realize()` (`0x1001b34c`, `.rdata`)
- `CMainMap::CheckCell` — `void CMainMap::CheckCell(long CELL)` (`0x1001b368`, `.rdata`)
- `CMainMap::WaitForTime` — `void CMainMap::WaitForTime(DWORD DeltaTime)` (`0x1001b38c`, `.rdata`)
- `CMainMap::StartNewSector` — `void CMainMap::StartNewSector(long island)` (`0x1001b3b8`, `.rdata`)
- `CMainMap::StartNewSector` — `CMainMap::StartNewSector(long island); api_core == NULL` (`0x1001b3e4`, `.rdata`)
- `CMainMap::GetNationFromLayer` — `long CMainMap::GetNationFromLayer(long layer, long x, long z, long near_island, long *pattern)` (`0x1001b41c`, `.rdata`)
- `CMainMap::GetShipType` — `long CMainMap::GetShipType(BOOL merchant, long min_class, long max_class)` (`0x1001b47c`, `.rdata`)
- `CMainMap::GetShipType` — `long CMainMap::GetShipType(BOOL merchant, long class_code)` (`0x1001b4c8`, `.rdata`)
- `CMainMap::ProcessPattern` — `long CMainMap::ProcessPattern(long idx, long _nation, long _pattern)` (`0x1001b504`, `.rdata`)
- `CMainMap::CalculateOurEnemyHP` — `void CMainMap::CalculateOurEnemyHP(long *our_hp, long *enemy_hp)` (`0x1001b54c`, `.rdata`)
- `CMainMap::isEnemy` — `BOOL CMainMap::isEnemy(long nation1, long nation2)` (`0x1001b590`, `.rdata`)
- `CMainMap::GetWar` — `BOOL CMainMap::GetWar(long exist_layer, long x, long y, long first_nation, long near_island, long *nation)` (`0x1001b5c4`, `.rdata`)
- `CMainMap::MapSailAndEvent` — `void CMainMap::MapSailAndEvent(DWORD DeltaTime, float x, float z)` (`0x1001b630`, `.rdata`)
- `CMainMap::OpenIsland` — `void CMainMap::OpenIsland(char *_NewIslandName,BOOL set_ship)` (`0x1001b674`, `.rdata`)
- `CMainMap::OpenIsland` — `void CMainMap::OpenIsland(long i, long cell)` (`0x1001b6b4`, `.rdata`)
- `CMainMap::Execute` — `BOOL CMainMap::Execute(DWORD DeltaTime)` (`0x1001b6e4`, `.rdata`)
- `CMainMap::ProcessMessage` — `BOOL CMainMap::ProcessMessage(LPBYTE pMData)` (`0x1001b70c`, `.rdata`)
- `CMainMap::GoGoGo` — `void CMainMap::GoGoGo()` (`0x1001b73c`, `.rdata`)
- `CMainMap::ProcessMessage` — `BOOL CMainMap::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1001b754`, `.rdata`)
- `CMainMap::DrawIslands` — `void CMainMap::DrawIslands()` (`0x1001b798`, `.rdata`)
- `CMainMap::DrawAnchors` — `void CMainMap::DrawAnchors()` (`0x1001b7b8`, `.rdata`)
- `CMainMap::DrawIslandsFlags` — `void CMainMap::DrawIslandsFlags()` (`0x1001b7d8`, `.rdata`)
- `CMainMap::SetMessages` — `void CMainMap::SetMessages(BOOL flag,long message,char *txt)` (`0x1001b7fc`, `.rdata`)
- `CMainMap::SetReputationMessage` — `long CMainMap::SetReputationMessage()` (`0x1001b83c`, `.rdata`)
- `CMainMap::TryBuntInSea` — `void CMainMap::TryBuntInSea()` (`0x1001b864`, `.rdata`)
- `CMainMap::TryBunt` — `void CMainMap::TryBunt()` (`0x1001b884`, `.rdata`)
- `CMainMap::ProcessButtonYes` — `void CMainMap::ProcessButtonYes()` (`0x1001b8a0`, `.rdata`)
- `CMainMap::PressExit` — `void CMainMap::PressExit()` (`0x1001b8c4`, `.rdata`)
- `CMainMap::ButtonCallback` — `void CMainMap::ButtonCallback(CButton *b, char *Temp)` (`0x1001b8e0`, `.rdata`)
- `CMainMap::EditCallback` — `void CMainMap::EditCallback(CEdit *e, char *Temp)` (`0x1001b918`, `.rdata`)
- `CMainMap::EditMessagesCallback` — `void CMainMap::EditMessagesCallback(CEdit *e, char *Temp)` (`0x1001b94c`, `.rdata`)
- `CMainMap::EditAnchorCallback` — `void CMainMap::EditAnchorCallback(CEdit *e, char *Temp)` (`0x1001b988`, `.rdata`)
- `CMainMap::Sail2Island` — `BOOL CMainMap::Sail2Island(long island)` (`0x1001b9c0`, `.rdata`)
- `CMainMap::EditIslandCallback` — `void CMainMap::EditIslandCallback(CEdit *e, char *Temp)` (`0x1001b9e8`, `.rdata`)
- `GMAP::Init` — `GMAP::Init(void * __API)` (`0x1001bad7`, `.rdata`)
- `SpriteLock` — `Init (DWORD*)_API_2D->SpriteLock(map_open) return < 10000` (`0x1001e628`, `.data`)

## Marker.dll

`ref/MODULES/Marker.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## MENU.dll

`ref/MODULES/MENU.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## MESSAGE_TERMINAL.dll

`ref/MODULES/MESSAGE_TERMINAL.dll` - entries: 5

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `MESSAGE_TERMINAL::Init` — `MESSAGE_TERMINAL::Init(void * _API)` (`0x100090f8`, `.rdata`)
- `MESSAGE_TERMINAL::ProcessMessage` — `MESSAGE_TERMINAL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1000911c`, `.rdata`)
- `MESSAGE_TERMINAL::ProcessMessage` — `MESSAGE_TERMINAL::ProcessMessage(LPBYTE pMData)` (`0x10009164`, `.rdata`)
- `MESSAGE_TERMINAL::Realize` — `MESSAGE_TERMINAL::Realize(DWORD DeltaTime,long viewport_code)` (`0x10009194`, `.rdata`)

## MODEL.dll

`ref/MODULES/MODEL.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## MODULE_LOADER.dll

`ref/MODULES/MODULE_LOADER.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## NAVIGATOR.dll

`ref/MODULES/NAVIGATOR.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## nsea.dll

`ref/MODULES/nsea.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## PLANE.dll

`ref/MODULES/PLANE.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## PLAYER.dll

`ref/MODULES/PLAYER.dll` - entries: 0

_No function names found._

## QUEST_EDITOR.dll

`ref/MODULES/QUEST_EDITOR.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Rain.dll

`ref/MODULES/Rain.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## RANSACK.dll

`ref/MODULES/RANSACK.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## SAIL.dll

`ref/MODULES/SAIL.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## sea.dll

`ref/MODULES/sea.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## sea_sector.dll

`ref/MODULES/sea_sector.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## SHADER.dll

`ref/MODULES/SHADER.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Shadow.dll

`ref/MODULES/Shadow.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## shelf.dll

`ref/MODULES/shelf.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## SHIP.dll

`ref/MODULES/SHIP.dll` - entries: 11

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `SHIP::Update` — `SHIP::Update(SHIP_STATE *state, CVECTOR *wind, float dtime)` (`0x1001b130`, `.rdata`)
- `SHIP::WaveMotion` — `SHIP::WaveMotion(float ftime)` (`0x1001b16c`, `.rdata`)
- `SHIP::Execute` — `SHIP::Execute(...)state.enemy_id:zero logic pointer` (`0x1001b228`, `.rdata`)
- `SHIP::AdvancedExecute` — `SHIP::AdvancedExecute(DWORD dtime)` (`0x1001b25c`, `.rdata`)
- `SHIP::Move` — `SHIP::Move(float ftime)` (`0x1001b280`, `.rdata`)
- `SHIP::request_route` — `SHIP::request_route` (`0x1001b298`, `.rdata`)
- `SHIP::ProcessMessage` — `SHIP::ProcessMessage(BYTE* pData)` (`0x1001b2c4`, `.rdata`)
- `SHIP::PointMove` — `SHIP::PointMove()` (`0x1001b2e8`, `.rdata`)
- `SHIP::CriticalHit` — `SHIP::CriticalHit(PLAYER *iam, PLAYER *enemy, CVECTOR pnt)` (`0x1001b2fc`, `.rdata`)
- `SHIP::Execute` — `SHIP::Execute(...): zero logic pointer` (`0x1001d410`, `.data`)

## SKIP_TIME.dll

`ref/MODULES/SKIP_TIME.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## sky.dll

`ref/MODULES/sky.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Smoke.dll

`ref/MODULES/Smoke.dll` - entries: 2

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `CSmokeContainer::ProcessMessage` — `8CSmokeContainer::ProcessMessage(LPBYTE data)` (`0x10008177`, `.rdata`)

## SPYGLASS.dll

`ref/MODULES/SPYGLASS.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## SQUAD_CONTROL.dll

`ref/MODULES/SQUAD_CONTROL.dll` - entries: 14

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `ICON_HP::Realize` — `?ICON_HP::Realize()` (`0x1000e0e7`, `.rdata`)
- `ICON_HP::SetState` — `ICON_HP::SetState(BOOL _state)` (`0x1000e0fc`, `.rdata`)
- `ICON_HP::Flash` — `ICON_HP::Flash(BOOL set_new)` (`0x1000e11c`, `.rdata`)
- `SQUAD_CONTROL::Init` — `SQUAD_CONTROL::Init(void * _API)` (`0x1000e190`, `.rdata`)
- `SQUAD_CONTROL::ProcessMessage` — `SQUAD_CONTROL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1000e1b4`, `.rdata`)
- `SQUAD_CONTROL::ProcessMessage` — `SQUAD_CONTROL::ProcessMessage(LPBYTE pMData)` (`0x1000e1f8`, `.rdata`)
- `SQUAD_CONTROL::Execute` — `SQUAD_CONTROL::Execute(DWORD DeltaTime)` (`0x1000e228`, `.rdata`)
- `SQUAD_CONTROL::Realize` — `SQUAD_CONTROL::Realize(DWORD DeltaTime,long viewport_code)` (`0x1000e250`, `.rdata`)
- `SQUAD_CONTROL::ADD_sco` — `SQUAD_CONTROL::ADD_sco(long engine_id)` (`0x1000e28c`, `.rdata`)
- `SQUAD_CONTROL::ADDALL_sco` — `SQUAD_CONTROL::ADDALL_sco()` (`0x1000e2b4`, `.rdata`)
- `SQUAD_CONTROL::DELALL_sco` — `SQUAD_CONTROL::DELALL_sco()` (`0x1000e2d0`, `.rdata`)
- `SQUAD_CONTROL::DEL_sco` — `SQUAD_CONTROL::DEL_sco(long engine_id)` (`0x1000e2ec`, `.rdata`)
- `SQUAD_CONTROL::SelectOtherPrev` — `SQUAD_CONTROL::SelectOtherPrev()` (`0x1000e314`, `.rdata`)

## STATUS.dll

`ref/MODULES/STATUS.dll` - entries: 82

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `CLogBook::Init` — `CLogBook::Init()` (`0x1001d14c`, `.rdata`)
- `CLogBook::Start` — `CLogBook::Start()` (`0x1001d160`, `.rdata`)
- `CLogBook::SetCurrentQuest` — `void CLogBook::SetCurrentQuest(long q)` (`0x1001d174`, `.rdata`)
- `CLogBook::LoadFile` — `CLogBook::LoadFile(char *filename)` (`0x1001d19c`, `.rdata`)
- `CLogBook::ListPages` — `CLogBook::ListPages(char *t)` (`0x1001d1c0`, `.rdata`)
- `CLogBook::Realize` — `CLogBook::Realize()` (`0x1001d1e0`, `.rdata`)
- `CLogBook::Execute` — `CLogBook::Execute()` (`0x1001d1f4`, `.rdata`)
- `CLogBook::ProcessMessage` — `CLogBook::ProcessMessage(LPBYTE pMData)` (`0x1001d208`, `.rdata`)
- `CLogBook::ProcessMessage` — `CLogBook::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1001d230`, `.rdata`)
- `CLogBook::NewPage` — `CLogBook::NewPage(long delta)` (`0x1001d270`, `.rdata`)
- `CLogBook::ButtonCallback` — `CLogBook::ButtonCallback(Cbutton *b, char *Temp)` (`0x1001d290`, `.rdata`)
- `CLogBook::EditHelpCallback` — `CLogBook::EditHelpCallback(CEdit *e, char *Temp)` (`0x1001d2c4`, `.rdata`)
- `STATUS::Init` — `BOOL STATUS::Init(void * __api)` (`0x1001d32c`, `.rdata`)
- `STATUS::Execute` — `STATUS::Execute(DWORD DeltaTime)` (`0x1001d34c`, `.rdata`)
- `STATUS::Realize` — `STATUS::Realize(DWORD DeltaTime,long viewport_index)` (`0x1001d3bc`, `.rdata`)
- `STATUS::ProcessMessage` — `STATUS::ProcessMessage(LPBYTE pMData)` (`0x1001d3f4`, `.rdata`)
- `STATUS::ProcessMessage` — `STATUS::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1001d41c`, `.rdata`)
- `CSChest::CSChest` — `CSChest::CSChest()` (`0x1001d4a4`, `.rdata`)
- `CSChest::~CSChest` — `CSChest::~CSChest()` (`0x1001d4b8`, `.rdata`)
- `CSChest::Init` — `void CSChest::Init()` (`0x1001d4cc`, `.rdata`)
- `CSChest::Start` — `void CSChest::Start()` (`0x1001d4e4`, `.rdata`)
- `CSChest::Stop` — `BOOL CSChest::Stop()` (`0x1001d4fc`, `.rdata`)
- `CSChest::Realize` — `BOOL CSChest::Realize()` (`0x1001d514`, `.rdata`)
- `CSChest::Execute` — `BOOL CSChest::Execute(DWORD DeltaTime)` (`0x1001d52c`, `.rdata`)
- `CSChest::DrawInventory` — `void CSChest::DrawInventory()` (`0x1001d554`, `.rdata`)
- `CSChest::ProcessMessage` — `BOOL CSChest::ProcessMessage(LPBYTE pMData)` (`0x1001d574`, `.rdata`)
- `CSChest::ProcessMessage` — `BOOL CSChest::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1001d5a0`, `.rdata`)
- `CSChest::ButtonCallback` — `void CSChest::ButtonCallback(CButton *b, char *Temp)` (`0x1001d5e4`, `.rdata`)
- `CSChest::EditHelpCallback` — `void CSChest::EditHelpCallback(CEdit *e, char *Temp)` (`0x1001d61c`, `.rdata`)
- `CSChest::EditLetterCallback` — `void CSChest::EditLetterCallback(CEdit *e, char *Temp)` (`0x1001d654`, `.rdata`)
- `CSChest::NewInventorySelect` — `void CSChest::NewInventorySelect(long clikstr)` (`0x1001d68c`, `.rdata`)
- `LoadTextFromFile` — `LoadTextFromFile(str,str1,sizeof(str1));` (`0x1001d6c4`, `.rdata`)
- `SetText` — `EditInvText->SetText(str1);` (`0x1001d6f0`, `.rdata`)
- `CSChest::EditInventoryCallback` — `void CSChest::EditInventoryCallback(CEdit *e, char *Temp)` (`0x1001d728`, `.rdata`)
- `CSChest::Scroll_Tovar` — `void CSChest::Scroll_Tovar(CScroll *s, char *Temp)` (`0x1001d764`, `.rdata`)
- `CSGoods::CSGoods` — `CSGoods::CSGoods()` (`0x1001d7c4`, `.rdata`)
- `CSGoods::~CSGoods` — `CSGoods::~CSGoods()` (`0x1001d7d8`, `.rdata`)
- `CSGoods::Init` — `void CSGoods::Init()` (`0x1001d7ec`, `.rdata`)
- `CSGoods::Start` — `void CSGoods::Start()` (`0x1001d804`, `.rdata`)
- `CSGoods::Realize` — `BOOL CSGoods::Realize()` (`0x1001d81c`, `.rdata`)
- `CSGoods::CalculateVirtualWeight` — `long CSGoods::CalculateVirtualWeight()` (`0x1001d834`, `.rdata`)
- `CSGoods::DrawTovars` — `void CSGoods::DrawTovars()` (`0x1001d85c`, `.rdata`)
- `CSGoods::Execute` — `BOOL CSGoods::Execute(DWORD DeltaTime)` (`0x1001d878`, `.rdata`)
- `CSGoods::ProcessMessage` — `BOOL CSGoods::ProcessMessage(LPBYTE pMData)` (`0x1001d8a0`, `.rdata`)
- `CSGoods::ProcessMessage` — `BOOL CSGoods::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1001d8cc`, `.rdata`)
- `CSGoods::ButtonCallback` — `void CSGoods::ButtonCallback(CButton *b, char *Temp)` (`0x1001d910`, `.rdata`)
- `CSGoods::EditHelpCallback` — `void CSGoods::EditHelpCallback(CEdit *e, char *Temp)` (`0x1001d948`, `.rdata`)
- `CSGoods::Scroll_Tovar` — `void CSGoods::Scroll_Tovar(CScroll *s, char *Temp)` (`0x1001d980`, `.rdata`)
- `CSGoods::NewTovarSelect` — `void CSGoods::NewTovarSelect(long numtovar)` (`0x1001d9b4`, `.rdata`)
- `CSGoods::isDrawTovars` — `void CSGoods::isDrawTovars()` (`0x1001d9e0`, `.rdata`)
- `CSGoods::EditShipTovarCallback` — `void CSGoods::EditShipTovarCallback(CEdit *e, char *Temp)` (`0x1001da00`, `.rdata`)
- `CSShip::CSShip` — `CSShip::CSShip()` (`0x1001da64`, `.rdata`)
- `CSShip::~CSShip` — `CSShip::~CSShip()` (`0x1001da78`, `.rdata`)
- `CSShip::Init` — `void CSShip::Init()` (`0x1001da8c`, `.rdata`)
- `CSShip::Stop` — `BOOL CSShip::Stop()` (`0x1001daa0`, `.rdata`)
- `CSShip::Start` — `void CSShip::Start()` (`0x1001dab4`, `.rdata`)
- `CSShip::DrawInfo` — `void CSShip::DrawInfo()` (`0x1001dacc`, `.rdata`)
- `CSShip::Realize` — `BOOL CSShip::Realize()` (`0x1001dae4`, `.rdata`)
- `CSShip::Execute` — `BOOL CSShip::Execute(DWORD DeltaTime)` (`0x1001dafc`, `.rdata`)
- `CSShip::ProcessMessage` — `BOOL CSShip::ProcessMessage(LPBYTE pMData)` (`0x1001db24`, `.rdata`)
- `CSShip::ProcessMessage` — `BOOL CSShip::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1001db50`, `.rdata`)
- `CSShip::ButtonCallback` — `void CSShip::ButtonCallback(CButton *b, char *Temp)` (`0x1001db94`, `.rdata`)
- `CSShip::EditHelpCallback` — `void CSShip::EditHelpCallback(CEdit *e, char *Temp)` (`0x1001dbc8`, `.rdata`)
- `CSShip::EditShipNameCallback` — `void CSShip::EditShipNameCallback(CEdit *e, char *Temp)` (`0x1001dbfc`, `.rdata`)
- `CSStuff::Init` — `@@CSStuff::Init()` (`0x1001dc66`, `.rdata`)
- `CSStuff::Start` — `CSStuff::Start()` (`0x1001dc78`, `.rdata`)
- `CSStuff::GetSkillDefine` — `CSStuff::GetSkillDefine(char *name)` (`0x1001dc8c`, `.rdata`)
- `CSStuff::GetSkills` — `CSStuff::GetSkills(long code, long *our_points, long *officer_points)` (`0x1001dcb0`, `.rdata`)
- `CSStuff::DrawSkills` — `CSStuff::DrawSkills()` (`0x1001dcf8`, `.rdata`)
- `CSStuff::AddOneSkillPoint` — `CSStuff::AddOneSkillPoint()` (`0x1001dd10`, `.rdata`)
- `CSStuff::DelOneSkillPoint` — `CSStuff::DelOneSkillPoint()` (`0x1001dd2c`, `.rdata`)
- `CSStuff::ProcessOfficersOrder` — `CSStuff::ProcessOfficersOrder()` (`0x1001dd48`, `.rdata`)
- `CSStuff::Realize` — `CSStuff::Realize()` (`0x1001dd68`, `.rdata`)
- `CSStuff::Execute` — `CSStuff::Execute(DWORD DeltaTime)` (`0x1001dd7c`, `.rdata`)
- `CSStuff::ProcessMessage` — `CSStuff::ProcessMessage(LPBYTE pMData)` (`0x1001dda0`, `.rdata`)
- `CSStuff::FireCurrentOfficer` — `CSStuff::FireCurrentOfficer()` (`0x1001ddc8`, `.rdata`)
- `CSStuff::ProcessMessage` — `CSStuff::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1001dde8`, `.rdata`)
- `CSStuff::DrawCrew` — `CSStuff::DrawCrew()` (`0x1001de28`, `.rdata`)
- `CSStuff::CalculateVirtualMoney` — `CSStuff::CalculateVirtualMoney()` (`0x1001de3c`, `.rdata`)
- `CSStuff::ButtonCallback` — `CSStuff::ButtonCallback(CButton *b, char *Temp)` (`0x1001de60`, `.rdata`)
- `CSStuff::EditHelpCallback` — `CSStuff::EditHelpCallback(CEdit *e, char *Temp)` (`0x1001de90`, `.rdata`)

## SUN.dll

`ref/MODULES/SUN.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## tacticlogic.dll

`ref/MODULES/tacticlogic.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## TARGET.dll

`ref/MODULES/TARGET.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## TOOLS_LAUNCHER.dll

`ref/MODULES/TOOLS_LAUNCHER.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## TOOLS_SHIPEDITOR.dll

`ref/MODULES/TOOLS_SHIPEDITOR.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## TOOLS_TACTIC.dll

`ref/MODULES/TOOLS_TACTIC.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Tornado.dll

`ref/MODULES/Tornado.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## TOUCH.dll

`ref/MODULES/TOUCH.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## TOWN.dll

`ref/MODULES/TOWN.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## twn_fontoms.dll

`ref/MODULES/twn_fontoms.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## VideoCamera.dll

`ref/MODULES/VideoCamera.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WaterTrail.dll

`ref/MODULES/WaterTrail.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_BACKGROUND.dll

`ref/MODULES/WS_BACKGROUND.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_BUTTON.dll

`ref/MODULES/WS_BUTTON.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_EDITSTRING.dll

`ref/MODULES/WS_EDITSTRING.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_HMENU.dll

`ref/MODULES/WS_HMENU.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_LIST.dll

`ref/MODULES/WS_LIST.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_PROGRESS.dll

`ref/MODULES/WS_PROGRESS.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_SLIDER.dll

`ref/MODULES/WS_SLIDER.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_SPIN.dll

`ref/MODULES/WS_SPIN.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_VCHECK.dll

`ref/MODULES/WS_VCHECK.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_VMENU.dll

`ref/MODULES/WS_VMENU.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_VRADIO.dll

`ref/MODULES/WS_VRADIO.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WSPOPUP.dll

`ref/MODULES/WSPOPUP.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## XWINDOWS.dll

`ref/MODULES/XWINDOWS.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## zombi.dll

`ref/MODULES/zombi.dll` - entries: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`


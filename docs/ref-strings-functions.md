# Game function names from reference binaries (ref/)

> **Status: REFERENCE (2026-12-27).** Third version: only game function names that existed in the original source code. Sources: function signatures/calls in game strings (assert/debug messages) and the PE export table. Imports contain only system DLLs (KERNEL32, USER32, GDI32, WINMM, ole32, DDRAW, AVIFIL32), so there are no game functions there.

Names from strings are taken as `Class::Method` (including constructors/destructors), free functions and method calls (`->Method(`). For modules with an export, `CreateEntity` from `?CreateEntity@@YAPAVEntity@@...` is added (103 DLLs; PLAYER has no export). Service/CRT/DirectX strings and fragments from numeric tables are excluded.

Modules: 105; function names: 363.

## Contents

| Module | File | Function names |
|---|---|---:|
| `ENGINE.exe` | `ref/ENGINE.exe` | 31 |
| `ABORDAGE_LOADER.dll` | `ref/MODULES/ABORDAGE_LOADER.dll` | 1 |
| `ACTION_EDITOR.dll` | `ref/MODULES/ACTION_EDITOR.dll` | 1 |
| `ADDRESS_MAKER.dll` | `ref/MODULES/ADDRESS_MAKER.dll` | 1 |
| `AlphaBlender.dll` | `ref/MODULES/AlphaBlender.dll` | 1 |
| `animal.dll` | `ref/MODULES/animal.dll` | 1 |
| `BALLISTIC.dll` | `ref/MODULES/BALLISTIC.dll` | 1 |
| `Binokular.dll` | `ref/MODULES/Binokular.dll` | 1 |
| `Blood.dll` | `ref/MODULES/Blood.dll` | 1 |
| `Boarding.dll` | `ref/MODULES/Boarding.dll` | 12 |
| `cam_twn.dll` | `ref/MODULES/cam_twn.dll` | 9 |
| `CAMERA_FOLLOW.dll` | `ref/MODULES/CAMERA_FOLLOW.dll` | 5 |
| `CANCLOUDS.dll` | `ref/MODULES/CANCLOUDS.dll` | 1 |
| `CANNON.dll` | `ref/MODULES/CANNON.dll` | 22 |
| `CHARACTER_EDITOR.dll` | `ref/MODULES/CHARACTER_EDITOR.dll` | 1 |
| `Cinema.dll` | `ref/MODULES/Cinema.dll` | 1 |
| `CinemaSun.dll` | `ref/MODULES/CinemaSun.dll` | 1 |
| `coordinator.dll` | `ref/MODULES/coordinator.dll` | 1 |
| `CORE.dll` | `ref/MODULES/CORE.dll` | 10 |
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
| `FORT.dll` | `ref/MODULES/FORT.dll` | 4 |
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
| `MAP.dll` | `ref/MODULES/MAP.dll` | 48 |
| `Marker.dll` | `ref/MODULES/Marker.dll` | 1 |
| `MENU.dll` | `ref/MODULES/MENU.dll` | 1 |
| `MESSAGE_TERMINAL.dll` | `ref/MODULES/MESSAGE_TERMINAL.dll` | 4 |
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
| `SHIP.dll` | `ref/MODULES/SHIP.dll` | 10 |
| `SKIP_TIME.dll` | `ref/MODULES/SKIP_TIME.dll` | 1 |
| `sky.dll` | `ref/MODULES/sky.dll` | 1 |
| `Smoke.dll` | `ref/MODULES/Smoke.dll` | 2 |
| `SPYGLASS.dll` | `ref/MODULES/SPYGLASS.dll` | 1 |
| `SQUAD_CONTROL.dll` | `ref/MODULES/SQUAD_CONTROL.dll` | 13 |
| `STATUS.dll` | `ref/MODULES/STATUS.dll` | 76 |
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

`ref/ENGINE.exe` — function names: 31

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
- `LAYER::CreateEntity` — `LAYER::CreateEntity(%s)` (`0x00437188`, `.data`)
- `LAYER::Transfer_Message` — `LAYER::Transfer_Message(BYTE * pTemp) -> unk` (`0x00437244`, `.data`)
- `CreateEntity_By_LogicName` — `obsolete function call : CreateEntity_By_LogicName()` (`0x004372f8`, `.data`)
- `SERVER::AddSystemMessage` — `SERVER::AddSystemMessage(DWORD iMSG,DWORD wParam,DWORD lParam)` (`0x004374a8`, `.data`)
- `SERVER::Init` — `SERVER::Init()` (`0x0043755c`, `.data`)
- `SERVER::ProcessSystemMessages_Direct` — `SERVER::ProcessSystemMessages_Direct(DWORD Msg,DWORD wParam,DWORD lParam)` (`0x00437758`, `.data`)
- `SERVER::Transfer_Message` — `SERVER::Transfer_Message(...)` (`0x004377cb`, `.data`)

## ABORDAGE_LOADER.dll

`ref/MODULES/ABORDAGE_LOADER.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## ACTION_EDITOR.dll

`ref/MODULES/ACTION_EDITOR.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## ADDRESS_MAKER.dll

`ref/MODULES/ADDRESS_MAKER.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## AlphaBlender.dll

`ref/MODULES/AlphaBlender.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## animal.dll

`ref/MODULES/animal.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## BALLISTIC.dll

`ref/MODULES/BALLISTIC.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Binokular.dll

`ref/MODULES/Binokular.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Blood.dll

`ref/MODULES/Blood.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Boarding.dll

`ref/MODULES/Boarding.dll` — function names: 12

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`
- `CBoarding::Init` — `CBoarding::Init(void * _api)` (`0x1000f178`, `.rdata`)
- `CBoarding::ProcessMessage` — `CBoarding::ProcessMessage(LPBYTE data)` (`0x1000f198`, `.rdata`)
- `CBoarding::Realize` — `CBoarding::Realize(DWORD DeltaTime,long viewport_code)` (`0x1000f200`, `.rdata`)
- `CBoarding::Execute` — `CBoarding::Execute(DWORD DeltaTime)` (`0x1000f238`, `.rdata`)
- `CBoarding::LoadDecoration` — `CBoarding::LoadDecoration(PLAYER * RealPlayer, PLAYER * RivalPlayer, BRD_PREDEF_MANS_POSITION * pdef)` (`0x1000f298`, `.rdata`)
- `CBoarding::LoadMan` — `CBoarding::LoadMan(PLAYER * player, char * name)` (`0x1000f300`, `.rdata`)
- `CBoarding::LoadActions` — `CBoarding::LoadActions(char * name, CActorController * ac)` (`0x1000f334`, `.rdata`)
- `CBoarding::Release` — `CBoarding::Release()` (`0x1000f370`, `.rdata`)
- `CBoarding::CreateLight` — `CBoarding::CreateLight(CVECTOR & pos, CVECTOR & spect, long flags, float intensity, float attenuation)` (`0x1000f388`, `.rdata`)
- `CBoarding::EndBoarding` — `CBoarding::EndBoarding()` (`0x1000f3f0`, `.rdata`)
- `CBoarding::PlayMovie` — `CBoarding::PlayMovie(char * actionName)` (`0x1000f40c`, `.rdata`)

## cam_twn.dll

`ref/MODULES/cam_twn.dll` — function names: 9

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `CAM_TWN::Init` — `CAM_TWN::Init(void * _API)` (`0x10009115`, `.rdata`)
- `CAM_TWN::CheckZombi` — `CAM_TWN::CheckZombi()` (`0x10009134`, `.rdata`)
- `CAM_TWN::Execute` — `CAM_TWN::Execute(DWORD time)` (`0x10009151`, `.rdata`)
- `CAM_TWN::xyztoaxay` — `CAM_TWN::xyztoaxay(float x,float y,float z,float x1,float y1,float z1,float* ax,float* ay)` (`0x10009175`, `.rdata`)
- `CAM_TWN::SetVertByaXaY` — `CAM_TWN::SetVertByaXaY(CVECTOR *a,float ax,float ay,float _rad,float _ht,float dx,float dz)` (`0x100091d5`, `.rdata`)
- `CAM_TWN::ProcessMessage` — `CAM_TWN::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)` (`0x10009239`, `.rdata`)
- `CAM_TWN::check_pozition` — `CAM_TWN::check_pozition(float angle)` (`0x1000927e`, `.rdata`)
- `CAM_TWN::chaek_free_pos` — `CAM_TWN::chaek_free_pos(int id1,int id2)` (`0x100092aa`, `.rdata`)

## CAMERA_FOLLOW.dll

`ref/MODULES/CAMERA_FOLLOW.dll` — function names: 5

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `Camera::Execute` — `Camera::Execute(DWORD time)` (`0x1000c120`, `.rdata`)
- `Camera::ProcessMessage` — `Camera::ProcessMessage(DWORD Msg,DWORD wParam,DWORD lParam)` (`0x1000c13c`, `.rdata`)
- `Camera::Move` — `Camera::Move(CVECTOR prev_pos, CVECTOR pos)` (`0x1000c19c`, `.rdata`)
- `Camera::trace` — `Camera::trace(long geoid, Vertex3DF** _vrt, Triangle3DF** _trg, CVECTOR *pos)` (`0x1000c1c8`, `.rdata`)

## CANCLOUDS.dll

`ref/MODULES/CANCLOUDS.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## CANNON.dll

`ref/MODULES/CANNON.dll` — function names: 22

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
- `CANNON::isCanFire` — `CANNON::isCanFire(long bort, CVECTOR *v_src, CVECTOR *v_dst)` (`0x1001140c`, `.rdata`)
- `CANNON::CalculateAllSkills` — `CANNON::CalculateAllSkills()` (`0x1001144c`, `.rdata`)
- `CANNON::Fire` — `CANNON::Fire()` (`0x1001146c`, `.rdata`)
- `CANNON::AddLight` — `CANNON::AddLight(float x, float y, float z, float vx, float vy, float vz, float angle)` (`0x100114bc`, `.rdata`)

## CHARACTER_EDITOR.dll

`ref/MODULES/CHARACTER_EDITOR.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Cinema.dll

`ref/MODULES/Cinema.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## CinemaSun.dll

`ref/MODULES/CinemaSun.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## coordinator.dll

`ref/MODULES/coordinator.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## CORE.dll

`ref/MODULES/CORE.dll` — function names: 10

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `LCORE::Init` — `LCORE::Init(void* _API)` (`0x1001710c`, `.rdata`)
- `LCORE::Execute` — `LCORE::Execute(DWORD DeltaTime)` (`0x10017124`, `.rdata`)
- `LCORE::ProcessMessage` — `LCORE::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x10017144`, `.rdata`)
- `LCORE::LoadInterface` — `LCORE::LoadInterface(char * logic_name,char * sub_name)` (`0x100171a8`, `.rdata`)
- `LCORE::LoadMain` — `LCORE::LoadMain(char * logic_name,char * sub_name)` (`0x100171e8`, `.rdata`)
- `LCORE::LoadSublevel` — `LCORE::LoadSublevel(char * logic_name,PLAYER * sub_PTR)` (`0x1001721c`, `.rdata`)
- `LCORE::LoadCharacters` — `LCORE::LoadCharacters()` (`0x10017254`, `.rdata`)
- `LCORE::AdvanceStoryLine` — `LCORE::AdvanceStoryLine(long sl_index)` (`0x1001726c`, `.rdata`)
- `LCORE::SetStoryLineQuest` — `LCORE::SetStoryLineQuest(char * story_name, char * quest_name)` (`0x10017294`, `.rdata`)

## DAMAGE.dll

`ref/MODULES/DAMAGE.dll` — function names: 13

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `DAMAGE::Init` — `DAMAGE::Init(void * _API)` (`0x10008105`, `.rdata`)
- `DAMAGE::ProcessMessage` — `DAMAGE::ProcessMessage(BYTE* pData)` (`0x10008125`, `.rdata`)
- `DAMAGE::Execute` — `DAMAGE::Execute(DWORD DeltaTime)` (`0x10008151`, `.rdata`)
- `DAMAGE::Realize` — `DAMAGE::Realize(DWORD DeltaTime, long vp_ind)` (`0x10008179`, `.rdata`)
- `DAMAGE::CodeDamageState` — `DAMAGE::CodeDamageState(int trg, float tx, float ty)` (`0x100081ae`, `.rdata`)
- `DAMAGE::DecodeDamageState` — `DAMAGE::DecodeDamageState(DWORD data, int &trg, float &tx, float &ty)` (`0x100081e9`, `.rdata`)
- `DAMAGE::SetStain` — `DAMAGE::SetStain(long geoID, long sobj, long trg, float x, float y, float z)` (`0x10008235`, `.rdata`)
- `DAMAGE::FreeStain` — `DAMAGE::FreeStain(UINT i)` (`0x10008289`, `.rdata`)
- `DAMAGE::FindFreeStain` — `DAMAGE::FindFreeStain()` (`0x100082a8`, `.rdata`)
- `DAMAGE::RestoreStain` — `DAMAGE::RestoreStain(long geoID, DWORD state)` (`0x100082c5`, `.rdata`)
- `DAMAGE::MoveByNormal` — `DAMAGE::MoveByNormal(UINT iTrg)` (`0x100082f9`, `.rdata`)
- `DAMAGE::CopyVertex` — `DAMAGE::CopyVertex(TSET_VERTEX & vd, Vertex3DF & vs)` (`0x10008321`, `.rdata`)

## DemoLogic.dll

`ref/MODULES/DemoLogic.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## DIALOG_EDITOR.dll

`ref/MODULES/DIALOG_EDITOR.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## DIALOG_TERMINAL.dll

`ref/MODULES/DIALOG_TERMINAL.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## drunkard.dll

`ref/MODULES/drunkard.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## exp_piece.dll

`ref/MODULES/exp_piece.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## EXPLOSION.dll

`ref/MODULES/EXPLOSION.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## EXPLOSION_X.dll

`ref/MODULES/EXPLOSION_X.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Fakel.dll

`ref/MODULES/Fakel.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Fakel2.dll

`ref/MODULES/Fakel2.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Fakels_Group.dll

`ref/MODULES/Fakels_Group.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## FALL.dll

`ref/MODULES/FALL.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## FANTOMS.dll

`ref/MODULES/FANTOMS.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## FIRE.dll

`ref/MODULES/FIRE.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## FIRE1.dll

`ref/MODULES/FIRE1.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Fire2.dll

`ref/MODULES/Fire2.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Fire_Candle2.dll

`ref/MODULES/Fire_Candle2.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## FirePlace2.dll

`ref/MODULES/FirePlace2.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Fish.dll

`ref/MODULES/Fish.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## FLAG.dll

`ref/MODULES/FLAG.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Fly.dll

`ref/MODULES/Fly.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## FORT.dll

`ref/MODULES/FORT.dll` — function names: 4

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `FORT::Init` — `FORT::Init(void * _API)` (`0x100080f8`, `.rdata`)
- `FORT::ProcessMessage` — `FORT::ProcessMessage(LPBYTE pData)` (`0x10008110`, `.rdata`)
- `FORT::Execute` — `FORT::Execute(DWORD Time)` (`0x10008134`, `.rdata`)

## FORT_CANNON.dll

`ref/MODULES/FORT_CANNON.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## FOUNTAIN.dll

`ref/MODULES/FOUNTAIN.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## INTRODUCTION.dll

`ref/MODULES/INTRODUCTION.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## INTRODUCTION_NEW.dll

`ref/MODULES/INTRODUCTION_NEW.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## ISLAND.dll

`ref/MODULES/ISLAND.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## ITEM.dll

`ref/MODULES/ITEM.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## l_flare.dll

`ref/MODULES/l_flare.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## land_sector.dll

`ref/MODULES/land_sector.dll` — function names: 15

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `LAND_SECTOR::Init` — `LAND_SECTOR::Init(void* _API)` (`0x1000e111`, `.rdata`)
- `LAND_SECTOR::Execute` — `LAND_SECTOR::Execute(DWORD DeltaTime)` (`0x1000e135`, `.rdata`)
- `LAND_SECTOR::ProcessMessage` — `LAND_SECTOR::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1000e161`, `.rdata`)
- `LAND_SECTOR::Check_dlg` — `LAND_SECTOR::Check_dlg(float x,float z,float ay)` (`0x1000e1f0`, `.rdata`)
- `LAND_SECTOR::Check_exit` — `LAND_SECTOR::Check_exit(float x,float z,float ay,int mode)` (`0x1000e228`, `.rdata`)
- `LAND_SECTOR::setfantom` — `LAND_SECTOR::setfantom()` (`0x1000e269`, `.rdata`)
- `LAND_SECTOR::setzombie` — `LAND_SECTOR::setzombie(long entity_id1,PLAYER* pl_ptr)` (`0x1000e288`, `.rdata`)
- `LAND_SECTOR::LoadLocation` — `LAND_SECTOR::LoadLocation(void)` (`0x1000e2c4`, `.rdata`)
- `LAND_SECTOR::loadpoint` — `LAND_SECTOR::loadpoint(FILE * f_id,int i)` (`0x1000e2e9`, `.rdata`)
- `LAND_SECTOR::LoadLocatinFile` — `LAND_SECTOR::LoadLocatinFile(char *name)` (`0x1000e318`, `.rdata`)
- `LAND_SECTOR::LoadLocSound` — `LAND_SECTOR::LoadLocSound(char *filename)` (`0x1000e349`, `.rdata`)
- `LAND_SECTOR::CheckModelType` — `LAND_SECTOR::CheckModelType(char *name)` (`0x1000e378`, `.rdata`)
- `LAND_SECTOR::LoadGoodsWeight` — `LAND_SECTOR::LoadGoodsWeight()` (`0x1000e3a5`, `.rdata`)
- `LAND_SECTOR::CalculateVirtualWeight` — `LAND_SECTOR::CalculateVirtualWeight(PLAYER *p)` (`0x1000e3c9`, `.rdata`)

## Lightning.dll

`ref/MODULES/Lightning.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Linker.dll

`ref/MODULES/Linker.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Make_Light.dll

`ref/MODULES/Make_Light.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## MAN.dll

`ref/MODULES/MAN.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## MAP.dll

`ref/MODULES/MAP.dll` — function names: 48

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `CMainMap::CMainMap` — `CMainMap::CMainMap()` (`0x1001b14c`, `.rdata`)
- `CMainMap::SaveAllFiles` — `CMainMap::SaveAllFiles()` (`0x1001b169`, `.rdata`)
- `CMainMap::~CMainMap` — `CMainMap::~CMainMap()` (`0x1001b184`, `.rdata`)
- `CMainMap::LoadFlags` — `CMainMap::LoadFlags()` (`0x1001b1a1`, `.rdata`)
- `CMainMap::Init` — `CMainMap::Init()` (`0x1001b1bd`, `.rdata`)
- `CMainMap::UpdateIslandsLayer` — `CMainMap::UpdateIslandsLayer()` (`0x1001b1d5`, `.rdata`)
- `CMainMap::LoadPatterns` — `CMainMap::LoadPatterns()` (`0x1001b1f9`, `.rdata`)
- `CMainMap::LoadMessages` — `CMainMap::LoadMessages()` (`0x1001b219`, `.rdata`)
- `CMainMap::LoadSprites` — `CMainMap::LoadSprites()` (`0x1001b239`, `.rdata`)
- `CMainMap::LoadIslands` — `CMainMap::LoadIslands()` (`0x1001b259`, `.rdata`)
- `CMainMap::LoadAnchors` — `CMainMap::LoadAnchors()` (`0x1001b279`, `.rdata`)
- `CMainMap::ShowIslandCell` — `CMainMap::ShowIslandCell(long x, long y, long flag, long sprite)` (`0x1001b299`, `.rdata`)
- `CMainMap::ShowCell` — `CMainMap::ShowCell(long x, long y, long flag, long sprite)` (`0x1001b2e1`, `.rdata`)
- `CMainMap::Start` — `CMainMap::Start()` (`0x1001b321`, `.rdata`)
- `CMainMap::Stop` — `CMainMap::Stop()` (`0x1001b339`, `.rdata`)
- `CMainMap::Realize` — `CMainMap::Realize()` (`0x1001b351`, `.rdata`)
- `CMainMap::CheckCell` — `CMainMap::CheckCell(long CELL)` (`0x1001b36d`, `.rdata`)
- `CMainMap::WaitForTime` — `CMainMap::WaitForTime(DWORD DeltaTime)` (`0x1001b391`, `.rdata`)
- `CMainMap::StartNewSector` — `CMainMap::StartNewSector(long island)` (`0x1001b3bd`, `.rdata`)
- `CMainMap::GetNationFromLayer` — `CMainMap::GetNationFromLayer(long layer, long x, long z, long near_island, long *pattern)` (`0x1001b421`, `.rdata`)
- `CMainMap::GetShipType` — `CMainMap::GetShipType(BOOL merchant, long min_class, long max_class)` (`0x1001b481`, `.rdata`)
- `CMainMap::ProcessPattern` — `CMainMap::ProcessPattern(long idx, long _nation, long _pattern)` (`0x1001b509`, `.rdata`)
- `CMainMap::CalculateOurEnemyHP` — `CMainMap::CalculateOurEnemyHP(long *our_hp, long *enemy_hp)` (`0x1001b551`, `.rdata`)
- `CMainMap::isEnemy` — `CMainMap::isEnemy(long nation1, long nation2)` (`0x1001b595`, `.rdata`)
- `CMainMap::GetWar` — `CMainMap::GetWar(long exist_layer, long x, long y, long first_nation, long near_island, long *nation)` (`0x1001b5c9`, `.rdata`)
- `CMainMap::MapSailAndEvent` — `CMainMap::MapSailAndEvent(DWORD DeltaTime, float x, float z)` (`0x1001b635`, `.rdata`)
- `CMainMap::OpenIsland` — `CMainMap::OpenIsland(char *_NewIslandName,BOOL set_ship)` (`0x1001b679`, `.rdata`)
- `CMainMap::Execute` — `CMainMap::Execute(DWORD DeltaTime)` (`0x1001b6e9`, `.rdata`)
- `CMainMap::ProcessMessage` — `CMainMap::ProcessMessage(LPBYTE pMData)` (`0x1001b711`, `.rdata`)
- `CMainMap::GoGoGo` — `CMainMap::GoGoGo()` (`0x1001b741`, `.rdata`)
- `CMainMap::DrawIslands` — `CMainMap::DrawIslands()` (`0x1001b79d`, `.rdata`)
- `CMainMap::DrawAnchors` — `CMainMap::DrawAnchors()` (`0x1001b7bd`, `.rdata`)
- `CMainMap::DrawIslandsFlags` — `CMainMap::DrawIslandsFlags()` (`0x1001b7dd`, `.rdata`)
- `CMainMap::SetMessages` — `CMainMap::SetMessages(BOOL flag,long message,char *txt)` (`0x1001b801`, `.rdata`)
- `CMainMap::SetReputationMessage` — `CMainMap::SetReputationMessage()` (`0x1001b841`, `.rdata`)
- `CMainMap::TryBuntInSea` — `CMainMap::TryBuntInSea()` (`0x1001b869`, `.rdata`)
- `CMainMap::TryBunt` — `CMainMap::TryBunt()` (`0x1001b889`, `.rdata`)
- `CMainMap::ProcessButtonYes` — `CMainMap::ProcessButtonYes()` (`0x1001b8a5`, `.rdata`)
- `CMainMap::PressExit` — `CMainMap::PressExit()` (`0x1001b8c9`, `.rdata`)
- `CMainMap::ButtonCallback` — `CMainMap::ButtonCallback(CButton *b, char *Temp)` (`0x1001b8e5`, `.rdata`)
- `CMainMap::EditCallback` — `CMainMap::EditCallback(CEdit *e, char *Temp)` (`0x1001b91d`, `.rdata`)
- `CMainMap::EditMessagesCallback` — `CMainMap::EditMessagesCallback(CEdit *e, char *Temp)` (`0x1001b951`, `.rdata`)
- `CMainMap::EditAnchorCallback` — `CMainMap::EditAnchorCallback(CEdit *e, char *Temp)` (`0x1001b98d`, `.rdata`)
- `CMainMap::Sail2Island` — `CMainMap::Sail2Island(long island)` (`0x1001b9c5`, `.rdata`)
- `CMainMap::EditIslandCallback` — `CMainMap::EditIslandCallback(CEdit *e, char *Temp)` (`0x1001b9ed`, `.rdata`)
- `GMAP::Init` — `GMAP::Init(void * __API)` (`0x1001bad7`, `.rdata`)
- `SpriteLock` — `Init (DWORD*)_API_2D->SpriteLock(map_open) return < 10000` (`0x1001e628`, `.data`)

## Marker.dll

`ref/MODULES/Marker.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## MENU.dll

`ref/MODULES/MENU.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## MESSAGE_TERMINAL.dll

`ref/MODULES/MESSAGE_TERMINAL.dll` — function names: 4

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `MESSAGE_TERMINAL::Init` — `MESSAGE_TERMINAL::Init(void * _API)` (`0x100090f8`, `.rdata`)
- `MESSAGE_TERMINAL::ProcessMessage` — `MESSAGE_TERMINAL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1000911c`, `.rdata`)
- `MESSAGE_TERMINAL::Realize` — `MESSAGE_TERMINAL::Realize(DWORD DeltaTime,long viewport_code)` (`0x10009194`, `.rdata`)

## MODEL.dll

`ref/MODULES/MODEL.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## MODULE_LOADER.dll

`ref/MODULES/MODULE_LOADER.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## NAVIGATOR.dll

`ref/MODULES/NAVIGATOR.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## nsea.dll

`ref/MODULES/nsea.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## PLANE.dll

`ref/MODULES/PLANE.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## PLAYER.dll

`ref/MODULES/PLAYER.dll` — function names: 0

_No function names found._

## QUEST_EDITOR.dll

`ref/MODULES/QUEST_EDITOR.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Rain.dll

`ref/MODULES/Rain.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## RANSACK.dll

`ref/MODULES/RANSACK.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## SAIL.dll

`ref/MODULES/SAIL.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## sea.dll

`ref/MODULES/sea.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## sea_sector.dll

`ref/MODULES/sea_sector.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## SHADER.dll

`ref/MODULES/SHADER.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Shadow.dll

`ref/MODULES/Shadow.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## shelf.dll

`ref/MODULES/shelf.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## SHIP.dll

`ref/MODULES/SHIP.dll` — function names: 10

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

## SKIP_TIME.dll

`ref/MODULES/SKIP_TIME.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## sky.dll

`ref/MODULES/sky.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## Smoke.dll

`ref/MODULES/Smoke.dll` — function names: 2

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `CSmokeContainer::ProcessMessage` — `CSmokeContainer::ProcessMessage(LPBYTE data)` (`0x10008178`, `.rdata`)

## SPYGLASS.dll

`ref/MODULES/SPYGLASS.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## SQUAD_CONTROL.dll

`ref/MODULES/SQUAD_CONTROL.dll` — function names: 13

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `ICON_HP::Realize` — `ICON_HP::Realize()` (`0x1000e0e8`, `.rdata`)
- `ICON_HP::SetState` — `ICON_HP::SetState(BOOL _state)` (`0x1000e0fc`, `.rdata`)
- `ICON_HP::Flash` — `ICON_HP::Flash(BOOL set_new)` (`0x1000e11c`, `.rdata`)
- `SQUAD_CONTROL::Init` — `SQUAD_CONTROL::Init(void * _API)` (`0x1000e190`, `.rdata`)
- `SQUAD_CONTROL::ProcessMessage` — `SQUAD_CONTROL::ProcessMessage(DWORD iMsg,DWORD wParam,DWORD lParam)` (`0x1000e1b4`, `.rdata`)
- `SQUAD_CONTROL::Execute` — `SQUAD_CONTROL::Execute(DWORD DeltaTime)` (`0x1000e228`, `.rdata`)
- `SQUAD_CONTROL::Realize` — `SQUAD_CONTROL::Realize(DWORD DeltaTime,long viewport_code)` (`0x1000e250`, `.rdata`)
- `SQUAD_CONTROL::ADD_sco` — `SQUAD_CONTROL::ADD_sco(long engine_id)` (`0x1000e28c`, `.rdata`)
- `SQUAD_CONTROL::ADDALL_sco` — `SQUAD_CONTROL::ADDALL_sco()` (`0x1000e2b4`, `.rdata`)
- `SQUAD_CONTROL::DELALL_sco` — `SQUAD_CONTROL::DELALL_sco()` (`0x1000e2d0`, `.rdata`)
- `SQUAD_CONTROL::DEL_sco` — `SQUAD_CONTROL::DEL_sco(long engine_id)` (`0x1000e2ec`, `.rdata`)
- `SQUAD_CONTROL::SelectOtherPrev` — `SQUAD_CONTROL::SelectOtherPrev()` (`0x1000e314`, `.rdata`)

## STATUS.dll

`ref/MODULES/STATUS.dll` — function names: 76

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`
- `CLogBook::Init` — `CLogBook::Init()` (`0x1001d14c`, `.rdata`)
- `CLogBook::Start` — `CLogBook::Start()` (`0x1001d160`, `.rdata`)
- `CLogBook::SetCurrentQuest` — `CLogBook::SetCurrentQuest(long q)` (`0x1001d179`, `.rdata`)
- `CLogBook::LoadFile` — `CLogBook::LoadFile(char *filename)` (`0x1001d19c`, `.rdata`)
- `CLogBook::ListPages` — `CLogBook::ListPages(char *t)` (`0x1001d1c0`, `.rdata`)
- `CLogBook::Realize` — `CLogBook::Realize()` (`0x1001d1e0`, `.rdata`)
- `CLogBook::Execute` — `CLogBook::Execute()` (`0x1001d1f4`, `.rdata`)
- `CLogBook::ProcessMessage` — `CLogBook::ProcessMessage(LPBYTE pMData)` (`0x1001d208`, `.rdata`)
- `CLogBook::NewPage` — `CLogBook::NewPage(long delta)` (`0x1001d270`, `.rdata`)
- `CLogBook::ButtonCallback` — `CLogBook::ButtonCallback(Cbutton *b, char *Temp)` (`0x1001d290`, `.rdata`)
- `CLogBook::EditHelpCallback` — `CLogBook::EditHelpCallback(CEdit *e, char *Temp)` (`0x1001d2c4`, `.rdata`)
- `STATUS::Init` — `STATUS::Init(void * __api)` (`0x1001d331`, `.rdata`)
- `STATUS::Execute` — `STATUS::Execute(DWORD DeltaTime)` (`0x1001d34c`, `.rdata`)
- `STATUS::Realize` — `STATUS::Realize(DWORD DeltaTime,long viewport_index)` (`0x1001d3bc`, `.rdata`)
- `STATUS::ProcessMessage` — `STATUS::ProcessMessage(LPBYTE pMData)` (`0x1001d3f4`, `.rdata`)
- `CSChest::CSChest` — `CSChest::CSChest()` (`0x1001d4a4`, `.rdata`)
- `CSChest::~CSChest` — `CSChest::~CSChest()` (`0x1001d4b8`, `.rdata`)
- `CSChest::Init` — `CSChest::Init()` (`0x1001d4d1`, `.rdata`)
- `CSChest::Start` — `CSChest::Start()` (`0x1001d4e9`, `.rdata`)
- `CSChest::Stop` — `CSChest::Stop()` (`0x1001d501`, `.rdata`)
- `CSChest::Realize` — `CSChest::Realize()` (`0x1001d519`, `.rdata`)
- `CSChest::Execute` — `CSChest::Execute(DWORD DeltaTime)` (`0x1001d531`, `.rdata`)
- `CSChest::DrawInventory` — `CSChest::DrawInventory()` (`0x1001d559`, `.rdata`)
- `CSChest::ProcessMessage` — `CSChest::ProcessMessage(LPBYTE pMData)` (`0x1001d579`, `.rdata`)
- `CSChest::ButtonCallback` — `CSChest::ButtonCallback(CButton *b, char *Temp)` (`0x1001d5e9`, `.rdata`)
- `CSChest::EditHelpCallback` — `CSChest::EditHelpCallback(CEdit *e, char *Temp)` (`0x1001d621`, `.rdata`)
- `CSChest::EditLetterCallback` — `CSChest::EditLetterCallback(CEdit *e, char *Temp)` (`0x1001d659`, `.rdata`)
- `CSChest::NewInventorySelect` — `CSChest::NewInventorySelect(long clikstr)` (`0x1001d691`, `.rdata`)
- `LoadTextFromFile` — `LoadTextFromFile(str,str1,sizeof(str1));` (`0x1001d6c4`, `.rdata`)
- `SetText` — `EditInvText->SetText(str1);` (`0x1001d6f0`, `.rdata`)
- `CSChest::EditInventoryCallback` — `CSChest::EditInventoryCallback(CEdit *e, char *Temp)` (`0x1001d72d`, `.rdata`)
- `CSChest::Scroll_Tovar` — `CSChest::Scroll_Tovar(CScroll *s, char *Temp)` (`0x1001d769`, `.rdata`)
- `CSGoods::CSGoods` — `CSGoods::CSGoods()` (`0x1001d7c4`, `.rdata`)
- `CSGoods::~CSGoods` — `CSGoods::~CSGoods()` (`0x1001d7d8`, `.rdata`)
- `CSGoods::Init` — `CSGoods::Init()` (`0x1001d7f1`, `.rdata`)
- `CSGoods::Start` — `CSGoods::Start()` (`0x1001d809`, `.rdata`)
- `CSGoods::Realize` — `CSGoods::Realize()` (`0x1001d821`, `.rdata`)
- `CSGoods::CalculateVirtualWeight` — `CSGoods::CalculateVirtualWeight()` (`0x1001d839`, `.rdata`)
- `CSGoods::DrawTovars` — `CSGoods::DrawTovars()` (`0x1001d861`, `.rdata`)
- `CSGoods::Execute` — `CSGoods::Execute(DWORD DeltaTime)` (`0x1001d87d`, `.rdata`)
- `CSGoods::ProcessMessage` — `CSGoods::ProcessMessage(LPBYTE pMData)` (`0x1001d8a5`, `.rdata`)
- `CSGoods::ButtonCallback` — `CSGoods::ButtonCallback(CButton *b, char *Temp)` (`0x1001d915`, `.rdata`)
- `CSGoods::EditHelpCallback` — `CSGoods::EditHelpCallback(CEdit *e, char *Temp)` (`0x1001d94d`, `.rdata`)
- `CSGoods::Scroll_Tovar` — `CSGoods::Scroll_Tovar(CScroll *s, char *Temp)` (`0x1001d985`, `.rdata`)
- `CSGoods::NewTovarSelect` — `CSGoods::NewTovarSelect(long numtovar)` (`0x1001d9b9`, `.rdata`)
- `CSGoods::isDrawTovars` — `CSGoods::isDrawTovars()` (`0x1001d9e5`, `.rdata`)
- `CSGoods::EditShipTovarCallback` — `CSGoods::EditShipTovarCallback(CEdit *e, char *Temp)` (`0x1001da05`, `.rdata`)
- `CSShip::CSShip` — `CSShip::CSShip()` (`0x1001da64`, `.rdata`)
- `CSShip::~CSShip` — `CSShip::~CSShip()` (`0x1001da78`, `.rdata`)
- `CSShip::Init` — `CSShip::Init()` (`0x1001da91`, `.rdata`)
- `CSShip::Stop` — `CSShip::Stop()` (`0x1001daa5`, `.rdata`)
- `CSShip::Start` — `CSShip::Start()` (`0x1001dab9`, `.rdata`)
- `CSShip::DrawInfo` — `CSShip::DrawInfo()` (`0x1001dad1`, `.rdata`)
- `CSShip::Realize` — `CSShip::Realize()` (`0x1001dae9`, `.rdata`)
- `CSShip::Execute` — `CSShip::Execute(DWORD DeltaTime)` (`0x1001db01`, `.rdata`)
- `CSShip::ProcessMessage` — `CSShip::ProcessMessage(LPBYTE pMData)` (`0x1001db29`, `.rdata`)
- `CSShip::ButtonCallback` — `CSShip::ButtonCallback(CButton *b, char *Temp)` (`0x1001db99`, `.rdata`)
- `CSShip::EditHelpCallback` — `CSShip::EditHelpCallback(CEdit *e, char *Temp)` (`0x1001dbcd`, `.rdata`)
- `CSShip::EditShipNameCallback` — `CSShip::EditShipNameCallback(CEdit *e, char *Temp)` (`0x1001dc01`, `.rdata`)
- `CSStuff::Init` — `CSStuff::Init()` (`0x1001dc68`, `.rdata`)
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
- `CSStuff::DrawCrew` — `CSStuff::DrawCrew()` (`0x1001de28`, `.rdata`)
- `CSStuff::CalculateVirtualMoney` — `CSStuff::CalculateVirtualMoney()` (`0x1001de3c`, `.rdata`)
- `CSStuff::ButtonCallback` — `CSStuff::ButtonCallback(CButton *b, char *Temp)` (`0x1001de60`, `.rdata`)
- `CSStuff::EditHelpCallback` — `CSStuff::EditHelpCallback(CEdit *e, char *Temp)` (`0x1001de90`, `.rdata`)

## SUN.dll

`ref/MODULES/SUN.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## tacticlogic.dll

`ref/MODULES/tacticlogic.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## TARGET.dll

`ref/MODULES/TARGET.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## TOOLS_LAUNCHER.dll

`ref/MODULES/TOOLS_LAUNCHER.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## TOOLS_SHIPEDITOR.dll

`ref/MODULES/TOOLS_SHIPEDITOR.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## TOOLS_TACTIC.dll

`ref/MODULES/TOOLS_TACTIC.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## Tornado.dll

`ref/MODULES/Tornado.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@XZ`

## TOUCH.dll

`ref/MODULES/TOUCH.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## TOWN.dll

`ref/MODULES/TOWN.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## twn_fontoms.dll

`ref/MODULES/twn_fontoms.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## VideoCamera.dll

`ref/MODULES/VideoCamera.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WaterTrail.dll

`ref/MODULES/WaterTrail.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_BACKGROUND.dll

`ref/MODULES/WS_BACKGROUND.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_BUTTON.dll

`ref/MODULES/WS_BUTTON.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_EDITSTRING.dll

`ref/MODULES/WS_EDITSTRING.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_HMENU.dll

`ref/MODULES/WS_HMENU.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_LIST.dll

`ref/MODULES/WS_LIST.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_PROGRESS.dll

`ref/MODULES/WS_PROGRESS.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_SLIDER.dll

`ref/MODULES/WS_SLIDER.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_SPIN.dll

`ref/MODULES/WS_SPIN.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_VCHECK.dll

`ref/MODULES/WS_VCHECK.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_VMENU.dll

`ref/MODULES/WS_VMENU.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WS_VRADIO.dll

`ref/MODULES/WS_VRADIO.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## WSPOPUP.dll

`ref/MODULES/WSPOPUP.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## XWINDOWS.dll

`ref/MODULES/XWINDOWS.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`

## zombi.dll

`ref/MODULES/zombi.dll` — function names: 1

- `CreateEntity` — export: `?CreateEntity@@YAPAVEntity@@PAD@Z`


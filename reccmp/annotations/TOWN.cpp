// reccmp catalogue for TOWN (first pass, in progress).
// Nameref markers only: not compiled and in no project.
// Addresses are the reference image's.
//
// Audit documentation (non-marker evidence; see notes/town.md):
// UNCOVERED: 0x10001c18 is the 40-byte switch case map of UI_DIALOG_WINDOW::Input;
// table data, not a game body.
// UNCOVERED: 0x1000cc60 is the 80-byte switch case map of TWN_TRADE::Input;
// table data, not a game body.
// UNCOVERED: 0x1000dd64 is the 252-byte switch case map of CButton::Process;
// table data, not a game body.
// UNCOVERED: 0x1000e6dc is the 58-byte switch case map of CEdit::Process
// (its last bytes overlap the 0x1000e710 OnEvent start); table data, not a game body.
// UNCOVERED: 0x1000e716 (sub_1000E716) is an interior split of CEdit::OnEvent
// that starts at 0x1000e710 (marked below).
// UNCOVERED: 0x10001c01 is 3-byte 8d 49 00 alignment padding after UI_DIALOG_WINDOW::Input;
// the 5-dword switch jump table follows at 0x10001c04..0x10001c17 and its trailing
// high byte 0x10001c17 is table data (structure audit unclassified only because it
// cannot begin an instruction); the case map starts at 0x10001c18.
// UNCOVERED: 0x100010a3 and 0x1000172d are alignment/gap boundaries before the
// already marked bodies 0x100010b0 (IDF scalar destructor) and 0x10001730
// (UI_DIALOG_WINDOW::Create).
// UNCOVERED: 0x10007bab is padding after CreateEntity (0x10007b90) before the
// TOWN scalar destructor (0x10007bb0); 0x1000a04f is the gap before
// TWN_DrawTextBlock (0x1000a050).
// UNCOVERED: 0x1000cc38 is the gap after TWN_TRADE::Input containing the
// ResetTradeMode body 0x1000ccb0 (marked) and the case-map table at 0x1000cc60.
// UNCOVERED: 0x1000d86c is the alignment gap after CControl::CControl
// before CControl::SetText (0x1000d870).
// UNCOVERED: 0x1000dd50 is the gap after CButton::Process: its 5-dword switch
// jump table is 0x1000dd50..0x1000dd63 (0x1000dd63 is the trailing high byte of the
// last pointer, unclassified table data), the case map starts at 0x1000dd64, and
// the CEdit constructor/destructor at 0x1000de60/0x1000de90 are marked.
// UNCOVERED: 0x1000e6bd is the gap after CEdit::HandleKey: its 7-dword
// pointer table is 0x1000e6c0..0x1000e6db, the case map starts at 0x1000e6dc,
// CEdit::OnEvent is at 0x1000e710 (marked) and Process is 0x1000e740.
// UNCOVERED: 0x100125ad is CRT/library alignment padding before 0x100125b0,
// beyond the module range and not game code.
// UNCOVERED: 0x100129ea (DllEntryPoint, CRT __DllMainCRTStartup@12) is the
// library entry point; reccmp pairs the module entry point automatically, so
// it is deliberately not given a LIBRARY marker here.

// STRING: TOWN 0x1001b040
// "background"
// STRING: TOWN 0x1001b04c
// "MessageBox"
// STRING: TOWN 0x1001b058
// "fon_rect"
// STRING: TOWN 0x1001b064
// "MessageBox"
// STRING: TOWN 0x1001b070
// "EditText"
// STRING: TOWN 0x1001b07c
// "MessageBox"
// STRING: TOWN 0x1001b088
// "lb_Yes"
// STRING: TOWN 0x1001b090
// "MessageBox"
// STRING: TOWN 0x1001b09c
// "lb_Ok"
// STRING: TOWN 0x1001b0a4
// "MessageBox"
// STRING: TOWN 0x1001b0b0
// "lb_No"
// STRING: TOWN 0x1001b0b8
// "MessageBox"
// STRING: TOWN 0x1001b0c4
// "lb_Cancel"
// STRING: TOWN 0x1001b0d0
// "MessageBox"
// STRING: TOWN 0x1001b0dc
// "lb_Retry"
// STRING: TOWN 0x1001b0e8
// "MessageBox"
// STRING: TOWN 0x1001b0f4
// "ABCD"
// STRING: TOWN 0x1001b0fc
// "%s"
// STRING: TOWN 0x1001b130
// "January"
// STRING: TOWN 0x1001b138
// "February"
// STRING: TOWN 0x1001b144
// "March"
// STRING: TOWN 0x1001b14c
// "April"
// STRING: TOWN 0x1001b154
// "May"
// STRING: TOWN 0x1001b158
// "June"
// STRING: TOWN 0x1001b160
// "July"
// STRING: TOWN 0x1001b168
// "August"
// STRING: TOWN 0x1001b170
// "September"
// STRING: TOWN 0x1001b17c
// "October"
// STRING: TOWN 0x1001b184
// "November"
// STRING: TOWN 0x1001b190
// "December"
// STRING: TOWN 0x1001b19c
// "%s %d, %d, %d.%d"
// STRING: TOWN 0x1001b1b0
// "RESOURCE\\WORLDS\\ships.idf"
// STRING: TOWN 0x1001b1cc
// "class"
// STRING: TOWN 0x1001b1d4
// "%d"
// STRING: TOWN 0x1001b1d8
// "class"
// STRING: TOWN 0x1001b1e0
// "%d"
// STRING: TOWN 0x1001b1e4
// "name"
// STRING: TOWN 0x1001b1ec
// "type"
// STRING: TOWN 0x1001b1f4
// "%d"
// STRING: TOWN 0x1001b1f8
// "capacity"
// STRING: TOWN 0x1001b204
// "%d"
// STRING: TOWN 0x1001b208
// "maxcrew"
// STRING: TOWN 0x1001b210
// "%d"
// STRING: TOWN 0x1001b214
// "mincrew"
// STRING: TOWN 0x1001b21c
// "%d"
// STRING: TOWN 0x1001b220
// "length"
// STRING: TOWN 0x1001b22c
// "speedrate"
// STRING: TOWN 0x1001b23c
// "turnrate"
// STRING: TOWN 0x1001b248
// "%d"
// STRING: TOWN 0x1001b24c
// "hitpoint"
// STRING: TOWN 0x1001b258
// "%d,%d"
// STRING: TOWN 0x1001b260
// "draft"
// STRING: TOWN 0x1001b268
// "%d"
// STRING: TOWN 0x1001b26c
// "damagemin"
// STRING: TOWN 0x1001b278
// "%d,%d,%d"
// STRING: TOWN 0x1001b284
// "cannonback"
// STRING: TOWN 0x1001b290
// "%d"
// STRING: TOWN 0x1001b294
// "cannonforward"
// STRING: TOWN 0x1001b2a4
// "%d"
// STRING: TOWN 0x1001b2a8
// "cannonstotal"
// STRING: TOWN 0x1001b2b8
// "%d"
// STRING: TOWN 0x1001b2bc
// "buyprice"
// STRING: TOWN 0x1001b2c8
// "%d"
// STRING: TOWN 0x1001b2cc
// "sellprice"
// STRING: TOWN 0x1001b2d8
// "%d"
// STRING: TOWN 0x1001b2dc
// "weapon_type"
// STRING: TOWN 0x1001b2e8
// "%d,%d,%d"
// STRING: TOWN 0x1001b2f4
// "deckcannons"
// STRING: TOWN 0x1001b300
// "filename"
// STRING: TOWN 0x1001b30c
// "RESOURCE\\WORLDS\\cannons.idf"
// STRING: TOWN 0x1001b328
// "name"
// STRING: TOWN 0x1001b330
// "filename"
// STRING: TOWN 0x1001b33c
// "%d"
// STRING: TOWN 0x1001b340
// "firerange"
// STRING: TOWN 0x1001b350
// "damage"
// STRING: TOWN 0x1001b358
// "%d"
// STRING: TOWN 0x1001b35c
// "reloadtime"
// STRING: TOWN 0x1001b368
// "%d"
// STRING: TOWN 0x1001b36c
// "weight"
// STRING: TOWN 0x1001b374
// "%d"
// STRING: TOWN 0x1001b378
// "price"
// STRING: TOWN 0x1001b380
// "%d,%d,%d,%d,%d"
// STRING: TOWN 0x1001b390
// "params"
// STRING: TOWN 0x1001b398
// "filename"
// STRING: TOWN 0x1001b3a4
// "RESOURCE\\WORLDS\\shells.idf"
// STRING: TOWN 0x1001b3c0
// "shelltypes"
// STRING: TOWN 0x1001b3cc
// "%d"
// STRING: TOWN 0x1001b3d0
// "class"
// STRING: TOWN 0x1001b3d8
// "shell%d"
// STRING: TOWN 0x1001b3e0
// "%d"
// STRING: TOWN 0x1001b3e4
// "hull"
// STRING: TOWN 0x1001b3ec
// "%d"
// STRING: TOWN 0x1001b3f0
// "rigging"
// STRING: TOWN 0x1001b3f8
// "%d"
// STRING: TOWN 0x1001b3fc
// "crew"
// STRING: TOWN 0x1001b404
// "%d"
// STRING: TOWN 0x1001b408
// "weight"
// STRING: TOWN 0x1001b410
// "%d"
// STRING: TOWN 0x1001b414
// "buy"
// STRING: TOWN 0x1001b418
// "%d"
// STRING: TOWN 0x1001b41c
// "sell"
// STRING: TOWN 0x1001b424
// "%d"
// STRING: TOWN 0x1001b428
// "rangeadjust"
// STRING: TOWN 0x1001b434
// "filename"
// STRING: TOWN 0x1001b440
// "RESOURCE\\WORLDS\\nations.idf"
// STRING: TOWN 0x1001b45c
// "name"
// STRING: TOWN 0x1001b464
// "filename"
// STRING: TOWN 0x1001b470
// "text"
// STRING: TOWN 0x1001b478
// "music"
// STRING: TOWN 0x1001b480
// "RESOURCE\\WORLDS\\crew.idf"
// STRING: TOWN 0x1001b49c
// "crewtypes"
// STRING: TOWN 0x1001b4a8
// "%d"
// STRING: TOWN 0x1001b4ac
// "class"
// STRING: TOWN 0x1001b4b4
// "crew%d"
// STRING: TOWN 0x1001b4bc
// "%d"
// STRING: TOWN 0x1001b4c0
// "buy"
// STRING: TOWN 0x1001b4c4
// "RESOURCE\\WORLDS\\officer.idf"
// STRING: TOWN 0x1001b4e0
// "name"
// STRING: TOWN 0x1001b4e8
// "%d"
// STRING: TOWN 0x1001b4ec
// "class"
// STRING: TOWN 0x1001b4f4
// "%d"
// STRING: TOWN 0x1001b4f8
// "shipclass"
// STRING: TOWN 0x1001b504
// "%d"
// STRING: TOWN 0x1001b508
// "gradation"
// STRING: TOWN 0x1001b514
// "%d"
// STRING: TOWN 0x1001b518
// "min"
// STRING: TOWN 0x1001b51c
// "%d"
// STRING: TOWN 0x1001b520
// "max"
// STRING: TOWN 0x1001b524
// "%d"
// STRING: TOWN 0x1001b528
// "Salary"
// STRING: TOWN 0x1001b530
// "text"
// STRING: TOWN 0x1001b538
// "no_exits_text"
// STRING: TOWN 0x1001b548
// "%s"
// STRING: TOWN 0x1001b54c
// "filename"
// GLOBAL: TOWN 0x1001b558
char g_strZero[2];
// STRING: TOWN 0x1001b55c
// "RESOURCE\\WORLDS\\items.idf"
// STRING: TOWN 0x1001b578
// "name"
// STRING: TOWN 0x1001b580
// "filename"
// STRING: TOWN 0x1001b58c
// "%s"
// STRING: TOWN 0x1001b590
// "description"
// STRING: TOWN 0x1001b59c
// "%s"
// STRING: TOWN 0x1001b5a0
// "RESOURCE\\WORLDS\\skills.idf"
// STRING: TOWN 0x1001b5bc
// "name"
// STRING: TOWN 0x1001b5c4
// "%s"
// STRING: TOWN 0x1001b5c8
// "filename"
// STRING: TOWN 0x1001b5d4
// "%d"
// STRING: TOWN 0x1001b5d8
// "upgrade_per_point"
// STRING: TOWN 0x1001b5ec
// "%d"
// STRING: TOWN 0x1001b5f0
// "min_value"
// STRING: TOWN 0x1001b5fc
// "%d"
// STRING: TOWN 0x1001b600
// "max_value"
// STRING: TOWN 0x1001b60c
// "%s"
// STRING: TOWN 0x1001b610
// "text"
// STRING: TOWN 0x1001b618
// "RESOURCE\\WORLDS\\islands_x.idf"
// STRING: TOWN 0x1001b638
// "name"
// STRING: TOWN 0x1001b640
// "class"
// STRING: TOWN 0x1001b648
// "%d"
// STRING: TOWN 0x1001b64c
// "map_cell"
// STRING: TOWN 0x1001b658
// "%d,%d,%d"
// STRING: TOWN 0x1001b664
// "type"
// STRING: TOWN 0x1001b66c
// "trade_name"
// STRING: TOWN 0x1001b678
// "town"
// STRING: TOWN 0x1001b680
// "%d"
// STRING: TOWN 0x1001b684
// "nation"
// STRING: TOWN 0x1001b68c
// "ERROR: Check ships.idf\n"
// STRING: TOWN 0x1001b6a4
// "ERROR: Check cannons.idf\n"
// STRING: TOWN 0x1001b6c0
// "ERROR: Check Nations.idf\n"
// STRING: TOWN 0x1001b6dc
// "ERROR: Check officers.idf\n"
// STRING: TOWN 0x1001b6f8
// "ERROR: Check items.idf\n"
// STRING: TOWN 0x1001b710
// "ERROR: Check skills.idf\n"
// STRING: TOWN 0x1001b72c
// "ERROR: Check islands_x.idf\n"
// STRING: TOWN 0x1001b748
// "background"
// STRING: TOWN 0x1001b754
// "ShipYard"
// STRING: TOWN 0x1001b760
// "vignette0"
// STRING: TOWN 0x1001b76c
// "ShipYard"
// STRING: TOWN 0x1001b778
// "vignette1"
// STRING: TOWN 0x1001b784
// "ShipYard"
// STRING: TOWN 0x1001b790
// "vignette_desc"
// STRING: TOWN 0x1001b7a0
// "Common"
// STRING: TOWN 0x1001b7a8
// "vignette_main"
// STRING: TOWN 0x1001b7b8
// "Common"
// STRING: TOWN 0x1001b7c0
// "EditHelp"
// STRING: TOWN 0x1001b7cc
// "ShipYard"
// STRING: TOWN 0x1001b7d8
// "EditTitle"
// STRING: TOWN 0x1001b7e4
// "Common"
// STRING: TOWN 0x1001b7ec
// "TitleTxt"
// STRING: TOWN 0x1001b7f8
// "ShipYard"
// STRING: TOWN 0x1001b804
// "lb_Exit"
// STRING: TOWN 0x1001b80c
// "ShipYard"
// STRING: TOWN 0x1001b818
// "lb_Sell"
// STRING: TOWN 0x1001b820
// "ShipYard"
// STRING: TOWN 0x1001b82c
// "lb_Repair"
// STRING: TOWN 0x1001b838
// "ShipYard"
// STRING: TOWN 0x1001b844
// "lb_RepairAll"
// STRING: TOWN 0x1001b854
// "ShipYard"
// STRING: TOWN 0x1001b860
// "lb_Buy"
// STRING: TOWN 0x1001b868
// "ShipYard"
// STRING: TOWN 0x1001b874
// "lb_Upgrade"
// STRING: TOWN 0x1001b880
// "ShipYard"
// STRING: TOWN 0x1001b88c
// "lb_LeftHull"
// STRING: TOWN 0x1001b898
// "ShipYard"
// STRING: TOWN 0x1001b8a4
// "lb_RightHull"
// STRING: TOWN 0x1001b8b4
// "ShipYard"
// STRING: TOWN 0x1001b8c0
// "lb_LeftRig"
// STRING: TOWN 0x1001b8cc
// "ShipYard"
// STRING: TOWN 0x1001b8d8
// "lb_RightRig"
// STRING: TOWN 0x1001b8e4
// "ShipYard"
// STRING: TOWN 0x1001b8f0
// "lb_ShipUp"
// STRING: TOWN 0x1001b8fc
// "ShipYard"
// STRING: TOWN 0x1001b908
// "lb_ShipDown"
// STRING: TOWN 0x1001b914
// "ShipYard"
// STRING: TOWN 0x1001b920
// "lb_DescUp"
// STRING: TOWN 0x1001b92c
// "ShipYard"
// STRING: TOWN 0x1001b938
// "lb_DescDown"
// STRING: TOWN 0x1001b944
// "ShipYard"
// STRING: TOWN 0x1001b950
// "lb_PrevShip"
// STRING: TOWN 0x1001b95c
// "ShipYard"
// STRING: TOWN 0x1001b968
// "lb_NextShip"
// STRING: TOWN 0x1001b974
// "ShipYard"
// STRING: TOWN 0x1001b980
// "lb_Refit"
// STRING: TOWN 0x1001b98c
// "ShipYard"
// STRING: TOWN 0x1001b998
// "title0"
// STRING: TOWN 0x1001b9a0
// "ShipYard"
// STRING: TOWN 0x1001b9ac
// "title%d"
// STRING: TOWN 0x1001b9b4
// "ShipYard"
// STRING: TOWN 0x1001b9c0
// "ramka"
// STRING: TOWN 0x1001b9c8
// "ShipYard"
// STRING: TOWN 0x1001b9d4
// "EditChar"
// STRING: TOWN 0x1001b9e0
// "ShipYard"
// STRING: TOWN 0x1001b9ec
// "EditCannon"
// STRING: TOWN 0x1001b9f8
// "ShipYard"
// STRING: TOWN 0x1001ba04
// "EditDesc"
// STRING: TOWN 0x1001ba10
// "ShipYard"
// STRING: TOWN 0x1001ba1c
// "EditBuy"
// STRING: TOWN 0x1001ba24
// "ShipYard"
// STRING: TOWN 0x1001ba30
// "EditShipType"
// STRING: TOWN 0x1001ba40
// "ShipYard"
// STRING: TOWN 0x1001ba4c
// "EditShipName"
// STRING: TOWN 0x1001ba5c
// "ShipYard"
// STRING: TOWN 0x1001ba68
// "s_ship%d"
// STRING: TOWN 0x1001ba74
// "ShipYard"
// STRING: TOWN 0x1001ba80
// "r_cannon"
// STRING: TOWN 0x1001ba8c
// "ShipYard"
// STRING: TOWN 0x1001ba98
// "s_rect"
// STRING: TOWN 0x1001baa0
// "ShipYard"
// STRING: TOWN 0x1001baac
// "s_class"
// STRING: TOWN 0x1001bab4
// "ShipYard"
// STRING: TOWN 0x1001bac0
// "s_classorder"
// STRING: TOWN 0x1001bad0
// "ShipYard"
// STRING: TOWN 0x1001badc
// "s_hitpoints"
// STRING: TOWN 0x1001bae8
// "ShipYard"
// STRING: TOWN 0x1001baf4
// "s_speedrate"
// STRING: TOWN 0x1001bb00
// "ShipYard"
// STRING: TOWN 0x1001bb0c
// "s_turnrate"
// STRING: TOWN 0x1001bb18
// "ShipYard"
// STRING: TOWN 0x1001bb24
// "s_maxcrew"
// STRING: TOWN 0x1001bb30
// "ShipYard"
// STRING: TOWN 0x1001bb3c
// "s_mincrew"
// STRING: TOWN 0x1001bb48
// "ShipYard"
// STRING: TOWN 0x1001bb54
// "s_capacity"
// STRING: TOWN 0x1001bb60
// "ShipYard"
// STRING: TOWN 0x1001bb6c
// "s_gunports"
// STRING: TOWN 0x1001bb78
// "ShipYard"
// STRING: TOWN 0x1001bb84
// "s_Board"
// STRING: TOWN 0x1001bb8c
// "ShipYard"
// STRING: TOWN 0x1001bb98
// "s_Stern"
// STRING: TOWN 0x1001bba0
// "ShipYard"
// STRING: TOWN 0x1001bbac
// "s_CaliberSet"
// STRING: TOWN 0x1001bbbc
// "ShipYard"
// STRING: TOWN 0x1001bbc8
// "s_shotweight"
// STRING: TOWN 0x1001bbd8
// "ShipYard"
// STRING: TOWN 0x1001bbe4
// "s_firerange"
// STRING: TOWN 0x1001bbf0
// "ShipYard"
// STRING: TOWN 0x1001bbfc
// "s_reloadrate"
// STRING: TOWN 0x1001bc0c
// "ShipYard"
// STRING: TOWN 0x1001bc18
// "s_lbsnum0"
// STRING: TOWN 0x1001bc24
// "ShipYard"
// STRING: TOWN 0x1001bc30
// "s_lbsnum1"
// STRING: TOWN 0x1001bc3c
// "ShipYard"
// STRING: TOWN 0x1001bc48
// "s_lbs0"
// STRING: TOWN 0x1001bc50
// "ShipYard"
// STRING: TOWN 0x1001bc5c
// "s_lbs1"
// STRING: TOWN 0x1001bc64
// "ShipYard"
// STRING: TOWN 0x1001bc70
// "s_goldnum0"
// STRING: TOWN 0x1001bc7c
// "ShipYard"
// STRING: TOWN 0x1001bc88
// "s_goldnum1"
// STRING: TOWN 0x1001bc94
// "ShipYard"
// STRING: TOWN 0x1001bca0
// "s_gold0"
// STRING: TOWN 0x1001bca8
// "ShipYard"
// STRING: TOWN 0x1001bcb4
// "s_gold1"
// STRING: TOWN 0x1001bcbc
// "ShipYard"
// STRING: TOWN 0x1001bcc8
// "s_shipcost"
// STRING: TOWN 0x1001bcd4
// "ShipYard"
// STRING: TOWN 0x1001bce0
// "s_shipdamages"
// STRING: TOWN 0x1001bcf0
// "ShipYard"
// STRING: TOWN 0x1001bcfc
// "s_money"
// STRING: TOWN 0x1001bd04
// "ShipYard"
// STRING: TOWN 0x1001bd10
// "s_Hull"
// STRING: TOWN 0x1001bd18
// "ShipYard"
// STRING: TOWN 0x1001bd24
// "s_Rig"
// STRING: TOWN 0x1001bd2c
// "ShipYard"
// STRING: TOWN 0x1001bd38
// "s_ShipTypeName"
// STRING: TOWN 0x1001bd48
// "ShipYard"
// STRING: TOWN 0x1001bd54
// "EditHullSum"
// STRING: TOWN 0x1001bd60
// "ShipYard"
// STRING: TOWN 0x1001bd6c
// "EditRigSum"
// STRING: TOWN 0x1001bd78
// "ShipYard"
// STRING: TOWN 0x1001bd84
// "EditShip"
// STRING: TOWN 0x1001bd90
// "ShipYard"
// STRING: TOWN 0x1001bd9c
// "EditSumma"
// STRING: TOWN 0x1001bda8
// "ShipYard"
// STRING: TOWN 0x1001bdb4
// "EditSummaNew"
// STRING: TOWN 0x1001bdc4
// "ShipYard"
// STRING: TOWN 0x1001bdd0
// "EditDamages"
// STRING: TOWN 0x1001bddc
// "ShipYard"
// STRING: TOWN 0x1001bde8
// "EditHull"
// STRING: TOWN 0x1001bdf4
// "ShipYard"
// STRING: TOWN 0x1001be00
// "EditRig"
// STRING: TOWN 0x1001be08
// "ShipYard"
// STRING: TOWN 0x1001be14
// "r_weapon%d"
// STRING: TOWN 0x1001be20
// "ShipYard"
// STRING: TOWN 0x1001be2c
// "#ShipYardWeapon%d#"
// STRING: TOWN 0x1001be40
// "GOODS\\GOODS\\%s64.tga"
// STRING: TOWN 0x1001be58
// "EditHelp"
// STRING: TOWN 0x1001be64
// "Common"
// STRING: TOWN 0x1001be6c
// "e_BuyButClass"
// STRING: TOWN 0x1001be7c
// "ShipYard"
// STRING: TOWN 0x1001be88
// "e_BuyButSell"
// STRING: TOWN 0x1001be98
// "ShipYard"
// STRING: TOWN 0x1001bea4
// "e_BuyButMoney"
// STRING: TOWN 0x1001beb4
// "ShipYard"
// STRING: TOWN 0x1001bec0
// "t_gold"
// STRING: TOWN 0x1001bec8
// "ShipYard"
// STRING: TOWN 0x1001bed4
// "ShipYardYourShip"
// STRING: TOWN 0x1001bee8
// "scroll_ship"
// STRING: TOWN 0x1001bef4
// "ShipYard"
// STRING: TOWN 0x1001bf00
// "shipsprite_rect"
// STRING: TOWN 0x1001bf10
// "ShipYard"
// STRING: TOWN 0x1001bf1c
// "ShipYardBoatWelcome"
// STRING: TOWN 0x1001bf30
// "ShipYard"
// STRING: TOWN 0x1001bf3c
// "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.txt"
// STRING: TOWN 0x1001bf64
// "GOODS\\SHIPS\\%s_lg.tga"
// STRING: TOWN 0x1001bf7c
// "RESOURCE\\WORLDS\\islands_x.idf"
// STRING: TOWN 0x1001bf9c
// "name"
// STRING: TOWN 0x1001bfa4
// "name"
// STRING: TOWN 0x1001bfac
// "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.nme"
// STRING: TOWN 0x1001bfd4
// "RESOURCE\\IMAGES\\GOODS\\ISLANDS\\%s.sht"
// STRING: TOWN 0x1001bffc
// "r"
// STRING: TOWN 0x1001c000
// "resource\\TEXTS\\%s\\GOODS\\SHIPS\\%s.nme"
// STRING: TOWN 0x1001c028
// "%d%%"
// STRING: TOWN 0x1001c030
// "%d%%"
// STRING: TOWN 0x1001c038
// "%s"
// STRING: TOWN 0x1001c03c
// "%s"
// STRING: TOWN 0x1001c040
// "Sheathe cost %d gold"
// STRING: TOWN 0x1001c058
// "%d"
// STRING: TOWN 0x1001c060
// "%s%d"
// STRING: TOWN 0x1001c068
// "WICKED"
// STRING: TOWN 0x1001c070
// "%s"
// STRING: TOWN 0x1001c074
// "%d"
// STRING: TOWN 0x1001c078
// "%d"
// STRING: TOWN 0x1001c07c
// "%.1f %s"
// STRING: TOWN 0x1001c084
// "%.1f"
// STRING: TOWN 0x1001c08c
// "%d %s"
// STRING: TOWN 0x1001c094
// "%d %s"
// STRING: TOWN 0x1001c09c
// "%d %s"
// STRING: TOWN 0x1001c0a4
// "%d"
// STRING: TOWN 0x1001c0a8
// "%d + %d"
// STRING: TOWN 0x1001c0b0
// "%d"
// STRING: TOWN 0x1001c0b4
// "%d"
// STRING: TOWN 0x1001c0b8
// "%d"
// STRING: TOWN 0x1001c0bc
// "%d"
// STRING: TOWN 0x1001c0c0
// "%d"
// STRING: TOWN 0x1001c0c8
// "%s"
// STRING: TOWN 0x1001c0cc
// "s"
// STRING: TOWN 0x1001c0d0
// "ABCD"
// STRING: TOWN 0x1001c0d8
// "%s"
// STRING: TOWN 0x1001c0dc
// "ABCD"
// STRING: TOWN 0x1001c0e4
// "%s"
// STRING: TOWN 0x1001c0e8
// "ABCD"
// STRING: TOWN 0x1001c0f0
// "%s"
// STRING: TOWN 0x1001c0f4
// "tartana"
// GLOBAL: TOWN 0x1001c110
char g_strButtonImageSuffixes[4][20];
// GLOBAL: TOWN 0x1001c16c
char g_strJonhGorynuch[14];
// GLOBAL: TOWN 0x1001c194
char g_frameLineNames[8][16];
// GLOBAL: TOWN 0x1001c214
char g_strDecorNames[7][16];
// GLOBAL: TOWN 0x1001c284
char g_strResourceIniTownIni[22];
// STRING: TOWN 0x1001c29c
// "ERROR: Not found INI\\town.ini\n"
// STRING: TOWN 0x1001c2bc
// "PATH"
// STRING: TOWN 0x1001c2c4
// "Common"
// STRING: TOWN 0x1001c2cc
// "cursor"
// STRING: TOWN 0x1001c2d4
// "Common"
// STRING: TOWN 0x1001c2dc
// "trans_137.tga"
// STRING: TOWN 0x1001c2ec
// "white_137.tga"
// STRING: TOWN 0x1001c2fc
// "scroll_up"
// STRING: TOWN 0x1001c308
// "Common"
// STRING: TOWN 0x1001c310
// "-nor.tga"
// STRING: TOWN 0x1001c31c
// "-hi.tga"
// STRING: TOWN 0x1001c324
// "-down.tga"
// STRING: TOWN 0x1001c330
// "scroll_down"
// STRING: TOWN 0x1001c33c
// "Common"
// STRING: TOWN 0x1001c344
// "-nor.tga"
// STRING: TOWN 0x1001c350
// "-hi.tga"
// STRING: TOWN 0x1001c358
// "-down.tga"
// STRING: TOWN 0x1001c364
// "scroll_polzun%d"
// STRING: TOWN 0x1001c374
// "Common"
// STRING: TOWN 0x1001c37c
// "frames\\%s%d.tga"
// STRING: TOWN 0x1001c38c
// "frames\\decor\\%s%d.tga"
// STRING: TOWN 0x1001c3a4
// "%d,%d,%d,%d"
// STRING: TOWN 0x1001c3b0
// "%d,%d,%d,%d,%d"
// STRING: TOWN 0x1001c3c0
// "FACES\\"
// STRING: TOWN 0x1001c3c8
// "face0.tga"
// STRING: TOWN 0x1001c3d4
// "trade"
// STRING: TOWN 0x1001c3dc
// "shipyard"
// STRING: TOWN 0x1001c3e8
// "xo:"
// STRING: TOWN 0x1001c3f0
// "%d"
// STRING: TOWN 0x1001c3f4
// "yo:"
// STRING: TOWN 0x1001c3fc
// "%d"
// STRING: TOWN 0x1001c400
// "xl:"
// STRING: TOWN 0x1001c408
// "%d"
// STRING: TOWN 0x1001c40c
// "yl:"
// STRING: TOWN 0x1001c414
// "%d"
// STRING: TOWN 0x1001c418
// "xr:"
// STRING: TOWN 0x1001c420
// "%d"
// STRING: TOWN 0x1001c424
// "yr:"
// STRING: TOWN 0x1001c42c
// "%d"
// STRING: TOWN 0x1001c430
// "font:\""
// STRING: TOWN 0x1001c43c
// "%d,%d"
// STRING: TOWN 0x1001c444
// "file:\""
// STRING: TOWN 0x1001c450
// "rgb:\""
// STRING: TOWN 0x1001c458
// "%d,%d,%d"
// STRING: TOWN 0x1001c464
// "txt:\""
// STRING: TOWN 0x1001c470
// "run:\""
// STRING: TOWN 0x1001c47c
// "rgbfont:\""
// STRING: TOWN 0x1001c488
// "%d,%d,%d"
// STRING: TOWN 0x1001c494
// "font:\""
// STRING: TOWN 0x1001c4a0
// "%d,%d"
// STRING: TOWN 0x1001c4a8
// "type:"
// STRING: TOWN 0x1001c4b4
// "%d"
// STRING: TOWN 0x1001c4b8
// "shadow:"
// STRING: TOWN 0x1001c4c4
// "%d"
// STRING: TOWN 0x1001c4c8
// "dx:"
// STRING: TOWN 0x1001c4d0
// "%d"
// STRING: TOWN 0x1001c4d4
// "dy:"
// STRING: TOWN 0x1001c4dc
// "%d"
// STRING: TOWN 0x1001c4e0
// "rgb:\""
// STRING: TOWN 0x1001c4e8
// "%d,%d,%d"
// STRING: TOWN 0x1001c4f4
// "rgb1:\""
// STRING: TOWN 0x1001c4fc
// "%d,%d,%d"
// STRING: TOWN 0x1001c508
// "font:\""
// STRING: TOWN 0x1001c514
// "%d,%d"
// STRING: TOWN 0x1001c51c
// "txt:\""
// STRING: TOWN 0x1001c528
// "dx:"
// STRING: TOWN 0x1001c530
// "%d"
// STRING: TOWN 0x1001c534
// "dy:"
// STRING: TOWN 0x1001c53c
// "%d"
// STRING: TOWN 0x1001c540
// "xo:"
// STRING: TOWN 0x1001c544
// "yo:"
// STRING: TOWN 0x1001c548
// "xl:"
// STRING: TOWN 0x1001c54c
// "yl:"
// STRING: TOWN 0x1001c550
// "xr:"
// STRING: TOWN 0x1001c554
// "yr:"
// STRING: TOWN 0x1001c558
// "rgb:\""
// STRING: TOWN 0x1001c560
// "%d,%d,%d"
// STRING: TOWN 0x1001c56c
// "rgbfont:\""
// STRING: TOWN 0x1001c578
// "%d,%d,%d"
// STRING: TOWN 0x1001c584
// "%d"
// STRING: TOWN 0x1001c588
// "%d"
// STRING: TOWN 0x1001c58c
// "font:\""
// STRING: TOWN 0x1001c598
// "%d,%d"
// STRING: TOWN 0x1001c5a0
// "file:\""
// STRING: TOWN 0x1001c5ac
// "%s%s.tga"
// STRING: TOWN 0x1001c5b8
// "type:"
// STRING: TOWN 0x1001c5c4
// "%d"
// STRING: TOWN 0x1001c5c8
// "txt1:\""
// STRING: TOWN 0x1001c5d4
// "txt:\""
// STRING: TOWN 0x1001c5e0
// "A%sA"
// STRING: TOWN 0x1001c5e8
// "%s"
// STRING: TOWN 0x1001c5ec
// "dx:"
// STRING: TOWN 0x1001c5f0
// "%d"
// STRING: TOWN 0x1001c5f4
// "dy:"
// STRING: TOWN 0x1001c5f8
// "%d"
// STRING: TOWN 0x1001c5fc
// "run:\""
// STRING: TOWN 0x1001c608
// "rgbn:\""
// STRING: TOWN 0x1001c610
// "%d,%d,%d"
// STRING: TOWN 0x1001c61c
// "rgba:\""
// STRING: TOWN 0x1001c624
// "%d,%d,%d"
// STRING: TOWN 0x1001c630
// "rgbd:\""
// STRING: TOWN 0x1001c638
// "%d,%d,%d"
// STRING: TOWN 0x1001c644
// "rgbi:\""
// STRING: TOWN 0x1001c64c
// "%d,%d,%d"
// STRING: TOWN 0x1001c658
// "rgbfont:\""
// STRING: TOWN 0x1001c664
// "%d,%d,%d"
// STRING: TOWN 0x1001c670
// "%s"
// STRING: TOWN 0x1001c674
// "%s"
// STRING: TOWN 0x1001c678
// "%d,%d,%d,%d,%d,%d,%d,%d"
// STRING: TOWN 0x1001c690
// "Abelard"
// STRING: TOWN 0x1001c698
// "Yon"
// STRING: TOWN 0x1001c69c
// "Tancrede"
// STRING: TOWN 0x1001c6a8
// "Varocher"
// STRING: TOWN 0x1001c6b4
// "Jean"
// STRING: TOWN 0x1001c6bc
// "Eustache"
// STRING: TOWN 0x1001c6c8
// "Begon"
// STRING: TOWN 0x1001c6d0
// "Fouqueret"
// STRING: TOWN 0x1001c6dc
// "Fromondin"
// STRING: TOWN 0x1001c6e8
// "Richard"
// STRING: TOWN 0x1001c6f0
// "Mainet"
// STRING: TOWN 0x1001c6f8
// "Beaudonnier"
// STRING: TOWN 0x1001c704
// "Brantome"
// STRING: TOWN 0x1001c710
// "Huidemar"
// STRING: TOWN 0x1001c71c
// "Richard"
// STRING: TOWN 0x1001c724
// "Robert"
// STRING: TOWN 0x1001c72c
// "Turpin"
// STRING: TOWN 0x1001c734
// "Galien"
// STRING: TOWN 0x1001c73c
// "Gaidon"
// STRING: TOWN 0x1001c744
// "Fiebras"
// STRING: TOWN 0x1001c74c
// "Ayol"
// STRING: TOWN 0x1001c754
// " Bourbonne"
// STRING: TOWN 0x1001c760
// " Choisi"
// STRING: TOWN 0x1001c768
// " Coligny"
// STRING: TOWN 0x1001c774
// " Ibelin"
// STRING: TOWN 0x1001c77c
// " Bracieux"
// STRING: TOWN 0x1001c788
// " Brienne"
// STRING: TOWN 0x1001c794
// " Choisi"
// STRING: TOWN 0x1001c79c
// " Colemi"
// STRING: TOWN 0x1001c7a4
// " Coligny"
// STRING: TOWN 0x1001c7b0
// " Cornaut"
// STRING: TOWN 0x1001c7bc
// " Cressonsacq"
// STRING: TOWN 0x1001c7cc
// " Fontaines"
// STRING: TOWN 0x1001c7d8
// " Frouville"
// STRING: TOWN 0x1001c7e4
// " Fuligny"
// STRING: TOWN 0x1001c7f0
// " Ham"
// STRING: TOWN 0x1001c7f8
// " Heumont"
// STRING: TOWN 0x1001c804
// " Houdain"
// STRING: TOWN 0x1001c810
// " Ibelin"
// STRING: TOWN 0x1001c818
// " Jenlain"
// STRING: TOWN 0x1001c824
// " Joinville"
// STRING: TOWN 0x1001c830
// " Jouy"
// STRING: TOWN 0x1001c838
// "background"
// STRING: TOWN 0x1001c844
// "Trade"
// STRING: TOWN 0x1001c84c
// "vignette_desc"
// STRING: TOWN 0x1001c85c
// "Common"
// STRING: TOWN 0x1001c864
// "vignette_main"
// STRING: TOWN 0x1001c874
// "Common"
// STRING: TOWN 0x1001c87c
// "vignette2"
// STRING: TOWN 0x1001c888
// "Trade"
// STRING: TOWN 0x1001c890
// "vignette3"
// STRING: TOWN 0x1001c89c
// "Trade"
// STRING: TOWN 0x1001c8a4
// "lb_WOnboard"
// STRING: TOWN 0x1001c8b0
// "Trade"
// STRING: TOWN 0x1001c8b8
// "lb_WAllowed"
// STRING: TOWN 0x1001c8c4
// "Trade"
// STRING: TOWN 0x1001c8cc
// "lb_Exit"
// STRING: TOWN 0x1001c8d4
// "Trade"
// STRING: TOWN 0x1001c8dc
// "lb_Sell"
// STRING: TOWN 0x1001c8e4
// "Trade"
// STRING: TOWN 0x1001c8ec
// "lb_All"
// STRING: TOWN 0x1001c8f4
// "Trade"
// STRING: TOWN 0x1001c8fc
// "lb_Buy"
// STRING: TOWN 0x1001c904
// "Trade"
// STRING: TOWN 0x1001c90c
// "lb_SCancel"
// STRING: TOWN 0x1001c918
// "Trade"
// STRING: TOWN 0x1001c920
// "lb_BCancel"
// STRING: TOWN 0x1001c92c
// "Trade"
// STRING: TOWN 0x1001c934
// "lb_Left"
// STRING: TOWN 0x1001c93c
// "Trade"
// STRING: TOWN 0x1001c944
// "lb_Right"
// STRING: TOWN 0x1001c950
// "Trade"
// STRING: TOWN 0x1001c958
// "lb_TovarUp"
// STRING: TOWN 0x1001c964
// "Trade"
// STRING: TOWN 0x1001c96c
// "lb_TovarDown"
// STRING: TOWN 0x1001c97c
// "Trade"
// STRING: TOWN 0x1001c984
// "lb_TovarUp1"
// STRING: TOWN 0x1001c990
// "Trade"
// STRING: TOWN 0x1001c998
// "lb_TovarDown1"
// STRING: TOWN 0x1001c9a8
// "Trade"
// STRING: TOWN 0x1001c9b0
// "lb_PrevShip"
// STRING: TOWN 0x1001c9bc
// "Trade"
// STRING: TOWN 0x1001c9c4
// "lb_NextShip"
// STRING: TOWN 0x1001c9d0
// "Trade"
// STRING: TOWN 0x1001c9d8
// "lb_DescUp"
// STRING: TOWN 0x1001c9e4
// "Trade"
// STRING: TOWN 0x1001c9ec
// "lb_DescDown"
// STRING: TOWN 0x1001c9f8
// "Trade"
// STRING: TOWN 0x1001ca00
// "title%d"
// STRING: TOWN 0x1001ca08
// "Trade"
// STRING: TOWN 0x1001ca10
// "EditTitle"
// STRING: TOWN 0x1001ca1c
// "Common"
// STRING: TOWN 0x1001ca24
// "TitleTxt"
// STRING: TOWN 0x1001ca30
// "Trade"
// STRING: TOWN 0x1001ca38
// "EditHelp"
// STRING: TOWN 0x1001ca44
// "Common"
// STRING: TOWN 0x1001ca4c
// "EditDesc"
// STRING: TOWN 0x1001ca58
// "Trade"
// STRING: TOWN 0x1001ca60
// "EditChars"
// STRING: TOWN 0x1001ca6c
// "Trade"
// STRING: TOWN 0x1001ca74
// "ramka"
// STRING: TOWN 0x1001ca7c
// "Trade"
// STRING: TOWN 0x1001ca84
// "rect_tovar"
// STRING: TOWN 0x1001ca90
// "Trade"
// STRING: TOWN 0x1001ca98
// "ramka_tavern"
// STRING: TOWN 0x1001caa8
// "Trade"
// STRING: TOWN 0x1001cab0
// "ramka_ship"
// STRING: TOWN 0x1001cabc
// "Trade"
// STRING: TOWN 0x1001cac4
// "EditShipTovars"
// STRING: TOWN 0x1001cad4
// "Trade"
// STRING: TOWN 0x1001cadc
// "EditShopTovars"
// STRING: TOWN 0x1001caec
// "Trade"
// STRING: TOWN 0x1001caf4
// "%d"
// STRING: TOWN 0x1001caf8
// "p_ShipTovarName"
// STRING: TOWN 0x1001cb08
// "Trade"
// STRING: TOWN 0x1001cb10
// "%d"
// STRING: TOWN 0x1001cb14
// "p_ShipPrice"
// STRING: TOWN 0x1001cb20
// "Trade"
// STRING: TOWN 0x1001cb28
// "%d"
// STRING: TOWN 0x1001cb2c
// "p_ShipOnBoard"
// STRING: TOWN 0x1001cb3c
// "Trade"
// STRING: TOWN 0x1001cb44
// "%d"
// STRING: TOWN 0x1001cb48
// "p_ShopStore"
// STRING: TOWN 0x1001cb54
// "Trade"
// STRING: TOWN 0x1001cb5c
// "%d"
// STRING: TOWN 0x1001cb60
// "p_ShopBuyPrice"
// STRING: TOWN 0x1001cb70
// "Trade"
// STRING: TOWN 0x1001cb78
// "%d"
// STRING: TOWN 0x1001cb7c
// "p_ShopBalance"
// STRING: TOWN 0x1001cb8c
// "Trade"
// STRING: TOWN 0x1001cb94
// "#t_TradeMoney#"
// STRING: TOWN 0x1001cba4
// "scroll_tovar"
// STRING: TOWN 0x1001cbb4
// "Trade"
// STRING: TOWN 0x1001cbbc
// "s_Weight"
// STRING: TOWN 0x1001cbc8
// "Trade"
// STRING: TOWN 0x1001cbd0
// "s_Capacity"
// STRING: TOWN 0x1001cbdc
// "Trade"
// STRING: TOWN 0x1001cbe4
// "s_Money"
// STRING: TOWN 0x1001cbec
// "Trade"
// STRING: TOWN 0x1001cbf4
// "s_Quant"
// STRING: TOWN 0x1001cbfc
// "Trade"
// STRING: TOWN 0x1001cc04
// "s_Sum"
// STRING: TOWN 0x1001cc0c
// "Trade"
// STRING: TOWN 0x1001cc14
// "s_Cost"
// STRING: TOWN 0x1001cc1c
// "Trade"
// STRING: TOWN 0x1001cc24
// "s_Quantity"
// STRING: TOWN 0x1001cc30
// "Trade"
// STRING: TOWN 0x1001cc38
// "EditShipName"
// STRING: TOWN 0x1001cc48
// "Trade"
// STRING: TOWN 0x1001cc50
// "EditShopName"
// STRING: TOWN 0x1001cc60
// "Trade"
// STRING: TOWN 0x1001cc68
// "rect_0"
// STRING: TOWN 0x1001cc70
// "Trade"
// STRING: TOWN 0x1001cc78
// "rect_1"
// STRING: TOWN 0x1001cc80
// "Trade"
// STRING: TOWN 0x1001cc88
// "rect_2"
// STRING: TOWN 0x1001cc90
// "Trade"
// STRING: TOWN 0x1001cc98
// "t_%d"
// STRING: TOWN 0x1001cca0
// "Trade"
// STRING: TOWN 0x1001cca8
// "#TradeExporting#"
// STRING: TOWN 0x1001ccbc
// "#TradeImporting#"
// STRING: TOWN 0x1001ccd0
// "RESOURCE\\IMAGES\\GOODS\\ISLANDS\\%s.gst"
// STRING: TOWN 0x1001ccf8
// "r"
// STRING: TOWN 0x1001ccfc
// "RESOURCE\\WORLDS\\goods.idf"
// STRING: TOWN 0x1001cd18
// "name"
// STRING: TOWN 0x1001cd20
// "filename"
// STRING: TOWN 0x1001cd2c
// "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.txt"
// STRING: TOWN 0x1001cd54
// "GOODS\\GOODS\\%s64.tga"
// STRING: TOWN 0x1001cd6c
// "%d"
// STRING: TOWN 0x1001cd70
// "class"
// STRING: TOWN 0x1001cd78
// "%d"
// STRING: TOWN 0x1001cd7c
// "type"
// STRING: TOWN 0x1001cd84
// "%d,%d,%d,%d,%d"
// STRING: TOWN 0x1001cd94
// "params"
// STRING: TOWN 0x1001cd9c
// "%d"
// STRING: TOWN 0x1001cda0
// "weight"
// STRING: TOWN 0x1001cda8
// "RESOURCE\\TEXTS\\%s\\GOODS\\GOODS\\%s.nme"
// STRING: TOWN 0x1001cdd0
// "%d"
// STRING: TOWN 0x1001cdd4
// "price"
// STRING: TOWN 0x1001cddc
// "RESOURCE\\WORLDS\\islands_x.idf"
// STRING: TOWN 0x1001cdfc
// "name"
// STRING: TOWN 0x1001ce04
// "type"
// STRING: TOWN 0x1001ce0c
// "name"
// STRING: TOWN 0x1001ce14
// "RESOURCE\\TEXTS\\%s\\GOODS\\ISLANDS\\%s.nme"
// STRING: TOWN 0x1001ce3c
// "%s"
// STRING: TOWN 0x1001ce40
// "WICKED"
// STRING: TOWN 0x1001ce48
// "%d"
// STRING: TOWN 0x1001ce4c
// "%d"
// STRING: TOWN 0x1001ce50
// "%d"
// STRING: TOWN 0x1001ce54
// "%d"
// STRING: TOWN 0x1001ce58
// "012345"
// STRING: TOWN 0x1001ce60
// "%d"
// STRING: TOWN 0x1001ce64
// "%d"
// STRING: TOWN 0x1001ce68
// "%s"
// STRING: TOWN 0x1001ce6c
// "%d"
// STRING: TOWN 0x1001ce70
// "%d"
// STRING: TOWN 0x1001ce74
// "money"
// STRING: TOWN 0x1001ce7c
// "click"
// STRING: TOWN 0x1001ce84
// "money"
// STRING: TOWN 0x1001ce8c
// "click"
// STRING: TOWN 0x1001ce94
// "sell"
// STRING: TOWN 0x1001ce9c
// "buy"
// STRING: TOWN 0x1001cea0
// "%s"
// STRING: TOWN 0x1001cea4
// "ABCD"
// STRING: TOWN 0x1001ceac
// "%s"
// STRING: TOWN 0x1001ceb0
// "click"
// STRING: TOWN 0x1001ceb8
// "ABCD"
// STRING: TOWN 0x1001cec0
// ".,;:\"'()^%$!?<>&"
// STRING: TOWN 0x1001ced4
// "%d"
// STRING: TOWN 0x1001cedc
// "RESOURCE\\TEXTS\\%s\\INI\\interface.ini"
// STRING: TOWN 0x1001cf08
// "main"
// STRING: TOWN 0x1001cf14
// "#%s#"
// STRING: TOWN 0x1001cf1c
// "#%s#"
// STRING: TOWN 0x1001cf4c
// "%d,%d,%d,%d"
// STRING: TOWN 0x1001cf58
// "%d,%d,%d,%d,%s"
// STRING: TOWN 0x1001cf68
// "%d,%d"
// STRING: TOWN 0x1001cf70
// "ERROR: Newfont - API || API2D == NULL\n"
// STRING: TOWN 0x1001cf98
// "RESOURCE\\INI\\"
// STRING: TOWN 0x1001cfa8
// "fonts.ini"
// STRING: TOWN 0x1001cfb4
// "%f,%d,%d,%s"
// STRING: TOWN 0x1001cfc0
// "seadogs"
// STRING: TOWN 0x1001cff4
// "r"
// STRING: TOWN 0x1001cffc
// "%s%s"
// STRING: TOWN 0x1001d004
// "%s%s"
// STRING: TOWN 0x1001d00c
// "rb"
// STRING: TOWN 0x1001d010
// "w+b"

// Module globals.
// STRING: TOWN 0x1001b228
// "%f"
// STRING: TOWN 0x1001b238
// "%f"
// STRING: TOWN 0x1001b34c
// "%f"
// STRING: TOWN 0x1001c05c
// "+"
// STRING: TOWN 0x1001c0c4
// " "
// GLOBAL: TOWN 0x1001c160
dword g_requestedScreen;
// GLOBAL: TOWN 0x1001c164
int g_faceImage;
// GLOBAL: TOWN 0x1001c168
dword g_shipIndex;
// STRING: TOWN 0x1001c3ec
// ","
// STRING: TOWN 0x1001c3f8
// ","
// STRING: TOWN 0x1001c404
// ","
// STRING: TOWN 0x1001c410
// ","
// STRING: TOWN 0x1001c41c
// ","
// STRING: TOWN 0x1001c428
// ","
// STRING: TOWN 0x1001c438
// ","
// STRING: TOWN 0x1001c44c
// "\""
// STRING: TOWN 0x1001c46c
// "\""
// STRING: TOWN 0x1001c478
// "\""
// STRING: TOWN 0x1001c49c
// ","
// STRING: TOWN 0x1001c4b0
// ","
// STRING: TOWN 0x1001c4c0
// ","
// STRING: TOWN 0x1001c4cc
// "\""
// STRING: TOWN 0x1001c4d8
// "\""
// STRING: TOWN 0x1001c510
// ","
// STRING: TOWN 0x1001c524
// "\""
// STRING: TOWN 0x1001c52c
// "\""
// STRING: TOWN 0x1001c538
// "\""
// STRING: TOWN 0x1001c594
// ","
// STRING: TOWN 0x1001c5a8
// "\""
// STRING: TOWN 0x1001c5c0
// ","
// STRING: TOWN 0x1001c5d0
// "\""
// STRING: TOWN 0x1001c5dc
// "\""
// STRING: TOWN 0x1001c604
// "\""
// STRING: TOWN 0x1001cf00
// "#"
// GLOBAL: TOWN 0x1001cf04
char g_templateDelimiter;
// STRING: TOWN 0x1001cf10
// "#"
// STRING: TOWN 0x1001cf24
// "@"
// GLOBAL: TOWN 0x1001cf28
char g_appDelimiter;
// STRING: TOWN 0x1001cf2c
// "@"
// GLOBAL: TOWN 0x1001cfc8
dword g_draggedSurface;
// GLOBAL: TOWN 0x1001cfcc
dword g_dragOffsetX;
// GLOBAL: TOWN 0x1001cfd0
dword g_dragOffsetY;
// GLOBAL: TOWN 0x1001cfd4
float g_scaleX;
// GLOBAL: TOWN 0x1001cfd8
float g_scaleY;
// GLOBAL: TOWN 0x1001cfdc
int g_currentSurface;
// GLOBAL: TOWN 0x1001cff8
char g_assetDelimiter;
// GLOBAL: TOWN 0x1001d030
dword dword_1001D030;
// GLOBAL: TOWN 0x1001d06e
char g_strSpace[2];
// GLOBAL: TOWN 0x1001dbc0
char g_emptyWeaponPrefix[4];
// GLOBAL: TOWN 0x1001dbc4
char g_emptyShipName[4];
// GLOBAL: TOWN 0x1001dbc8
char g_emptyShipImagePrefix[4];
// GLOBAL: TOWN 0x1001dbcc
char g_emptyIslandTitle[4];
// GLOBAL: TOWN 0x1001dbd0
char g_emptyHullText[4];
// GLOBAL: TOWN 0x1001dbd4
char g_emptyRigText[4];
// GLOBAL: TOWN 0x1001dbd8
char g_emptyBuyText[4];
// GLOBAL: TOWN 0x1001dbdc
char g_emptyHullSumText[4];
// GLOBAL: TOWN 0x1001dbe0
char g_emptyRigSumText[4];
// GLOBAL: TOWN 0x1001dbe4
char g_minusSign[4];
// GLOBAL: TOWN 0x1001dbe8
void * g_fleetShips[8];
// GLOBAL: TOWN 0x1001dc08
dword g_screenLeft;
// GLOBAL: TOWN 0x1001dc0c
dword g_screenTop;
// GLOBAL: TOWN 0x1001dc10
dword g_screenRight;
// GLOBAL: TOWN 0x1001dc14
dword g_screenBottom;
// GLOBAL: TOWN 0x1001dc18
dword g_priceModifier;
// GLOBAL: TOWN 0x1001dc1c
dword g_transparentOverlay;
// GLOBAL: TOWN 0x1001dc20
UI_MANAGER g_uiManager;
// GLOBAL: TOWN 0x1001dc70
dword g_whiteOverlayImage;
// GLOBAL: TOWN 0x1001dc74
dword g_tradeSkillBonus;
// GLOBAL: TOWN 0x1001dc78
WORLD_DATA * g_worldData;
// GLOBAL: TOWN 0x1001dc7c
char g_pathPrefix[4096];
// GLOBAL: TOWN 0x1001ec7c
dword g_fleetCount;
// GLOBAL: TOWN 0x1001ed90
dword g_activeScreen;
// GLOBAL: TOWN 0x1001ed94
dword g_frameImages[32][8];
// GLOBAL: TOWN 0x1001f194
float g_uiScaleX;
// GLOBAL: TOWN 0x1001f1d8
float g_uiScaleY;
// GLOBAL: TOWN 0x1001f1dc
dword g_decorImages[10][8];
// GLOBAL: TOWN 0x1001f31c
int g_mainSurface;
// GLOBAL: TOWN 0x1001f320
dword g_sliderImages[3];
// GLOBAL: TOWN 0x1001f32c
dword g_unk_1F32C[2];
// GLOBAL: TOWN 0x1001f334
dword g_scrollUpNormal;
// GLOBAL: TOWN 0x1001f338
dword g_scrollUpHot;
// GLOBAL: TOWN 0x1001f33c
dword g_scrollUpDown;
// GLOBAL: TOWN 0x1001f348
dword g_scrollDownNormal;
// GLOBAL: TOWN 0x1001f34c
dword g_scrollDownHot;
// GLOBAL: TOWN 0x1001f350
dword g_scrollDownDown;
// GLOBAL: TOWN 0x1001f35c
ENGINE_CONFIG * g_gameInfo;
// GLOBAL: TOWN 0x1001f360
UI_WINDOW_BASE * g_screenWindows[32];
// GLOBAL: TOWN 0x1001f504
LOCALIZED_PATH * g_townPath;
// GLOBAL: TOWN 0x1001f508
VAPI * g_api;
// GLOBAL: TOWN 0x1001f50c
VAPI_DISPATCH_OBJECT * g_dispatch;
// GLOBAL: TOWN 0x1001f510
API2D * g_api2d;
// GLOBAL: TOWN 0x1001f514
SOUND_API * g_soundApi;
// GLOBAL: TOWN 0x1001f518
dword g_screenSwitchPending;
// GLOBAL: TOWN 0x1001f51c
dword g_regionFlags;
// GLOBAL: TOWN 0x1001f524
dword g_lastFrameDelta;
// GLOBAL: TOWN 0x1001f528
dword g_regionEntry;
// GLOBAL: TOWN 0x1001f52c
void * g_tradeWindow;
// GLOBAL: TOWN 0x1001f530
FONT * g_townFont;
// GLOBAL: TOWN 0x1001f534
void * g_shipyardWindow;
// GLOBAL: TOWN 0x1001f538
void * g_dialogWindow;
// GLOBAL: TOWN 0x1001f53c
void * g_playerShip;
// GLOBAL: TOWN 0x1001f540
void * g_selectedShip;
// GLOBAL: TOWN 0x1001f544
int * g_goldPtr;
// GLOBAL: TOWN 0x1001f548
int * g_shipRankNumPtr;
// GLOBAL: TOWN 0x1001f54c
void * g_crewCurPtr;
// GLOBAL: TOWN 0x1001f550
dword g_unk_1F550;
// GLOBAL: TOWN 0x1001f554
dword g_framesPerSecond;
// GLOBAL: TOWN 0x1001f558
dword g_secondAccumulator;
// GLOBAL: TOWN 0x1001f55c
dword g_frameCounter;
// GLOBAL: TOWN 0x1001f560
char g_emptyPathDir[4];
// GLOBAL: TOWN 0x1001f564
char g_emptyFramePrefix[4];
// GLOBAL: TOWN 0x1001f568
char g_emptyDecorPrefix[4];
// GLOBAL: TOWN 0x1001f56c
char g_emptyCharsText[4];
// GLOBAL: TOWN 0x1001f570
char g_emptyGoodsPrefix[4];
// GLOBAL: TOWN 0x1001f574
char g_emptyTitleText[4];
// GLOBAL: TOWN 0x1001f578
char g_emptyShipNameText[4];
// GLOBAL: TOWN 0x1001f57c
char g_emptyShopNameText[4];
// GLOBAL: TOWN 0x1001f580
dword g_twn2dDispatch;
// GLOBAL: TOWN 0x1001f584
dword g_twn2dApi;
// GLOBAL: TOWN 0x1001f588
dword g_twn2dApi2d;
// GLOBAL: TOWN 0x1001f58c
dword g_twn2dSound;
// GLOBAL: TOWN 0x1001f594
char g_templateDefault[4];
// GLOBAL: TOWN 0x1001f598
char g_readKeyDefault[4];
// GLOBAL: TOWN 0x1001f59c
char g_getKeyDefault[4];
// GLOBAL: TOWN 0x1001f5a0
dword g_blendPixel0;
// GLOBAL: TOWN 0x1001f5a4
dword g_srcPitch;
// GLOBAL: TOWN 0x1001f5a8
dword g_blendGreenMask;
// GLOBAL: TOWN 0x1001f5ac
dword g_dstPitch;
// GLOBAL: TOWN 0x1001f5b0
dword g_blendWidth;
// GLOBAL: TOWN 0x1001f5c8
dword g_blendPixel1;
// GLOBAL: TOWN 0x1001f5d0
dword g_blendHeight;
// GLOBAL: TOWN 0x1001f5d4
dword g_blendCol;
// GLOBAL: TOWN 0x1001f5d8
byte g_blendShift[4];
// GLOBAL: TOWN 0x1001f5dc
dword g_blendRow;
// GLOBAL: TOWN 0x1001f5e0
dword g_blendFillColor;
// GLOBAL: TOWN 0x1001f5e4
char g_fontLanguage[4];
// GLOBAL: TOWN 0x1001f5e8
char g_surfacePathCache[0x400][128];
// GLOBAL: TOWN 0x1003f5e8
dword g_trackedSurfaces[0x400];
// GLOBAL: TOWN 0x100405e8
dword g_trackedSurfaceCount;
// GLOBAL: TOWN 0x10041cf4
API2D * g_renderer;
// GLOBAL: TOWN 0x10041cf8
word g_pathPrefixWordA;
// GLOBAL: TOWN 0x10041cfc
word g_pathPrefixWordB;
// GLOBAL: TOWN 0x100432B4
void * __pRawDllMain;

// Module functions.

// FUNCTION: TOWN 0x10001000 SYMBOL
// ?Init@Entity@@UAEHPAX@Z

// FUNCTION: TOWN 0x10001010 SYMBOL
// ?CreateState@Entity@@UAEKKK@Z

// FUNCTION: TOWN 0x10001020 SYMBOL
// ?LoadState@Entity@@UAEKK@Z

// FUNCTION: TOWN 0x10001030 SYMBOL
// ?ProcessMessage@Entity@@UAEJKKK@Z

// FUNCTION: TOWN 0x10001040 SYMBOL
// ??_GEntity@@UAEPAXI@Z

// FUNCTION: TOWN 0x10001060 SYMBOL
// ??0IDF@@QAE@XZ

// FUNCTION: TOWN 0x100010b0 SYMBOL
// ??_GIDF@@UAEPAXI@Z

// FUNCTION: TOWN 0x10001130 SYMBOL
// ??1IDF@@UAE@XZ

// FUNCTION: TOWN 0x100011a0 SYMBOL
// ?Open@IDF@@UAEHPBD@Z

// FUNCTION: TOWN 0x10001270 SYMBOL
// ?Close@IDF@@QAEXXZ

// FUNCTION: TOWN 0x100012d0 SYMBOL
// ?LoadIndex@IDF@@QAEHXZ

// FUNCTION: TOWN 0x100013a0 SYMBOL
// ?LoadRecord@IDF@@QAEHH@Z

// FUNCTION: TOWN 0x10001580 SYMBOL
// ?FindRecord@IDF@@QAEHPBD0@Z

// FUNCTION: TOWN 0x10001600 SYMBOL
// ?FindField@IDF@@QAEPBDHPBD@Z

// FUNCTION: TOWN 0x10001670 SYMBOL
// ??0UI_DIALOG_WINDOW@@QAE@XZ

// FUNCTION: TOWN 0x100016c0 SYMBOL
// ?AlwaysOne@UI_WINDOW_BASE@@UAEHXZ

// FUNCTION: TOWN 0x100016d0 SYMBOL
// ?NoopArg@UI_WINDOW_BASE@@UAEXH@Z

// FUNCTION: TOWN 0x100016e0 SYMBOL
// ?Noop@UI_WINDOW_BASE@@UAEXXZ

// FUNCTION: TOWN 0x100016f0 SYMBOL
// ??1UI_DIALOG_WINDOW@@QAE@XZ

// FUNCTION: TOWN 0x10001730 SYMBOL
// ?Create@UI_DIALOG_WINDOW@@UAEXXZ

// FUNCTION: TOWN 0x10001920 SYMBOL
// ?Show@UI_DIALOG_WINDOW@@UAEXXZ

// FUNCTION: TOWN 0x10001980 SYMBOL
// ?Activate@UI_DIALOG_WINDOW@@UAEHXZ

// FUNCTION: TOWN 0x10001990 SYMBOL
// ?Update@UI_DIALOG_WINDOW@@UAEHXZ

// FUNCTION: TOWN 0x10001a20 SYMBOL
// ?MouseMove@UI_DIALOG_WINDOW@@UAEHH@Z

// FUNCTION: TOWN 0x10001a60 SYMBOL
// ?OnNotify@UI_DIALOG_WINDOW@@UAEHPAX@Z

// FUNCTION: TOWN 0x10001a70 SYMBOL
// ?Input@UI_DIALOG_WINDOW@@UAEHHHH@Z

// FUNCTION: TOWN 0x10001c40 SYMBOL
// ?OpenDialog@UI_DIALOG_WINDOW@@QAEXHPADHHH@Z

// FUNCTION: TOWN 0x10001f50 SYMBOL
// ?TWN_WindowButtonNotify@@YIXPAVCButton@@PAVUI_DIALOG_WINDOW@@@Z

// FUNCTION: TOWN 0x10002070 SYMBOL
// ?TWN_WindowEditNotify@@YIXPAVCEdit@@PAVUI_DIALOG_WINDOW@@@Z

// FUNCTION: TOWN 0x100021c0 SYMBOL
// ?FleetRemove@PLAYER@@QAEHPAV1@@Z

// FUNCTION: TOWN 0x10002220 SYMBOL
// ?UpdateExperience@PLAYER@@QAEHH@Z

// FUNCTION: TOWN 0x10002380 SYMBOL
// ?FleetAssign@PLAYER@@QAEHPAV1@@Z

// FUNCTION: TOWN 0x10002400 SYMBOL
// ?GetSkill@PLAYER@@QAEHH@Z

// FUNCTION: TOWN 0x10002460 SYMBOL
// ??0WORLD_DATA@@QAE@XZ

// FUNCTION: TOWN 0x100024a0 SYMBOL
// ??1WORLD_DATA@@QAE@XZ

// FUNCTION: TOWN 0x100024b0 SYMBOL
// ?LoadShips@WORLD_DATA@@QAEHXZ

// FUNCTION: TOWN 0x10002c10 SYMBOL
// ?LoadCannons@WORLD_DATA@@QAEHXZ

// FUNCTION: TOWN 0x10002f70 SYMBOL
// ?LoadNations@WORLD_DATA@@QAEHXZ

// FUNCTION: TOWN 0x100030f0 SYMBOL
// ?LoadOfficers@WORLD_DATA@@QAEHXZ

// FUNCTION: TOWN 0x10003470 SYMBOL
// ?LoadItems@WORLD_DATA@@QAEHXZ

// FUNCTION: TOWN 0x100035e0 SYMBOL
// ?FindShip@WORLD_DATA@@QAEHPBD@Z

// FUNCTION: TOWN 0x10003640 SYMBOL
// ?FindIsland@WORLD_DATA@@QAEHPBD@Z

// FUNCTION: TOWN 0x100036a0 SYMBOL
// ?LoadSkills@WORLD_DATA@@QAEHXZ

// FUNCTION: TOWN 0x100038e0 SYMBOL
// ?LoadIslands@WORLD_DATA@@QAEHXZ

// FUNCTION: TOWN 0x10003c10 SYMBOL
// ?CheckAll@WORLD_DATA@@QAEXXZ

// FUNCTION: TOWN 0x10003ca0 SYMBOL
// ??0TWN_SHIPYARD@@QAE@XZ

// FUNCTION: TOWN 0x10003ce0 SYMBOL
// ??1TWN_SHIPYARD@@QAE@XZ

// FUNCTION: TOWN 0x10003d10 SYMBOL
// ?Create@TWN_SHIPYARD@@UAEXXZ

// FUNCTION: TOWN 0x10004cb0 SYMBOL
// ?Activate@TWN_SHIPYARD@@UAEHXZ

// FUNCTION: TOWN 0x10004cc0 SYMBOL
// ?Show@TWN_SHIPYARD@@UAEXXZ

// FUNCTION: TOWN 0x10005270 SYMBOL
// ?GetRigPercent@TWN_SHIPYARD@@QAEMXZ

// FUNCTION: TOWN 0x10005310 SYMBOL
// ?UpdateCost@TWN_SHIPYARD@@QAEXXZ

// FUNCTION: TOWN 0x10005600 SYMBOL
// ?Update@TWN_SHIPYARD@@UAEHXZ

// FUNCTION: TOWN 0x100056c0 SYMBOL
// ?UpdateMode@TWN_SHIPYARD@@QAEXH@Z

// FUNCTION: TOWN 0x10005c00 SYMBOL
// ?SelectItem@TWN_SHIPYARD@@QAEXH@Z

// FUNCTION: TOWN 0x10005f10 SYMBOL
// ?UpdateWeaponDisplay@TWN_SHIPYARD@@QAEXXZ

// FUNCTION: TOWN 0x10006120 SYMBOL
// ?UpdateInfo@TWN_SHIPYARD@@QAEXXZ

// FUNCTION: TOWN 0x10006830 SYMBOL
// ?MouseMove@TWN_SHIPYARD@@UAEHH@Z

// FUNCTION: TOWN 0x100068f0 SYMBOL
// ?OnNotify@TWN_SHIPYARD@@UAEHPAX@Z

// FUNCTION: TOWN 0x10006940 SYMBOL
// ?Input@TWN_SHIPYARD@@UAEHHHH@Z

// FUNCTION: TOWN 0x10006ba0 SYMBOL
// ?ApplyRepair@TWN_SHIPYARD@@QAEXXZ

// FUNCTION: TOWN 0x10006e10 SYMBOL
// ?SelectShip@TWN_SHIPYARD@@QAEHH@Z

// FUNCTION: TOWN 0x10006fa0 SYMBOL
// ?TWN_ShipyardButtonNotify@@YIXPAVCButton@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x10007710 SYMBOL
// ?TWN_ShipyardEditNotify@@YIXPAVCEdit@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x10007860 SYMBOL
// ?TWN_ShipyardEditBuyNotify@@YIXPAVCEdit@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x100079a0 SYMBOL
// ?TWN_ShipyardShipSelectNotify@@YIXPAVCEdit@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x10007a00 SYMBOL
// ?TWN_ShipyardSumNotify@@YIXPAVCEdit@@PAVTWN_SHIPYARD@@@Z

// FUNCTION: TOWN 0x10007b00 SYMBOL
// ?TWN_ShipyardDialogCallback@@YIHHH@Z

// FUNCTION: TOWN 0x10007b90 SYMBOL
// ?CreateEntity@@YAPAVEntity@@PAD@Z

// FUNCTION: TOWN 0x10007bb0 SYMBOL
// ??_GTOWN@@UAEPAXI@Z

// FUNCTION: TOWN 0x10007bd0
// $E4

// FUNCTION: TOWN 0x10007bf0
// $E2

// FUNCTION: TOWN 0x10007c00 SYMBOL
// ??1TOWN@@UAE@XZ

// FUNCTION: TOWN 0x10007cc0 SYMBOL
// ?Init@TOWN@@UAEHPAX@Z

// FUNCTION: TOWN 0x10008220 SYMBOL
// ?TWN_SyncLayoutRect@@YIHPBD0H@Z

// FUNCTION: TOWN 0x100082c0 SYMBOL
// ?TWN_FillRect@@YIXHHHHHHPAUtagRECT@@@Z

// FUNCTION: TOWN 0x10008320 SYMBOL
// ?TWN_LoadLayoutRect@@YIXPBD0HHHHPAUtagRECT@@@Z

// FUNCTION: TOWN 0x10008410 SYMBOL
// ?TWN_SwitchScreen@@YIHH@Z

// FUNCTION: TOWN 0x10008460 SYMBOL
// ?Execute@TOWN@@UAEJK@Z

// FUNCTION: TOWN 0x100087d0 SYMBOL
// ?Realize@TOWN@@UAEJKJ@Z

// FUNCTION: TOWN 0x10008850 SYMBOL
// ?ProcessMessage@TOWN@@UAEJPAE@Z

// FUNCTION: TOWN 0x100089c0 SYMBOL
// ?ProcessMessage@TOWN@@UAEJKKK@Z

// FUNCTION: TOWN 0x100089f0 SYMBOL
// ?TWN_LayoutPositions@@YIHPBDPAUtagRECT@@PAH2@Z

// FUNCTION: TOWN 0x10008c20 SYMBOL
// ?TWN_ParseFormat@@YIHPBD0HPAX@Z

// FUNCTION: TOWN 0x10009030 SYMBOL
// ?TWN_CreateText@@YIHPBD0HHHHPAVUI_2D@@@Z

// FUNCTION: TOWN 0x100093b0 SYMBOL
// ?TWN_ParseFormatEx@@YIHPBD0HPAXHHHH@Z

// FUNCTION: TOWN 0x10009880 SYMBOL
// ?TWN_CreateButton@@YIHPBD0HHHHHHPAXPAVUI_2D@@@Z

// FUNCTION: TOWN 0x1000a050 SYMBOL
// ?TWN_DrawTextBlock@@YIHPAVCEdit@@PAVUI_DIALOG_WINDOW@@@Z

// FUNCTION: TOWN 0x1000a420 SYMBOL
// ?TWN_CreateTextBox@@YIHPBD0PAXPAVUI_2D@@H1HH@Z

// FUNCTION: TOWN 0x1000a6c0 SYMBOL
// ?TWN_FindShipIndex@@YIHPAVPLAYER@@@Z

// FUNCTION: TOWN 0x1000a720 SYMBOL
// ??0TWN_TRADE@@QAE@XZ

// FUNCTION: TOWN 0x1000a770 SYMBOL
// ?Activate@TWN_TRADE@@UAEHXZ

// FUNCTION: TOWN 0x1000a780 SYMBOL
// ??1TWN_TRADE@@QAE@XZ

// FUNCTION: TOWN 0x1000a7c0 SYMBOL
// ?Create@TWN_TRADE@@UAEXXZ

// FUNCTION: TOWN 0x1000b2e0 SYMBOL
// ?GenerateGoods@TWN_TRADE@@QAEXHHHH@Z

// FUNCTION: TOWN 0x1000bb60 SYMBOL
// ?Show@TWN_TRADE@@UAEXXZ

// FUNCTION: TOWN 0x1000bdb0 SYMBOL
// ?Update@TWN_TRADE@@UAEHXZ

// FUNCTION: TOWN 0x1000be20 SYMBOL
// ?BuildGoodsOverlay@TWN_TRADE@@QAEXXZ

// FUNCTION: TOWN 0x1000c070 SYMBOL
// ?DrawRowAdjust@TWN_TRADE@@QAEXHH@Z

// FUNCTION: TOWN 0x1000c270 SYMBOL
// ?CalcShipWeight@TWN_TRADE@@QAEHXZ

// FUNCTION: TOWN 0x1000c350 SYMBOL
// ?DrawGoodsRows@TWN_TRADE@@QAEXXZ

// FUNCTION: TOWN 0x1000c5b0 SYMBOL
// ?DrawTradeInfo@TWN_TRADE@@QAEXXZ

// FUNCTION: TOWN 0x1000c7f0 SYMBOL
// ?MouseMove@TWN_TRADE@@UAEHH@Z

// FUNCTION: TOWN 0x1000c960 SYMBOL
// ?OnNotify@TWN_TRADE@@UAEHPAX@Z

// FUNCTION: TOWN 0x1000c9b0 SYMBOL
// ?Input@TWN_TRADE@@UAEHHHH@Z

// FUNCTION: TOWN 0x1000ccb0 SYMBOL
// ?ResetTradeMode@TWN_TRADE@@QAEXH@Z

// FUNCTION: TOWN 0x1000cdb0 SYMBOL
// ?ChangeQuantity@TWN_TRADE@@QAEXH@Z

// FUNCTION: TOWN 0x1000cfc0 SYMBOL
// ?TwnTradeButtonNotify@@YIXPAVCButton@@PAVTWN_TRADE@@@Z

// FUNCTION: TOWN 0x1000d5c0 SYMBOL
// ?TwnTradeTextDraw@@YIXPAVCEdit@@PAVTWN_TRADE@@@Z

// FUNCTION: TOWN 0x1000d720 SYMBOL
// ?SelectGoodsRow@TWN_TRADE@@QAEHH@Z

// FUNCTION: TOWN 0x1000d7d0 SYMBOL
// ?TwnTradeEditNotify@@YIHPAVCEdit@@PAVTWN_TRADE@@@Z

// FUNCTION: TOWN 0x1000d820 SYMBOL
// ??0CControl@@QAE@XZ

// FUNCTION: TOWN 0x1000d870 SYMBOL
// ?SetTitle@CControl@@UAEXPBD@Z

// FUNCTION: TOWN 0x1000d8b0 SYMBOL
// ?ProcessMessage@CControl@@UAEKPAHKKK@Z

// FUNCTION: TOWN 0x1000d8c0 SYMBOL
// ?SetEnabled@CControl@@UAEXK@Z

// FUNCTION: TOWN 0x1000d8d0 SYMBOL
// ?PointInRect@CControl@@UAEKPAH0@Z

// FUNCTION: TOWN 0x1000d910 SYMBOL
// ?SetWidth@CControl@@UAEKK@Z

// FUNCTION: TOWN 0x1000d920 SYMBOL
// ?OffsetRect@CControl@@UAEKHH@Z

// FUNCTION: TOWN 0x1000d960 SYMBOL
// ??0CButton@@QAE@PAVAPI2D@@@Z

// FUNCTION: TOWN 0x1000d9d0 SYMBOL
// ?Setup@CButton@@QAEHKPAUtagRECT@@KKP6IXPAXK@ZK@Z

// FUNCTION: TOWN 0x1000da20 SYMBOL
// ?Update@CButton@@UAEXXZ

// FUNCTION: TOWN 0x1000da60 SYMBOL
// ?SetState@CButton@@QAEXH@Z

// FUNCTION: TOWN 0x1000da80 SYMBOL
// ?SetEnabledState@CButton@@QAEXH@Z

// FUNCTION: TOWN 0x1000dad0 SYMBOL
// ?SetEnabled@CButton@@UAEXK@Z

// FUNCTION: TOWN 0x1000db00 SYMBOL
// ?PointInRect@CButton@@UAEKPAH0@Z

// FUNCTION: TOWN 0x1000db10 SYMBOL
// ?ProcessMessage@CButton@@UAEKPAHKKK@Z

// FUNCTION: TOWN 0x1000de60 SYMBOL
// ??0CEdit@@QAE@XZ

// FUNCTION: TOWN 0x1000de90 SYMBOL
// ??1CControl@@QAE@XZ

// FUNCTION: TOWN 0x1000dea0 SYMBOL
// ?Setup@CEdit@@QAEHKPAUtagRECT@@PBDHKP6IXPAXK@ZK@Z

// FUNCTION: TOWN 0x1000dff0 SYMBOL
// ?SetLineHeight@CEdit@@QAEHH@Z

// FUNCTION: TOWN 0x1000e010 SYMBOL
// ?Layout@CEdit@@QAEHHPBDH@Z

// FUNCTION: TOWN 0x1000e200 SYMBOL
// ?SetText@CEdit@@QAEXPBD@Z

// FUNCTION: TOWN 0x1000e280 SYMBOL
// ?Update@CEdit@@UAEXXZ

// FUNCTION: TOWN 0x1000e3d0 SYMBOL
// ?SetEnabled@CEdit@@UAEXK@Z

// FUNCTION: TOWN 0x1000e3f0 SYMBOL
// ?InputChar@CEdit@@QAEHI@Z

// FUNCTION: TOWN 0x1000e4f0 SYMBOL
// ?HandleKey@CEdit@@QAEXH@Z

// FUNCTION: TOWN 0x1000e710 SYMBOL
// ?OnNotify@CEdit@@UAEXXZ

// FUNCTION: TOWN 0x1000e740 SYMBOL
// ?ProcessMessage@CEdit@@UAEKPAHKKK@Z

// FUNCTION: TOWN 0x1000e910 SYMBOL
// ?TWN_FindToken@@YIPBDPBD0@Z

// FUNCTION: TOWN 0x1000e9d0 SYMBOL
// ??1UI_MANAGER@@QAE@XZ

// FUNCTION: TOWN 0x1000e9e0 SYMBOL
// ??0LOCALIZED_PATH@@QAE@PBD00@Z

// FUNCTION: TOWN 0x1000eac0 SYMBOL
// ?ResolveTemplate@LOCALIZED_PATH@@QAEXPAD@Z

// FUNCTION: TOWN 0x1000ec40 SYMBOL
// ?ResolveKey@LOCALIZED_PATH@@QAEXPADPBD@Z

// FUNCTION: TOWN 0x1000ec70 SYMBOL
// ?ResolveApp@LOCALIZED_PATH@@QAEXPBDPAD@Z

// FUNCTION: TOWN 0x1000eee0 SYMBOL
// ?ReadKey@LOCALIZED_PATH@@QAEXPBD0PAD@Z

// FUNCTION: TOWN 0x1000eff0 SYMBOL
// ?GetKey@LOCALIZED_PATH@@QAEPADPBD0@Z

// FUNCTION: TOWN 0x1000f110 SYMBOL
// ?GetKey@LOCALIZED_PATH@@QAEXPBD0PAD@Z

// FUNCTION: TOWN 0x1000f270 SYMBOL
// ?GetText@LOCALIZED_PATH@@QAEXPAD@Z

// FUNCTION: TOWN 0x1000f300 SYMBOL
// ?GetRectKey@LOCALIZED_PATH@@QAEXPBD0PAHMM@Z

// FUNCTION: TOWN 0x1000f4a0 SYMBOL
// ?GetIntList@LOCALIZED_PATH@@QAEXPBD0PAHH@Z

// FUNCTION: TOWN 0x1000f600 SYMBOL
// ??0UI_2D@@QAE@PAVVAPI@@PAX@Z

// FUNCTION: TOWN 0x1000f6a0 SYMBOL
// ??1UI_2D@@QAE@XZ

// FUNCTION: TOWN 0x1000f700 SYMBOL
// ?SetViewport@UI_2D@@QAEXHH@Z

// FUNCTION: TOWN 0x1000f720 SYMBOL
// ?CreateButton@UI_2D@@QAEPAVCButton@@HPAUtagRECT@@HHP6IXPAXK@ZK@Z

// FUNCTION: TOWN 0x1000f7c0 SYMBOL
// ?CreateTextPanel@UI_2D@@QAEPAVCEdit@@HPAUtagRECT@@PAVFONT@@PBDHHP6IXPAXK@ZK@Z

// FUNCTION: TOWN 0x1000f860 SYMBOL
// ?CreateEditBox@UI_2D@@QAEPAVCScrollBar@@HPAUtagRECT@@HP6IXPAXK@ZK@Z

// FUNCTION: TOWN 0x1000f900 SYMBOL
// ?AttachEditBoxButtons@UI_2D@@QAEXPAVCScrollBar@@PAUtagRECT@@1HH@Z

// FUNCTION: TOWN 0x1000fa80 SYMBOL
// ?Reset@UI_2D@@QAEHXZ

// FUNCTION: TOWN 0x1000fae0 SYMBOL
// ?SetModal@UI_2D@@QAEHH@Z

// FUNCTION: TOWN 0x1000fba0 SYMBOL
// ?ProcessEvent@UI_2D@@QAEHPAUtagPOINT@@HHH@Z

// FUNCTION: TOWN 0x1000ffe0 SYMBOL
// ?BlendSurfaces@FONT@@QAEXHH@Z

// FUNCTION: TOWN 0x10010280 SYMBOL
// ?ClipBlit@FONT@@QAEXHPAUtagRECT@@0@Z

// FUNCTION: TOWN 0x100103c0 SYMBOL
// ??0FONT@@QAE@PAVVAPI@@PAVAPI2D@@@Z

// FUNCTION: TOWN 0x100104b0 SYMBOL
// ??1FONT@@QAE@XZ

// FUNCTION: TOWN 0x10010530 SYMBOL
// ?GetFont@FONT@@QAEHPADH@Z

// FUNCTION: TOWN 0x10010790 SYMBOL
// ?TWN_DrawText@@YAJPAVFONT@@PADHHHHHHKPBDZZ

// FUNCTION: TOWN 0x10010b90 SYMBOL
// ?MeasureText@FONT@@QAEPAHPADHHPBDPAH2@Z

// FUNCTION: TOWN 0x10010c50 SYMBOL
// ?GetFontId@FONT@@QAEHPBDH@Z

// FUNCTION: TOWN 0x10010c70 SYMBOL
// ?MeasureFont@FONT@@QAEPAHHPBDPAH1@Z

// FUNCTION: TOWN 0x10010d20 SYMBOL
// ?Reset@CScrollBar@@QAEHXZ

// FUNCTION: TOWN 0x10010d40 SYMBOL
// ??0CScrollBar@@QAE@XZ

// FUNCTION: TOWN 0x10010d60 SYMBOL
// ?Setup@CScrollBar@@QAEHHPAUtagRECT@@HP6IXPAXK@ZK@Z

// FUNCTION: TOWN 0x10010df0 SYMBOL
// ?SetEnabled@CScrollBar@@UAEXK@Z

// FUNCTION: TOWN 0x10010e00 SYMBOL
// ?UpdateScrollBar@CScrollBar@@QAEXXZ

// FUNCTION: TOWN 0x10010f20 SYMBOL
// ?SetPageSize@CScrollBar@@QAEXH@Z

// FUNCTION: TOWN 0x10010f40 SYMBOL
// ?SetScrollPos@CScrollBar@@QAEXH@Z

// FUNCTION: TOWN 0x10010fc0 SYMBOL
// ?SetScrollRange@CScrollBar@@QAEXHHH@Z

// FUNCTION: TOWN 0x10011020 SYMBOL
// ?ProcessMessage@CScrollBar@@UAEKPAHKKK@Z

// FUNCTION: TOWN 0x10011030 SYMBOL
// ?TWN_RegisterApi2D@@YIHPAVAPI2D@@@Z

// FUNCTION: TOWN 0x10011050 SYMBOL
// ?TWN_SetCurrentSurface@@YIXK@Z

// FUNCTION: TOWN 0x10011060 SYMBOL
// ?TWN_SetScale@@YGXMM@Z

// FUNCTION: TOWN 0x10011080 SYMBOL
// ?TWN_FileExists@@YIHPBD@Z

// FUNCTION: TOWN 0x100110b0 SYMBOL
// ?TWN_BlitBackground@@YAHXZ

// FUNCTION: TOWN 0x10011140 SYMBOL
// ?TWN_ScaleRect@@YIXPAUtagRECT@@@Z

// FUNCTION: TOWN 0x10011190 SYMBOL
// ?TWN_GetCursor@@YIHPAUtagPOINT@@@Z

// FUNCTION: TOWN 0x100111a0 SYMBOL
// ?TWN_LoadImageVariant@@YIHPBD00@Z

// FUNCTION: TOWN 0x10011240 SYMBOL
// ?TWN_ReleaseSurfaces@@YAXXZ

// FUNCTION: TOWN 0x100112a0 SYMBOL
// ?TWN_CreateSurface@@YIHPAUtagRECT@@@Z

// FUNCTION: TOWN 0x100112d0 SYMBOL
// ?TWN_CreateImage@@YIHPBD0@Z

// FUNCTION: TOWN 0x10011380 SYMBOL
// ?TWN_LoadImage@@YIHPBD0@Z

// FUNCTION: TOWN 0x100114d0 SYMBOL
// ?TWN_ReadFile@@YIXPBDPAXI@Z

// FUNCTION: TOWN 0x10011520 SYMBOL
// ?TWN_SplitToken@@YIPBDPBDPAD0@Z

// FUNCTION: TOWN 0x10011580 SYMBOL
// ?TWN_ClipScreenRects@@YIXPAUtagRECT@@0@Z

// FUNCTION: TOWN 0x100116d0 SYMBOL
// ?TWN_ClipRects@@YIXPAUtagRECT@@00@Z

// FUNCTION: TOWN 0x10011850 SYMBOL
// ?TWN_Blit@@YIXHHHH@Z

// FUNCTION: TOWN 0x100118e0 SYMBOL
// ?TWN_BlitImage@@YIXHHHHH@Z

// FUNCTION: TOWN 0x10011970 SYMBOL
// ?TWN_BlitRect@@YIXHHPAUtagRECT@@H@Z

// FUNCTION: TOWN 0x100119d0 SYMBOL
// ?TWN_BlitRectOffset@@YIXHHPAUtagRECT@@HHH@Z

// FUNCTION: TOWN 0x10011a40 SYMBOL
// ?TWN_BlitImageRect@@YIXHHPAUtagRECT@@HHH@Z

// FUNCTION: TOWN 0x10011ac0 SYMBOL
// ?TWN_BlitScaled@@YIXHHPAUtagRECT@@HHH@Z

// FUNCTION: TOWN 0x10011b60 SYMBOL
// ?TWN_BlitRects@@YIXHHPAUtagRECT@@0H@Z

// FUNCTION: TOWN 0x10011ba0 SYMBOL
// ??0UI_MANAGER@@QAE@XZ

// FUNCTION: TOWN 0x10011bc0 SYMBOL
// ?Add@UI_MANAGER@@QAEXPAX@Z

// FUNCTION: TOWN 0x10011c40 SYMBOL
// ?Remove@UI_MANAGER@@QAEHPAX@Z

// FUNCTION: TOWN 0x10011cc0 SYMBOL
// ?Update@UI_MANAGER@@QAEHXZ

// FUNCTION: TOWN 0x10011da0 SYMBOL
// ?MouseMove@UI_MANAGER@@QAEHH@Z

// FUNCTION: TOWN 0x10011e70 SYMBOL
// ?Notify@UI_MANAGER@@QAEHPAX@Z

// FUNCTION: TOWN 0x10011eb0 SYMBOL
// ?BringToFront@UI_MANAGER@@QAEXH@Z

// FUNCTION: TOWN 0x10011f20 SYMBOL
// ?Dispatch@UI_MANAGER@@QAEHHHH@Z

// LIBRARY: TOWN 0x10012414 SYMBOL
// _srand

// Module vtables.

// VTABLE: TOWN 0x1001a100
class Entity {};

// VTABLE: TOWN 0x1001a124
class IDF {};

// VTABLE: TOWN 0x1001a12c
class UI_DIALOG_WINDOW {};

// VTABLE: TOWN 0x1001a168
class TWN_SHIPYARD {};

// VTABLE: TOWN 0x1001a1cc
class TOWN {};

// VTABLE: TOWN 0x1001a214
class TWN_TRADE {};

// VTABLE: TOWN 0x1001a254
class CControl {};

// VTABLE: TOWN 0x1001a274
class CButton {};

// VTABLE: TOWN 0x1001a294
class CEdit {};

// VTABLE: TOWN 0x1001a2b4
class CScrollBar {};

// Library (CRT) functions after the module code range.

// LIBRARY: TOWN 0x10012150 SYMBOL
// ??3@YAXPAX@Z

// LIBRARY: TOWN 0x1001215b SYMBOL
// __fpmath

// LIBRARY: TOWN 0x10012172 SYMBOL
// nullsub_5

// LIBRARY: TOWN 0x10012173 SYMBOL
// __cfltcvt_init

// LIBRARY: TOWN 0x100121ab SYMBOL
// _free

// LIBRARY: TOWN 0x100121da SYMBOL
// _malloc

// LIBRARY: TOWN 0x100121ec SYMBOL
// __nh_malloc

// LIBRARY: TOWN 0x10012218 SYMBOL
// __heap_alloc

// LIBRARY: TOWN 0x1001224e SYMBOL
// ??2@YAPAXI@Z

// LIBRARY: TOWN 0x1001225c SYMBOL
// __ftol

// LIBRARY: TOWN 0x10012290 SYMBOL
// _strncpy

// LIBRARY: TOWN 0x1001238e SYMBOL
// _sscanf

// LIBRARY: TOWN 0x100123c2 SYMBOL
// _sprintf

// LIBRARY: TOWN 0x1001241e SYMBOL
// _rand

// LIBRARY: TOWN 0x1001243c SYMBOL
// _fgets

// LIBRARY: TOWN 0x10012493 SYMBOL
// __fsopen

// LIBRARY: TOWN 0x100124b3 SYMBOL
// _fopen

// LIBRARY: TOWN 0x100124d0 SYMBOL
// __chkstk

// LIBRARY: TOWN 0x100124ff SYMBOL
// __onexit

// LIBRARY: TOWN 0x1001256c SYMBOL
// _atexit

// LIBRARY: TOWN 0x1001257e SYMBOL
// ___onexitinit

// LIBRARY: TOWN 0x100125b0 SYMBOL
// found_bx

// LIBRARY: TOWN 0x100125c0 SYMBOL
// _strchr

// LIBRARY: TOWN 0x100125c6 SYMBOL
// ___from_strstr_to_strchr

// LIBRARY: TOWN 0x10012680 SYMBOL
// _strncat

// LIBRARY: TOWN 0x100127a3 SYMBOL
// _vsprintf

// LIBRARY: TOWN 0x100127f4 SYMBOL
// _fclose

// LIBRARY: TOWN 0x1001284a SYMBOL
// _fread

// LIBRARY: TOWN 0x10012932 SYMBOL
// __CRT_INIT@12

// LIBRARY: TOWN 0x10012a87 SYMBOL
// __amsg_exit

// LIBRARY: TOWN 0x10012aba SYMBOL
// __setdefaultprecision

// LIBRARY: TOWN 0x10012acc SYMBOL
// __ms_p5_test_fdiv

// LIBRARY: TOWN 0x10012b0a SYMBOL
// __ms_p5_mp_test_fdiv

// LIBRARY: TOWN 0x10012b33 SYMBOL
// __forcdecpt

// LIBRARY: TOWN 0x10012b8d SYMBOL
// __cropzeros

// LIBRARY: TOWN 0x10012bdb SYMBOL
// __positive

// LIBRARY: TOWN 0x10012bf3 SYMBOL
// __fassign

// LIBRARY: TOWN 0x10012c31 SYMBOL
// __cftoe

// LIBRARY: TOWN 0x10012d35 SYMBOL
// __cftof

// LIBRARY: TOWN 0x10012e13 SYMBOL
// __cftog

// LIBRARY: TOWN 0x10012eae SYMBOL
// __cftoe_g

// LIBRARY: TOWN 0x10012ed5 SYMBOL
// __cftof_g

// LIBRARY: TOWN 0x10012ef8 SYMBOL
// __cfltcvt

// LIBRARY: TOWN 0x10012f49 SYMBOL
// __shift

// LIBRARY: TOWN 0x10012f6e SYMBOL
// __heap_init

// LIBRARY: TOWN 0x10012faa SYMBOL
// __heap_term

// LIBRARY: TOWN 0x1001301f SYMBOL
// ___sbh_heap_init

// LIBRARY: TOWN 0x1001305d SYMBOL
// ___sbh_find_block

// LIBRARY: TOWN 0x10013088 SYMBOL
// ___sbh_free_block

// LIBRARY: TOWN 0x100133b3 SYMBOL
// ___sbh_alloc_block

// LIBRARY: TOWN 0x100136bc SYMBOL
// ___sbh_alloc_new_region

// LIBRARY: TOWN 0x1001376d SYMBOL
// ___sbh_alloc_new_group

// LIBRARY: TOWN 0x10013868 SYMBOL
// ___sbh_resize_block

// LIBRARY: TOWN 0x10013b5e SYMBOL
// __callnewh

// LIBRARY: TOWN 0x10013b79 SYMBOL
// __isctype

// LIBRARY: TOWN 0x10013bf0 SYMBOL
// __allmul

// LIBRARY: TOWN 0x10013c30 SYMBOL
// _strlen

// LIBRARY: TOWN 0x10013cab SYMBOL
// __input

// LIBRARY: TOWN 0x100146d0 SYMBOL
// __hextodec

// LIBRARY: TOWN 0x10014707 SYMBOL
// _fgetc

// LIBRARY: TOWN 0x10014721 SYMBOL
// __un_inc

// LIBRARY: TOWN 0x10014738 SYMBOL
// __whiteout

// LIBRARY: TOWN 0x1001475c SYMBOL
// __flsbuf

// LIBRARY: TOWN 0x10014871 SYMBOL
// __output

// LIBRARY: TOWN 0x10014fb2 SYMBOL
// _write_char

// LIBRARY: TOWN 0x10014fe7 SYMBOL
// _write_multi_char

// LIBRARY: TOWN 0x10015018 SYMBOL
// _write_string

// LIBRARY: TOWN 0x10015050 SYMBOL
// _get_int_arg

// LIBRARY: TOWN 0x1001505d SYMBOL
// _get_int64_arg

// LIBRARY: TOWN 0x1001506d SYMBOL
// _get_short_arg

// LIBRARY: TOWN 0x1001507b SYMBOL
// __filbuf

// LIBRARY: TOWN 0x10015154 SYMBOL
// __openfile

// LIBRARY: TOWN 0x100152c4 SYMBOL
// __getstream

// LIBRARY: TOWN 0x1001533c SYMBOL
// _realloc

// LIBRARY: TOWN 0x1001545c SYMBOL
// __cinit

// LIBRARY: TOWN 0x10015489 SYMBOL
// __exit

// LIBRARY: TOWN 0x1001549a SYMBOL
// __cexit

// LIBRARY: TOWN 0x100154a9 SYMBOL
// _doexit

// LIBRARY: TOWN 0x10015542 SYMBOL
// __initterm

// LIBRARY: TOWN 0x1001555c SYMBOL
// __msize

// LIBRARY: TOWN 0x10015585 SYMBOL
// __close

// LIBRARY: TOWN 0x10015638 SYMBOL
// __freebuf

// LIBRARY: TOWN 0x10015663 SYMBOL
// _fflush

// LIBRARY: TOWN 0x1001569e SYMBOL
// __flush

// LIBRARY: TOWN 0x100156fa SYMBOL
// sub_100156FA

// LIBRARY: TOWN 0x10015703 SYMBOL
// _flsall

// LIBRARY: TOWN 0x10015770 SYMBOL
// __read

// LIBRARY: TOWN 0x10015970 SYMBOL
// _memcpy

// LIBRARY: TOWN 0x10015ca5 SYMBOL
// __write

// LIBRARY: TOWN 0x10015e52 SYMBOL
// __ioinit

// LIBRARY: TOWN 0x10015ffd SYMBOL
// __ioterm

// LIBRARY: TOWN 0x10016020 SYMBOL
// __setenvp

// LIBRARY: TOWN 0x100160d9 SYMBOL
// __setargv

// LIBRARY: TOWN 0x10016172 SYMBOL
// _parse_cmdline

// LIBRARY: TOWN 0x10016326 SYMBOL
// ___crtGetEnvironmentStringsA

// LIBRARY: TOWN 0x10016458 SYMBOL
// _DllMain@12

// LIBRARY: TOWN 0x10016478 SYMBOL
// __FF_MSGBANNER

// LIBRARY: TOWN 0x100164b1 SYMBOL
// __NMSG_WRITE

// LIBRARY: TOWN 0x10016604 SYMBOL
// __control87

// LIBRARY: TOWN 0x10016639 SYMBOL
// __controlfp

// LIBRARY: TOWN 0x1001664f SYMBOL
// __abstract_cw

// LIBRARY: TOWN 0x100166e1 SYMBOL
// __hw_cw

// LIBRARY: TOWN 0x1001676a SYMBOL
// _tolower

// LIBRARY: TOWN 0x10016835 SYMBOL
// __ZeroTail

// LIBRARY: TOWN 0x1001687e SYMBOL
// __IncMan

// LIBRARY: TOWN 0x100168d4 SYMBOL
// __RoundMan

// LIBRARY: TOWN 0x10016960 SYMBOL
// __CopyMan

// LIBRARY: TOWN 0x1001697b SYMBOL
// __FillZeroMan

// LIBRARY: TOWN 0x10016987 SYMBOL
// __IsZeroMan

// LIBRARY: TOWN 0x100169a2 SYMBOL
// __ShrMan

// LIBRARY: TOWN 0x10016a2f SYMBOL
// __ld12cvt

// LIBRARY: TOWN 0x10016b9b SYMBOL
// sub_10016B9B

// LIBRARY: TOWN 0x10016bb1 SYMBOL
// sub_10016BB1

// LIBRARY: TOWN 0x10016bc7 SYMBOL
// sub_10016BC7

// LIBRARY: TOWN 0x10016bf4 SYMBOL
// sub_10016BF4

// LIBRARY: TOWN 0x10016c30 SYMBOL
// _strcpy

// LIBRARY: TOWN 0x10016c40 SYMBOL
// _strcat

// LIBRARY: TOWN 0x10016d20 SYMBOL
// __fptostr

// LIBRARY: TOWN 0x10016d97 SYMBOL
// __fltout

// LIBRARY: TOWN 0x10016dfb SYMBOL
// ___dtold

// LIBRARY: TOWN 0x10016ec0 SYMBOL
// _memset

// LIBRARY: TOWN 0x10016f20 SYMBOL
// _memcpy_0

// LIBRARY: TOWN 0x10017255 SYMBOL
// __fptrap

// LIBRARY: TOWN 0x1001725c SYMBOL
// sub_1001725C

// LIBRARY: TOWN 0x1001725e SYMBOL
// ___crtGetStringTypeA

// LIBRARY: TOWN 0x100173a7 SYMBOL
// ___strgtold12

// LIBRARY: TOWN 0x10017878 SYMBOL
// _mbtowc

// LIBRARY: TOWN 0x10017940 SYMBOL
// _isspace

// LIBRARY: TOWN 0x10017970 SYMBOL
// __allshl

// LIBRARY: TOWN 0x1001798f SYMBOL
// _ungetc

// LIBRARY: TOWN 0x100179fd SYMBOL
// __lseek

// LIBRARY: TOWN 0x10017a97 SYMBOL
// __getbuf

// LIBRARY: TOWN 0x10017adb SYMBOL
// __isatty

// LIBRARY: TOWN 0x10017b01 SYMBOL
// ___initstdio

// LIBRARY: TOWN 0x10017ba6 SYMBOL
// ___endstdio

// LIBRARY: TOWN 0x10017bba SYMBOL
// _wctomb

// LIBRARY: TOWN 0x10017c30 SYMBOL
// __aulldiv

// LIBRARY: TOWN 0x10017ca0 SYMBOL
// __aullrem

// LIBRARY: TOWN 0x10017d15 SYMBOL
// __sopen

// LIBRARY: TOWN 0x10017fce SYMBOL
// __dosmaperr

// LIBRARY: TOWN 0x10018035 SYMBOL
// __alloc_osfhnd

// LIBRARY: TOWN 0x100180ca SYMBOL
// __set_osfhnd

// LIBRARY: TOWN 0x10018141 SYMBOL
// __free_osfhnd

// LIBRARY: TOWN 0x100181bb SYMBOL
// __get_osfhandle

// LIBRARY: TOWN 0x100181f8 SYMBOL
// __commit

// LIBRARY: TOWN 0x1001824f SYMBOL
// __setmbcp

// LIBRARY: TOWN 0x100183e8 SYMBOL
// _getSystemCP

// LIBRARY: TOWN 0x10018432 SYMBOL
// _CPtoLCID

// LIBRARY: TOWN 0x10018465 SYMBOL
// _setSBCS

// LIBRARY: TOWN 0x1001848e SYMBOL
// _setSBUpLow

// LIBRARY: TOWN 0x10018613 SYMBOL
// ___initmbctable

// LIBRARY: TOWN 0x1001862f SYMBOL
// ___crtMessageBoxA

// LIBRARY: TOWN 0x100186b8 SYMBOL
// ___crtLCMapStringA

// LIBRARY: TOWN 0x100188dc SYMBOL
// _strncnt

// LIBRARY: TOWN 0x10018907 SYMBOL
// ___addl

// LIBRARY: TOWN 0x10018928 SYMBOL
// ___add_12

// LIBRARY: TOWN 0x10018986 SYMBOL
// ___shl_12

// LIBRARY: TOWN 0x100189b4 SYMBOL
// ___shr_12

// LIBRARY: TOWN 0x100189e1 SYMBOL
// ___mtold12

// LIBRARY: TOWN 0x10018aa8 SYMBOL
// _$I10_OUTPUT

// LIBRARY: TOWN 0x10018d3c SYMBOL
// __global_unwind2

// LIBRARY: TOWN 0x10018d5c SYMBOL
// __unwind_handler

// LIBRARY: TOWN 0x10018d7e SYMBOL
// __local_unwind2

// LIBRARY: TOWN 0x10018de6 SYMBOL
// __abnormal_termination

// LIBRARY: TOWN 0x10018e09 SYMBOL
// __NLG_Notify1

// LIBRARY: TOWN 0x10018e12 SYMBOL
// __NLG_Notify

// LIBRARY: TOWN 0x10018e34 SYMBOL
// __except_handler3

// LIBRARY: TOWN 0x10018ef1 SYMBOL
// __seh_longjmp_unwind@4

// LIBRARY: TOWN 0x10018f0c SYMBOL
// ___ld12mul

// LIBRARY: TOWN 0x1001912c SYMBOL
// ___multtenpow12

// LIBRARY: TOWN 0x100191a8 SYMBOL
// _calloc

// LIBRARY: TOWN 0x10019225 SYMBOL
// __fcloseall

// LIBRARY: TOWN 0x1001927d SYMBOL
// __chsize

// LIBRARY: TOWN 0x100193c3 SYMBOL
// __setmode

// LIBRARY: TOWN 0x10019440 SYMBOL
// RtlUnwind

// LIBRARY: TOWN 0x10019450 SYMBOL
// __strcmpi

// LIBRARY: TOWN 0x100194dc SYMBOL
// __strlwr


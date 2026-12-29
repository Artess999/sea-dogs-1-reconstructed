#ifndef _STATUS_DATA_H_
#define _STATUS_DATA_H_

// Module string data, in reference order.
extern const char g_strLogCLogBookInit[17];                   // 0x1001d14c
extern const char g_strLogCLogBookStart[18];                  // 0x1001d160
extern const char g_strLogCLogBookSetCurrentQuest[39];        // 0x1001d174
extern const char g_strLogCLogBookLoadFile[35];               // 0x1001d19c
extern const char g_strLogCLogBookListPages[29];              // 0x1001d1c0
extern const char g_strLogCLogBookRealize[20];                // 0x1001d1e0
extern const char g_strLogCLogBookExecute[20];                // 0x1001d1f4
extern const char g_strLogCLogBookProcessMessage_0[40];       // 0x1001d208
extern const char g_strLogCLogBookProcessMessage[63];         // 0x1001d230
extern const char g_strLogCLogBookNewPage[30];                // 0x1001d270
extern const char g_strLogCLogBookButtonCallback[49];         // 0x1001d290
extern const char g_strLogCLogBookEditHelpCallback[49];       // 0x1001d2c4
extern const char g_strLogStatusInit[32];                     // 0x1001d32c
extern const char g_strLogStatusExecute[33];                  // 0x1001d34c
extern const char g_strLogStatusGetPlayer[20];                // 0x1001d370
extern const char g_strLogStatusGetIslandInfo[25];            // 0x1001d384
extern const char g_strLogStatusFillPartyList[25];            // 0x1001d3a0
extern const char g_strLogStatusRealize[53];                  // 0x1001d3bc
extern const char g_strLogStatusProcessMessage[38];           // 0x1001d3f4
extern const char g_strLogStatusProcessMessage_0[61];         // 0x1001d41c
extern const char g_strLogCSChestConstructor[19];             // 0x1001d4a4
extern const char g_strLogCSChestDestructor[20];              // 0x1001d4b8
extern const char g_strLogCSChestInit[21];                    // 0x1001d4cc
extern const char g_strLogCSChestStart[22];                   // 0x1001d4e4
extern const char g_strLogCSChestStop[21];                    // 0x1001d4fc
extern const char g_strLogCSChestRealize[24];                 // 0x1001d514
extern const char g_strLogCSChestExecute[39];                 // 0x1001d52c
extern const char g_strLogCSChestDrawInventory[30];           // 0x1001d554
extern const char g_strLogCSChestProcessMessage_0[44];        // 0x1001d574
extern const char g_strLogCSChestProcessMessage[67];          // 0x1001d5a0
extern const char g_strLogCSChestButtonCallback[53];          // 0x1001d5e4
extern const char g_strLogCSChestEditHelpCallback[53];        // 0x1001d61c
extern const char g_strLogCSChestEditLetterCallback[55];      // 0x1001d654
extern const char g_strLogCSChestNewInventorySelect[47];      // 0x1001d68c
extern const char g_strSprintf[8];                            // 0x1001d6bc
extern const char g_strLogLoadTextFromFile[41];               // 0x1001d6c4
extern const char g_strLogEditInvTextSetText[28];             // 0x1001d6f0
extern const char g_strLogEditInvTextClearCursor[27];         // 0x1001d70c
extern const char g_strLogCSChestEditInventoryCallback[58];   // 0x1001d728
extern const char g_strLogCSChestScrollTovar[51];             // 0x1001d764
extern const char g_strLogCSGoodsConstructor[19];             // 0x1001d7c4
extern const char g_strLogCSGoodsDestructor[20];              // 0x1001d7d8
extern const char g_strLogCSGoodsInit[21];                    // 0x1001d7ec
extern const char g_strLogCSGoodsStart[22];                   // 0x1001d804
extern const char g_strLogCSGoodsRealize[24];                 // 0x1001d81c
extern const char g_strLogCSGoodsCalculateVirtualWeight[39];  // 0x1001d834
extern const char g_strLogCSGoodsDrawTovars[27];              // 0x1001d85c
extern const char g_strLogCSGoodsExecute[39];                 // 0x1001d878
extern const char g_strLogCSGoodsProcessMessage_0[44];        // 0x1001d8a0
extern const char g_strLogCSGoodsProcessMessage[67];          // 0x1001d8cc
extern const char g_strLogCSGoodsButtonCallback[53];          // 0x1001d910
extern const char g_strLogCSGoodsEditHelpCallback[53];        // 0x1001d948
extern const char g_strLogCSGoodsScrollTovar[51];             // 0x1001d980
extern const char g_strLogCSGoodsNewTovarSelect[44];          // 0x1001d9b4
extern const char g_strLogCSGoodsIsDrawTovars[29];            // 0x1001d9e0
extern const char g_strLogCSGoodsEditShipTovarCallback[58];   // 0x1001da00
extern const char g_strLogCSShipConstructor[17];              // 0x1001da64
extern const char g_strLogCSShipDestructor[18];               // 0x1001da78
extern const char g_strLogCSShipInit[20];                     // 0x1001da8c
extern const char g_strLogCSShipStop[20];                     // 0x1001daa0
extern const char g_strLogCSShipStart[21];                    // 0x1001dab4
extern const char g_strLogCSShipDrawInfo[24];                 // 0x1001dacc
extern const char g_strLogCSShipRealize[23];                  // 0x1001dae4
extern const char g_strLogCSShipExecute[38];                  // 0x1001dafc
extern const char g_strLogCSShipProcessMessage_0[43];         // 0x1001db24
extern const char g_strLogCSShipProcessMessage[66];           // 0x1001db50
extern const char g_strLogCSShipButtonCallback[52];           // 0x1001db94
extern const char g_strLogCSShipEditHelpCallback[52];         // 0x1001dbc8
extern const char g_strLogCSShipEditShipNameCallback[56];     // 0x1001dbfc
extern const char g_strLogCSStuffInit[16];                    // 0x1001dc68
extern const char g_strLogCSStuffStart[17];                   // 0x1001dc78
extern const char g_strLogCSStuffGetSkillDefine[36];          // 0x1001dc8c
extern const char g_strLogCSStuffGetSkills[70];               // 0x1001dcb0
extern const char g_strLogCSStuffDrawSkills[22];              // 0x1001dcf8
extern const char g_strLogCSStuffAddOneSkillPoint[28];        // 0x1001dd10
extern const char g_strLogCSStuffDelOneSkillPoint[28];        // 0x1001dd2c
extern const char g_strLogCSStuffProcessOfficersOrder[32];    // 0x1001dd48
extern const char g_strLogCSStuffRealize[19];                 // 0x1001dd68
extern const char g_strLogCSStuffExecute[34];                 // 0x1001dd7c
extern const char g_strLogCSStuffProcessMessage_1[39];        // 0x1001dda0
extern const char g_strLogCSStuffFireCurrentOfficer[30];      // 0x1001ddc8
extern const char g_strLogCSStuffProcessMessage[62];          // 0x1001dde8
extern const char g_strLogCSStuffDrawCrew[20];                // 0x1001de28
extern const char g_strLogCSStuffCalculateVirtualMoney[33];   // 0x1001de3c
extern const char g_strLogCSStuffButtonCallback[48];          // 0x1001de60
extern const char g_strLogCSStuffEditHelpCallback[48];        // 0x1001de90
extern char g_playerTitle[14];                          // 0x10021938

#endif

// Additional single-character/short literals not listed by IDA.
extern char g_iniKeyDelim[2];       // 0x1002339c
extern char g_atKeyDelim[2];        // 0x100233c0

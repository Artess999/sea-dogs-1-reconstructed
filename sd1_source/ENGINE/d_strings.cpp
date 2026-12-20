// Module string data, reference address order.
// Byte contents are taken from ref/ENGINE.exe at the listed addresses.
#include "ENGINE_strings.h"

char aApiBaseConSend[96] =
    "API_BASE_CON::Send_Message(long _Message,long _Destination,long _Source,char *_Data_Format,...)";
char aEngineSpritelo[28] = "ENGINE::SpriteLock(long id)";
char aLongGeometryLo[47] = "long GEOMETRY::LoadFile(char *fname, long pos)";
char aDeleteentityLo[47] = "_DeleteEntity(long Id,BOOL free_entity_memory)";
char aLayerExecutese[42] = "LAYER::ExecuteServerMessage(BYTE* pMData)";
char aLayerProcessme[25] = "LAYER::ProcessMessages()";
char aLayerExecuteDw[32] = "LAYER::Execute(DWORD DeltaTime)";
char aLayerExecuteex[41] = "LAYER::ExecuteExclusive(DWORD DeltaTime)";
char aLayerExecuteno[38] = "LAYER::ExecuteNormal(DWORD DeltaTime)";
char aLayerProcessev[79] = "LAYER::ProcessEvent(long event_code,long event_data_size,BYTE* event_data_PTR)";
char aLayerLinkLongC[42] = "LAYER::Link(long child_id,long parent_id)";
char aLayerUnlinkLon[29] = "LAYER::Unlink(long child_id)";
char aLayerBuildChai[37] = "LAYER::Build_ChainList(long root_id)";
char aLayerFindrootL[31] = "LAYER::FindRoot(long child_id)";
char aLayerAddChainn[35] = "LAYER::Add_ChainNode(long root_id)";
char aRemovelightLon_0[38] = "RemoveLight(long Layer_code, long id)";
char aServerHardware[26] = "SERVER::HardwareRestart()";
char aServerRealize[18] = "SERVER::Realize()";
char aServerRealizeC[23] = "SERVER::Realize_Core()";
char aServerRealizeL[25] = "SERVER::Realize_Layers()";
char aServerProcesss[32] = "SERVER::ProcessSystemMessages()";
char aServerProcessm[26] = "SERVER::ProcessMessages()";
char aExclusiveentit[36] = "ExclusiveEntity->Execute(DeltaTime)";
char aServerExecuteL[34] = "SERVER::Execute(): Layers execute";
char aCsoundExecuteD[26] = "CSound.Execute(DeltaTime)";
char aEngineCreatete[39] = "ENGINE::CreateTexture(char * uni_name)";
char aEngineCreatete_0[35] = "ENGINE::CreateTexture(char *fname)";
char ProcName[26] = "IsProcessorFeaturePresent";
char ModuleName[9] = "KERNEL32";
char Source[6] = "e+000";
char aLoadingSpriteS[19] = "Loading sprite: %s";
char aLoadingSpriteE[43] = "Loading sprite: error -> zero name pointer";
char aCreatingSprite[27] = "Creating sprite: [%d x %d]";
char aCreatingSprite_0[44] = "Creating sprite: error -> zero rect pointer";
char aLoadingMusicS[18] = "Loading music: %s";
char aLoadingMusicEr[42] = "Loading music: error -> zero name pointer";
char aWindowWidth[13] = "WINDOW_WIDTH";
char aWindowHeight[14] = "WINDOW_HEIGHT";
char aWindowMode[12] = "WINDOW_MODE";
char aDdrawDevice[13] = "DDRAW_DEVICE";
char aAntialiasMode[15] = "ANTIALIAS_MODE";
char aFogMode[9] = "FOG_MODE";
char aSoundOn[9] = "SOUND_ON";
char aEngineIni_0[11] = "engine.ini";
char aDxinit_0[7] = "DxInit";
char aD3dOk[7] = "D3D_OK";
char aD3derrBadmajor[23] = "D3DERR_BADMAJORVERSION";
char aD3derrBadminor[23] = "D3DERR_BADMINORVERSION";
char aD3derrDeviceag[24] = "D3DERR_DEVICEAGGREGATED";
char aD3derrExecuteC[30] = "D3DERR_EXECUTE_CLIPPED_FAILED";
char aD3derrExecuteC_0[29] = "D3DERR_EXECUTE_CREATE_FAILED";
char aD3derrExecuteD[30] = "D3DERR_EXECUTE_DESTROY_FAILED";
char aD3derrExecuteF[22] = "D3DERR_EXECUTE_FAILED";
char aD3derrExecuteL[27] = "D3DERR_EXECUTE_LOCK_FAILED";
char aD3derrExecuteL_0[22] = "D3DERR_EXECUTE_LOCKED";
char aD3derrExecuteN[26] = "D3DERR_EXECUTE_NOT_LOCKED";
char aD3derrExecuteU[29] = "D3DERR_EXECUTE_UNLOCK_FAILED";
char aD3derrInitfail[18] = "D3DERR_INITFAILED";
char aD3derrInbegin[15] = "D3DERR_INBEGIN";
char aD3derrInvalidD[22] = "D3DERR_INVALID_DEVICE";
char aD3derrInvalidc[30] = "D3DERR_INVALIDCURRENTVIEWPORT";
char aD3derrInvalidp[22] = "D3DERR_INVALIDPALETTE";
char aD3derrInvalidp_0[28] = "D3DERR_INVALIDPRIMITIVETYPE";
char aD3derrInvalidr[26] = "D3DERR_INVALIDRAMPTEXTURE";
char aD3derrInvalidv[25] = "D3DERR_INVALIDVERTEXTYPE";
char aD3derrLightSet[24] = "D3DERR_LIGHT_SET_FAILED";
char aD3derrLighthas[24] = "D3DERR_LIGHTHASVIEWPORT";
char aD3derrLightnot[30] = "D3DERR_LIGHTNOTINTHISVIEWPORT";
char aD3derrMaterial[30] = "D3DERR_MATERIAL_CREATE_FAILED";
char aD3derrMaterial_0[31] = "D3DERR_MATERIAL_DESTROY_FAILED";
char aD3derrMaterial_1[31] = "D3DERR_MATERIAL_GETDATA_FAILED";
char aD3derrMaterial_2[31] = "D3DERR_MATERIAL_SETDATA_FAILED";
char aD3derrMatrixCr[28] = "D3DERR_MATRIX_CREATE_FAILED";
char aD3derrMatrixDe[29] = "D3DERR_MATRIX_DESTROY_FAILED";
char aD3derrMatrixGe[29] = "D3DERR_MATRIX_GETDATA_FAILED";
char aD3derrMatrixSe[29] = "D3DERR_MATRIX_SETDATA_FAILED";
char aD3derrNocurren[25] = "D3DERR_NOCURRENTVIEWPORT";
char aD3derrNotinbeg[18] = "D3DERR_NOTINBEGIN";
char aD3derrNoviewpo[19] = "D3DERR_NOVIEWPORTS";
char aD3derrSceneBeg[26] = "D3DERR_SCENE_BEGIN_FAILED";
char aD3derrSceneEnd[24] = "D3DERR_SCENE_END_FAILED";
char aD3derrSceneInS[22] = "D3DERR_SCENE_IN_SCENE";
char aD3derrSceneNot[26] = "D3DERR_SCENE_NOT_IN_SCENE";
char aD3derrSetviewp[30] = "D3DERR_SETVIEWPORTDATA_FAILED";
char aD3derrSurfacen[26] = "D3DERR_SURFACENOTINVIDMEM";
char aD3derrTextureB[23] = "D3DERR_TEXTURE_BADSIZE";
char aD3derrTextureC[29] = "D3DERR_TEXTURE_CREATE_FAILED";
char aD3derrTextureD[30] = "D3DERR_TEXTURE_DESTROY_FAILED";
char aD3derrTextureG[30] = "D3DERR_TEXTURE_GETSURF_FAILED";
char aD3derrTextureL[27] = "D3DERR_TEXTURE_LOAD_FAILED";
char aD3derrTextureL_0[27] = "D3DERR_TEXTURE_LOCK_FAILED";
char aD3derrTextureL_1[22] = "D3DERR_TEXTURE_LOCKED";
char aD3derrTextureN[26] = "D3DERR_TEXTURE_NO_SUPPORT";
char aD3derrTextureN_0[26] = "D3DERR_TEXTURE_NOT_LOCKED";
char aD3derrTextureS[27] = "D3DERR_TEXTURE_SWAP_FAILED";
char aD3derrTextureU[29] = "D3DERR_TEXTURE_UNLOCK_FAILED";
char aD3derrViewport[26] = "D3DERR_VIEWPORTDATANOTSET";
char aD3derrViewport_0[27] = "D3DERR_VIEWPORTHASNODEVICE";
char aD3derrZbuffNee[32] = "D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY";
char aD3derrZbuffNee_0[31] = "D3DERR_ZBUFF_NEEDS_VIDEOMEMORY";
char aUnknownError[14] = "UNKNOWN ERROR";
char aTheRequestComp[35] = "The request completed successfully";
char aTheObjectHasAl[40] = "The object has already been initialized";
char aADirectdrawcli[130] =
    "A DirectDrawClipper object is attached to a source surface that has passed into a call to the IDirectDrawSurface3::BltFast method";
char aASurfaceCannot[58] = "A surface cannot be attached to another requested surface";
char aASurfaceCannot_0[60] = "A surface cannot be detached from another requested surface";
char aWindowsCannotC[53] = "Windows cannot create any more device contexts (DCs)";
char aPrimaryAnd3DSu[88] = "Primary and 3-D surfaces, or surfaces that are implicitly created, cannot be duplicated";
char aAccessToThisSu[110] =
    "Access to this surface is refused because an attempt was made to lock the primary surface without DCI support";
char aAnAttemptToPag_0[125] =
    "An attempt to page lock a surface failed. Page lock will not work on a display-memory surface or an emulated primary surface";
char aAnAttemptToPag[129] =
    "An attempt to page unlock a surface failed. Page unlock will not work on a display-memory surface or an emulated primary surface";
char aAnAttemptWasMa_3[113] =
    "An attempt was made to set a clip list for a DirectDrawClipper object that is already monitoring a window handle";
char aNoSourceColorK[52] = "No source color key is specified for this operation";
char aNoSupportIsCur[34] = "No support is currently available";
char aADeviceContext[112] =
    "A device context (DC) has already been returned for this surface. Only one DC can be retrieved for each surface";
char aSurfacesCreate[97] =
    "Surfaces created by one direct draw device cannot be used directly by another direct draw device";
char aADirectdrawObj[87] = "A DirectDraw object representing this driver has already been created for this process";
char aAnExceptionWas[70] = "An exception was encountered while performing the requested operation";
char aAnAttemptWasMa_4[86] = "An attempt was made to set the cooperative level when it was already set to exclusive";
char aThereIsAnUndef[38] = "There is an undefined error condition";
char aTheHeightOfThe[81] = "The height of the provided rectangle is not a multiple of the required alignment";
char aTheDirectdrawC[139] =
    "The DirectDraw cooperative level window handle has already been set. It cannot be reset while the process has surfaces or palettes created";
char aDirectdrawIsPr[120] =
    "DirectDraw is prevented from restoring state because the DirectDraw cooperative level window handle has been subclassed";
char aTheSurfaceCann[75] = "The surface cannot be restored because it is an implicitly created surface";
char aThePrimarySurf[86] = "The primary surface creation request does not match with the existing primary surface";
char aOneOrMoreOfThe_0[81] = "One or more of the capability bits passed to the callback function are incorrect";
char aDirectdrawDoes_0[53] = "DirectDraw does not support the provided clip list. ";
char aTheGloballyUni[124] =
    "The globally unique identifier (GUID) passed to the DirectDrawCreate function is not a valid DirectDraw driver identifier. ";
char aDirectdrawDoes_1[49] = "DirectDraw does not support the requested mode. ";
char aDirectdrawRece[70] = "DirectDraw received a pointer that was an invalid DirectDraw object. ";
char aOneOrMoreOfThe[66] = "One or more of the parameters passed to the method are incorrect ";
char aThePixelFormat[44] = "The pixel format was invalid as specified. ";
char aThePositionOfT[68] = "The position of the overlay on the destination is no longer legal. ";
char aTheProvidedRec[37] = "The provided rectangle was invalid. ";
char aTheRequestedOp[91] = "The requested operation could not be performed because the surface was of the wrong type. ";
char aOneOrMoreSurfa[82] = "One or more surfaces are locked, causing the failure of the requested operation. ";
char aThereIsMoreDat[70] = "There is more data available than the specified buffer size can hold.";
char aNo3DHardwareOr[42] = "No 3-D hardware or emulation is present. ";
char aNoAlphaAcceler[105] =
    "No alpha acceleration hardware is present or available, causing the failure of the requested operation. ";
char aNoBlitterHardw[33] = "No blitter hardware is present. ";
char aNoClipListIsAv[28] = "No clip list is available. ";
char aNoDirectdrawcl[64] = "No DirectDrawClipper object is attached to the surface object. ";
char aTheOperationCa[99] =
    "The operation cannot be carried out because no color-conversion hardware is present or available. ";
char aTheSurfaceDoes[50] = "The surface does not currently have a color key. ";
char aTheOperationCa_0[105] =
    "The operation cannot be carried out because there is no hardware support for the destination color key. ";
char aACreateFunctio[96] =
    "A create function is called without the IDirectDraw2::SetCooperativeLevel method being called. ";
char aNoDcHasEverBee[47] = "No DC has ever been created for this surface. ";
char aNoDirectdrawRa[61] = "No DirectDraw raster operation (ROP) hardware is available. ";
char aHardwareOnlyDi[101] =
    "Hardware-only DirectDraw object creation is not possible; the driver does not support any hardware. ";
char aDirectdrawSupp[69] = "DirectDraw support is not possible with the current display driver. ";
char aSoftwareEmulat[38] = "Software emulation is not available. ";
char aTheOperationRe[114] =
    "The operation requires the application to have exclusive mode, but the application does not have exclusive mode. ";
char aFlippingVisibl[45] = "Flipping visible surfaces is not supported. ";
char aNoGdiIsPresent[20] = "No GDI is present. ";
char aClipperNotific[132] =
    "Clipper notification requires a window handle, or no window handle has been previously set as the cooperative level window handle. ";
char aTheOperationCa_8[105] =
    "The operation cannot be carried out because no mipmap texture mapping hardware is present or available. ";
char aTheOperationCa_1[92] =
    "The operation cannot be carried out because no mirroring hardware is present or available. ";
char aAnAttemptWasMa_5[115] =
    "An attempt was made to allocate non-local video memory from a device that does not support non-local video memory.";
char aTheDeviceDoesN[48] = "The device does not support optimized surfaces.";
char aTheIdirectdraw_0[178] =
    "The IDirectDrawSurface3::GetOverlayPosition method is called on an overlay that the IDirectDrawSurface3::UpdateOverlay method has not been called on to establish a destination. ";
char aTheOperationCa_2[90] =
    "The operation cannot be carried out because no overlay hardware is present or available. ";
char aNoPaletteObjec[48] = "No palette object is attached to this surface. ";
char aThereIsNoHardw[61] = "There is no hardware support for 16- or 256-color palettes. ";
char aTheOperationCa_3[111] =
    "The operation cannot be carried out because no appropriate raster operation hardware is present or available. ";
char aTheOperationCa_4[91] =
    "The operation cannot be carried out because no rotation hardware is present or available. ";
char aTheOperationCa_5[90] =
    "The operation cannot be carried out because there is no hardware support for stretching. ";
char aTheDirectdraws[125] =
    "The DirectDrawSurface object is not using a 4-bit color palette and the requested operation requires a 4-bit color palette. ";
char aTheDirectdraws_0[137] =
    "The DirectDrawSurface object is not using a 4-bit color index palette and the requested operation requires a 4-bit color index palette. ";
char aTheDirectdraws_1[127] =
    "The DirectDrawSurface object is not using an 8-bit color palette and the requested operation requires an 8-bit color palette. ";
char aAnOverlayCompo[59] = "An overlay component is called for a non-overlay surface. ";
char aTheOperationCa_6[98] =
    "The operation cannot be carried out because no texture-mapping hardware is present or available. ";
char aAnAttemptHasBe[68] = "An attempt has been made to flip a surface that cannot be flipped. ";
char aTheRequestedIt[35] = "The requested item was not found. ";
char aAnAttemptWasMa[135] =
    "An attempt was made to call an interface method of a DirectDraw object created by CoCreateInstance before the object was initialized. ";
char aTheSurfaceIsAn[83] = "The surface is an optimized surface, but it has not yet been allocated any memory.";
char aAnAttemptIsMad[61] = "An attempt is made to unlock a surface that was not locked. ";
char aAnAttemptIsMad_0[77] = "An attempt is made to page unlock a surface with no outstanding page locks. ";
char aTheSurfaceBein[56] = "The surface being used is not a palette-based surface. ";
char aTheOperationCa_7[118] =
    "The operation cannot be carried out because there is no hardware support for vertical blank synchronized operations. ";
char aTheOperationTo[166] =
    "The operation to create a z-buffer in display memory or to perform a blit using a z-buffer cannot be carried out because there is no hardware support for z-buffers. ";
char aTheOverlaySurf[125] =
    "The overlay surfaces cannot be z-layered based on the z-order because the hardware does not support z-ordering of overlays. ";
char aTheHardwareNee[77] = "The hardware needed for the requested operation has already been allocated. ";
char aDirectdrawDoes[66] = "DirectDraw does not have enough memory to perform the operation. ";
char aDirectdrawDoes_2[74] = "DirectDraw does not have enough display memory to perform the operation. ";
char aTheHardwareDoe[49] = "The hardware does not support clipped overlays. ";
char aAnAttemptWasMa_0[75] = "An attempt was made to have more than one color key active on an overlay. ";
char aTheIdirectdraw[83] = "The IDirectDrawSurface3::GetOverlayPosition method is called on a hidden overlay. ";
char aAccessToThisPa[84] = "Access to this palette is refused because the palette is locked by another thread. ";
char aThisProcessHas[53] = "This process has already created a primary surface. ";
char aTheRegionPasse[79] = "The region passed to the IDirectDrawClipper::GetClipList method is too small. ";
char aAnAttemptWasMa_1[93] =
    "An attempt was made to attach a surface to another surface to which it is already attached. ";
char aAnAttemptWasMa_2[105] =
    "An attempt was made to make a surface a dependency of another surface to which it is already dependent. ";
char aAccessToTheSur[83] = "Access to the surface is refused because the surface is locked by another thread. ";
char aAccessToTheSur_0[67] = "Access to the surface is refused because the surface is obscured. ";
char aAccessToTheSur_1[191] =
    "Access to the surface is refused because the surface memory is gone. The DirectDrawSurface object representing this surface should have the IDirectDrawSurface3::Restore method called on it. ";
char aTheRequestedSu[40] = "The requested surface is not attached. ";
char aTheHeightReque[50] = "The height requested by DirectDraw is too large. ";
char aTheSizeRequest[97] =
    "The size requested by DirectDraw is too large. However, the individual height and width are OK. ";
char aTheWidthReques[49] = "The width requested by DirectDraw is too large. ";
char aTheOperationIs[33] = "The operation is not supported. ";
char aTheFourccForma[61] = "The FourCC format requested is not supported by DirectDraw. ";
char aTheBitmaskInTh[75] = "The bitmask in the pixel format requested is not supported by DirectDraw. ";
char aTheDisplayIsCu[50] = "The display is currently in an unsupported mode. ";
char aAVerticalBlank[34] = "A vertical blank is in progress. ";
char aTheVideoPortIs[30] = "The video port is not active.";
char aThePreviousBli[101] =
    "The previous blit operation that is transferring information to or from this surface is incomplete. ";
char aThisSurfaceCan[77] = "This surface cannot be restored because it was created in a different mode. ";
char aTheProvidedRec_0[77] = "The provided rectangle was not horizontally aligned on a required boundary. ";
char aUnidentifiedEr[19] = "Unidentified error";
char aTheRequestComp_0[35] = "The request completed successfully";
char aTheRequestFail[104] =
    "The request failed because resources, such as a priority level, were already in use by another caller. ";
char aTheObjectIsAlr[36] = "The object is already initialized. ";
char aTheSpecifiedWa[45] = "The specified wave format is not supported. ";
char aTheBufferMemor[55] = "The buffer memory has been lost and must be restored. ";
char aTheControlVolu[83] = "The control (volume, pan, and so forth) requested by the caller is not available. ";
char aAnUndetermined[66] = "An undetermined error occurred inside the DirectSound subsystem. ";
char aThisFunctionIs[66] = "This function is not valid for the current state of this object. ";
char aAnInvalidParam[60] = "An invalid parameter was passed to the returning function. ";
char aTheObjectDoesN[42] = "The object does not support aggregation. ";
char aNoSoundDriverI[39] = "No sound driver is available for use. ";
char aTheRequestedCo[47] = "The requested COM interface is not available. ";
char aAnotherApplica[87] = "Another application has a higher priority level, preventing this call from succeeding ";
char aTheDirectsound[98] =
    "The DirectSound subsystem could not allocate sufficient memory to complete the caller's request. ";
char aTheCallerDoesN[83] = "The caller does not have the priority level required for the function to succeed. ";
char aTheIdirectsoun[127] =
    "The IDirectSound::Initialize method has not been called or has not been called successfully before other methods were called. ";
char aTheFunctionCal[52] = "The function called is not supported at this time. ";
char aUnknownDirectS[27] = "Unknown Direct Sound Error";
char aSDD[7] = "%s%d%d";
char aEngineErrorMax_0[26] = "Engine: ERROR MAX_SPRITES";
char aCanTOpenTgaFil[21] = "Can't open TGA file\n";
char aFileIsNotA16Bi[22] = "\nfile is not a 16 bit";
char aEngineErrorMax[26] = "Engine: ERROR MAX_SPRITES";
char aAttemptToRelea[40] = "attempt to release system locked sprite";
char aAttemptToLockS[37] = "attempt to lock system locked sprite";
char aResourceTextur_0[19] = "RESOURCE\\TEXTURES\\";
char aCanTOpenTgaFil_0[21] = "Can't open TGA file\n";
char aPax[5] = ".PAX";
char aTga[5] = ".tga";
char aResourceImages[17] = "RESOURCE\\IMAGES\\";
char aLay[5] = ".lay";
char aResourceImages_0[17] = "RESOURCE\\IMAGES\\";
char aFls[5] = ".fls";
char aSrD[6] = "%sr%d";
char aSDD_0[7] = "%s%d%d";
char aResourceTextur_1[19] = "RESOURCE\\TEXTURES\\";
char aResourceModels[17] = "RESOURCE\\MODELS\\";
char aCoreModule[12] = "CORE_MODULE";
char aWindowWidth_0[13] = "WINDOW_WIDTH";
char aWindowHeight_0[14] = "WINDOW_HEIGHT";
char aWindowMode_0[12] = "WINDOW_MODE";
char aDdrawDevice_0[13] = "DDRAW_DEVICE";
char aAntialiasMode_0[15] = "ANTIALIAS_MODE";
char aSoundOn_0[9] = "SOUND_ON";
char aMusicOn[9] = "MUSIC_ON";
char aGamma[6] = "GAMMA";
char aSoundVol[10] = "SOUND_VOL";
char aMusicVol[10] = "MUSIC_VOL";
char aTextureDetail[15] = "TEXTURE_DETAIL";
char aSystemMonitor[15] = "SYSTEM_MONITOR";
char aSleepTime[11] = "SLEEP_TIME";
char aLanguage[9] = "LANGUAGE";
char aCore[5] = "core";
char aEnglish[8] = "ENGLISH";
char aLayerCreateent[24] = "LAYER::CreateEntity(%s)";
char aCreatingEntity[25] = "Creating entity: [%s/%s]";
char aEntityDeletedS[41] = "Entity deleted [%s] HPIO [pE->Init(api)]";
char aEntityDeletedS_0[43] = "Entity deleted : [%s] HPIO [pE->Init(api)]";
char aEntityDeletedU[47] = "Entity deleted :[unknown] HPIO [pE->Init(api)]";
char aLayerTransferM[45] = "LAYER::Transfer_Message(BYTE * pTemp) -> unk";
char aLayerTransferM_0[44] = "LAYER::Transfer_Message(BYTE * pTemp) -> %s";
char aInvalidEntityP[23] = "invalid entity pointer";
char aSSIdDIllegalOp[45] = "[%s / %s] ID:%d  illegal operation (deleted)";
char aNone_0[5] = "none";
char aNone[5] = "none";
char aObsoleteFuncti[53] = "obsolete function call : CreateEntity_By_LogicName()";
char aS[2] = "s";
char aS_0[2] = "s";
char aS_1[2] = "s";
char aInfinityCycle[15] = "infinity cycle";
char aInfinityCycle_0[15] = "infinity cycle";
char aInfinityCycle_1[15] = "infinity cycle";
char aUnknown[8] = "unknown";
char aSEntitySS[21] = "%s  / Entity [%s/%s]";
char aSEntitySS_0[21] = "%s  / Entity [%s/%s]";
char aRemovelightLon[42] = "RemoveLight(long Layer_code, long id < 0)";
char WindowName[14] = "Seadogs v 1.0";
char aAvivideo[9] = "avivideo";
char Name[13] = "Threads_sync";
char aEngineIni[11] = "engine.ini";
char aEnglish_0[8] = "ENGLISH";
char aResourceWorlds_0[26] = "resource\\worlds\\logo2.avi";
char aResourceWorlds_1[26] = "resource\\worlds\\logo2.avi";
char aBeyondTheLimit[17] = "beyond the limit";
char aServerAddsyste[63] = "SERVER::AddSystemMessage(DWORD iMSG,DWORD wParam,DWORD lParam)";
char aDxinit[7] = "DxInit";
char Caption[7] = "DxInit";
char aCursorClf[11] = "cursor.clf";
char aChangeMode[12] = "Change Mode";
char aDxinit_1[7] = "DxInit";
char aDxinit_2[7] = "DxInit";
char Type[7] = "BINARY";
char aNoCoreS[12] = "no core: %s";
char aCursorClf_0[11] = "cursor.clf";
char aResourceWorlds[26] = "resource\\worlds\\logo1.avi";
char aServerInit[15] = "SERVER::Init()";
char aLoadingGeometr[21] = "Loading geometry: %s";
char aLoadingTexture[20] = "Loading texture: %s";
char aBadResourceSNo[28] = "Bad resource: %s not loaded";
char aLayersCDCloade[93] =
    "Layers : %c%d  %cLoaded modules : %c%d  %cCore : [%c%s%c]  Objects : %c%d  %cViewports: %c%d";
char aTexturesTotalC[61] = "Textures Total : %c%d  %cvideo: %c%d  %cvideo_size : %c%f mb";
char aSoundsCDCbuffe[52] = "Sounds : %c%d  %cbuffers: %c%d %cSprites num : %c%d";
char aSCD_1[10] = "%s : %c%d";
char aTopDSleepers[16] = "Top %d Sleepers";
char aExecute[10] = "[execute]";
char aRealize[10] = "[realize]";
char aSCD[10] = "%s : %c%d";
char aSCD_0[10] = "%s : %c%d";
char aStormEngineVDD[66] = "STORM ENGINE v %d.%d Press Enter to continue... [ALT + F4 - exit]";
char aCexceptionsSta[19] = "%cexceptions stack";
char aStormEngineV16[18] = "STORM ENGINE v1.6";
char aStormEngineVDD_0[24] = "STORM ENGINE v %d.%d %s";
char aServerProcesss_0[74] = "SERVER::ProcessSystemMessages_Direct(DWORD Msg,DWORD wParam,DWORD lParam)";
char aModules[9] = "MODULES\\";
char aSD[7] = " %s %d";
char aExceptionServe[41] = "Exception: SERVER::Transfer_Message(...)";
char aServerExecute[18] = "SERVER::Execute()";
char aModules_0[9] = "MODULES\\";
char aDll[5] = ".dll";
char aLoadingSoundS[18] = "Loading sound: %s";
char aLoadingSoundEr[42] = "Loading sound: error -> zero name pointer";
char aResourceSounds[23] = "Resource\\Sounds\\%s.wav";
char aResourceSounds_0[25] = "Resource\\Sounds\\%s%d.wav";
char aRb[3] = "rb";
char aResourceSounds_1[27] = "Resource\\Sounds\\msound.ini";
char aRb_0[3] = "rb";
char aResourceMusicM[26] = "Resource\\Music\\mmusic.ini";
char aResourceMusicS[22] = "Resource\\Music\\%s.mp3";
char aSTf[7] = "@%s.tf";
char aResourceTextur[19] = "RESOURCE\\TEXTURES\\";
char Format[27] = "Can't open texture file %s";
char aResourceSystem[17] = "RESOURCE\\SYSTEM\\";
char aLay_0[5] = ".lay";
char aResourceSystem_0[17] = "RESOURCE\\SYSTEM\\";
char aFlt[5] = ".flt";
char aShot0000Tga[13] = "shot0000.tga";
char FileName[10] = "trace.log";
char aTraceLog_0[10] = "trace.log";
char String2[2] = "\r";
char aLuK[6] = "%lu k";
char aAvtypeInfo[16] = ".?AVtype_info@@";

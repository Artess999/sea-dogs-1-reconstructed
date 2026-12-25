// Module string data, reference address order.
// Byte contents are taken from ref/ENGINE.exe at the listed addresses.
#include "ENGINE_strings.h"

char g_strTraceApiBaseConSend[96] =
    "API_BASE_CON::Send_Message(long _Message,long _Destination,long _Source,char *_Data_Format,...)";
char g_strTraceEngineSpriteLock[28] = "ENGINE::SpriteLock(long id)";
char g_strTraceGeometryLoadFile[47] = "long GEOMETRY::LoadFile(char *fname, long pos)";
char g_strTraceDeleteEntity[47] = "_DeleteEntity(long Id,BOOL free_entity_memory)";
char g_strTraceLayerExecuteServerMessage[42] = "LAYER::ExecuteServerMessage(BYTE* pMData)";
char g_strTraceLayerProcessMessages[25] = "LAYER::ProcessMessages()";
char g_strTraceLayerExecute[32] = "LAYER::Execute(DWORD DeltaTime)";
char g_strTraceLayerExecuteExclusive[41] = "LAYER::ExecuteExclusive(DWORD DeltaTime)";
char g_strTraceLayerExecuteNormal[38] = "LAYER::ExecuteNormal(DWORD DeltaTime)";
char g_strTraceLayerProcessEvent[79] = "LAYER::ProcessEvent(long event_code,long event_data_size,BYTE* event_data_PTR)";
char g_strTraceLayerLink[42] = "LAYER::Link(long child_id,long parent_id)";
char g_strTraceLayerUnlink[29] = "LAYER::Unlink(long child_id)";
char g_strTraceLayerBuildChainList[37] = "LAYER::Build_ChainList(long root_id)";
char g_strTraceLayerFindRoot[31] = "LAYER::FindRoot(long child_id)";
char g_strTraceLayerAddChainNode[35] = "LAYER::Add_ChainNode(long root_id)";
char g_strTraceRemoveLight[38] = "RemoveLight(long Layer_code, long id)";
char g_strTraceServerHardwareRestart[26] = "SERVER::HardwareRestart()";
char g_strTraceServerRealize[18] = "SERVER::Realize()";
char g_strTraceServerRealizeCore[23] = "SERVER::Realize_Core()";
char g_strTraceServerRealizeLayers[25] = "SERVER::Realize_Layers()";
char g_strTraceServerProcessSystemMessages[32] = "SERVER::ProcessSystemMessages()";
char g_strTraceServerProcessMessages[26] = "SERVER::ProcessMessages()";
char g_strTraceExclusiveEntityExecute[36] = "ExclusiveEntity->Execute(DeltaTime)";
char g_strTraceServerExecuteLayers[34] = "SERVER::Execute(): Layers execute";
char g_strTraceSoundExecute[26] = "CSound.Execute(DeltaTime)";
char g_strTraceEngineCreateTextureName[39] = "ENGINE::CreateTexture(char * uni_name)";
char g_strTraceEngineCreateTextureFile[35] = "ENGINE::CreateTexture(char *fname)";
char g_strProcessorFeaturePresent[26] = "IsProcessorFeaturePresent";
char g_strKernel32ModuleName[9] = "KERNEL32";
char g_strPositiveExponentZero[6] = "e+000";
char g_strLoadingSprite[19] = "Loading sprite: %s";
char g_strLoadingSpriteNullName[43] = "Loading sprite: error -> zero name pointer";
char g_strCreatingSprite[27] = "Creating sprite: [%d x %d]";
char g_strCreatingSpriteNullRect[44] = "Creating sprite: error -> zero rect pointer";
char g_strLoadingMusic[18] = "Loading music: %s";
char g_strLoadingMusicNullName[42] = "Loading music: error -> zero name pointer";
char g_strKeyWindowWidth[13] = "WINDOW_WIDTH";
char g_strKeyWindowHeight[14] = "WINDOW_HEIGHT";
char g_strKeyWindowMode[12] = "WINDOW_MODE";
char g_strKeyDdrawDevice[13] = "DDRAW_DEVICE";
char g_strKeyAntialiasMode[15] = "ANTIALIAS_MODE";
char g_strKeyFogMode[9] = "FOG_MODE";
char g_strKeySoundOn[9] = "SOUND_ON";
char g_strEngineIni[11] = "engine.ini";
char g_strDxInit[7] = "DxInit";
char g_strD3dOk[7] = "D3D_OK";
char g_strD3dErrBadMajorVersion[23] = "D3DERR_BADMAJORVERSION";
char g_strD3dErrBadMinorVersion[23] = "D3DERR_BADMINORVERSION";
char g_strD3dErrDeviceAggregated[24] = "D3DERR_DEVICEAGGREGATED";
char g_strD3dErrExecuteClippedFailed[30] = "D3DERR_EXECUTE_CLIPPED_FAILED";
char g_strD3dErrExecuteCreateFailed[29] = "D3DERR_EXECUTE_CREATE_FAILED";
char g_strD3dErrExecuteDestroyFailed[30] = "D3DERR_EXECUTE_DESTROY_FAILED";
char g_strD3dErrExecuteFailed[22] = "D3DERR_EXECUTE_FAILED";
char g_strD3dErrExecuteLockFailed[27] = "D3DERR_EXECUTE_LOCK_FAILED";
char g_strD3dErrExecuteLocked[22] = "D3DERR_EXECUTE_LOCKED";
char g_strD3dErrExecuteNotLocked[26] = "D3DERR_EXECUTE_NOT_LOCKED";
char g_strD3dErrExecuteUnlockFailed[29] = "D3DERR_EXECUTE_UNLOCK_FAILED";
char g_strD3dErrInitFailed[18] = "D3DERR_INITFAILED";
char g_strD3dErrInBegin[15] = "D3DERR_INBEGIN";
char g_strD3dErrInvalidDevice[22] = "D3DERR_INVALID_DEVICE";
char g_strD3dErrInvalidCurrentViewport[30] = "D3DERR_INVALIDCURRENTVIEWPORT";
char g_strD3dErrInvalidPalette[22] = "D3DERR_INVALIDPALETTE";
char g_strD3dErrInvalidPrimitiveType[28] = "D3DERR_INVALIDPRIMITIVETYPE";
char g_strD3dErrInvalidRampTexture[26] = "D3DERR_INVALIDRAMPTEXTURE";
char g_strD3dErrInvalidVertexType[25] = "D3DERR_INVALIDVERTEXTYPE";
char g_strD3dErrLightSetFailed[24] = "D3DERR_LIGHT_SET_FAILED";
char g_strD3dErrLightHasViewport[24] = "D3DERR_LIGHTHASVIEWPORT";
char g_strD3dErrLightNotInThisViewport[30] = "D3DERR_LIGHTNOTINTHISVIEWPORT";
char g_strD3dErrMaterialCreateFailed[30] = "D3DERR_MATERIAL_CREATE_FAILED";
char g_strD3dErrMaterialDestroyFailed[31] = "D3DERR_MATERIAL_DESTROY_FAILED";
char g_strD3dErrMaterialGetDataFailed[31] = "D3DERR_MATERIAL_GETDATA_FAILED";
char g_strD3dErrMaterialSetDataFailed[31] = "D3DERR_MATERIAL_SETDATA_FAILED";
char g_strD3dErrMatrixCreateFailed[28] = "D3DERR_MATRIX_CREATE_FAILED";
char g_strD3dErrMatrixDestroyFailed[29] = "D3DERR_MATRIX_DESTROY_FAILED";
char g_strD3dErrMatrixGetDataFailed[29] = "D3DERR_MATRIX_GETDATA_FAILED";
char g_strD3dErrMatrixSetDataFailed[29] = "D3DERR_MATRIX_SETDATA_FAILED";
char g_strD3dErrNoCurrentViewport[25] = "D3DERR_NOCURRENTVIEWPORT";
char g_strD3dErrNotInBegin[18] = "D3DERR_NOTINBEGIN";
char g_strD3dErrNoViewports[19] = "D3DERR_NOVIEWPORTS";
char g_strD3dErrSceneBeginFailed[26] = "D3DERR_SCENE_BEGIN_FAILED";
char g_strD3dErrSceneEndFailed[24] = "D3DERR_SCENE_END_FAILED";
char g_strD3dErrSceneInScene[22] = "D3DERR_SCENE_IN_SCENE";
char g_strD3dErrSceneNotInScene[26] = "D3DERR_SCENE_NOT_IN_SCENE";
char g_strD3dErrSetViewportDataFailed[30] = "D3DERR_SETVIEWPORTDATA_FAILED";
char g_strD3dErrSurfaceNotInVidMem[26] = "D3DERR_SURFACENOTINVIDMEM";
char g_strD3dErrTextureBadSize[23] = "D3DERR_TEXTURE_BADSIZE";
char g_strD3dErrTextureCreateFailed[29] = "D3DERR_TEXTURE_CREATE_FAILED";
char g_strD3dErrTextureDestroyFailed[30] = "D3DERR_TEXTURE_DESTROY_FAILED";
char g_strD3dErrTextureGetSurfFailed[30] = "D3DERR_TEXTURE_GETSURF_FAILED";
char g_strD3dErrTextureLoadFailed[27] = "D3DERR_TEXTURE_LOAD_FAILED";
char g_strD3dErrTextureLockFailed[27] = "D3DERR_TEXTURE_LOCK_FAILED";
char g_strD3dErrTextureLocked[22] = "D3DERR_TEXTURE_LOCKED";
char g_strD3dErrTextureNoSupport[26] = "D3DERR_TEXTURE_NO_SUPPORT";
char g_strD3dErrTextureNotLocked[26] = "D3DERR_TEXTURE_NOT_LOCKED";
char g_strD3dErrTextureSwapFailed[27] = "D3DERR_TEXTURE_SWAP_FAILED";
char g_strD3dErrTextureUnlockFailed[29] = "D3DERR_TEXTURE_UNLOCK_FAILED";
char g_strD3dErrViewportDataNotSet[26] = "D3DERR_VIEWPORTDATANOTSET";
char g_strD3dErrViewportHasNoDevice[27] = "D3DERR_VIEWPORTHASNODEVICE";
char g_strD3dErrZBufferNeedsSystemMemory[32] = "D3DERR_ZBUFF_NEEDS_SYSTEMMEMORY";
char g_strD3dErrZBufferNeedsVideoMemory[31] = "D3DERR_ZBUFF_NEEDS_VIDEOMEMORY";
char g_strD3dUnknownError[14] = "UNKNOWN ERROR";
char g_strDdSuccess[35] = "The request completed successfully";
char g_strDdErrAlreadyInitialized[40] = "The object has already been initialized";
char g_strDdErrClipperOnSourceSurface[130] =
    "A DirectDrawClipper object is attached to a source surface that has passed into a call to the IDirectDrawSurface3::BltFast method";
char g_strDdErrSurfaceCannotAttach[58] = "A surface cannot be attached to another requested surface";
char g_strDdErrSurfaceCannotDetach[60] = "A surface cannot be detached from another requested surface";
char g_strDdErrNoMoreDeviceContexts[53] = "Windows cannot create any more device contexts (DCs)";
char g_strDdErrCannotDuplicateSurface[88] =
    "Primary and 3-D surfaces, or surfaces that are implicitly created, cannot be duplicated";
char g_strDdErrLockPrimaryWithoutDci[110] =
    "Access to this surface is refused because an attempt was made to lock the primary surface without DCI support";
char g_strDdErrPageLockFailed[125] =
    "An attempt to page lock a surface failed. Page lock will not work on a display-memory surface or an emulated primary surface";
char g_strDdErrPageUnlockFailed[129] =
    "An attempt to page unlock a surface failed. Page unlock will not work on a display-memory surface or an emulated primary surface";
char g_strDdErrClipperAlreadyOnWindow[113] =
    "An attempt was made to set a clip list for a DirectDrawClipper object that is already monitoring a window handle";
char g_strDdErrNoSourceColorKey[52] = "No source color key is specified for this operation";
char g_strDdErrNoSupportAvailable[34] = "No support is currently available";
char g_strDdErrDeviceContextAlreadyReturned[112] =
    "A device context (DC) has already been returned for this surface. Only one DC can be retrieved for each surface";
char g_strDdErrSurfaceFromOtherDevice[97] =
    "Surfaces created by one direct draw device cannot be used directly by another direct draw device";
char g_strDdErrDirectDrawAlreadyCreated[87] =
    "A DirectDraw object representing this driver has already been created for this process";
char g_strDdErrExceptionInOperation[70] = "An exception was encountered while performing the requested operation";
char g_strDdErrCooperativeLevelAlreadyExclusive[86] =
    "An attempt was made to set the cooperative level when it was already set to exclusive";
char g_strDdErrUndefinedErrorCondition[38] = "There is an undefined error condition";
char g_strDdErrHeightNotAligned[81] =
    "The height of the provided rectangle is not a multiple of the required alignment";
char g_strDdErrCooperativeWindowAlreadySet[139] =
    "The DirectDraw cooperative level window handle has already been set. It cannot be reset while the process has surfaces or palettes created";
char g_strDdErrCooperativeWindowSubclassed[120] =
    "DirectDraw is prevented from restoring state because the DirectDraw cooperative level window handle has been subclassed";
char g_strDdErrCannotRestoreImplicitSurface[75] =
    "The surface cannot be restored because it is an implicitly created surface";
char g_strDdErrPrimarySurfaceMismatch[86] =
    "The primary surface creation request does not match with the existing primary surface";
char g_strDdErrInvalidCapabilityBits[81] =
    "One or more of the capability bits passed to the callback function are incorrect";
char g_strDdErrCliplistNotSupported[53] = "DirectDraw does not support the provided clip list. ";
char g_strDdErrInvalidDriverGuid[124] =
    "The globally unique identifier (GUID) passed to the DirectDrawCreate function is not a valid DirectDraw driver identifier. ";
char g_strDdErrModeNotSupported[49] = "DirectDraw does not support the requested mode. ";
char g_strDdErrInvalidDirectDrawObject[70] = "DirectDraw received a pointer that was an invalid DirectDraw object. ";
char g_strDdErrInvalidParameters[66] = "One or more of the parameters passed to the method are incorrect ";
char g_strDdErrInvalidPixelFormat[44] = "The pixel format was invalid as specified. ";
char g_strDdErrOverlayPositionIllegal[68] = "The position of the overlay on the destination is no longer legal. ";
char g_strDdErrInvalidRectangle[37] = "The provided rectangle was invalid. ";
char g_strDdErrWrongSurfaceType[91] =
    "The requested operation could not be performed because the surface was of the wrong type. ";
char g_strDdErrSurfacesLocked[82] = "One or more surfaces are locked, causing the failure of the requested operation. ";
char g_strDdErrMoreDataThanBuffer[70] = "There is more data available than the specified buffer size can hold.";
char g_strDdErrNo3dHardware[42] = "No 3-D hardware or emulation is present. ";
char g_strDdErrNoAlphaAcceleration[105] =
    "No alpha acceleration hardware is present or available, causing the failure of the requested operation. ";
char g_strDdErrNoBlitterHardware[33] = "No blitter hardware is present. ";
char g_strDdErrNoClipList[28] = "No clip list is available. ";
char g_strDdErrNoClipperAttached[64] = "No DirectDrawClipper object is attached to the surface object. ";
char g_strDdErrNoColorConversionHardware[99] =
    "The operation cannot be carried out because no color-conversion hardware is present or available. ";
char g_strDdErrSurfaceHasNoColorKey[50] = "The surface does not currently have a color key. ";
char g_strDdErrNoDestColorKeyHardware[105] =
    "The operation cannot be carried out because there is no hardware support for the destination color key. ";
char g_strDdErrCreateWithoutCooperativeLevel[96] =
    "A create function is called without the IDirectDraw2::SetCooperativeLevel method being called. ";
char g_strDdErrNoDcCreatedForSurface[47] = "No DC has ever been created for this surface. ";
char g_strDdErrNoRasterOpHardware[61] = "No DirectDraw raster operation (ROP) hardware is available. ";
char g_strDdErrDriverDoesNotSupportHardware[101] =
    "Hardware-only DirectDraw object creation is not possible; the driver does not support any hardware. ";
char g_strDdErrDirectDrawUnsupportedDisplay[69] =
    "DirectDraw support is not possible with the current display driver. ";
char g_strDdErrNoSoftwareEmulation[38] = "Software emulation is not available. ";
char g_strDdErrExclusiveModeRequired[114] =
    "The operation requires the application to have exclusive mode, but the application does not have exclusive mode. ";
char g_strDdErrFlipVisibleNotSupported[45] = "Flipping visible surfaces is not supported. ";
char g_strDdErrNoGdi[20] = "No GDI is present. ";
char g_strDdErrClipperNotificationNeedsWindow[132] =
    "Clipper notification requires a window handle, or no window handle has been previously set as the cooperative level window handle. ";
char g_strDdErrNoMipmapHardware[105] =
    "The operation cannot be carried out because no mipmap texture mapping hardware is present or available. ";
char g_strDdErrNoMirroringHardware[92] =
    "The operation cannot be carried out because no mirroring hardware is present or available. ";
char g_strDdErrNoNonLocalVideoMemory[115] =
    "An attempt was made to allocate non-local video memory from a device that does not support non-local video memory.";
char g_strDdErrNoOptimizedSurfaces[48] = "The device does not support optimized surfaces.";
char g_strDdErrOverlayDestinationNotEstablished[178] =
    "The IDirectDrawSurface3::GetOverlayPosition method is called on an overlay that the IDirectDrawSurface3::UpdateOverlay method has not been called on to establish a destination. ";
char g_strDdErrNoOverlayHardware[90] =
    "The operation cannot be carried out because no overlay hardware is present or available. ";
char g_strDdErrNoPaletteAttached[48] = "No palette object is attached to this surface. ";
char g_strDdErrNo16Or256ColorPaletteHardware[61] = "There is no hardware support for 16- or 256-color palettes. ";
char g_strDdErrNoRasterOperationHardware[111] =
    "The operation cannot be carried out because no appropriate raster operation hardware is present or available. ";
char g_strDdErrNoRotationHardware[91] =
    "The operation cannot be carried out because no rotation hardware is present or available. ";
char g_strDdErrNoStretchingHardware[90] =
    "The operation cannot be carried out because there is no hardware support for stretching. ";
char g_strDdErrRequires4BitPalette[125] =
    "The DirectDrawSurface object is not using a 4-bit color palette and the requested operation requires a 4-bit color palette. ";
char g_strDdErrRequires4BitIndexPalette[137] =
    "The DirectDrawSurface object is not using a 4-bit color index palette and the requested operation requires a 4-bit color index palette. ";
char g_strDdErrRequires8BitPalette[127] =
    "The DirectDrawSurface object is not using an 8-bit color palette and the requested operation requires an 8-bit color palette. ";
char g_strDdErrOverlayComponentOnNonOverlay[59] = "An overlay component is called for a non-overlay surface. ";
char g_strDdErrNoTextureMappingHardware[98] =
    "The operation cannot be carried out because no texture-mapping hardware is present or available. ";
char g_strDdErrSurfaceCannotBeFlipped[68] = "An attempt has been made to flip a surface that cannot be flipped. ";
char g_strDdErrRequestedItemNotFound[35] = "The requested item was not found. ";
char g_strDdErrInterfaceCalledBeforeInit[135] =
    "An attempt was made to call an interface method of a DirectDraw object created by CoCreateInstance before the object was initialized. ";
char g_strDdErrOptimizedSurfaceNoMemory[83] =
    "The surface is an optimized surface, but it has not yet been allocated any memory.";
char g_strDdErrUnlockNotLockedSurface[61] = "An attempt is made to unlock a surface that was not locked. ";
char g_strDdErrPageUnlockNoLocks[77] = "An attempt is made to page unlock a surface with no outstanding page locks. ";
char g_strDdErrSurfaceNotPaletteBased[56] = "The surface being used is not a palette-based surface. ";
char g_strDdErrNoVerticalBlankHardware[118] =
    "The operation cannot be carried out because there is no hardware support for vertical blank synchronized operations. ";
char g_strDdErrNoZBufferHardware[166] =
    "The operation to create a z-buffer in display memory or to perform a blit using a z-buffer cannot be carried out because there is no hardware support for z-buffers. ";
char g_strDdErrNoOverlayZOrderHardware[125] =
    "The overlay surfaces cannot be z-layered based on the z-order because the hardware does not support z-ordering of overlays. ";
char g_strDdErrHardwareAlreadyAllocated[77] =
    "The hardware needed for the requested operation has already been allocated. ";
char g_strDdErrOutOfMemory[66] = "DirectDraw does not have enough memory to perform the operation. ";
char g_strDdErrOutOfDisplayMemory[74] = "DirectDraw does not have enough display memory to perform the operation. ";
char g_strDdErrNoClippedOverlays[49] = "The hardware does not support clipped overlays. ";
char g_strDdErrOverlayMultipleColorKeys[75] =
    "An attempt was made to have more than one color key active on an overlay. ";
char g_strDdErrOverlayHidden[83] = "The IDirectDrawSurface3::GetOverlayPosition method is called on a hidden overlay. ";
char g_strDdErrPaletteLockedByThread[84] =
    "Access to this palette is refused because the palette is locked by another thread. ";
char g_strDdErrPrimarySurfaceAlreadyCreated[53] = "This process has already created a primary surface. ";
char g_strDdErrClipListRegionTooSmall[79] =
    "The region passed to the IDirectDrawClipper::GetClipList method is too small. ";
char g_strDdErrSurfaceAlreadyAttachedToSurface[93] =
    "An attempt was made to attach a surface to another surface to which it is already attached. ";
char g_strDdErrSurfaceAlreadyDependent[105] =
    "An attempt was made to make a surface a dependency of another surface to which it is already dependent. ";
char g_strDdErrSurfaceLockedByThread[83] =
    "Access to the surface is refused because the surface is locked by another thread. ";
char g_strDdErrSurfaceObscured[67] = "Access to the surface is refused because the surface is obscured. ";
char g_strDdErrSurfaceMemoryGone[191] =
    "Access to the surface is refused because the surface memory is gone. The DirectDrawSurface object representing this surface should have the IDirectDrawSurface3::Restore method called on it. ";
char g_strDdErrRequestedSurfaceNotAttached[40] = "The requested surface is not attached. ";
char g_strDdErrRequestedHeightTooLarge[50] = "The height requested by DirectDraw is too large. ";
char g_strDdErrRequestedSizeTooLarge[97] =
    "The size requested by DirectDraw is too large. However, the individual height and width are OK. ";
char g_strDdErrRequestedWidthTooLarge[49] = "The width requested by DirectDraw is too large. ";
char g_strDdErrOperationNotSupported[33] = "The operation is not supported. ";
char g_strDdErrFourccFormatNotSupported[61] = "The FourCC format requested is not supported by DirectDraw. ";
char g_strDdErrBitmaskNotSupported[75] = "The bitmask in the pixel format requested is not supported by DirectDraw. ";
char g_strDdErrDisplayModeUnsupported[50] = "The display is currently in an unsupported mode. ";
char g_strDdErrVerticalBlankInProgress[34] = "A vertical blank is in progress. ";
char g_strDdErrVideoPortNotActive[30] = "The video port is not active.";
char g_strDdErrPreviousBlitIncomplete[101] =
    "The previous blit operation that is transferring information to or from this surface is incomplete. ";
char g_strDdErrSurfaceCreatedInOtherMode[77] =
    "This surface cannot be restored because it was created in a different mode. ";
char g_strDdErrRectangleNotHorizontallyAligned[77] =
    "The provided rectangle was not horizontally aligned on a required boundary. ";
char g_strDdErrUnidentifiedError[19] = "Unidentified error";
char g_strDsSuccess[35] = "The request completed successfully";
char g_strDsErrResourcesInUse[104] =
    "The request failed because resources, such as a priority level, were already in use by another caller. ";
char g_strDsErrAlreadyInitialized[36] = "The object is already initialized. ";
char g_strDsErrWaveFormatNotSupported[45] = "The specified wave format is not supported. ";
char g_strDsErrBufferLost[55] = "The buffer memory has been lost and must be restored. ";
char g_strDsErrControlUnavailable[83] =
    "The control (volume, pan, and so forth) requested by the caller is not available. ";
char g_strDsErrUndeterminedError[66] = "An undetermined error occurred inside the DirectSound subsystem. ";
char g_strDsErrInvalidState[66] = "This function is not valid for the current state of this object. ";
char g_strDsErrInvalidParameter[60] = "An invalid parameter was passed to the returning function. ";
char g_strDsErrNoAggregation[42] = "The object does not support aggregation. ";
char g_strDsErrNoSoundDriver[39] = "No sound driver is available for use. ";
char g_strDsErrInterfaceNotAvailable[47] = "The requested COM interface is not available. ";
char g_strDsErrOtherApplicationHasPriority[87] =
    "Another application has a higher priority level, preventing this call from succeeding ";
char g_strDsErrOutOfMemory[98] =
    "The DirectSound subsystem could not allocate sufficient memory to complete the caller's request. ";
char g_strDsErrPriorityLevelRequired[83] =
    "The caller does not have the priority level required for the function to succeed. ";
char g_strDsErrNotInitialized[127] =
    "The IDirectSound::Initialize method has not been called or has not been called successfully before other methods were called. ";
char g_strDsErrUnsupportedFunction[52] = "The function called is not supported at this time. ";
char g_strDsErrUnknown[27] = "Unknown Direct Sound Error";
char g_strFormatStringIntInt[7] = "%s%d%d";
char g_strEngineErrorMaxSprites[26] = "Engine: ERROR MAX_SPRITES";
char g_strCannotOpenTgaFile[21] = "Can't open TGA file\n";
char g_strFileIsNot16Bit[22] = "\nfile is not a 16 bit";
char g_strEngineErrorMaxSpritesAlt[26] = "Engine: ERROR MAX_SPRITES";
char g_strAttemptReleaseSystemLockedSprite[40] = "attempt to release system locked sprite";
char g_strAttemptLockSystemLockedSprite[37] = "attempt to lock system locked sprite";
char g_strResourceTexturesDir[19] = "RESOURCE\\TEXTURES\\";
char g_strCannotOpenTgaFileAlt[21] = "Can't open TGA file\n";
char g_strExtensionPax[5] = ".PAX";
char g_strExtensionTga[5] = ".tga";
char g_strResourceImagesDir[17] = "RESOURCE\\IMAGES\\";
char g_strExtensionLay[5] = ".lay";
char g_strResourceImagesDirAlt[17] = "RESOURCE\\IMAGES\\";
char g_strExtensionFls[5] = ".fls";
char g_strFormatStringInt[6] = "%sr%d";
char g_strFormatStringIntIntAlt[7] = "%s%d%d";
char g_strResourceTexturesDirAlt[19] = "RESOURCE\\TEXTURES\\";
char g_strResourceModelsDir[17] = "RESOURCE\\MODELS\\";
char *g04_iniKeys[17] = {g_strIniKeyCoreModule,    g_strIniKeyWindowWidth,   g_strIniKeyWindowHeight,
                         g_strIniKeyWindowMode,    g_strIniKeyDdrawDevice,   g_strIniKeyAntialiasMode,
                         g_strIniKeySoundOn,       g_strIniKeyMusicOn,       g_strIniKeyBpp,
                         g_strIniKeyGamma,         g_strIniKeySoundVol,      g_strIniKeyMusicVol,
                         g_strIniKeyTextureDetail, g_strIniKeySystemMonitor, g_strIniKeySleepTime,
                         g_strIniKeyEax,           g_strIniKeyLanguage};
char g_strIniKeyCoreModule[12] = "CORE_MODULE";
char g_strIniKeyWindowWidth[13] = "WINDOW_WIDTH";
char g_strIniKeyWindowHeight[14] = "WINDOW_HEIGHT";
char g_strIniKeyWindowMode[12] = "WINDOW_MODE";
char g_strIniKeyDdrawDevice[13] = "DDRAW_DEVICE";
char g_strIniKeyAntialiasMode[15] = "ANTIALIAS_MODE";
char g_strIniKeySoundOn[9] = "SOUND_ON";
char g_strIniKeyMusicOn[9] = "MUSIC_ON";
char g_strIniKeyBpp[4] = "BPP";
char g_strIniKeyGamma[6] = "GAMMA";
char g_strIniKeySoundVol[10] = "SOUND_VOL";
char g_strIniKeyMusicVol[10] = "MUSIC_VOL";
char g_strIniKeyTextureDetail[15] = "TEXTURE_DETAIL";
char g_strIniKeySystemMonitor[15] = "SYSTEM_MONITOR";
char g_strIniKeySleepTime[11] = "SLEEP_TIME";
char g_strIniKeyEax[4] = "EAX";
char g_strIniKeyLanguage[9] = "LANGUAGE";
char g_strIniValueCore[5] = "core";
char g_strIniValueEnglish[8] = "ENGLISH";
char g_strLayerCreateEntity[24] = "LAYER::CreateEntity(%s)";
char g_strCreatingEntity[25] = "Creating entity: [%s/%s]";
char g_strEntityDeleted[41] = "Entity deleted [%s] HPIO [pE->Init(api)]";
char g_strEntityDeletedAlt[43] = "Entity deleted : [%s] HPIO [pE->Init(api)]";
char g_strEntityDeletedUnknown[47] = "Entity deleted :[unknown] HPIO [pE->Init(api)]";
char g_strTraceLayerTransferMessageUnknown[45] = "LAYER::Transfer_Message(BYTE * pTemp) -> unk";
char g_strTraceLayerTransferMessage[44] = "LAYER::Transfer_Message(BYTE * pTemp) -> %s";
char g_strInvalidEntityPointer[23] = "invalid entity pointer";
char g_strEntityIllegalOperation[45] = "[%s / %s] ID:%d  illegal operation (deleted)";
char g_strNoneAlt[5] = "none";
char g_strNone[5] = "none";
char g_strObsoleteCreateEntityCall[53] = "obsolete function call : CreateEntity_By_LogicName()";
char g_strLetterS[2] = "s";
char g_strLetterSAlt1[2] = "s";
char g_strLetterSAlt2[2] = "s";
char g_strInfinityCycle[15] = "infinity cycle";
char g_strInfinityCycleAlt1[15] = "infinity cycle";
char g_strInfinityCycleAlt2[15] = "infinity cycle";
char g_strUnknown[8] = "unknown";
char g_strFormatEntityPath[21] = "%s  / Entity [%s/%s]";
char g_strFormatEntityPathAlt[21] = "%s  / Entity [%s/%s]";
char g_strTraceRemoveLightNegativeId[42] = "RemoveLight(long Layer_code, long id < 0)";
char g_strWindowClassName[14] = "Seadogs v 1.0";
char g_strMciDeviceAvivideo[9] = "avivideo";
char g_strThreadSyncName[13] = "Threads_sync";
char g_strEngineIniAlt[11] = "engine.ini";
char g_strEnglishLocale[8] = "ENGLISH";
char g_strResourceWorldsLogo2Avi[26] = "resource\\worlds\\logo2.avi";
char g_strResourceWorldsLogo2AviAlt[26] = "resource\\worlds\\logo2.avi";
char g_strCheatBeyondTheLimit[17] = "beyond the limit";
char g_strTraceServerAddSystemMessage[63] = "SERVER::AddSystemMessage(DWORD iMSG,DWORD wParam,DWORD lParam)";
char g_strDxInitTitle[7] = "DxInit";
char g_strDxInitCaption[7] = "DxInit";
char g_strCursorClf[11] = "cursor.clf";
char g_strChangeModeTrace[12] = "Change Mode";
char g_strDxInitAlt1[7] = "DxInit";
char g_strDxInitAlt2[7] = "DxInit";
char g_strBinaryType[7] = "BINARY";
char g_strNoCoreFormat[12] = "no core: %s";
char g_strCursorClfAlt[11] = "cursor.clf";
char g_strResourceWorldsLogo1Avi[26] = "resource\\worlds\\logo1.avi";
char g_strTraceServerInit[15] = "SERVER::Init()";
char g_strLoadingGeometry[21] = "Loading geometry: %s";
char g_strLoadingTexture[20] = "Loading texture: %s";
char g_strBadResourceNotLoaded[28] = "Bad resource: %s not loaded";
char g_strDebugLayersLoadedModules[93] =
    "Layers : %c%d  %cLoaded modules : %c%d  %cCore : [%c%s%c]  Objects : %c%d  %cViewports: %c%d";
char g_strDebugTexturesMemory[61] = "Textures Total : %c%d  %cvideo: %c%d  %cvideo_size : %c%f mb";
char g_strDebugSoundsBuffers[52] = "Sounds : %c%d  %cbuffers: %c%d %cSprites num : %c%d";
char g_strFormatNameCharInt[10] = "%s : %c%d";
char g_strTopSleepers[16] = "Top %d Sleepers";
char g_strDebugExecute[10] = "[execute]";
char g_strDebugRealize[10] = "[realize]";
char g_strFormatNameCharIntAlt1[10] = "%s : %c%d";
char g_strFormatNameCharIntAlt2[10] = "%s : %c%d";
char g_strStormEngineSplash[66] = "STORM ENGINE v %d.%d Press Enter to continue... [ALT + F4 - exit]";
char g_strExceptionsStack[19] = "%cexceptions stack";
char g_strStormEngineVersion16[18] = "STORM ENGINE v1.6";
char g_strStormEngineVersionFormat[24] = "STORM ENGINE v %d.%d %s";
char g_strTraceServerProcessSystemMessagesDirect[74] =
    "SERVER::ProcessSystemMessages_Direct(DWORD Msg,DWORD wParam,DWORD lParam)";
char g_strModulesDir[9] = "MODULES\\";
char g_strFormatSpaceStringInt[7] = " %s %d";
char g_strTraceExceptionServerTransferMessage[41] = "Exception: SERVER::Transfer_Message(...)";
char g_strTraceServerExecute[18] = "SERVER::Execute()";
char g_strModulesDirAlt[9] = "MODULES\\";
char g_strExtensionDll[5] = ".dll";
char g_strLoadingSound[18] = "Loading sound: %s";
char g_strLoadingSoundNullName[42] = "Loading sound: error -> zero name pointer";
char g_strResourceSoundsWavFormat[23] = "Resource\\Sounds\\%s.wav";
char g_strResourceSoundsNumberedWavFormat[25] = "Resource\\Sounds\\%s%d.wav";
char g_strFileModeReadBinary[3] = "rb";
char g_strResourceSoundsIni[27] = "Resource\\Sounds\\msound.ini";
char g_strFileModeReadBinaryAlt[3] = "rb";
char g_strResourceMusicIni[26] = "Resource\\Music\\mmusic.ini";
char g_strResourceMusicMp3Format[22] = "Resource\\Music\\%s.mp3";
char g_strTextureFileFormat[7] = "@%s.tf";
char g_strResourceTexturesDirAlt2[19] = "RESOURCE\\TEXTURES\\";
char g_strCannotOpenTextureFile[27] = "Can't open texture file %s";
char g_strResourceSystemDir[17] = "RESOURCE\\SYSTEM\\";
char g_strExtensionLayAlt[5] = ".lay";
char g_strResourceSystemDirAlt[17] = "RESOURCE\\SYSTEM\\";
char g_strExtensionFlt[5] = ".flt";
char g_strScreenshotTgaName[13] = "shot0000.tga";
char g_strTraceLogFileName[10] = "trace.log";
char g_strTraceLogFileNameAlt[10] = "trace.log";
char g_strCarriageReturn[2] = "\r";
char g_strFormatUnsignedLongK[6] = "%lu k";
char g_strTypeInfoTypeName[16] = ".?AVtype_info@@";

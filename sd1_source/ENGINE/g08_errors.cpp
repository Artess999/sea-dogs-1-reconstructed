#include <windows.h>
#include "ENGINE_strings.h"
#include "g08_geometry.h"

// ---------------------------------------------------------------------------
// Direct3D error code -> message string (reference 0x407A70).
// ---------------------------------------------------------------------------
char * __fastcall D3DErrorMessage(int errorCode)
{
    if (errorCode > 0)
        return aUnknownError;
    if (errorCode == 0)
        return aD3dOk;

    switch (errorCode)
    {
    case -2005531972: return aD3derrBadmajor;
    case -2005531971: return aD3derrBadminor;
    case -2005531967: return aD3derrInvalidD;
    case -2005531966: return aD3derrInitfail;
    case -2005531965: return aD3derrDeviceag;
    case -2005531962: return aD3derrExecuteC_0;
    case -2005531961: return aD3derrExecuteD;
    case -2005531960: return aD3derrExecuteL;
    case -2005531959: return aD3derrExecuteU;
    case -2005531958: return aD3derrExecuteL_0;
    case -2005531957: return aD3derrExecuteN;
    case -2005531956: return aD3derrExecuteF;
    case -2005531955: return aD3derrExecuteC;
    case -2005531952: return aD3derrTextureN;
    case -2005531951: return aD3derrTextureC;
    case -2005531950: return aD3derrTextureD;
    case -2005531949: return aD3derrTextureL_0;
    case -2005531948: return aD3derrTextureU;
    case -2005531947: return aD3derrTextureL;
    case -2005531946: return aD3derrTextureS;
    case -2005531945: return aD3derrTextureL_1;
    case -2005531944: return aD3derrTextureN_0;
    case -2005531943: return aD3derrTextureG;
    case -2005531942: return aD3derrMatrixCr;
    case -2005531941: return aD3derrMatrixDe;
    case -2005531940: return aD3derrMatrixSe;
    case -2005531939: return aD3derrMatrixGe;
    case -2005531938: return aD3derrSetviewp;
    case -2005531937: return aD3derrInvalidc;
    case -2005531936: return aD3derrInvalidp_0;
    case -2005531935: return aD3derrInvalidv;
    case -2005531934: return aD3derrTextureB;
    case -2005531933: return aD3derrInvalidr;
    case -2005531932: return aD3derrMaterial;
    case -2005531931: return aD3derrMaterial_0;
    case -2005531930: return aD3derrMaterial_2;
    case -2005531929: return aD3derrMaterial_1;
    case -2005531928: return aD3derrInvalidp;
    case -2005531927: return aD3derrZbuffNee;
    case -2005531926: return aD3derrZbuffNee_0;
    case -2005531925: return aD3derrSurfacen;
    case -2005531922: return aD3derrLightSet;
    case -2005531921: return aD3derrLighthas;
    case -2005531920: return aD3derrLightnot;
    case -2005531912: return aD3derrSceneInS;
    case -2005531911: return aD3derrSceneNot;
    case -2005531910: return aD3derrSceneBeg;
    case -2005531909: return aD3derrSceneEnd;
    case -2005531902: return aD3derrInbegin;
    case -2005531901: return aD3derrNotinbeg;
    case -2005531900: return aD3derrNoviewpo;
    case -2005531899: return aD3derrViewport;
    case -2005531898: return aD3derrViewport_0;
    case -2005531897: return aD3derrNocurren;
    default: return aUnknownError;
    }
}

// ---------------------------------------------------------------------------
// DirectDraw error code -> message string (reference 0x407D20).
// ---------------------------------------------------------------------------
char * __fastcall DirectDrawErrorMessage(int errorCode)
{
    switch (errorCode)
    {
    case -2005532662: return aASurfaceCannot;
    case -2005532667: return aTheObjectHasAl;
    case -2147024882: return aDirectdrawDoes;
    case -2147467263: return aTheOperationIs;
    case -2147467259: return aThereIsAnUndef;
    case -2147221008: return aAnAttemptWasMa;
    case -2147024809: return aOneOrMoreOfThe;

    case -2005532652: return aASurfaceCannot_0;
    case -2005532632: return aNoSupportIsCur;
    case -2005532617: return aAnExceptionWas;
    case -2005532582: return aTheHeightOfThe;
    case -2005532577: return aThePrimarySurf;
    case -2005532572: return aOneOrMoreOfThe_0;

    case -2005532562: return aDirectdrawDoes_0;
    case -2005532552: return aDirectdrawDoes_1;
    case -2005532542: return aDirectdrawRece;
    case -2005532527: return aThePixelFormat;
    case -2005532522: return aTheProvidedRec;
    case -2005532512: return aOneOrMoreSurfa;
    case -2005532502: return aNo3DHardwareOr;
    case -2005532492: return aNoAlphaAcceler;
    case -2005532467: return aNoClipListIsAv;
    case -2005532462: return aTheOperationCa;
    case -2005532460: return aACreateFunctio;
    case -2005532457: return aTheSurfaceDoes;
    case -2005532452: return aTheOperationCa_0;

    case -2005532450: return aDirectdrawSupp;
    case -2005532447: return aTheOperationRe;
    case -2005532442: return aFlippingVisibl;
    case -2005532432: return aNoGdiIsPresent;
    case -2005532422: return aTheOperationCa_1;
    case -2005532417: return aTheRequestedIt;
    case -2005532412: return aTheOperationCa_2;
    case -2005532392: return aTheOperationCa_3;
    case -2005532382: return aTheOperationCa_4;
    case -2005532362: return aTheOperationCa_5;
    case -2005532356: return aTheDirectdraws;
    case -2005532355: return aTheDirectdraws_0;
    case -2005532352: return aTheDirectdraws_1;
    case -2005532342: return aTheOperationCa_6;
    case -2005532337: return aTheOperationCa_7;
    case -2005532332: return aTheOperationTo;
    case -2005532322: return aTheOverlaySurf;
    case -2005532312: return aTheHardwareNee;
    case -2005532292: return aDirectdrawDoes_2;
    case -2005532290: return aTheHardwareDoe;
    case -2005532288: return aAnAttemptWasMa_0;
    case -2005532285: return aAccessToThisPa;
    case -2005532272: return aNoSourceColorK;
    case -2005532262: return aAnAttemptWasMa_1;
    case -2005532252: return aAnAttemptWasMa_2;
    case -2005532242: return aAccessToTheSur;
    case -2005532237: return aAccessToThisSu;
    case -2005532232: return aAccessToTheSur_0;

    case -2005532222: return aAccessToTheSur_1;
    case -2005532212: return aTheRequestedSu;
    case -2005532202: return aTheHeightReque;
    case -2005532192: return aTheSizeRequest;
    case -2005532182: return aTheWidthReques;
    case -2005532162: return aTheFourccForma;
    case -2005532152: return aTheBitmaskInTh;
    case -2005532135: return aAVerticalBlank;
    case -2005532132: return aThePreviousBli;
    case -2005532112: return aTheProvidedRec_0;
    case -2005532111: return aTheGloballyUni;
    case -2005532110: return aADirectdrawObj;
    case -2005532109: return aHardwareOnlyDi;
    case -2005532108: return aThisProcessHas;
    case -2005532107: return aSoftwareEmulat;
    case -2005532106: return aTheRegionPasse;
    case -2005532105: return aAnAttemptWasMa_3;
    case -2005532104: return aNoDirectdrawcl;
    case -2005532103: return aClipperNotific;
    case -2005532102: return aDirectdrawIsPr;
    case -2005532101: return aTheDirectdrawC;
    case -2005532100: return aNoPaletteObjec;
    case -2005532099: return aThereIsNoHardw;
    case -2005532098: return aADirectdrawcli;
    case -2005532097: return aNoBlitterHardw;
    case -2005532096: return aNoDirectdrawRa;
    case -2005532095: return aTheIdirectdraw;

    case -2005532094: return aTheIdirectdraw_0;
    case -2005532093: return aThePositionOfT;
    case -2005532092: return aAnOverlayCompo;
    case -2005532091: return aAnAttemptWasMa_4;
    case -2005532090: return aAnAttemptHasBe;
    case -2005532089: return aPrimaryAnd3DSu;
    case -2005532088: return aAnAttemptIsMad;
    case -2005532087: return aWindowsCannotC;
    case -2005532086: return aNoDcHasEverBee;
    case -2005532085: return aThisSurfaceCan;
    case -2005532084: return aTheSurfaceCann;
    case -2005532083: return aTheSurfaceBein;
    case -2005532082: return aTheDisplayIsCu;
    case -2005532081: return aTheOperationCa_8;
    case -2005532080: return aTheRequestedOp;
    case -2005532072: return aTheDeviceDoesN;
    case -2005532071: return aTheSurfaceIsAn;
    case -2005532052: return aADeviceContext;

    case -2005532042: return aAnAttemptWasMa_5;
    case -2005532032: return aAnAttemptToPag_0;
    case -2005532012: return aAnAttemptToPag;
    case -2005531992: return aAnAttemptIsMad_0;
    case -2005531982: return aThereIsMoreDat;
    case -2005531977: return aTheVideoPortIs;
    case -2005531973: return aSurfacesCreate;
    case 0: return aTheRequestComp;
    default: return aUnidentifiedEr;
    }
}

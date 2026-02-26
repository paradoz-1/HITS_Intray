
#ifndef     COMMONDEF_H
#define     COMMONDEF_H

#include "Gendif.h"

static int    Type16[16][7]  = {
            { 4,  4,  4,  4,  4,  4, -1},   //  0
            { 4,  4,  0,  4,  0,  0,  0},   //  1
			{ 4,  4,  4,  1,  0,  1,  1},   //  2
            { 4,  4,  0,  1,  4,  0,  0},   //  3
			{ 2,  4,  4,  4,  0,  2,  2},   //  4
            { 0,  4,  2,  4,  4,  0,  0},   //  5
            { 1,  4,  4,  2,  4,  1,  1},   //  6
            { 0,  4,  1,  2,  4,  1,  0},   //  7
			{ 4,  3,  4,  4,  0,  3, -1},   //  8
            { 4,  0,  3,  4,  4,  0, -1},   //  9
			{ 4,  1,  4,  3,  4,  1, -1},   //  0
            { 4,  0,  1,  3,  4,  3, -1},   //  1
			{ 3,  2,  4,  4,  4,  3, -1},   //  2
            { 3,  0,  2,  4,  4,  0, -1},   //  3
            { 3,  1,  4,  2,  4,  1, -1},   //  4
            { 3,  0,  1,  2,  4,  0, -1}    //  5
            };


typedef struct _Cbox{
	float dist;       // from refer point to char box
	float angle;
	unsigned char dx,dy;  // height , width
//	unsigned char CboxMap[40][40];
//	int ddx,ddy;
	int x,y;
	int Cont_no;
	int MinP;
	int PixinBox;
	int EdgeinBox;
}C_box;

typedef struct _Sbox{
	float dist;
	double angle;
	short dx,dy;  
	int x,y;
	short Cont_no;
	short hpix_avg;
	unsigned int  hcnt;
	unsigned int  lcnt;
	BYTE status;
	unsigned int sumx;

}S_box;

typedef struct _Rbox{
	int x;       // from refer point to char box
	int y;
	unsigned char dx,dy;  // height , width
	int PixinBox;
	int EdgeinBox;
}R_box;

#define ERODE_X_SIZE 640
#define ERODE_Y_SIZE 480
#define MAXPKGNO	40	//30
#define MAXCELLNO	30000
#define MASKNUM 10


typedef struct  {
	short   Threshold;
	short   InThreshold;
	unsigned int AutoThresholdPixelNo[MAXPKGNO];			//no
    short	AutoThreshold[MAXPKGNO];
	short	HighLevelThres[MAXPKGNO];
	short   PkgNoX[MAXPKGNO][10],  PkgNoY[MAXPKGNO][10];
	short   PkgNoDx[MAXPKGNO][10], PkgNoDy[MAXPKGNO][10];
	unsigned char 	ErodeImage[IMAGE_X_SIZE1*IMAGE_Y_SIZE1];
	S_box	SboxAttr[1][1000];
	short	Sboxno[MAXPKGNO];
	FPOINT	AlignPt[10][MAXPKGNO];
	int		ImageMarginX1;//no
	int		ImageMarginX2;//no
	int		ImageMarginY1;//no
	int		ImageMarginY2;//no
	bool	m_CharEdgeBuf[IMAGE_X_SIZE1*IMAGE_Y_SIZE1];
	//Inlet & Outlet 공통 
	int		InPkgPitchX;
	int		InPkgPitchY;
	int		InPkgRangeX;
	int		InPkgRangeY;
	int		OutPkgPitchX;
    int		OutPkgPitchY;
	int		OutPkgRangeX;
	int		OutPkgRangeY;
	int		ShutTray;
	int		TrayColNum;
	int		TrayRowNum;
	int		PkgCol;
	int		PkgRow;
	int     OcrCnt;
	char    OcrBuffer[256];		//no
	CRect	PreAlignTrack;    //PreAlign
	CRect	SurfaceTrack;     //표면 검사 
	CRect	MarkTrack;        //표면 검사 
	CRect	MaskTrack;		//Mask-Pin1 제거
	CRect	UnitPitchTrack;
	box		MarkSurBox; 
	box		MarkTeachBox; 
	box		MaskBox; 
	int		RefSurfDistX; //no
	int		RefSurfDistY; //no   //Surface와 Reference의 거리 기억 
	int		RefMarkDistX;
	int		RefMarkDistY;    //Mark와 Reference의 거리 기억 
	int		RefMaskDistX;
	int		RefMaskDistY;    //Mask와 Reference의 거리 기억 
	int		RefUnitDistX;    //Unit 왼쪽 지점과 Reference의 거리 
	int		RefUnitDistY;    //이 거리를이용하여 Reference의 찾은 위치 결정 
	short	MinCharSize;    //Marking Text 관련 
   	int		nMinCharWidth ;
	int		nMinCharHeight;
	int		nMaxCharWidth ;
	int		nMaxCharHeight;
	int		ChBroSizeTol;    //Marking Inspectin Tolerance
    int		ScrOffsetTol;
	int		ScrSizeTol;
	int		ChContGvTol;
	int		MarkPosTol;
	int		OverPrintTol;
	bool	bIsScratch;
	bool	bIsChBroken;
	bool	bIsChContrast;
	bool	bIsMarkPosition;
	bool	bIsCharMatching;
	bool	bIsOverPrint;
    int		TempAutoThresholdPixelNo; //no
	int		OverprintOffsetGV;
	int		BrokenOffsetGV;    
	float	MarkAngleTol;
	float	MarkAngleRef;
    bool	bIsMarkAngle;
	int		Distx1;
	int		Disty1;
	int		Distx2;
	int		Disty2;
	bool	bCharInsp[1000];    //Non Inspection Character 
	box		OutUnitAreaBox[MAXPKGNO];//Unit Area Teach Box
	int		ManualTeachPkgPos;    //Teaching 시의 Package Index 
	box		RMarkTeachBox;
	int		AveWidthX; //no
	int		AveWidthY; //no
	box		INUnitAreaBox[MAXPKGNO];//Unit Area Teach Box 
	CRect	InUnitPitchTrack;
	int		rDistX;
	int		rDistY;
	//////////////////////////////////////////////////////////////////////////
	//OCR Parameter
	//////////////////////////////////////////////////////////////////////////
	char	m_szSetOCRRecoText[50];	 //no // OCR String for Recognition Results 
	int		nMinOCRCharWidth;
	int		nMaxOCRCharWidth;
	int		nMinOCRCharHeight;
	int		nMaxOCRCharHeight;
	int		nOcrCharRatio;
	int		Pin1AcceptRaio;
	int		OcrThres   ;
	int		OcrSpace   ;
	int		OcrLineNum ;
	bool	ChkPin1Insp;
	bool	ChkOcrInsp ;
	int		OcrShiftX  ;
	int		OcrShiftY  ;
	BOOL	UseOCRSelectInsp[15];   
	CRect	OcrCharTrack;
	CRect	OcrAreaTrack;
	CRect	IdAreaTrack;
	char	ManualOcrChar[100];
	int		OcrPitchX;
	int		OcrDistX[20];
	int		OcrDistY[20];
	int		OcrWidth[20];
	int		OcrHeight[20];
    int		InspOcrNum;
	int		OcrManual;
	int		InspOcrGV;
	int		nOcrCharRatio2;
	box		RealInspArea;
	float	RealInspDistx1 ;
	float	RealInspDisty1 ;
	float	RealInspDistx2 ;
	float	RealInspDisty2 ;
	int		RefUnitDistY2;     
	int		RefAngleDistX;
	int		RefAngleDistY;
	int		iAngleMatch;
	float	SldPreGainVal;
	int		SldPreOffsetVal;
	float	SldFinalGainVal;
	int 	SldFinalOffsetVal;
	float	SldFinalGainVal_Edge;
	int		SldFinalOffsetVal_Edge;
	float	SldPreGainVal_Edge;
	int		SldPreOffsetVal_Edge;
	BOOL	bIsMarkPosition2;
	int		nMarkPosLeft;
	int		nMarkPosRight;
	int		nMarkPosTop;
	int		nMarkPosBtm;
	int		nMarkPosLeftEx;
	int		nMarkPosRightEx;
	int		nMarkPosTopEx;
	int		nMarkPosBtmEx;
	int		MarkPosDefThres;
	int		MarkPosDefWidth;
	int		MarkPosDefHeight;
	// Data Elimination Date
	int		ElimateDay;
	int		nAngleSizeWidth;
	int		nAngleSizeHeight;
	int		nBlobCount;
	CRect	MatchBox;
	int		nMarkAngleBlobPlusGV;
	int		nMarkAngleBlobMinusGV;
	bool	bChkMask;						
	bool    bChkInMark;							
	int     nInMarkOffset;						
	int     nInMarkRatio;						
	CRect	InMarkAreaTeachTracker;						
	CRect	InTHRESTracker;							
	CRect	OutTHRESTracker;	
	BOOL    ex_Chk_Char_Move; 
	int		ex_nChar_Move; 
	int		ex_nChar_Move_Rej; 	
	int		ex_nCHMOVE_DISTANCE;
	int		RotateImage;
	CString CamSerial1;
	CString CamSerial2;
	CRect	InUnitEdgeTrack;
	BOOL	bChkPreEdge;
	int		nPreEdgePara1;
	int		nPreEdgePara2;
	int		nPreEdgePara3;
	int		nPreEdgePara4;
	int		nPreEdgePara5;
	int		nPreEdgePara6;
	int		nPreEdgePara7;
	int		nPreEdgePara8;
	int		nPreEdgePara9;
	int		nPreEdgePara10;
	CRect	InUnitAlignTrack;
	CPoint InUnitAlignResult;
	CRect	EmptyPocketTrack;
	int		EmptyPocketValue;
	bool	bIsRunMarkAngle;
	float	RunMarkAngleTol;
	CRect	OutUnitEdgeTrack;
	BOOL	bChkFinEdge;
	CRect	OutUnitAlignTrack;
	CPoint OutUnitAlignResult;
	CRect	OutEmptyPocketTrack;
	int		OutEmptyPocketValue;
	BOOL	bChkFinEmp;
	BOOL	bChkPreEmp;
	BOOL	bChkFinTrayAlign;
	BOOL	bChkPreTrayAlign;
	int		OutEdgeValue;
	int		nFinEdgeCol0;
	int		nFinEdgeCol1;
	int		nFinEdgeCol2;
	int		nPreEdgeCol0;
	int		nPreEdgeCol1;
	int		nPreEdgeCol2;
	int		nFinEdgeRange;
	int		nPreEdgeRange;
	int		nFinEmptyCount;
	int		nPreEmptyCount;
	int		nFinEdgeLength2;
	int		nPreEdgeLength2;
	BOOL	bChkFinChipOut;
	BOOL	bChkFinCrack;
	int		OutChipThres;
	int		OutChipRatio;
	int		OutChipMargin;
	int		OutCrackThres;
	int		OutCrackMinWidth;
	int		OutCrackMinHeight;
	CRect	MarkOCRTrack;
	BOOL	bChkMarkOCR;
	int		nMarkOCRMinCharWidth;
	int		nMarkOCRMinCharHeight;
	int		nMarkOCRMaxCharWidth;
	int		nMarkOCRMaxCharHeight;
	int		nMarkOCRCharSpacing;
	int		nMarkOCRCharShiftX;
	int		nMarkOCRCharShiftY;
	int		nRunMarkLeftDist;
	int		nRunMarkTopDist;
	int		nRunMarkRightDist;
	int		nRunMarkBottomDist;
	int		nMarkLineOCRNum;
	int		nMarkTeachLeftDist; //new Mark Teach para 20180911 JW
	int		nMarkTeachTopDist;
	int		nMarkTeachRightDist;
	int		nMarkTeachBottomDist;
	BOOL	bChkPartialTray;
	int		nMarkOCRPassNum;
	int		OutChipWidth;
	int		OutChipHeight;
	int		nFinLTPort;
	int		nPreLTPort;
	int		nFinEdgeLTVal;
	int		nPreEdgeLTVal;
	int		nPreMarkLeftDist; //Pre Mark-Insp para 20181205 JW
	int		nPreMarkTopDist;
	int		nPreMarkRightDist;
	int		nPreMarkBottomDist;
	BOOL	bChkDotMark;
	int		nPreUnitIDLeftDist;
	int		nPreUnitIDTopDist;
	int		nPreUnitIDRightDist;
	int		nPreUnitIDBottomDist;
	BOOL	bChkPreUnitID;
	BOOL	bChkUseHitIO;
	int		nFinLTVal;
	int		nPreLTVal;
	BOOL	bChkMarkOCRDownChar;
	int		nFinMaskLeftDist;  //Mask Box Dist (Edge Align좌표기준 MaskBox영역 지정)
	int		nFinMaskTopDist;
	int		nFinMaskRightDist;
	int		nFinMaskBottomDist;
	BOOL	bChkMarkCenterInsp;
	int		nFinEmpLeftDist;
	int		nFinEmpTopDist;
	int		nFinEmpRightDist;
	int		nFinEmpBottomDist;
	int		nPreEmpLeftDist;
	int		nPreEmpTopDist;
	int		nPreEmpRightDist;
	int		nPreEmpBottomDist;
	float	nFinTeachModelAngle;
	float	nFinEdgeAngle;
	float	SldFinalGainVal_Crack;
	int		SldFinalOffsetVal_Crack;
	int		nFinCrackLTVal;
	BOOL	bChkChipPass;
	int		OutChipPass;
	BOOL	bUseFTP;
	CString	strIP;
	CString	strUser;
	CString	strPass;
	CString	strPath;
	BOOL	bChkEndLineDiff;
	int		nDiff_EndLine;
	int		nTeachLineNum;
	int		nMarkRotate; // bVerticalMark -> nMarkRotate(0,90,180,270) :: 251027 kms
	int     nInUnitOffset;						
	int     nInUnitRatio;
	BOOL	bForeignMaterialPass;
	BOOL	bIsChBroken_XY_OP;
	int		nBroken_Width;
	int		nBroken_Height;
	int		nAutoTeach_Offset_Width;
	int		nAutoTeach_Offset_Height;
	BOOL	bIsChCounte;
	int		nCharacter_Counte_Min;
	int		nCharacter_Counte_Max;
	int		MarkPosTol_X;
	int		MarkPosTol_Y;
	BOOL	bChkOcrManualNum;
	CString	OutletRej;

} LMARK_PKG_INFO;	  					
				   
// const static CString strPreYieldPath = "c:\\hitvwork\\resdata\\prevision\\yield\\";			
// const static CString strFinalYieldPath = "c:\\hitvwork\\resdata\\finalvision\\yield\\";	
const BOOL gb_TTL_NOBOARD = FALSE;										
typedef struct  {
	bool	bOcrMenualNum;
	bool	bOcr_4_8;	
}stOCRMENUALNUM;										

#endif
									
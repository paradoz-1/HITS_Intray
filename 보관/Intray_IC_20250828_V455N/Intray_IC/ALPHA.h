#if !defined(AFX_ALPHA_H__1F91F4BB_B5BE_4253_96C5_8F62B352E7A0__INCLUDED_)
#define AFX_ALPHA_H__1F91F4BB_B5BE_4253_96C5_8F62B352E7A0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ALPHA.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// ALPHA window
//// board 1 Outlet 

/*
#define HYNIX_ALPHA_BOARD
#ifdef HYNIX_ALPHA_BOARD
	#define BOARD_NAME1 "ALPHA_X"
	#define CAM_FILENAME1 "XC-HR70_P30RA.cam"
	#define PROGRAM_EXPOSURE1 500   
//// board 1 Inlet 
	#define BOARD_NAME2 "ALPHA_Y"
	#define CAM_FILENAME2 "XC-HR70_P30RA.cam"
	#define PROGRAM_EXPOSURE2 500   
#else
	#define BOARD_NAME1 "HARMONY"
	#define CAM_FILENAME1 "VCC-G20X30T1_P30RM_X.cam"
	#define PROGRAM_EXPOSURE1 500   
//// board 1 Inlet 
	#define BOARD_NAME2 "HARMONY"
	#define CAM_FILENAME2 "VCC-G20X30T1_P30RM_Y.cam"
	#define PROGRAM_EXPOSURE2 500   
#endif
*/

/*
#define BOARD_NAME1 = "ALPHA_X";
#define CAM_FILENAME1 "XC-HR70_P30RA.cam"
#define PROGRAM_EXPOSURE1 500   

#define BOARD_NAME2 "ALPHA_Y"
#define CAM_FILENAME2 "XC-HR70_P30RA.cam"
#define PROGRAM_EXPOSURE2 500   


#define BOARD_NAME1 "HARMONY"
#define CAM_FILENAME1 "VCC-G20X30T1_P30RM_X.cam"
#define PROGRAM_EXPOSURE1 500   

#define BOARD_NAME2 "HARMONY"
#define CAM_FILENAME2 "VCC-G20X30T1_P30RM_Y.cam"
#define PROGRAM_EXPOSURE2 500   
#endif
*/




//// board 2
#define EURESYS_SAMPLE_PROGRAM_MPF_FILENAME3 "IOTA_X"
#define EURESYS_SAMPLE_PROGRAM_CAM_FILENAME3 "VCC-870A_P15RA.cam"
#define EURESYS_SAMPLE_PROGRAM_EXPOSURE3 2000

//// board 2
#define EURESYS_SAMPLE_PROGRAM_MPF_FILENAME4 "ALPHA_Y"
#define EURESYS_SAMPLE_PROGRAM_CAM_FILENAME4 "VCC-870A_P15RA.cam"
#define EURESYS_SAMPLE_PROGRAM_EXPOSURE4 62

//// board 3
#define EURESYS_SAMPLE_PROGRAM_MPF_FILENAME5 "ALPHA_X"
#define EURESYS_SAMPLE_PROGRAM_CAM_FILENAME5 "CV-A1_P16RD.cam"
#define EURESYS_SAMPLE_PROGRAM_EXPOSURE5 16

//#define TIMING_FILE_JAI00	"CV-M1Async640_2.TDF"

#include <multicam.h>
//#include <Domino.h>
#include <EImage.h>
#include "Insp1.h"
#include "Insp2.h"

//#include "mil.h"
#define NBR_SURFACE 1
class ALPHA : public CWnd
{
// Construction
public:
	ALPHA();
	virtual ~ALPHA();

// Attributes
public:
	float Cam0Exposure;
	float Cam1Exposure;


	float Cam0Offset;
	float Cam0Gain;

	float Cam1Offset;
	float Cam1Gain;

	CString str;
	bool bNoBoard;
	BOOL bRestoreTest;
	CInsp1 Insp1;
	CInsp2 Insp2;

	bool bPreVisEvenGrab;
	bool bFinVisEvenGrab;
	int HorPreGrabNo,VerPreGrabNo;
	int HorFinGrabNo,VerFinGrabNo;

// Operations
	public:
	void InternalImageRead(int cam);
	void CombineBuffer();
	void AutoModeCombineBuffer(int index);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(ALPHA)
	//}}AFX_VIRTUAL

// Implementation
private:
	MCHANDLE m_ChannelInstance1;
	MCHANDLE m_ChannelInstance2;
	//MCHANDLE m_ChannelInstance3;
	//MCHANDLE m_ChannelInstance4;
	
	MCHANDLE m_SurfaceInstance1[NBR_SURFACE];
	MCHANDLE m_SurfaceInstance2[NBR_SURFACE];
	//MCHANDLE m_SurfaceInstance3[NBR_SURFACE];
	//MCHANDLE m_SurfaceInstance4[NBR_SURFACE];

	PUINT8 m_ImageBuffer1[NBR_SURFACE];
	PUINT8 m_ImageBuffer2[NBR_SURFACE];
	//PUINT8 m_ImageBuffer3[NBR_SURFACE];
	//PUINT8 m_ImageBuffer4[NBR_SURFACE];

	BOOL MultiInitialize1();
	BOOL MultiInitialize2();

public:
	void BitmapInitial1();
	void BitmapInitial2();
    void BitmapInitial3();
    void BitmapInitial4();

    CPalette* SetPalette(CPalette* pPalette);
	void CreateDisplayPalette();
	CPalette* GetPalette();
	CPalette* m_pPalette;
   	
	void ErrorDisplay(const char *Msg, int Code);
	

public:
	void ConvertImage(BYTE* dstImg,int cam);
	BOOL Vision1ArmStatus();
	BOOL Vision2ArmStatus();
	bool Vision3ArmStatus();
	bool Vision4ArmStatus();
	
	void MultiCallBackFunction1 (MCCALLBACKINFO&);
	void MultiCallBackFunction2 (MCCALLBACKINFO&);
	void MultiCallBackFunction3 (MCCALLBACKINFO&);
	void MultiCallBackFunction4 (MCCALLBACKINFO&);

	void VirtualMultiCallBack1();
	void VirtualMultiCallBack2();
	void VirtualMultiCallBack3();
	void VirtualMultiCallBack4();
public:
	INT32 m_ImageSizeX1;
	INT32 m_ImageSizeY1;
	BITMAPINFO  *m_pBitmapInfo1;
	INT32 m_PixelSize;

	INT32 m_ImageSizeX2;
	INT32 m_ImageSizeY2;
	BITMAPINFO  *m_pBitmapInfo2;
	
	//INT32 m_ImageSizeX3;
	//INT32 m_ImageSizeY3;
	//BITMAPINFO  *m_pBitmapInfo3;

	//INT32 m_ImageSizeX4;
	//INT32 m_ImageSizeY4;
	//BITMAPINFO  *m_pBitmapInfo4;
	

	/*MIL_ID  MilApplication,     /* Application identifier.     */
	//		  MilSystem1,          /* System identifier.          */
	//		  MilSystem2,          /* System identifier.          */
	//		  
	//		  MilDisplay,         /* Display identifier.         */
	//		  MilModelImage1,
	//		  MilTargetImage1,
	//		   MilModelImage2,
	//		  MilTargetImage2;

	
//	BOOL MultiGo ();
//Image
public:
	BYTE* InspImg1;
	BYTE* InspImg2;
	BYTE* InspImg3;
	BYTE* InspImg4;
	BYTE* InspImg5;
//	BYTE* NBRebxImg;
	BYTE** OutStoreImg;
	BYTE** InStoreImg;
 
    bool m_Cam1Filled;
    bool m_Cam2Filled;
    bool m_bCombineStart;

public:
	int m_Pre_EndTray_Check;
	int m_Fin_EndTray_Check;
	void AllSystemGrab();
	void Cam0HardTrigWaitReady();
	void Cam1HardTrigWaitReady();
	void Cam2HardTrigWaitReady();
	void Cam3HardTrigWaitReady();
	void SetTriggerMode(bool bIsHard);
	void FreeBoardMemory();
	void SetExposure(int Cam,int Type);
	void SetExposerVal(int Cam,int ExpoVal);
	void MilInitial();
	void Grab(int cam,int OperationMode);
	void Init();
	void SetOrgOffsetVal(int Cam);
    void SetOffsetValue(int Cam,int OffsetValue);

	///Domino
//	DOMINOTRIGGERSTRUCT m_TriggerInfo00;	// Trigger info for timing 10 ( board 1 channel 0)
//	DOMINOTRIGGERSTRUCT m_TriggerInfo01;	// Trigger info for timing 01 ( board 0 channel 1)
	
//	DOMINOHANDLE m_hDomino, m_hBuffer,m_hTiming;
//	PUINT8       m_pun8AlignedBuffer;
//	DWORD        m_dwImageHeight, m_dwImageWidth;
//	BOOL         m_bOnGoingRefresh;
	BITMAPINFO  *m_pBitmapInfo;
	static void _stdcall EndOfTransfer(LPVOID context);
	//static void _stdcall AsyncReset00(LPVOID context);
	void TriggerSet();


	// Generated message map functions
protected:
	//{{AFX_MSG(ALPHA)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ALPHA_H__1F91F4BB_B5BE_4253_96C5_8F62B352E7A0__INCLUDED_)

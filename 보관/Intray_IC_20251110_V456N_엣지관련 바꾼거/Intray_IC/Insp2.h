#if !defined(AFX_INSP2_H__0352C088_BAA5_4480_96F5_2442BE0D59A4__INCLUDED_)
#define AFX_INSP2_H__0352C088_BAA5_4480_96F5_2442BE0D59A4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Insp2.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInsp2 window
#include "Gendif.h"

#include "InspMain.h"
#include "gendif.h"
#include "EOCR.h"
#include "Commondef.h"

#include "Ocr.h"

//dihans
#include <list>


#define MIN_IN_PKG_RANGE_X 7
#define MIN_IN_PKG_RANGE_Y 7

#define CHAR_CODE_NONE	0
#define CHAR_CODE_UPPER	1
#define CHAR_CODE_DIGIT	2

typedef struct BLOB_OBJECT
{
	float x,y;
	float width,height;
	int nArea;
	int nIndex;
}BLOB_OBJECT;

typedef std::vector<BLOB_OBJECT>   BLOB_ARRAY;


typedef struct OCR_1ST_OBJECT
{
	char chChar;
	CRect rcChar;
}OCR_1ST_OBJECT;

typedef std::vector<OCR_1ST_OBJECT>   OCR_ARRAY;

///////////////////////////////////


class CInsp2 : public CInspMain
{
	class comp_less_left
	{
	public:
		BOOL operator() ( const BLOB_OBJECT& objStd, const BLOB_OBJECT& objEnd )
			const
		{
			return objStd.x < objEnd.x;
		}
	};
	//dihans_131109 , comp_less_top
	class comp_less_top
	{
	public:
		BOOL operator() ( const BLOB_OBJECT& objStd, const BLOB_OBJECT& objEnd )
			const
		{
			return objStd.y < objEnd.y;
		}
	};
	//Add, 251013 :: kms
	class comp_less_right
	{
	public:
		BOOL operator() ( const BLOB_OBJECT& objStd, const BLOB_OBJECT& objEnd )
			const
		{
			return objStd.x > objEnd.x; 
		}
	};
	//dihans_131109 , comp_less_bottom
	class comp_less_bottom
	{
	public:
		BOOL operator() ( const BLOB_OBJECT& objStd, const BLOB_OBJECT& objEnd )
			const
		{
			return objStd.y > objEnd.y;
		}
	};
	// Construction
public:
	CInsp2();
	
	// Attributes
public:
	BYTE InspRealImg[IMAGE_X_SIZE1*IMAGE_Y_SIZE1];
	BYTE InspRealImg3[IMAGE_X_SIZE2*IMAGE_Y_SIZE2];
	int SaveInspNo;
	int InspDevNum;
	void LoadingFont();
	void ConfirmBoxRegion(box* b);
	int m_nPreAutoTeachGv;

	bool RestoreTest;
	void InspProcVis();
	int DryCnt;
	EOCR m_Ocr;	
	COcr MyOCR;
	char m_szOCRRecoText[256];	// OCR String for Recognition Results 
	UINT32 un32OCRRecoClasses;					// OCR Character Recognition Classes
	CRect m_rtOcrFindChar[256];
	int GetResCol(int HorGrabNo,int col);
	int GetResRow(int VerGrabNo,int row);
    int ResData[20][50];
	bool BorderAlign(BYTE Th,int x1,int y1,int dx,int dy,box *b);
	CRect  GetRealInspArea();
    void SetOcrOutAreaMask(BYTE* pImg,box b);

	int	m_CntIn;
	EOCR m_eOcr;
	CRect m_rcOcrGroupOutter;
	CString m_strOcr1stInsp;
	std::vector<float> m_vcCharRatio;
	// Operations
public:
	
	int GetOperationMode();
	void SetOperationMode(int mode);
	void Init();
	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInsp2)
	//}}AFX_VIRTUAL
	
	// Implementation
public:
	int GetCharCode(char chBuff);
	BOOL InspectOcrInArea(CRect rcRect);
	void MakeOcrGroupOutter(CRect rcRect);
	void SetOcrAreaTrack(int nX,int nY,int nWidth,int nHeight);
	void SetOcrAreaTrack(int nX, int nY, int nWidth, int nHeight,int nCol,int nRow);
	//dihans_131109 , Insp2 pre-auto teach 관련추가 함수
	BOOL SetPreOcrAutoTeach(CRect rcRect,CRect& rcReturn);
	LONG FindBlobObject(EImageBW8& eImgBlob,BYTE thresh,BLOB_ARRAY& ptArray,int nType,int nSizeX,int nSizeY,int nArea);  //dihans_130406 , for blob
	BLOB_ARRAY m_arBlob;	//dihans_130406 , blob 결과 저장
	void SetOcrRefImage(CRect rcRect);		//dihans_130328 , ocr auto teach 후 메인창의 ocr ref image에 업데이트.
	BOOL InletAutoTeach();
	BOOL InletAutoTeach(int nCol, int nRow);
	BOOL InletAutoTeach( int sx, int sy, int dx, int dy);
	BOOL SetPreOcrAutoTeach2(CRect rcRect);
	

	BOOL m_TestMode;
	bool InspInMark(int ni,int nj,int nRangeX,int nRangeY);
	
	float ScoreArrange(float Confidence);
	bool InspId(int Isteach, int x, int y, int dx, int dy);
	void DataWrite();
	bool InletInspection(int HorGrabNo, int VerGrabNo);
	bool InspId(int x,int y,int dx,int dy);


	bool InspOcr(int Isteach,int x,int y,int dx,int dy);
	BOOL InspOcrTJ(int Isteach, IMG_INFO* pImgInfo, int x, int y, int dx, int dy);
	BOOL InspOcrAutoTeach(IMG_INFO* pImgInfo, int x, int y, int dx, int dy);
	bool ReInspOcr(int ThVal,int x,int y,int dx,int dy);
	BYTE GetOcrThreshold(int x,int y,int dx,int dy);
	int k_OptimizeImage(int gv, int x, int y, int dx, int dy);
	void ApplyOcrParams();
	void TimeDelayOk();
	void SignalClear();
    void AutoRunProc(int HorGrabNo,int VerGrabNo);
	void SetFlagInitial();
	CString MakeErrMsgFormat(CString serr,int ErrorNo,int ErrorVal);
	virtual ~CInsp2();

	//추가된것들
	int m_nPreEdgeNgNum;
	BOOL InspPreEdge(int ni,int nj,int nRangeX,int nRangeY);
	BOOL InspUnitID(int ni,int nj,int nRangeX,int nRangeY);
	BOOL EmptyPocketInspection(int col, int row);
	int EdgeBoxInsp(CRect box, int type, int Range, int nThres);

	//20170925 JW
	//Tray Align data para
	int ch_x;
	int ch_y;
	//edge data para
	int ch_left;
	int ch_top;
	int ch_right;
	int ch_bottom;
	
	CRect In_EdgeRect; //Edge Rect 저장

	//edge data restore array 20180110 JW
	int Edge_left[50][10];
	int Edge_top[50][10];
	int Edge_right[50][10];
	int Edge_bottom[50][10];

	CRect In_EdgeRect_Res[50][10]; //Edge Rect 저장 (RestoreTest용)
	//

	int Tray_x[50];
	int Tray_y[50];

	int ResShutNum;

	int inletGrabTime;
	int inletcallbackTime;
	int inletInspStime;
	int inletInspEtime;

	BOOL bEmpChk;
	int nEmpCount;
	int nPreTrayInspNum;
	BOOL bPreEmpInsp;
	BOOL bChkEmpNum;
	BOOL bJobStart;
	int PreShutNum;
	CRect AutoTeachRect;	//매칭 실패시 사용할 AutoTeach Box 
	BOOL bWithOutGrab;

	BOOL LoadFont();

	int m_nReject;
	void InRejTempReset();

	//Generated message map functions
protected:
	//{{AFX_MSG(CInsp2)
	// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INSP2_H__0352C088_BAA5_4480_96F5_2442BE0D59A4__INCLUDED_)

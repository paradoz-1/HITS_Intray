#if !defined(AFX_MARKPROC_H__AF6F82E3_A805_11D3_A285_C9A415C691D5__INCLUDED_)
#define AFX_MARKPROC_H__AF6F82E3_A805_11D3_A285_C9A415C691D5__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Markproc1.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMarkproc window
#define MAXLINE_NUM	100
//#include "EOCR.h"
//#include "EImage.h"

#include "EOCR.h"
#include "EImage.h"
#define PERMI_SCORE 0.75
#define PERMI_MINANG  -15.0
#define PERMI_MAXANG  -15.0
#define OCR_POS 4
#define MAXSUBBOX 50    // Final Auto Teach Blob Count Overflow : 200->50; :: 250409 kms  Memory Overfolw로 죽는 현상 발생하여 수정 
#define NB_MAX_RECO_CHARS  256    // OCR Max Nb of Characters that can be recognised
const int MaxLineTextNum = 10;
#include "EFind.h"
//#include "ipl.h"
#include "cv.h"

class CMarkproc : public CWnd
{
	//dihans_131109 , comp_less_left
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
	CMarkproc();
	CHAIN_INFO  edge;
	FE_INFO     boundary; 
	void MakeBinaryImg(BYTE* Img, int ImgXsize, int ImgYsize, BYTE* IMG);
	bool MakeAutoMarkAreaSetting(box Inspb, box &MarkB);
    int ErrorNo[100][100];
	float EVal[100][100];
    int BrokenSize,ContGv,OverPrintSize,ScratchSize,XmarkSize;
	unsigned char*  pErodeImage;
	unsigned char*  pDilateImage;
    unsigned char* ExtraTempImg;
//	unsigned char* ScratchImage;
	unsigned char* ExtraImage;
	unsigned char* TempScratchImage;
	unsigned char* CvImage;
	unsigned char* CvImage_NB;
	unsigned char* m_pTempBuf;
	unsigned char* NBBrokenImage;
 	unsigned char* NBExtraImage;   
    unsigned char* FGEdgeImage;
	BYTE* TempRotImg;
    BYTE Gradient;
    BYTE*  LogoImg;
    short CboxCnt;
    CString MakeErrMsgFormat(CString serr,int Col,int Row);
    bool AutoTeachConfirm(int CurrentShut, int ParameterShut);
	//FPOINT   AlignPoint[4];
	box SubCharBox[10][MAXSUBBOX];
	box SubContBox[MAXSUBBOX][MAXSUBBOX*5];
	box SubEdgeBox[MAXSUBBOX][MAXSUBBOX*5];
    box ResultBox[MAXPKGNO*MAXPKGNO];
	box CBox[MAXSUBBOX];
	short CharBoxNbr;
	short sboxno[12];
	box abox[MAXSUBBOX*5][MAXSUBBOX*5];
	bool m_AutoTeaching;
	box MarkSubBox;
	box CharTempBox[MAXSUBBOX];
	int CharTempCnt;
	BOOL GetMarkOutLine(box b, box *outb, BYTE Th);//표면의 최외곽 라인 찾음 -Teaching 시 
    void FindModelBoxOutLine(box ab,box* ab1);
	void DrawCross(int Cam, int ModelNo);
	bool InspMark(int HorGrabNo, int VerGrabNo);
	bool CheckChipRotate(short pno,int Col,int Row, box b);
    bool FindAlign(short pno,int Col,int Row);
	bool FindAlignAutoTeach(short pno,int Col,int Row);
    void GetGradient(box b,BYTE* Gradient);
    void SetMask(int pno, box ISBox, bool Teach=true);
	box SegmentCell;
	void Erode(); 
	void Dilate(); 
	void ConfirmBoxRegion(box* b);
	CString m_strResultDesc;

	CvSize Size;
	IplImage *plImage1;
	IplImage *plImage2;
    IplImage *plImage1_NB;
	IplImage *plImage2_NB;
	box alibox[2];
    int nPkgTh;
	int m_nAutoThreshold;
	int ContrastValue;
	RECT    rAngleDiff; 
	//OCR
	//	_OCRvariable	OcrSizeParameter;
	char m_szOCRRecoText[NB_MAX_RECO_CHARS];	// OCR String for Recognition Results 
	UINT32 un32OCRRecoClasses;					// OCR Character Recognition Classes
	enum IMAGE_FILE_TYPES eFileFormat;			// File type for load and save of images


	//ocr
	EOCR m_Ocr;
	void ApplyOcrParams();
	int  InspOcr(int x,int y,int dx,int dy);
    void RotateImage(int uno,BYTE* dstImg,box b,float degree,float pcx,float pcy);
    bool EdgeCheckBroken(BYTE *pImg,box b,short Th, int NBtype,int diff_x = 0,int diff_y = 0);
	bool EdgeCheckOverPrint(BYTE *pImg,box b,short Th, int NBtype,int diff_x = 0,int diff_y= 0);

    
	int RegionChain(BYTE *Img, BYTE *pBoundImg,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, BOUNDARY_INFO *bdy);
    int Chain_Code4(BYTE *Img, BYTE *pBoundImg,int sx, int sy, int nImgSizeX, int nImgSizeY, int thresh, CHAIN_INFO *bound);
	bool Chain_Code4_analysis(BYTE* Img, BYTE *pBoundImg, CHAIN_INFO *edge, FE_INFO *boundary, int nImgSizeX, int nImgSizeY );
	 
	int  CharEdgeCheck(box b,BYTE Th);
	short SubBoxCorr2(BYTE uno,box ab);
	double Measure_degree2( double  x1, double  y1, double  x2, double  y2);
	int    CellSearch(BYTE *pImg,int th,int x,int y,int nSize,int ImgXsize);
	int    CharPatternMatching( int x1,int y1,int dx,int dy,int adx,int ady);
	int    NBCharPatternMatching( int x1,int y1,int dx,int dy,int adx,int ady,int diff_x,int diff_y);
	int    SubCharPatternMatching( int x1,int y1,int dx,int dy,float fadx,float fady);
	bool   CharRealign(int x1,int y1,int dx,int dy,int adx,int ady,int *aidx,int *aidy);
	int		GetInhancedImage(BYTE *pImg, int x1,int y1,int dx,int dy,int ImgXsize);

	int CharSegmentation(box b);

	short GetRealCnt(short i,short j,BYTE th);
	void RebulidLeadPos();
	

	bool FindNoMark(bool bIsTeach,int pno,BYTE Th);
	void Line ( int x1, int y1, int x2, int y2,BYTE gray,BYTE* Img);
    

	bool FindPin1(bool bIsTeach,int pno);




	BYTE FindPatternLearning(int pno,int x1,int y1,int x2,int y2,BYTE *Image,box * rTb);
	void FindUnitRealPosition(int boxIndex);
	bool IsNonInspArea(int xp,int yp);
	bool MarkPosition(int pno, double x, double y);
//	bool k_ScrCheck(int uno, box iBox);
	bool MakeExtraRefernce(short pno);
	bool MakeContReference(short pno);
	void FindSkeltenize(box b,BYTE Th);

	void FilteringImg(BYTE *pImage,short sx,short sy,short dx,short dy);
	void MakeExpansionImage(short RepeatNo,int x,int y,int dx,int dy,BYTE Th);
	void MakeConvolution(int x,int y,int dx,int dy, int area);
	void MakeEnhanceImage(BYTE *pImg,int x,int y,int dx,int dy);
	int IsInCharBoxNum(short uno,short x,short y ,box *cBox);
	void CodeInitial();
	bool EdgeCheckScratch(int no, box b,short Th);
	bool ChkMarkAngle( int pno, box Surb, int nThreshold );
	

	BYTE FindAutoThreshold(int pno,box b);
	int GetAutoThreshold( int pno,int x,int y,int dx,int dy);

///////////////////////////////////////////////
	int  RegionChain(BYTE *Img,int x, int y, int dx, int dy, int nImgSizeX, int nImgSizeY, int thresh, BOUNDARY_INFO *bdy);
	void SideFill(BYTE *Img, int x, int y, int dx, int dy, unsigned char val, int nImgSizeX);
	bool Chain_Code4_analysis(BYTE* Img, CHAIN_INFO *edge, FE_INFO *boundary, int nImgSizeX, int nImgSizeY );
	int  Chain_Code4(BYTE *Img, int sx, int sy, int nImgSizeX, int nImgSizeY, int thresh, CHAIN_INFO *bound);
//////////////////////////////////////////////

	bool NeighborGraySearch(int x,int y);

	bool IsInserBox(short cno);
	bool ReSizingCharEdge(short unum);
	short ClearCharBox(short u_no, box iBox);

	double Measure_degree( int  x1, int  y1, int  x2, int  y2);
	bool  CharSegmentationproc(short pno,box b,BYTE Threshold);

	bool EdgeCheck(box b,BYTE Th);
	bool SubBoxRegister(short uno,short cno,BYTE Th);
	void CellDistCal(UINT8 u_no,short no,int px,int py);
	void SubDistCal(UINT8 u_no,short no,int px,int py,short dx,short dy);
	void SubBoxPosRealign(short u_no,short no,int *pdx,int *pdy,float rx,float ry,double theta);
	void SubEdgeBoxPosRealign(short u_no,short no,int *pdx,int *pdy,float rx,float ry,double theta);
    void GetGradient(box b,BYTE* HighTh,BYTE* LowTh,BYTE* Gradient);

	bool RealContConfirm(short pno,short no);
	short SubBoxCorr(BYTE u_no);
	bool IsInCharBox(short uno,short x,short y);
	BYTE IsSmallBox(box b,unsigned char th);
	bool MakeRealSubBox(short uno,box b,short no);

	bool MakeMatchReference(short u_no,short no,int px,int py,short dx,short dy);
	bool ConfirmCorr(short uno,short no,short x1,short y1,short dx,short dy,short rx,short ry,short *CorrVal,short *ContVal,short *ExtCnt);
	bool FindXMark(int pno);

	bool NBEdgeCheck(box b,BYTE Th,box& NBRebx,int width, int height); 
	BOOL bFindConfirm;
	
	CRect moveRect;	// 마크스 이동 사각형을 저장 할 변수

	BOOL Out_OCR_Insp(int sx, int sy, int dx, int dy); //MarkOCR 검사함수
	BOOL bMarkOCR; //Mark OCR 검사 flag
	CString ReadOCRString;
	int OCRInspCnt;
	BOOL bOCRNotRead;

	int Edge_left;   //Restore Test용 edge Data 임시저장 변수 20180110 JW
	int Edge_top;
	int Edge_right;
	int Edge_bottom;

	CRect OCR_Teach_Rect;
	BOOL bWMflag;
	BOOL bWRflag;
	BOOL bWMflag2;
	BOOL bWRflag2;
	BOOL bRWRflag;

	BOOL bFinEmpInsp;

	float fMarkTeachAngle;

	BOOL bTeaching;

public:

// Operations
public:
	int LineSegPosHor[MAXLINE_NUM];
	int LineSegPosVer[MAXLINE_NUM];
	short m_LineNumHor;
	short m_LineNumVer;
	short m_MeanBoxDx;
	short m_MeanBoxDy;
	double Orgx1,Orgy1,Orgx2,Orgy2;//Pattern Align Point

	OBJINFO ObjInfo;
	CEasyObject Obj;

	COcr MarkOCR; //MarkOCR검사용

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMarkproc)
	//}}AFX_VIRTUAL

// Implementation
public:
	BYTE CharFindAutoTh(int x1, int y1, int dx, int dy);
	BOOL IS_Position(int pno, box ISBox, box MaskBox/*, int nThreshold*/);
	CString NoMarkStr;
	int nRejectImgCnt;
    void ErrMsgDisplay(int HorGrabNo, int VerGrabNo);
	bool FindOutXMark(int pno, box b,short Th,bool bIsTeach=false);
	void Init();
	virtual ~CMarkproc();

	// Generated message map functions
protected:
	//{{AFX_MSG(CMarkproc)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MARKPROC_H__AF6F82E3_A805_11D3_A285_C9A415C691D5__INCLUDED_)

// HITSView.h : interface of the CHITSView class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_HITSVIEW_H__4426E1E6_37AB_44AE_9A69_F261BA149777__INCLUDED_)
#define AFX_HITSVIEW_H__4426E1E6_37AB_44AE_9A69_F261BA149777__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Gendif.h"

#include "FlatScrollBar.h"
#include "ExceptLib.h"
#include "MyTracker.h"
#include "MyTracker2.h"
#include "Dib.h"
#include "BitmapEx2.h"	
#include "BaseImage.h"
#include "Dib2.h"
#include "DrawDib.h"
#define  MAXGRAPHIC 5000
#define	WM_MSG_POPUP	WM_USER+3001

typedef struct
{
  
  COLORREF color;
  box RectBox;
}_GBOX;

typedef struct
{
 
  COLORREF color;
  CPoint p1,p2;
  //int LineSize;
}_GLINE;

typedef struct
{
 
  COLORREF tcolor;
  COLORREF bcolor;
  char strf[100];
  int FSize;
  CPoint Fpt;
  int FontBold;
}_GSTR;

typedef struct
{
  CString strxoff;
  CString stryoff;
  CString strTheta;
  CString strx;
  CString stry;
}_GSTR2;

typedef struct
{
 
  COLORREF color;
  CPoint Pt;
}_GPIX;
#include "NetWallTalk.h"

class CHITSView : public CFormView
{
protected: // create from serialization only
	CHITSView();
	
	DECLARE_DYNCREATE(CHITSView)

public:
	//{{AFX_DATA(CHITSView)
	enum{ IDD = IDD_HITS_SCRN1 };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA
	CNetWallTalk* m_pNetWallTalk;
    int m_Widths[4];	
	HBRUSH		m_hBrush;
  	HBITMAP hBmp;
	CPen m_BluePen;
	CPen m_GreenPen;
    CPen m_RedPen;
	float ZoomScale[10];
	long OldscaleIndex; 
    bool TeachMode;
	bool bScreenMaximizeStatus;
    
	bool bUseGridBallMap;
	SCROLLINFO HScrollInfo;
	SCROLLINFO VScrollInfo;
	int m_nHscrollPos,m_nVscrollPos;
	int m_nOldHScrlPos,m_nOldVScrlPos;
	int m_nVscrollMax, m_nHscrollMax;
	void SetupScrollbars();
	CFlatScrollBar scrollbar;
	short GetHeight();
    short GetWidth();
	void  ScrollTrackMove();
	void  SetRealPointandLogicPoint(CPoint p);
	void  SetViewPort();
    //화면 외곽  그래픽
	void DrawZoomInOutBut(int s,bool up);
    bool bZoomOut,bZoomIn;
    CRect rZoomFit;
	CRect rZoomIn;
	CRect rZoomOut;
    bool bZoomFitDown,bZoomInDown,bZoomOutDown;
	void ZoomInOutandFit(int s);
	int ScrnWidth,ScrnHeight;
	void ResultDraw(bool Good);
    void TextOut(short x,short y,CString str,COLORREF bcolor,COLORREF tcolor,short Fontsize,int bFontBold=FW_DONTCARE);
    void TextOut(float x,float y,CString str="");
	void NextTeachPosScroll(CRect rcTeach);
	int GetScrlVPos(CPoint p, float scale);
	int GetScrlHPos(CPoint p, float scale);


	//Image Update
	virtual void ImageUpdate(BYTE *pImg=NULL);
    CDib*		pDib;
	CDib2		m_Dib;
	CDrawDib	m_DrawDib;
	CBaseImage* pBaseImage;
	CBitmapEx2	m_Image;
	void BitmapInitial();
    BITMAPINFO  *m_pBitmapInfo;
	void StructInitialize();
	BYTE* InspImg;
	LONG bRgbColor[256];
	BOOL m_bHeightChanged;
	BOOL m_bWidthChanged;
	bool NoNeedDisplay;
	bool ToolResultDisplay;
	short bInspResult;
    
	int BoxCnt;
    int LineCnt;
	int StrCnt;
	int StrCnt2;
	int PixCnt;
    
    _GBOX Gbox[MAXGRAPHIC];
	_GLINE GLine[MAXGRAPHIC];
    _GSTR GStr[MAXGRAPHIC];
	_GSTR2 GStr2[10];

	_GPIX GPix[(IMAGE_X_SIZE1*IMAGE_Y_SIZE1)/4];
	//Camera Width,Height
	int ImgSizeX,ImgSizeY;
	float ScrScale;
    CExceptLib Exlib;
	//Overlay 기능 대신 ....쩝...
	void DrawBox();
	void DrawPixel();
    void DrawString();
    void DrawLine();	
	void DrawString2();

	///

	void SetPixel(short x,short y,COLORREF color);
    void SetPixel(CDC* pDC,float x,float y,COLORREF color);
	void LineDraw(short x1,short y1,short x2,short y2,COLORREF color);
	void BorderRect(box b, COLORREF color);
	void BorderRect(short x1,short y1,short x2,short y2,COLORREF color);
	void BorderRect(CDC* pDC,short x1,short y1,short x2,short y2,COLORREF color);
	void PixelLineDraw(CPoint point);
	void PixelCrossDraw(short x,short y,COLORREF color);
	void CrossDraw(short x,short y,short Size,COLORREF color);
    void DrawScreenCross(int ImgSizeX,int ImgSizeY);
	void BorderRect(CRect r, COLORREF color);
	
	bool bPixelLengthView;
	bool m_bDown;
	CString strPixelLength;
	CRect rPixelMsg;

    CPoint m_StartPoint;
	CPoint m_OldPoint;
	CPoint m_EndPoint;

    int srtposImgx,srtposImgy;
   
	//Traker 
	void OnUpdate(CMyTracker* pTrack,CDialog* /*pSender*/, LPARAM lHint, CObject* /*pHint*/);
    void RectTrackCheck(CMyTracker* pTrack,CPoint point);

	void OnUpdate(CMyTracker2* pTrack,CDialog* /*pSender*/, LPARAM lHint, CObject* /*pHint*/);
    void RectTrackCheck(CMyTracker2* pTrack,CPoint point);

	//Zoom
	bool m_ZoomInMode;
	bool m_ZoomOutMode;
	bool ZoomOut();
    bool ZoomIn();
	int scaleIndex; 
	float ScaleArray;
	float SrtScale;
// Attributes
public:
	CHITSDoc* GetDocument();

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHITSView)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void OnInitialUpdate(); // called first time after construct
	//}}AFX_VIRTUAL

// Implementation
public:
	void NetSet();
	void CreatePopup(WORD wStyle);
	virtual void Calibration();
	virtual void BgaGraphicDraw();
	void DrawGraphic();
	virtual ~CHITSView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CHITSView)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnPaint();
	afx_msg void OnWindowPosChanged(WINDOWPOS FAR* lpwndpos);
	afx_msg void OnWindowPosChanging(WINDOWPOS FAR* lpwndpos);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
    afx_msg LRESULT OnMsgAccept(WPARAM wParam, LPARAM lParam);          // 소켓 연결(서버모드일경우 onAccept수신시)
	afx_msg LRESULT OnMsgClose(WPARAM wParam, LPARAM lParam);	        // 소켓 해제(서버, 클라이언트 모드일 경우 onClose수신시)
	afx_msg LRESULT OnMsgReceive(WPARAM wParam, LPARAM lParam);	        // 데이터 수신시(서버, 클라이언트 모드일 경우 onReceive수신시)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	afx_msg LRESULT OnSendPOPUP(WPARAM wParam, LPARAM lClient);
	

	
public:
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	
};

#ifndef _DEBUG  // debug version in HITSView.cpp
inline CHITSDoc* CHITSView::GetDocument()
   { return (CHITSDoc*)m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HITSVIEW_H__4426E1E6_37AB_44AE_9A69_F261BA149777__INCLUDED_)

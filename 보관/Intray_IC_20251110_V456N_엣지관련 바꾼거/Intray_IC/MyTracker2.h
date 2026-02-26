// MyTracker2.h: interface for the CMyTracker2 class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MYTRACKER2_H__5387DEE3_0EE5_11D4_92BD_D0C0542EB08C__INCLUDED_)
#define AFX_MYTRACKER2_H__5387DEE3_0EE5_11D4_92BD_D0C0542EB08C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include "Gendif.h"
class CMyTracker2 : public CRectTracker  
{
public:
	void SetImageWidthandHeight();
	CString strRoi;
	bool bGridTeachType;
//	void GetTrueRect(LPRECT lpTrueRect) const;
	short m_subtractY;
	short m_subtractX;
    int Widht,Height;
	COLORREF Color;
	COLORREF HandleColor;
    int BallCol,BallRow;
	float BallWidth;
	CRect BallRect[BALL_NO][BALL_NO];
	float CalX,CalY;
	int TrackType;
	int rsx,rsy,rex,rey;
	CRect TrackRect;
	CRect InitalRect;
	CRect InitalSmallRect[BALL_NO][BALL_NO];
	CRect InitalBallRect[BALL_NO][BALL_NO];
	int PenStyle;
	CRect SmallRect[BALL_NO][BALL_NO];
	void SetTrackRectData();
	void RebuildTrack();
    void DrawSmallRectangle(CDC* pDC,CRect r,int xscr,int yscr,float zoomscale);
	float scale;
	int hscrlpos,vscrlpos;
	CRect FirstIniRect;
	virtual void OnChangedRect( const CRect& rectOld );
	BOOL TrackHandle(int nHandle, CWnd* pWnd, CPoint point, CWnd* pWndClipTo);
	BOOL Track(CWnd* pWnd, CPoint point, BOOL bAllowInvert = FALSE,
		CWnd* pWndClipTo = NULL);

	CMyTracker2();
	
public:

	void SetTest();
	void SetAdjustRectSize(int sx,int sy,int ex,int ey);
	CRect m_TrackRect2;
//	DWORD m_nStyle;
	virtual ~CMyTracker2();
	void DrawObliquelineRect(CDC* pDC,short type,short rsx,short rsy,short rex,short rey);
	void Draw(CDC* pDC,int xscr,int yscr,float zoomscale) ;
	BOOL SetCursor(CWnd* pWnd, UINT nHitTest) const;
	void Construct();
    void ChangeHandlePosition(int i,CRect newrect,CRect oldrect);

};

#endif // !defined(AFX_MYTRACKER2_H__5387DEE3_0EE5_11D4_92BD_D0C0542EB08C__INCLUDED_)

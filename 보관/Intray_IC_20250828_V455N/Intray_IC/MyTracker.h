// MyTracker.h: interface for the CMyTracker class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MYTRACKER_H__5387DEE3_0EE5_11D4_92BD_D0C0542EB08C__INCLUDED_)
#define AFX_MYTRACKER_H__5387DEE3_0EE5_11D4_92BD_D0C0542EB08C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CMyTracker : public CRectTracker  
{
public:
	void SetImageWidthandHeight();
	CString strRoi;
//	void GetTrueRect(LPRECT lpTrueRect) const;
	short m_subtractY;
	short m_subtractX;
    int Widht,Height;
	COLORREF Color;
	COLORREF HandleColor;

	int TrackType;
	int rsx,rsy,rex,rey;
	CRect TrackRect;
	CRect InitalRect;
	int PenStyle;
	void SetTrackRectData();
	void RebuildTrack();

	float scale;
	int hscrlpos,vscrlpos;
	CRect FirstIniRect;
	virtual void OnChangedRect( const CRect& rectOld );
	BOOL TrackHandle(int nHandle, CWnd* pWnd, CPoint point, CWnd* pWndClipTo);
	BOOL Track(CWnd* pWnd, CPoint point, BOOL bAllowInvert = FALSE,
		CWnd* pWndClipTo = NULL);

	CMyTracker();
	
public:

	void SetTest();
	void SetAdjustRectSize(int sx,int sy,int ex,int ey);
	CRect m_TrackRect2;
//	DWORD m_nStyle;
	virtual ~CMyTracker();
	void DrawObliquelineRect(CDC* pDC,short type,short rsx,short rsy,short rex,short rey);
	void Draw(CDC* pDC,int xscr,int yscr,float zoomscale) ;
	BOOL SetCursor(CWnd* pWnd, UINT nHitTest) const;
	void Construct();
    void ChangeHandlePosition(int i,CRect newrect,CRect oldrect);

};

#endif // !defined(AFX_MYTRACKER_H__5387DEE3_0EE5_11D4_92BD_D0C0542EB08C__INCLUDED_)

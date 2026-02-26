// BitmapEx.h: interface for the CBitmapEx class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BITMAPEX2_H__1A5FEF06_7A64_11D4_8F9E_00A024826CE0__INCLUDED_)
#define AFX_BITMAPEX2_H__1A5FEF06_7A64_11D4_8F9E_00A024826CE0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CBitmapEx2 : public CBitmap  
{
public:

	void SetBitmap(int nWidth, int nHeight, UINT nPlanes, UINT nBitCount, BYTE* pData);

	int GetWidth();
	int GetHeight();
	BOOL Load(LPCTSTR szPath);
	BOOL Save(LPCTSTR szPath);
	BOOL CaptureWindow(CWnd* pWnd);
	BOOL Draw(CRect& rect,CDC* pDC,BOOL bTrans=FALSE);
	BOOL Draw(CPoint &point, CDC *pDC, BOOL bTrans);
	void DrawBitmap(CDC* pDC, int x, int y, int nWidth, int nHeight);
	void DrawBitmapRect(CDC* pDC, int scrn_x, int scrn_y, int scrn_width, int scrn_height, int x, int y, int dx, int dy);

	CBitmapEx2();
	virtual ~CBitmapEx2();
	CBitmap& operator =(CBitmap &bitmap);
protected:
	BOOL CreateFromDib(LPBITMAPINFO lpBi, BYTE* pData);
	BOOL Draw2(CRect& rect,CDC* pDC);
	BOOL Draw2(CPoint& point,CDC* pDC);
	void DrawTransparentBitmap(HDC hdc, HBITMAP hBitmap, CPoint& point, COLORREF cTransparentColor);
	void DrawTransparentBitmap(HDC hdc, HBITMAP hBitmap, CRect& rect, COLORREF cTransparentColor);
	void GetBitmapRgn(CRect& rect);
};

#endif // !defined(AFX_BITMAPEX2_H__1A5FEF06_7A64_11D4_8F9E_00A024826CE0__INCLUDED_)

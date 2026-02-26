// Dib.h: interface for the CDib class.
//
//	Creator : El Barto (ef00@luc.ac.be)
//	Location : http://www.luc.ac.be/~ef00/ebgfx
//	Date : 09-04-98
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_DIB2_H__4AC8F494_CB24_11D1_91CA_0020AFF82585__INCLUDED_)
#define AFX_DIB2_H__4AC8F494_CB24_11D1_91CA_0020AFF82585__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


class CDib2  
{
public:
	COLORREF *m_Bits;
	BITMAPINFO m_Info;
	HBITMAP m_Bitmap;
	CSize m_Size;

	BOOL Create ( int Width, int Height );
	BOOL Destroy ();

	void Render ( CDC *pDC, int Width, int Height );
	void SetBitmap ( CDC *pDC, CBitmap *pBitmap );
	
	void Fill ( int R, int G, int B );
	void FillGlass ( int R, int G, int B, int A );
	void FillStippledGlass ( int R, int G, int B );

	void Copy ( CDib2 *Dib );
	void Paste ( CDib2 *Dib );

	void Blend ( CDib2 *Dib, int A );
	void Darken ( CDib2 *Dib );
	void Difference ( CDib2 *Dib );
	void Lighten ( CDib2 *Dib );
	void Multiply ( CDib2 *Dib );
	void Screen ( CDib2 *Dib );

	void CopyRect ( CDib2 *Dib, int x, int y );
	void PasteRect ( CDib2 *Dib, int x, int y );

	void FillRect ( int x, int y, int w, int h, COLORREF color);
	void FillGlassRect ( int x, int y, int w, int h, int R, int G, int B, int A );
	void FillStippledGlassRect ( int x, int y, int w, int h, int R, int G, int B );
	
	void BlendRect ( CDib2 *Dib, int x, int y, int A );
	void DarkenRect ( CDib2 *Dib, int x, int y );
	void DifferenceRect ( CDib2 *Dib, int x, int y );
	void LightenRect ( CDib2 *Dib, int x, int y );
	void MultiplyRect ( CDib2 *Dib, int x, int y );
	void ScreenRect ( CDib2 *Dib, int x, int y );

	void Rect ( int x1, int y1, int x2, int y2, COLORREF color);
	void Line ( int x1, int y1, int x2, int y2,COLORREF color);
	void LineGlass ( int x1, int y1, int x2, int y2, int R, int G, int B, int A );

	void draw_num(int x, int y, int num, COLORREF col );
	void draw_char(int x, int y, char c, COLORREF col );
	void draw_string(int x, int y, CString cstr, COLORREF col );

	CDib2 ();
	virtual ~CDib2 ();
};

#endif // !defined(AFX_DIB2_H__4AC8F494_CB24_11D1_91CA_0020AFF82585__INCLUDED_)

#ifndef __CDIB_H__
#define __CDIB_H__


//dib.h
//
//CDib - bitmap file management
//CImg - img file (raw data) management 

class CDib : public CObject	{
	DECLARE_SERIAL(CDib)

public:
	CDib();
	CDib(BYTE *pBuf, CSize szDib);
	CDib(CSize szDib);
	CDib(BYTE *pBuf, int nImgSizeX, int nImgSizeY, int nScrnSizeX, int nScrnSizeY);

	virtual		~CDib();
	void		Serialize(CArchive& ar);
	BOOL		m_bValid;			
	BOOL		Display(CDC *pDC);
	BOOL		Display(CDC *pDC,double s);
	BOOL		Display(CDC *pDC,CPoint point);
	BOOL		Display(CDC *pDC,double s, CPoint point);

	CSize		GetSize();
	BOOL		IsValid() { return m_bValid; }
	BYTE*		GetData();
	void		GetBits(BYTE *pBuf);
	void		SetBits(BYTE *pBuf);
	void        BitmapInitial();
	BYTE		*m_pData;			//DIB data buffer
	BYTE		*m_pImgBuf;
	BITMAPINFO  *m_pBitmapInfo;

	DWORD		m_dwLength;			//data buffer length
	DWORD		m_dwColors;			//Palette data
	int			m_nImgSizeX;
	int			m_nImgSizeY;			//Palette data
	int         m_nScrnSizeX;
	int         m_nScrnSizeY;

	void		CreateDisplayPalette();
	CPalette*	SetPalette(CPalette* pPalette);
	BOOL		QueryNewPalette();
	CPalette*	GetPalette();
	BOOL        BMPDisplay2(CDC *pDC,BYTE *p_mImg, int sx,int sy,int dx,int dy);
	BOOL		BMPDisplay2(CClientDC &dc,BYTE *p_mImg, int sx,int sy,int dx,int dy);

	int         m_nSrcSx;
	int         m_nSrcSy;
	int         m_nDestSx;
	int         m_nDestSy;
	void		SetDrawingPosition(int nDestSx, int nDestSy, int nSrcSx, int nSrcSy);

protected:
	CPalette	*m_pPalette;

public:
	BYTE *GetDataAddress()	
	{
		return (BYTE*) (((LPSTR)(m_pData)) +
			sizeof(BITMAPFILEHEADER) + 
			sizeof(BITMAPINFOHEADER) + 
			m_dwColors*sizeof(RGBQUAD));
	}       // ptr to the bits
	RGBQUAD *GetColorTableAddress()
	{
		return (LPRGBQUAD) (((LPSTR)(m_pData)) +
			sizeof(BITMAPFILEHEADER) + 
			sizeof(BITMAPINFOHEADER));
	}  	   	// ptr to color table
	BITMAPINFOHEADER *GetBMIHAddress()
	{
		return (LPBITMAPINFOHEADER) (((LPSTR)(m_pData)) +		// ptr to bitmap info header
			sizeof(BITMAPFILEHEADER));
	}
	BITMAPFILEHEADER *GetBMFHAddress()
	{
		return (LPBITMAPFILEHEADER) ((LPSTR)(m_pData));	// ptr to bitmap file header
	}  
	BITMAPINFO *GetBMIAddress()
	{
		return (LPBITMAPINFO) (((LPSTR)(m_pData)) + // ptr to bitmap info header
		sizeof(BITMAPFILEHEADER));
	}

	BOOL	BMPDisplay(CDC *pDC,double s,CPoint point);
	DWORD	GetColors();
	virtual BOOL Read(CArchive& ar);
	BOOL	Write(CArchive& ar);
};

#endif // __CDIB_H__
// BaseImage.h : interface for the CBaseImage class.
// Information : Coded by Kim Hyung-Cheol, AI. Lab. 
// Create	   : 2000. 4. 6
// Update	   : 2000. 8. 28
// Comment	   : 기초적 비트맵 이미지 처리 모듈
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_BASEIMAGE_H__9ACE55EF_0BCA_11D4_97F5_0080ADAB9599__INCLUDED_)
#define AFX_BASEIMAGE_H__9ACE55EF_0BCA_11D4_97F5_0080ADAB9599__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
 
#define DIB_HEADER_MARKER ((WORD)('M'<<8)|'B')
#define PALETTECOLOR 1024	// for Bit offset (Palette Color)

// Pixel Color 정의를 위한 구조체
struct COLOR {
	BYTE b;		// blue
	BYTE g;		// green
	BYTE r;		// red
	COLOR() { b=0xff, g=0xff, r=0xff; }		// default constructor
	COLOR( BYTE bb, BYTE bg, BYTE br) { b=bb, g=bg, r=br; }	// constructor
};

class CBaseImage  
{
private:
	BYTE* m_pImage1D;			// 이미지 데이터 1-D 접근을 위한 포인터
	BYTE** m_pImage2D;			// 이미지 데이터 2-D 접근을 위한 포인터
	int m_bitCount;				// bit count
	int m_size;					// image size = width*height
public:
//	int m_ndumy;
	LPBITMAPINFOHEADER m_lpBMIH;	// Bitmap Info Header
	LPBITMAPFILEHEADER m_lpBMFH;	// Bitmap File Header
	LPBITMAPINFO m_lpBitmapInfo;	// Bitmap Info
public:

	int m_width;
	int m_height;
	CBaseImage();			// Constructor
	CBaseImage( int width, int height, COLOR col );
	virtual ~CBaseImage();	// Destructor

public:
	void reassign2Dpointer();
	BITMAPINFO* m_pBitmapInfo;
	void CreateImage( int width, int height, COLOR col );	// 지정된 color에 해당하는 빈 이미지 Buffer생성
	void MakeBitmapImage(int width, int height, int BitCount);
	void SetBMPInfo(int BitCount,int width, int height, LPBITMAPINFOHEADER m_lpBMIH/*, HPALETTE m_hPalette*/);
	BYTE** malloc2D( int width, int height );	// 2-D Memory Allocation
	void free2D( int height, BYTE** ptr );		// 2-D Memory Free
	bool GetBmpInfo( char filename[256] );		// 파일로부터 Bitmap image 정보를 읽어온다.
	void GetBmpData( char filename[256] );		// 파일로부터 Bitmap data(raw) 정보를 읽어온다.
	void Set1Dto2DimageData( );					// 1D image data -> 2D image data
	void Set2Dto1DimageData();					// 2D image data -> 1D image data

public:
	void SaveBmp( char filename[256] );
	bool LoadBmp(char filename[256]);			// load bitmap file from disk
	// 지정된 이미지 사이즈로 이미지를 출력
	void PaintScaleImage(int X, int Y, int width, int height, CDC* pDC);
	void PaintScaleImage(int X, int Y, int width, int height, HDC hDC);
	void PaintImage(int X, int Y, CPaintDC* pDC);		// 이미지 출력  on CPaintDC
	void PaintImage(int X, int Y, CDC* pDC);			// 이미지 출력  on CDC
	BYTE* GetImageptr1D() {return m_pImage1D; }			// 이미지 포인터 1D 얻기
	BYTE** GetImageptr2D() {return m_pImage2D; }		// 이미지 포인터 2D 얻기
	int GetWidth() {return m_width;}			// 이미지 Width 얻기
	int GetHeight() {return m_height;}			// 이미지 Height 얻기
//	int GetWidth(); //{}			// 이미지 Width 얻기
//	int GetHeight(); //{return m_height;}			// 이미지 Height 얻기
	int GetBitCount() {return m_bitCount; }		// 이미지 Bit Count 얻기
	BYTE* GetImageData1D();						// 1D Image Data 얻기
	void FreeImageData1D( BYTE* ptr1D);			// 1D Image Data Free
	BYTE** GetImageData2D();					// 2D Image Data 얻기
	void FreeImageData2D( BYTE** ptr2D);		// 2D Image Data Free
	void SetImageData1D( BYTE* ptr1D);			// 1D Image Data to Internal buffer
	void SetImageData2D( BYTE** ptr2D);			// 2D Image Data to Internal buffer
	void SetColor(BYTE colGray, COLORREF colRGB);
};

#endif // !defined(AFX_BASEIMAGE_H__9ACE55EF_0BCA_11D4_97F5_0080ADAB9599__INCLUDED_)

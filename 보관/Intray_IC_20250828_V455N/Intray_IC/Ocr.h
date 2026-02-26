// Ocr.h: interface for the COcr class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_OCR_H__D6B480A1_5BAA_47E1_8508_0613B85944E2__INCLUDED_)
#define AFX_OCR_H__D6B480A1_5BAA_47E1_8508_0613B85944E2__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EOCR.h"

#define		MAX_OCR_NUM		10

class COcr : public CObject  
{
public:
	void MakeOcrGroupOutter(RECT rcRect);
	BOOL INS_LoadFont();
	BOOL Initialize(void);
	BOOL FindCharRect(IMG_INFO* pImgInfo, int nCharNum, char* pBuf, int* pScore, int nBufSize, BOOL bAllFind,int InspDevNum);

	typedef struct _INFO_OCR {
		BOOL	bMatch;
		RECT	Rect;		
		POINT	ptCenter;
	}INFO_OCR;


	EOCR		m_eOcr;
	EOCR		m_markOcr; //MarkOCR검사용
	RECT		m_RectOuter;
	INFO_OCR	m_InfoOCR[MAX_OCR_NUM];
	char		m_chStdChar[MAX_OCR_NUM];

	//dihans_131206 , 검사한 ocr 영역의 외곽 사각형
	RECT m_rcOcrGroupOutter;
	RECT GetOcrGroupOutter();

	BOOL LoadFont(void);
	BOOL FontReLoad(void);
	BOOL ApplyParam(void);
	BOOL ApplyParam_MarkOCR(void);
	BOOL SetRectOuter(RECT RectOuter);	
	BOOL SetStdChar(char* pCharStd, int nCharNum);
	BOOL ReFindCharacter(IMG_INFO* pImgInfo, LPRECT pRect, int nCharNum, int nThreshold, BOOL* pbMatch);
	BOOL SetMask(IMG_INFO* pImgInfo, RECT RectMask);
	BOOL GetCharacter(IMG_INFO* pImgInfo, LPRECT pRect, int nCharNum, char* pBuf, int* pScore, int nBufSize, BOOL* pbMatch);
	BOOL InspMarkOCR(CRect RectOCR, char* pBuf, int n);
	

	COcr();
	virtual ~COcr();

};

#endif // !defined(AFX_OCR_H__D6B480A1_5BAA_47E1_8508_0613B85944E2__INCLUDED_)

// Segment.h: interface for the CSegment class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_SEGMENT_H__F251C010_D09E_4F99_9662_60CD2A10E209__INCLUDED_)
#define AFX_SEGMENT_H__F251C010_D09E_4F99_9662_60CD2A10E209__INCLUDED_


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#pragma warning(disable:4786)

#include <list>
#include <deque>
#include <algorithm>
using namespace std;

#include <windows.h>
#include <math.h>


#define SEG_MINCELL		2
#define SEG_DIVIDER		4
#define SEG_FIRST		0xC0
#define SEG_LAST		0x03
#define SEG_EINE		0xAA
#define SEG_ZWEI		0x55

#define SEG_LOWER		0
#define SEG_MIDDLE		0
#define SEG_HIGHER		1



class CSegment  
{
	typedef struct BPTR {
		LPBYTE ptr;
		int cx;
		int cy;
		BYTE bit;
	} BPTR;

	typedef struct BRECT {
		RECT rect;
		bool use;
	} BRECT;

	class RectSize
	{
		int m_rat;
		int m_bx;
		int m_by;

	public:
		RectSize(int rat, int bx, int by) {
			m_rat = rat;
			m_bx = bx;
			m_by = by;
		}

		void operator() (BRECT &rect) {
			if(rect.use)
			{
				rect.rect.left = m_bx + rect.rect.left*m_rat;
				rect.rect.top = m_by + rect.rect.top*m_rat;
				rect.rect.right = m_bx + rect.rect.right*m_rat;
				rect.rect.bottom = m_by + rect.rect.bottom*m_rat;
			}
		}
	};

	

	list<BRECT> m_upper;
	list<BRECT> m_lower;

	inline void UnionRect(RECT &dest, RECT &rt1, RECT &rt2);
	inline bool IsRectCross(RECT &rt1, RECT &rt2);
	inline int RectDist(RECT &r1, RECT &r2);
	void Blob_select(list<RECT> &blocks, list<BRECT> &brect, int width, int height, bool orOperation);
	void Blob_link(list<BRECT> &brect, int dist);
	void Blob_loop(LPBYTE ptr, BYTE bit, int &cx, int &cy, int &width, int &height, int &wln, BYTE sel, RECT &rect);
	void Blob_block(LPBYTE buf, int width, int height, int wln, int cellwidth, int cellheight, bool orOperation);
	void ClearInvalid(list<BRECT> &brect);
	BYTE CalcMean(LPBYTE buf, int width, int height, int pitch, RECT src);

public:

	RECT DFbox;

	BOOL RunInspect(BOOL bGetAvg, LPBYTE pImg, RECT RectIS, int nImgWidth, int nImgHeight);
	BYTE CalcBackground(LPBYTE buf, int width, int height, int pitch, int cellwidth, int cellheight);

	int Blob(LPBYTE buf, int width, int height, int pitch, BYTE thresmin, BYTE thresmax,
		bool isiner, int linkdist, RECT rect, int cellwidth, int cellheight,
		bool orOperation, BYTE invalid, int scan);
	LPRECT Select(int width, int height, LPDWORD count, bool orOperation, int type);
	void Delete(LPRECT blocks);
	void Clear();

	CSegment();
	~CSegment();
};

#endif // !defined(AFX_SEGMENT_H__F251C010_D09E_4F99_9662_60CD2A10E209__INCLUDED_)

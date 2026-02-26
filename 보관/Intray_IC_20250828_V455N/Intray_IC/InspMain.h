#if !defined(AFX_INSPMAIN_H__0ED53E38_980F_441A_9CDC_29B423252CB6__INCLUDED_)
#define AFX_INSPMAIN_H__0ED53E38_980F_441A_9CDC_29B423252CB6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// Insp1.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CInsp1 window
//#include "Piofunc.h"
class CInspMain : public CWnd
{
// Construction
public:
	CInspMain();
	int OperationMode;
    int InspShutNo;
	int CheckType;
	int GrabNo;
	bool bDryRun;
	bool bTeachMode;
	int PrsGrabShut;
	int  PreSrtX,PreSrtY;
	int  BallPreAliDx,BallPreAliDy;
// Attributes
public:


// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CInspMain)
	//}}AFX_VIRTUAL

// Implementation
public:
	void ImgCopy(BYTE* dstImg,BYTE* srcImg);
	void ImgMemset(BYTE *Img);
	void ImgMemset(bool *bFlag);
	void Init();
	void ImgOverFlow(int* x1, int* y1, int* x2, int* y2, int ImgSizeX, int ImgSizeY);

	virtual ~CInspMain();

	// Generated message map functions
protected:
	//{{AFX_MSG(CInspMain)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_INSPMAIN_H__0ED53E38_980F_441A_9CDC_29B423252CB6__INCLUDED_)

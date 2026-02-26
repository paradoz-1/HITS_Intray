#if !defined(AFX_OCRREFERIMG_H__EC0907D1_B757_44F4_A40F_BE8476315CEB__INCLUDED_)
#define AFX_OCRREFERIMG_H__EC0907D1_B757_44F4_A40F_BE8476315CEB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// OcrReferImg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// COcrReferImg dialog

class COcrReferImg : public CDialog
{
// Construction
public:
	COcrReferImg(CWnd* pParent = NULL);   // standard constructor
	float  MAGI;
	int WIDTH;
	int HEIGHT;
	BYTE* Img;
	BITMAPINFO  *m_pBitmapInfo1;
	CRect OrgPosRect;
	float ScrScale;
	HICON m_hIcon;
	void ChangeWindow(box b);
	void ReBuildMarkReferImg(box b,BYTE* ReferTempImgint );
	~COcrReferImg();
	void BitmapInitial();

// Dialog Data
	//{{AFX_DATA(COcrReferImg)
	enum { IDD = IDD_REFER_OCR_IMAGE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(COcrReferImg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(COcrReferImg)
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_OCRREFERIMG_H__EC0907D1_B757_44F4_A40F_BE8476315CEB__INCLUDED_)

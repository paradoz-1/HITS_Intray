#define AFX_MARKREFERIMG_H__52B06111_F299_4C12_BCA4_7810CF789CFD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MarkReferImg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMarkReferImg dialog

class CMarkReferImg : public CDialog
{
// Construction
public:
	HICON m_hIcon;
	void ChangeWindow(box b);
	void ReBuildMarkReferImg(box b,BYTE* ReferTempImgint );
	~CMarkReferImg();
	void BitmapInitial();
	CMarkReferImg(CWnd* pParent = NULL);   // standard constructor
    int WIDTH;
	int HEIGHT;
	BYTE* Img;
	BITMAPINFO  *m_pBitmapInfo1;
	box CharBox[200];
	int MaxCharNum;
	bool bCharInsp[200];
	CRect OrgPosRect;
	float ScrScale;
// Dialog Data
	//{{AFX_DATA(CMarkReferImg)
	enum { IDD = IDD_REFER_IMAGE };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMarkReferImg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMarkReferImg)
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

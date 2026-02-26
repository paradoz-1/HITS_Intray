#if !defined(AFX_MENUDLG_H__CF97C1AC_5AA9_4E03_BE9D_743050DF5A48__INCLUDED_)
#define AFX_MENUDLG_H__CF97C1AC_5AA9_4E03_BE9D_743050DF5A48__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MenuDlg.h : header file
//
//#include "TrackLookButton.h"

/////////////////////////////////////////////////////////////////////////////
// CMenuDlg dialog

class CMenuDlg : public CDialog
{
// Construction

public:
	CMenuDlg(CWnd* pParent = NULL);   // standard constructor


public:
	//Btn Ctl Func
	void BtnCtlMenu();
	bool SetBitmap(UINT ID);
	void CreateMenuButton();
public:
	void MenuEnable(int type);
	CBitmap*	m_pBmp;
	CBitmapButton m_Bit_FileManager;
	//CBitmapButton m_Bit_AutoRun;
	CBitmapButton m_Bit_PreAutoRun;
	CBitmapButton m_Bit_FinAutoRun;
	CBitmapButton m_Bit_DryRun;
	CBitmapButton m_Bit_Stop;
	CBitmapButton m_Bit_Parameter;
	CBitmapButton m_Bit_Dio;
	CBitmapButton m_Bit_Option;
	CBitmapButton m_Bit_Account;
	CBitmapButton m_Bit_Exit;


//	CTrackLookButton OpenBtn;
// Dialog Data  //CTrackLookButton
	//{{AFX_DATA(CMenuDlg)
	enum { IDD = IDD_MENU_DLG };
//	CTrackLookButton m_Exit;
//	CTrackLookButton m_Account;
//	CTrackLookButton m_Option;
//	CTrackLookButton m_Dio;
//	CTrackLookButton m_Parameter;
//	CTrackLookButton m_Stop;
//	CTrackLookButton m_DryRun;
//	CTrackLookButton m_AutoRun;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMenuDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CMenuDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MENUDLG_H__CF97C1AC_5AA9_4E03_BE9D_743050DF5A48__INCLUDED_)

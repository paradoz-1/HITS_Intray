#if !defined(AFX_PASSDLG_H__3D537CC4_A3EB_11D3_92BA_8A3EF09E70AE__INCLUDED_)
#define AFX_PASSDLG_H__3D537CC4_A3EB_11D3_92BA_8A3EF09E70AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PassDlg.h : header file
//
typedef struct
{
  unsigned char chLevel0[100];
  unsigned char chLevel1[100];
  unsigned char chLevel2[100];
  unsigned char chLevel3[100];

}_PASS;

/////////////////////////////////////////////////////////////////////////////
// CPassDlg dialog
#include "BitButton.h"
class CPassDlg : public CDialog
{
// Construction
public:
	CPassDlg(CWnd* pParent = NULL);   // standard constructor
    bool bPassChange[3];
// Dialog Data
	//{{AFX_DATA(CPassDlg)
	enum { IDD = IDD_PASS_DLG };
	CButton	m_PasswordSave;
	CButton	m_Ok;
	CBitButton	c_cancel;
	CComboBox	c_combo;
	//}}AFX_DATA
    bool SetBitmap(UINT ID);
    CBitmap*	m_pBmp;
    CString strPass[3];
	CString newpass[3];
    CString re_enter[3];
    int  nLevel;
    CString str;
    _PASS strpass;
	void WritePassFile();
	void ReadPassFile();
	CBitmap m_bmpOk;
	CBitmap m_bmpPasswordSave;
	CString Str_Operator,Str_Engineer,Str_Administrator,Str_Programmer;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CPassDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CPassDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnChangeOldPass();
	afx_msg void OnChangeReEnterPass();
	afx_msg void OnSelchangeComPass();
	afx_msg void OnChangeNewPass();
	virtual void OnOK();
	afx_msg void OnSetfocusComPass();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnPassSave();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PASSDLG_H__3D537CC4_A3EB_11D3_92BA_8A3EF09E70AE__INCLUDED_)

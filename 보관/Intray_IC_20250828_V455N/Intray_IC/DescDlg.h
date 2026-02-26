//{{AFX_INCLUDES()
#include "msflexgrid.h"
#include "labelcontrol.h"
//}}AFX_INCLUDES

#if !defined(AFX_DESCDLG_H__A545DEE2_C990_4495_8F96_5674FE7862DE__INCLUDED_)
#define AFX_DESCDLG_H__A545DEE2_C990_4495_8F96_5674FE7862DE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// DescDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CDescDlg dialog
#include "Label.h"
#include "GridCtrl.h"
class CDescDlg : public CDialog
{
// Construction
public:
	void ResetYield();
	void Rev_Dummy_OutDescCountUpdate();
	void Rev_Dummy_OutCountUpdate();
	void Rev_Dummy_InCountUpdate();
	void Dummy_OutDescCountUpdate();
	void Dummy_OutCountUpdate();
	void Dummy_InCountUpdate();
	void OutCountUpdate();
	void InCountUpdate();
	void OutSCountUpdate();
	void InXMarkCountUpdate();
	void OutDescCountUpdate();
	void SetText(CLabel* pLabel,int FSize,bool bBold,bool bBackColor,COLORREF bc=F_BLACK,COLORREF ctext=F_WHITE);

	CDescDlg(CWnd* pParent = NULL);   // standard constructor
    HBRUSH m_hBrush;
// Dialog Data
	//{{AFX_DATA(CDescDlg)
	enum { IDD = IDD_DESC_DLG };
	CButton	m_ctrlOcrMenualNum;
	CButton	m_ctrlOcr_4_8;
	CLabel	m_Broken;
	CLabel	m_Align;
	CLabel	m_Contrast;
    CLabel	m_Scratch;
	CLabel	m_OverPrint;
	CLabel	m_MarkPos;
	CLabel	m_MarkAngle;
	CLabel	m_EdgeAlign; //20210514
	CLabel	m_StaticBroken;
	CLabel	m_StaticAlign;
	CLabel	m_StaticContrast;
    CLabel	m_StaticScratch;
	CLabel	m_StaticOverPrint;
	CLabel	m_StaticMarkPos;
	CLabel	m_StaticMarkAngle;
	CLabel	m_StaticEdgeAlign; //20210514
	CLabel  m_StaticPreGood;
	CLabel  m_StaticPreRej;
	CLabel  m_StaticPreYield;
	CLabel  m_StaticPreTotal;
	CLabel  m_StaticFinGood;
	CLabel  m_StaticFinRej;
	CLabel  m_StaticFinYield;
	CLabel  m_StaticFinTotal;
	CLabel  m_PreGood;
	CLabel  m_PreRej;
	CLabel  m_PreYield;
	CLabel  m_PreTotal;
	CLabel  m_FinGood;
	CLabel  m_FinRej;
	CLabel  m_FinYield;
	CLabel  m_FinTotal;
	CLabelControl	m_ActiveXCtl_labelInspType;
	//}}AFX_DATA
    void GridInitial();
	//CGridCtrl m_Grid1;
	//CGridCtrl m_Grid2;
	//CGridCtrl m_Grid3;


	bool bInit;
    int sx,sy,dx,dy;
	int OutGood,OutRej,OutTotal; 
	float OutYield;
	int InGood,InRej,InRej_PIN,InTotal;
	float InYield;
	int OutSGood,OutSRej,OutSTotal;
	float OutSYield;
	int InXMark,InNoMark,InXMarkTotal;
	float InXMarkYield;
	int Broken,Contrast,Scratch,XMark,Align,OverPrint,MarkPos,MarkAngle,EdgeAlign;

//	bool bInit;
//  int sx,sy,dx,dy;
	int Dummy_OutGood,Dummy_OutRej,Dummy_OutTotal; 
	float Dummy_OutYield;
	int Dummy_InGood,Dummy_InRej,Dummy_InRej_PIN,Dummy_InTotal;
	float Dummy_InYield;
	int Dummy_OutSGood,Dummy_OutSRej,Dummy_OutSTotal;
	float Dummy_OutSYield;
	int Dummy_Broken,Dummy_Contrast,Dummy_Scratch,Dummy_Align,Dummy_OverPrint,Dummy_MarkPos,Dummy_MarkAngle,Dummy_EdgeAlign;
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDescDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CDescDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnDestroy();
	afx_msg void OnClickReset();
	afx_msg void OnClickReset2();
	afx_msg void OnClickReset3();
	afx_msg void OnClose();
	afx_msg void OnCheckOcrNum();
	afx_msg void OnCheckOcr48();
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DESCDLG_H__A545DEE2_C990_4495_8F96_5674FE7862DE__INCLUDED_)

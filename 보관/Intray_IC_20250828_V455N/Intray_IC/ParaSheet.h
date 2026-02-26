#if !defined(AFX_PARASHEET_H__5CDDA5A5_B765_4539_859C_4BC94179B3E7__INCLUDED_)
#define AFX_PARASHEET_H__5CDDA5A5_B765_4539_859C_4BC94179B3E7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ParaSheet.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CParaSheet

#include "MarkPara2.h"
#include "Commondef.h"

#include "InOcrParaPage1.h"
#include "InOcrParaPage2.h"

class CParaSheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CParaSheet)

// Construction
public:
	CParaSheet(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CParaSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0,UINT Type=0);

// Attributes
public:
    

    //CPComponents ComponentPage;
	//CPArrays ArrayPage;
    CRect SheetRect;
	CMarkPara2 MarkPara2;

	CInOcrParaPage1   OcrParaPage1;
	CInOcrParaPage2   OcrParaPage2;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CParaSheet)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
public:
	void ValueChangeFunc2(NM_UPDOWN *iUpDown, UINT ID,CWnd* pthis=NULL,int minNum=0, int maxNum=1000);
	void ValueChangeFunc(NM_UPDOWN *iUpDown,UINT ID,CWnd* pthis=NULL);
	void ValueChangeFunc3(NM_UPDOWN *iUpDown, UINT ID,CWnd* pthis=NULL);
	bool DefaultDataOpen(LMARK_PKG_INFO* pDefData);
	void DefaultDataSave(LMARK_PKG_INFO* pDefData);
	int ParaType;
	int OldParaType;
	void SetParaSheetType(int type);
	virtual ~CParaSheet();

	// Generated message map functions
protected:
	//{{AFX_MSG(CParaSheet)
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	virtual BOOL OnInitDialog();
	afx_msg void OnWindowPosChanged(WINDOWPOS FAR* lpwndpos);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PARASHEET_H__5CDDA5A5_B765_4539_859C_4BC94179B3E7__INCLUDED_)

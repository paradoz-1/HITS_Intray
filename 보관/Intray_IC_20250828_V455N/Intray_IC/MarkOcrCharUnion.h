#pragma once


// CMarkOcrCharUnion 대화 상자입니다.

class CMarkOcrCharUnion : public CDialogEx
{
	DECLARE_DYNAMIC(CMarkOcrCharUnion)

public:
	CMarkOcrCharUnion(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMarkOcrCharUnion();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MARK_OCR_CHAR_UNION };
	CString m_strCharUnion[9][5];
 	CEdit m_ctrCharUnion[9][5];
	BOOL m_bUnionCheck[9];

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

protected:
	// Generated message map functions
	//{{AFX_MSG(CMarkOcrCharUnion)
	afx_msg void OnSave();
	afx_msg void OnClose();
	virtual BOOL OnInitDialog();
	afx_msg void OnCheckUnion1();
	afx_msg void OnCheckUnion2();
	afx_msg void OnCheckUnion3();
	afx_msg void OnCheckUnion4();
	afx_msg void OnCheckUnion5();
	afx_msg void OnCheckUnion6();
	afx_msg void OnCheckUnion7();
	afx_msg void OnCheckUnion8();
	afx_msg void OnCheckUnion9();
	void Controlinitial();
	void DataUpdate();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

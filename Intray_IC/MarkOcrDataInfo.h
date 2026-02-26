#pragma once


// CMarkOcrDataInfo 대화 상자입니다.

class CMarkOcrDataInfo : public CDialogEx
{
	DECLARE_DYNAMIC(CMarkOcrDataInfo)

public:
	CMarkOcrDataInfo(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMarkOcrDataInfo();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_MARK_OCR_DATA_INFO };
	CLabelControl	m_ctlMarkOcrLable;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	void SetMarkOcrDisplayData(CString strOcrData);
	virtual BOOL OnInitDialog();
};

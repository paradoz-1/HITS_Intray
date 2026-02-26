#pragma once
#include "labelcontrol.h"


// COcrDataInfo 대화 상자입니다.

class COcrDataInfo : public CDialogEx
{
	DECLARE_DYNAMIC(COcrDataInfo)


public:
	COcrDataInfo(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~COcrDataInfo();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_OCR_DATA_INFO };
	CLabelControl	m_ctlOcrLable;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	void SetOcrDisplayData(CString strOcrData);
};

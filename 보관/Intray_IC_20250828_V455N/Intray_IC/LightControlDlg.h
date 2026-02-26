#pragma once


// CLightControlDlg 대화 상자입니다.

class CLightControlDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CLightControlDlg)

public:
	CLightControlDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CLightControlDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_LIGHT_CONTROL };
public:
	CSliderCtrl	m_SldPreEdgeLight;
	CSliderCtrl	m_SldFinEdgeLight;
	CSliderCtrl	m_SldPreLight;
	CSliderCtrl	m_SldFinLight;
	CSliderCtrl	m_SldFinCrackLight;
	int	m_PreEdgeLightVal;
	int	m_FinEdgeLightVal;
	int	m_PreLightVal;
	int	m_FinLightVal;
	int	m_FinCrackLightVal;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnBnClickedSave();
	afx_msg void OnBnClickedClose();
};

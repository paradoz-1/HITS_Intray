#pragma once


// EDGE_BOXSIZE 대화 상자입니다.

class EDGE_BOXSIZE : public CDialogEx
{
	DECLARE_DYNAMIC(EDGE_BOXSIZE)

public:
	EDGE_BOXSIZE(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~EDGE_BOXSIZE();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_EDGE_BOXSIZE };

public:
	int m_EdgeLength;
	int m_EdgeLength2;
	int m_EdgeWidth;
	int m_EdgeHorPitch;
	int m_EdgeVerPitch;
	int m_EdgeCol0;
	int m_EdgeCol1;
	int m_EdgeCol2;
	int Cam;

protected:
	afx_msg void OnDeltaposSpinLength(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinLength2(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinWidth(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinHorPitch(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinVerPitch(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinCol0(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinCol1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinCol2(NMHDR* pNMHDR, LRESULT* pResult);

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnBnClickedEdgeTeachFinish();
};

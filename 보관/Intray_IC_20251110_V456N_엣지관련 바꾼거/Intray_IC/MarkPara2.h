#include "afxwin.h"
#if !defined(AFX_MARKPARA2_H__0CCCBBB5_C47B_40CF_84BE_68707C7CB2B1__INCLUDED_)
#define AFX_MARKPARA2_H__0CCCBBB5_C47B_40CF_84BE_68707C7CB2B1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// MarkPara2.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CMarkPara2 dialog

class CMarkPara2 : public CPropertyPage
{
	DECLARE_DYNCREATE(CMarkPara2)

// Construction
public:
	CMarkPara2();
	~CMarkPara2();

// Dialog Data
	//{{AFX_DATA(CMarkPara2)
	enum { IDD = IDD_MARK_PARA2 };
	int		m_MaxCharWidth;
	int		m_MaxCharHeight;
	int		m_MinCharHeight;
	int		m_MinCharWidth;
	int		m_ChBroSizeTol;
	int		m_ChContGvTol;
	int		m_MarkPosTol;
	int		m_ScrOffsetTol;
	int		m_ScrSizeTol;
	BOOL	m_bIsChBroken;
	BOOL	m_bIsChContrast;
	BOOL	m_bIsMarkPostion;
	BOOL	m_bIsScratch;
	BOOL	m_bIsOverPrint;
	int		m_OverPrintTol;
	int		m_nBrokenOffsetGV;
	int		m_nOverprintOffsetGV;
	BOOL	m_bIsMarkAngle;
	BOOL	m_bIsRunMarkAngle;
	float	m_MarkAngleTol;
	float	m_RunMarkAngleTol;
	float	m_TeachModelAngleTol;
	int		m_iAngleMatch;
	BOOL	m_bISMarkPosition2;
	int		m_MarkPosBtm;
	int		m_MarkPosLeft;
	int		m_MarkPosRight;
	int		m_MarkPosTop;
	int		m_DefThreshold;
	int		m_DefWidth;
	int		m_DefHeight;
	int		m_MarkPosBtmEx;
	int		m_MarkPosLeftEx;
	int		m_MarkPosRightEx;
	int		m_MarkPosTopEx;
	int		m_nAngBlobWidth;
	int		m_nAngBlobHeight;
	int		m_BlobNumber;
	int		m_MarkAngleBlobGV;
	int		m_nMarkAngleBlobPlusGV;
	int		m_nMarkAngleBlobMinusGV;
	BOOL	m_bUseMask;
	BOOL	m_Chk_Char_Move;
	int		m_nChar_Move;
	int		m_nChar_Move_Rej;
	int		m_CHMOVE_DISTANCE;
	BOOL	m_bIsChBroken_XY_OP;
	int		m_nBroken_Width;
	int		m_nBroken_Height;
	int		m_Character_Counte_Min;
	int		m_Character_Counte_Max;
	BOOL	m_bIsChCounte;
	int		m_MarkPosTol_X;
	int		m_MarkPosTol_Y;
	BOOL	m_bIsDotMark;
	BOOL	m_bIsMarkCenterInsp;
	int		m_nAutoTeach_Offset_Height;
	int		m_nAutoTeach_Offset_Width;
	//Outlet Mark Position Display box // 20230126 By kms
	int		m_nMarkPosDispLeft;
	int		m_nMarkPosDispTop;
	int		m_nMarkPosDispRight;
	int		m_nMarkPosDispBottom;

	//}}AFX_DATA


// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CMarkPara2)
	public:
	virtual BOOL OnSetActive();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CMarkPara2)
	afx_msg void OnClickSave();
	virtual BOOL OnInitDialog();
	afx_msg void OnClickLabelCharBroken();
	afx_msg void OnClickLabelCharOverPrint();
	afx_msg void OnClickLabelCharCont();
	afx_msg void OnClickLabelCharPos();
	afx_msg void OnClickLabelCharScratch();
	afx_msg void OnClickLabelCharSample();
	afx_msg void OnClickLabelXmarkPass();
	afx_msg void OnClickDefOpen();
	afx_msg void OnClickDefSave();
	afx_msg void OnChangeBrokenTol();
	afx_msg void OnChangeOverprintTol();
	afx_msg void OnChangeMarkPosTol();
	afx_msg void OnChangeScratchTol();
	afx_msg void OnChangeXmarkSizeTol();
	afx_msg void OnDeltaposMinCharWidthSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMinCharHeightSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMaxCharWidthSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMaxCharHeightSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposBrokenTolSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposOverprintTolSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposContrastTolSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposScratchTolSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposScrOffsetSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposXmarkChkAreaSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposXmarkOffsetgvSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposXmarkSizeTolSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnClickClose();
	afx_msg void OnChangeMinCharWidth();
	afx_msg void OnChangeMinCharHeight();
	afx_msg void OnChangeMaxCharWidth();
	afx_msg void OnChangeMaxCharHeight();
	afx_msg void OnChangeXmarkChkArea();
	afx_msg void OnClickLabelReverseImage();
	afx_msg void OnDeltaposMarkAteachNumSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnClickLabelXmarkPass2();
	afx_msg void OnDeltaposAngleSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposRunAngleSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposTeachModelAngleSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnChangeMarkAngleTol();
	afx_msg void OnDeltaposSpinBrokenOffsetGv(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposSpinOverprintOffsetGv(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposAngleMatchSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMarkPosTolSpin(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnDeltaposMarkPosTolSpin2(NMHDR* pNMHDR, LRESULT* pResult);
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedDispMarkPos();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MARKPARA2_H__0CCCBBB5_C47B_40CF_84BE_68707C7CB2B1__INCLUDED_)

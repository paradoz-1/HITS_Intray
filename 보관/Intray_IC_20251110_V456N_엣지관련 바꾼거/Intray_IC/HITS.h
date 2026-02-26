// HITS.h : main header file for the HITS application
//

#if !defined(AFX_HITS_H__BF4EC8C7_573A_4521_BF5B_59CBC9217D64__INCLUDED_)
#define AFX_HITS_H__BF4EC8C7_573A_4521_BF5B_59CBC9217D64__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CHITSApp:
// See HITS.cpp for the implementation of this class
//
#include "MainFrm.h"
#include "Gendif.h"
#include "HITSDoc.h"
#include "HITSView.h"
#include "ImgScrnView1.h"
#include "ImgScrnView2.h"
#include "ImgScrnView3.h"
#include "ImgScrnView4.h"
//#include "ImgScrnView5.h"
#include "Commondef.h"
#include "Iodef.h"
#include "config.h"


#ifdef _DEBUG
#pragma comment(lib, "EasyMs60d.lib") 
#pragma comment(lib, "EAviMs60d.lib") 
#pragma comment(lib, "EBgaMs60d.lib") 
#pragma comment(lib, "EBrcMs60d.lib") 
#pragma comment(lib, "EClrMs60d.lib") 
#pragma comment(lib, "EEmcMs60d.lib") 
#pragma comment(lib, "EFndMs60d.lib") 
#pragma comment(lib, "EGgeMs60d.lib") 
#pragma comment(lib, "EImgMs60d.lib") 
#pragma comment(lib, "EInsMs60d.lib") 
#pragma comment(lib, "EMchMs60d.lib") 
#pragma comment(lib, "EMsrMs60d.lib") 
#pragma comment(lib, "EMxcMs60d.lib") 
#pragma comment(lib, "EObjMs60d.lib") 
#pragma comment(lib, "EOcrMs60d.lib") 
#pragma comment(lib, "EOcvMs60d.lib") 
#else
#pragma comment(lib, "EasyMs60.lib") 
#pragma comment(lib, "EAviMs60.lib") 
#pragma comment(lib, "EBgaMs60.lib") 
#pragma comment(lib, "EBrcMs60.lib") 
#pragma comment(lib, "EClrMs60.lib") 
#pragma comment(lib, "EEmcMs60.lib") 
#pragma comment(lib, "EFndMs60.lib") 
#pragma comment(lib, "EGgeMs60.lib") 
#pragma comment(lib, "EImgMs60.lib") 
#pragma comment(lib, "EInsMs60.lib") 
#pragma comment(lib, "EMchMs60.lib") 
#pragma comment(lib, "EMsrMs60.lib") 
#pragma comment(lib, "EMxcMs60.lib") 
#pragma comment(lib, "EObjMs60.lib") 
#pragma comment(lib, "EOcrMs60.lib") 
#pragma comment(lib, "EOcvMs60.lib") 
#endif


class CHITSApp : public CWinApp
{
public:
	HANDLE hTinyPort;
	
	void LoadConfig();
	void SaveConfig();
	CString ConvertRecttoString(CRect rect);
    CRect ConvertStringtoRect(CString str);

	CHITSApp();
    ~CHITSApp();

    CMultiDocTemplate *pDocTemplate2;
	CMultiDocTemplate *pDocTemplate3;
	CMultiDocTemplate *pDocTemplate4;
	CMultiDocTemplate *pDocTemplate5;
	
	_CALIDATA CaliData;
    void	SdataMalloc();
	void	CopyToSave();
	void	CopyToData();
    void   LoadCaliFile();
	void   SaveCaliFile();
	void SaveDefModelPos();
	LMARK_PKG_INFO              MarkPkg;
	stOCRMENUALNUM				stOCRMENUALNUM;
protected:
	//StApi::CStApiAutoInit	m_objStApiAutoInit;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHITSApp)
	public:
	virtual BOOL InitInstance();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	//}}AFX_VIRTUAL

// Implementation
	//{{AFX_MSG(CHITSApp)
	afx_msg void OnAppAbout();
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
extern CHITSApp theApp;
extern CMainFrame* pFrame1;
extern CImgScrnView1* pImgScrnView1;
extern CImgScrnView2* pImgScrnView2;
extern CImgScrnView3* pImgScrnView3;
extern CImgScrnView4* pImgScrnView4;
extern _WCONFIG Wconfig;

extern void Trace(CString str);
extern void ErrMessage(CString str,int Err);

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HITS_H__BF4EC8C7_573A_4521_BF5B_59CBC9217D64__INCLUDED_)

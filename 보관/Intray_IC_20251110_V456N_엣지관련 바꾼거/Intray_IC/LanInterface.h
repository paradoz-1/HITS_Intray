#if !defined(AFX_LANINTERFACE_H__4ACA84BA_826C_4F71_9AD5_717AEA70CC7C__INCLUDED_)
#define AFX_LANINTERFACE_H__4ACA84BA_826C_4F71_9AD5_717AEA70CC7C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// LanInterface.h : header file
//
#include <afxsock.h>
#include <afxinet.h>
#include <direct.h>
/////////////////////////////////////////////////////////////////////////////
// CLanInterface window


class CLanInterface : public CWnd
{
// Construction
public:
	CLanInterface();
	CInternetSession m_Session;
	CFtpConnection *m_pConnection;
	CFtpFileFind *m_pFileFind;
// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CLanInterface)
	public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	//}}AFX_VIRTUAL

// Implementation
public:
	void SetErrorDataPath(CString strPath);
	CString GetErrorDataPath();

	//dihans_140109 , FvData.txt , PvData.txt , ErrorData.txt 의 Path 설정 변수 추가
	CString m_strFvDataPath;
	CString m_strPvDataPath;
	CString m_strErrorDataPath;
	CString m_strToviPath;
	BOOL m_bFileLoadOnce;

	CTime time_Lot;
//	bool m_LotChange;
	void EndTestEnd();
	void Auto_Yield();


	int m_babo_Juns;
	int m_bReadMultiReadOCR;
	CString m_Ftp_PASS;
	CString m_ftp_ID;
	CString m_HereTxt;
	BOOL SendGPD(CString FileName,CString sServer_F_Name);
	void M_ReadConfig();
	void M_FindConfig(char *pFile, int nLength);
	void AutoYieldReset();
	int EmptyTrayNum();
	CString Str_Parse(char* pFile,int nLength);
	void ReadErrorFile(LPVOID lpData);

	void AllAutoModeCheck();


	void ReadJANGBIFile();
	void Auto_Send_Yield();
	CString GetLocalIP();
	void searchOldFolder(CString strPath);
	void WritePreVisData(int *ResData ,int DefectCnt);
	void WriteFinalVisData(int* ResData ,int DefectCnt);
	void ReadJobFile();
    
	void MakeResHeader(char* pFile,int DefectCnt);
	void MakeResData(char* pFile,int* ResData,int DefectCnt);
    void MakeDefPosdata(char* buf,int data,int DecfectCnt);
	void FindJobOcr(char* pFile,int nLength);
    void FindDeviceType(char* pFile,int nLength);
	
	void FindJANGBINO(char* pFile,int nLength);
	void FindJobNo(char* pFile,int nLength);
	void FindInMarkSkip(CString strBuff);
	BOOL m_bInMarkSkip;
	BOOL IsInMarkSkip() { return m_bInMarkSkip; }
	
	int removeRejData(void);
	int countFolder(CString strPath);
	void removeDir(CString strDir);

	void WritePreEmpty();//20200820 Add
	void WritePreEmptyClear();
	void WriteFinalOcrRead();
	void WriteFinalOcrReadClear();

	int RejImgCount;
	int OutRejImgCount;
	virtual ~CLanInterface();
    int JobNo;
	int OldJobNo;
	CString strLot;
	int strLotCmp;
	CString strOcr;
	//CString strLotNo;
	int ColofTray;
	int RowofTray;
	CString strMultiOcrChar;
	// Generated message map functions
protected:
	//{{AFX_MSG(CLanInterface)
	afx_msg void OnTimer(UINT nIDEvent);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_LANINTERFACE_H__4ACA84BA_826C_4F71_9AD5_717AEA70CC7C__INCLUDED_)

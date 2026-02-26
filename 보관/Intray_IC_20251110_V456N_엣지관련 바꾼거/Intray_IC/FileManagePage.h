#if !defined(AFX_FILEMANAGEPAGE_H__0B4A117D_8CAC_43EA_A4E4_5DFE9F1C5631__INCLUDED_)
#define AFX_FILEMANAGEPAGE_H__0B4A117D_8CAC_43EA_A4E4_5DFE9F1C5631__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// FileManagePage.h : header file
//

#include <afx.h>
#include <afxwin.h>
#include <afxinet.h>

/////////////////////////////////////////////////////////////////////////////
// CFileManagePage dialog
#include "MyListBox.h"
class CFileManagePage : public CDialog
{
// Construction
public:
	int m_Chk_device_num;
	BOOL m_bDeviceNOt;
	bool m_bNoMatchFile;
	CString strOpenFile;
	bool bNewDataOpen;
	void DeviceChange(char* buf);
	void DeviceChangeNOT(short num);
	void DeviceChange(short num);
	CFileManagePage(CWnd* pParent = NULL);
	~CFileManagePage();
    LOGFONT lf;
	CFont m_font;
	CString strfname[256];
	int m_IoNum;
	CString strfnum[256];
	bool ChkDirectory();
    void CreateDirectory();
	bool FileOpen(const char* fname);
	bool FileSave(const char *fname); 
	short FindFileType(const char *fn);
    void IOReadDisp();
	void SetIOFileChange();
	CString m_fname;
	CString m_strSavePath;
	char* charPath;
	CString m_filePath;
	int m_nMnlSelectedNum;
	int m_nCurFileNum;
	BOOL bFTP_NOFILE;

	void SearchDirPathDlg( ITEMIDLIST *pidlBrowse,   BROWSEINFO BrInfo, CString& strPath);
	BOOL UserWriteProfileString( CString strFilePath );
	BOOL UserWriteProfileString_Lay( CString strFilePath );
	BOOL UserWriteProfileString_M( CString strFilePath );
	BOOL UserWriteProfileString_Ftp( CString strFilePath );
	BOOL UserReadProfileString( LPCTSTR strFilePath);
	BOOL UserReadProfileString_Lay( LPCTSTR strFilePath);
	BOOL UserReadProfileString_M( LPCTSTR strFilePath);
	BOOL UserReadProfileString_Ftp( LPCTSTR strFilePath);

	// ahn - ftp variable.
	CString m_ftpIP;
	CString m_ftpUser;
	CString m_ftpPW;
	CString m_ftpDir;
	
	CInternetSession m_ftpSession;
	CFtpConnection* m_pFtpCon;
	////////////////////////////
	
	static CFileManagePage* GetPtr() { return m_pThis; }
// Dialog Data
	//{{AFX_DATA(CFileManagePage)
	enum { IDD = IDD_FILE_MANAGER_PAGE };
	CLabel	c_CurFileName;
	CMyListBox	c_filelist;
	BOOL	m_OpenNowSelFile;
	BOOL	m_OpenUserWantFile;
	CString	m_CurFileName;
	CString m_UserFileName;
	BOOL	m_OpenServerFile;
	//}}AFX_DATA
	

// Overrides
	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CFileManagePage)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(CFileManagePage)
	virtual BOOL OnInitDialog();
	afx_msg void OnFileSave();
	afx_msg void OnFileLoad();
	afx_msg void OnChkUserfile();
	afx_msg void OnChkNowselfile();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnSetfocusFileList();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnBtnDir();
	afx_msg void OnChkServerfile();
	afx_msg void OnDestroy();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

private:
	static CFileManagePage* m_pThis;
public:
	afx_msg void OnBnClickedBtnSetFtp();
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_FILEMANAGEPAGE_H__0B4A117D_8CAC_43EA_A4E4_5DFE9F1C5631__INCLUDED_)

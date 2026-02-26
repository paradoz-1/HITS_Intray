#if !defined(AFX_ERRLOGDB_H__71092E74_0245_44AA_AEAA_EF0FC6725E28__INCLUDED_)
#define AFX_ERRLOGDB_H__71092E74_0245_44AA_AEAA_EF0FC6725E28__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ErrLogDb.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CErrLogDb window

class CErrLogDb : public CWnd
{
// Construction
public:
	CErrLogDb();
   

// Attributes
public:
	typedef struct BMP_BUF {
		LPBYTE data;
		DWORD size;
		CString iname;
	} BMP_BUF;
    void MakeNewLogFile(CTime* T);
    int MakeBMP(LPBYTE buf, int width, int height, CRect roi, BMP_BUF *bmp);
	int m_hFile;
	CString m_file;
	CString m_imgpath;
	EImageBW8 r_Image;
    int AddLog(BYTE *Img,LPCSTR name,int sx, int sy, int width, int height,int orgXsize,int orgYsize, bool wrnow);

// Operations
public:
// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CErrLogDb)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CErrLogDb();

	// Generated message map functions
protected:
	//{{AFX_MSG(CErrLogDb)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ERRLOGDB_H__71092E74_0245_44AA_AEAA_EF0FC6725E28__INCLUDED_)

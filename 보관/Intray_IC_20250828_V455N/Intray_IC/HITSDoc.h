// HITSDoc.h : interface of the CHITSDoc class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_HITSDOC_H__055FD1F9_AAE5_400B_BA99_F2120FA36F3B__INCLUDED_)
#define AFX_HITSDOC_H__055FD1F9_AAE5_400B_BA99_F2120FA36F3B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


class CHITSDoc : public CDocument
{
protected: // create from serialization only
	CHITSDoc();
	DECLARE_DYNCREATE(CHITSDoc)

// Attributes
public:
CMDIChildWnd* m_pCam2Form;
CMDIChildWnd* m_pCam3Form;
CMDIChildWnd* m_pCam4Form;
CMDIChildWnd* m_pCam5Form;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHITSDoc)
	public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CHITSDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//{{AFX_MSG(CHITSDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HITSDOC_H__055FD1F9_AAE5_400B_BA99_F2120FA36F3B__INCLUDED_)

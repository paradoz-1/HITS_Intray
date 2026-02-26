// HITSDoc.cpp : implementation of the CHITSDoc class
//

#include "stdafx.h"
#include "HITS.h"
#include "Splash.h"
#include "HITSDoc.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHITSDoc

IMPLEMENT_DYNCREATE(CHITSDoc, CDocument)

BEGIN_MESSAGE_MAP(CHITSDoc, CDocument)
	//{{AFX_MSG_MAP(CHITSDoc)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHITSDoc construction/destruction

CHITSDoc::CHITSDoc()
{
	// TODO: add one-time construction code here
}

CHITSDoc::~CHITSDoc()
{
//  	AfxMessageBox("CHITSDoc");
}


BOOL CHITSDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;
		
	// TODO: add reinitialization code here
	// (SDI documents will reuse this document)
	CHITSApp* pApp =(CHITSApp*)AfxGetApp();
	   
	   /////////////////////////////////
	CMultiDocTemplate* pTemplate =pApp->pDocTemplate2;
	m_pCam2Form =(CMDIChildWnd*)pTemplate ->CreateNewFrame(this, NULL);
	pTemplate->InitialUpdateFrame(m_pCam2Form, this);
	   
	   /*pTemplate =pApp->pDocTemplate3;
       m_pCam3Form =(CMDIChildWnd*)pTemplate ->CreateNewFrame(this,NULL);
	   pTemplate->InitialUpdateFrame(m_pCam3Form,this);
       
		 pTemplate =pApp->pDocTemplate4;
		 m_pCam4Form =(CMDIChildWnd*)pTemplate ->CreateNewFrame(this,NULL);
		 pTemplate->InitialUpdateFrame(m_pCam4Form,this);
		 
		   //pTemplate =pApp->pDocTemplate5;
		   //m_pCam5Form =(CMDIChildWnd*)pTemplate ->CreateNewFrame(this,NULL);
		   //pTemplate->InitialUpdateFrame(m_pCam5Form,this);
       */
	   //pFrame1->SetDocP(this);
	   
   return TRUE;
}



/////////////////////////////////////////////////////////////////////////////
// CHITSDoc serialization

void CHITSDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: add storing code here
	}
	else
	{
		// TODO: add loading code here
	}
}

/////////////////////////////////////////////////////////////////////////////
// CHITSDoc diagnostics

#ifdef _DEBUG
void CHITSDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CHITSDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CHITSDoc commands

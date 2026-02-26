// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__9F4FF10A_BCDB_4127_967E_87A6EAFEF790__INCLUDED_)
#define AFX_STDAFX_H__9F4FF10A_BCDB_4127_967E_87A6EAFEF790__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#include <afxsock.h>		// MFC socket extensions
#include "AniDialog.h"

enum {	Grab_Default, Grab_Edge, Grab_Crack };
#define  USER_MESSAGE (WM_USER+1000)

enum CAM_NO { CN_FINAL=0, CN_PRE, CN_MAX };
enum IMAGE_TYPE { IT_FINAL=0, IT_PRE, IT_PRE_EDGE, IT_FINAL_EDGE, IT_FINAL_CRACK, IT_MAX };
enum ACCESS_LEVEL { OPERATOR=0, ENGINEER, ADMIN, PROGRAMMER };

//#include <vld.h>

#endif // _AFX_NO_AFXCMN_SUPPORT
#include <afxdisp.h> // CG: added by ActiveX Control Containment component
#include <afxcontrolbars.h>

//#define  SOLIOS_M
extern void trace(LPCTSTR lpszFormat, ...);
//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__9F4FF10A_BCDB_4127_967E_87A6EAFEF790__INCLUDED_)

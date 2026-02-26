// ResultValue.h: interface for the CResultValue class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_RESULTVALUE_H__BDC1987B_B802_48F6_A19C_B887D1FA1E54__INCLUDED_)
#define AFX_RESULTVALUE_H__BDC1987B_B802_48F6_A19C_B887D1FA1E54__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class CResultValue  
{
public:
	void init(void);
	typedef struct Log_Save
	{        
		int		Res;
		int		DevNum;
		int		ShutNum;
		char	Char[MAX_OCR_NUM];
		float	ChScore[MAX_OCR_NUM];
	}Log_Save;

	Log_Save	_lSave;
	EImageBW8	r_Image;

	int			POS;
	int			m_Cam;    
    int			m_hFile;
	
	CString		ipath;
	CString		m_path;
	CString		m_file;
	CString		m_imgpath;		
	
	void SetStartText(int Cam);
	void SetData(int Cam, Log_Save Log);
	void SetReturnData(int Cam);
	void SetWindowData(int Cam, int Window);
	int SetOutletRejImg(int OutCount);
	int SetInletRejImg(int InCount);
	//MO
	void SetOutMarkImg(box b, BYTE* ReferTempImgint);

	int countFile(CString strDir);
	CString SearchOldFile(CString strPath);
	
	CResultValue();
	CResultValue(int Cam);
	virtual ~CResultValue();
};

#endif // !defined(AFX_RESULTVALUE_H__BDC1987B_B802_48F6_A19C_B887D1FA1E54__INCLUDED_)

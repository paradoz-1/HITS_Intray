/////////////////////////////////////////////////////////////////////////////
// CIoInterface window

#ifndef     IOINTERFACE_H
#define     IOINTERFACE_H


class CIoInterface : public CWnd
{
// Construction
public:
	CIoInterface();
//	CIoInterface(U16 CardType, U16 CardNum);

// Attributes
public:
   unsigned long TestInput;
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CIoInterface)
	//}}AFX_VIRTUAL
	int m_bWait;
	int m_nStatus;
	int m_nCardNum;
	int m_nCardNum2;
    long ReadSignal();
    void WriteSignal(long val);
	void InitIOCard();
	void CloseIOCard();


// Implementation
public:
	void Init();
	virtual ~CIoInterface();

	// Generated message map functions
protected:
	//{{AFX_MSG(CIoInterface)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
#endif
/////////////////////////////////////////////////////////////////////////////

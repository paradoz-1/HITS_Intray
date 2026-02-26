// Piofunc.h: interface for the Piofunc class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PIOFUNC_H__3EC17EC2_8611_11D2_B906_444553540000__INCLUDED_)
#define AFX_PIOFUNC_H__3EC17EC2_8611_11D2_B906_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#define VISION_READY	1




#define VISION_ALL_CLEAR 100

class Piofunc : public CObject  
{
public:
	void ChangeDataFile();
	void ChangeDeviceData(char* buf);
	void Init();

	Piofunc();
	void IoRet(BYTE *Inb,BYTE *Inb1, BYTE *Inb2, BYTE *Inb3,BYTE *Outb,BYTE *Outb1,BYTE *Outb2,BYTE *Outb3);
	void ManOutsig(BYTE val,BYTE val1,BYTE val2,BYTE val3);
	void SignalOutput(int type);
	virtual ~Piofunc();
	
    
	BYTE InVal0;
	BYTE InVal1;
	BYTE InVal2;
	BYTE InVal3;
	unsigned  long OutVal;
    unsigned char Dev_type;
	unsigned char Old_Dev_type;
	
};


#endif // !defined(AFX_PIOFUNC_H__3EC17EC2_8611_11D2_B906_444553540000__INCLUDED_)

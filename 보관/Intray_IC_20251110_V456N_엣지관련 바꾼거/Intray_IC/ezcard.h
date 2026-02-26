
#include <windows.h>
#include <winioctl.h>
#include <io.h>
#include <process.h>
#include "pci_io.h"

#ifndef __EZ_CARD_H_INCLUDED
#define __EZ_CARD_H_INCLUDED

#ifdef __cplusplus
extern "C" {
#endif


// error code
enum {
	EZ_DEVICE_OPEN_ERROR		= 0x1000,
	EZ_DEVICE_NO_HANDLE
};

// dwFlags definitions

#define		EZLIB_F_INIT		(1<<0)

#define		MAX_CARD_NUMBERS		6


// Ez Card class for the basic I/O operation for the each card

class EzCard
{
	LPOVERLAPPED		ovlIrq[2];
	HANDLE				intrEventHandleIrq[2];

public:

	HANDLE		hDevice;
	BYTE		*IoStart;
	DWORD		pMdl;
	DWORD		dwFlags;

	EzCard(LPCTSTR lpFileName);
	virtual ~EzCard();
	int	Open(LPCTSTR lpFileName);
	int	Close();
	BYTE	*GetBase();
	int	IsInitOk();
	void	WriteWord(DWORD offset,WORD data);
	WORD	ReadWord(DWORD offset);
	void	WriteByte(DWORD offset,BYTE data);
	BYTE	ReadByte(DWORD offset);

};

#ifdef __cplusplus
}
#endif


#endif




#ifndef PCI_IO_H_INCLUDED
#define PCI_IO_H_INCLUDED

#ifdef __cplusplus
extern "C" {
#endif

#define	BOOL	int
#define	BYTE	unsigned char
#define	WORD	unsigned short
#define	DWORD	unsigned long
#define	ULONG	unsigned long


#define  DW_MINUS       0xffffffff

#define  MAX_CARD_NUMS			6
#define  MAX_BASE_ADDR_NUMS		6	  

#pragma pack(1)         /* Assume byte packing throughout */

typedef struct _IOCTLDATA {
	ULONG	Addr;
	ULONG	Data;
	ULONG	Status;
	ULONG	res;
} IOCTLDATA, *PIOCTLDATA;

#pragma pack() 

                         
/////////////////////////
#define INT_END_FLAG          0xffff4444
#define INT_PENDING           0x80000000

#define PCI_NT_DEVICE_NAME          L"\\Device\\ezsys"
#define PCI_WIN32_DEVICE_NAME       L"\\DosDevices\\ezsys"

#define DEVICE_USER_TYPE                  0xd003

#define	PCI_WDM_DEVICE_NAME			"\\\\.\\ezsys"

//////////////////////////////////////
//    PCI DEVICE REGISTER MAP 
//////////////////////////////////////

enum {
	PCI_READ_REGISTER	= 0x800,
	PCI_WRITE_REGISTER,
	PCI_WAIT_INT,
	PCI_CANCEL_WAIT_INT,
	PCI_MAP_IO_BUFFER,
	PCI_UNMAP_IO_BUFFER
};

#define PCI_IOCTL_READ_REGISTER		CTL_CODE( DEVICE_USER_TYPE, PCI_READ_REGISTER,		METHOD_BUFFERED, FILE_ANY_ACCESS)
#define PCI_IOCTL_WRITE_REGISTER	CTL_CODE( DEVICE_USER_TYPE, PCI_WRITE_REGISTER,		METHOD_BUFFERED, FILE_ANY_ACCESS)
#define PCI_IOCTL_WAIT_INT			CTL_CODE( DEVICE_USER_TYPE, PCI_WAIT_INT,			METHOD_BUFFERED, FILE_ANY_ACCESS)
#define PCI_IOCTL_CANCEL_WAIT_INT	CTL_CODE( DEVICE_USER_TYPE, PCI_CANCEL_WAIT_INT,	METHOD_BUFFERED, FILE_ANY_ACCESS)
#define PCI_IOCTL_MAP_IO_BUFFER		CTL_CODE( DEVICE_USER_TYPE, PCI_MAP_IO_BUFFER,		METHOD_BUFFERED, FILE_ANY_ACCESS)
#define PCI_IOCTL_UNMAP_IO_BUFFER	CTL_CODE( DEVICE_USER_TYPE, PCI_UNMAP_IO_BUFFER,	METHOD_BUFFERED, FILE_ANY_ACCESS)

#ifdef __cplusplus
}
#endif

#endif


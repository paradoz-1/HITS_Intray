
#ifndef __EZ_DLL_H__
#define __EZ_DLL_H__

#ifdef __cplusplus
extern "C" {
#endif

extern int _stdcall EZ_Init();
extern int _stdcall EZ_End();
extern int _stdcall EZ_GetMaxCards();
extern	DWORD _stdcall EZ_GetBase(int card_num);
extern	int		_stdcall EZ_WriteWord(int card_num,int offset,unsigned short data);
extern	unsigned short _stdcall EZ_ReadWord(int card_num,int offset);
extern	int		_stdcall EZ_WriteByte(int card_num,int offset,BYTE data);
extern	BYTE	_stdcall EZ_ReadByte(int card_num,int offset);
extern int _stdcall EZ_IoModeSet(int card_num,DWORD *RegAddress);

#ifdef __cplusplus
}
#endif


#endif



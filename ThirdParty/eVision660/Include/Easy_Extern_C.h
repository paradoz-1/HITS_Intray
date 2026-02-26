#ifndef __EASY_EXTERN_C_H__
#define __EASY_EXTERN_C_H__

#include "Easy_Compilers.h"


extern "C"
{
  E_DLL0 void E_DLL1 eVision_Free(void* data);
  E_DLL0 void* E_DLL1 eVision_Malloc(int size);

  E_DLL0 void E_DLL1 InternalDLLMain();
  E_DLL0 void E_DLL1 InternalDLLMainExit();
  E_DLL0 void E_DLL1 TraceSilent();

}

#endif //__EASY_EXTERN_C_H__


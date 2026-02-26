#pragma once

#include <shlwapi.h>					// for PathIsDirectory(), PathFileExists()
#pragma comment (lib, "shlwapi.lib")	// for PathIsDirectory(), PathFileExists()

//디렉토리 존재여부 체크
bool IsDirectoryExists(LPCSTR strPath)
{
	if ( PathIsDirectory( strPath ) )
		return true;
	else
		return false;
}


//  기존 디렉토리가 있을경우 안만들어지고 없으면 만든다. 부모디렉토리가 없어도 생성가능
void CreateDir(char* Path)
{
	char DirName[256] = {0,};  //생성할 디렉토리 이름 
    char* p = Path;     //인자로 받은 디렉토리 
    char* q = DirName;   
 
    while(*p)
    {
        if (('\\' == *p) || ('/' == *p))   //루트디렉토리 혹은 Sub디렉토리 
        {
            if (':' != *(p-1)) 
            {
                CreateDirectory(DirName, NULL);
            }
        }
        *q++ = *p++;
        *q = '\0';
    }

    CreateDirectory(DirName, NULL);  
}

//파일존재여부 체크
bool FileExist(LPCTSTR lpFilePath)
{
	HANDLE hFind;
    WIN32_FIND_DATA fd;
  
    if ((hFind = FindFirstFile(lpFilePath, &fd)) != INVALID_HANDLE_VALUE) {
		FindClose (hFind);
        return TRUE;
    }
     
    return FALSE; 
}


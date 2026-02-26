#ifndef __EASY_AUXILIARYTYPES_H__
#define __EASY_AUXILIARYTYPES_H__

////////////////////////////////////////////////////////////////////////////////////////////////////
// Auxiliary types

// List pointer
struct EListItem;

// Run descriptor
struct ERun
{
  // Pixel pointers
  void* pBeg, * pEnd;

  // Starting point coordinates
  INT16 n16X, n16Y;
};



#endif //__EASY_AUXILIARYTYPES_H__

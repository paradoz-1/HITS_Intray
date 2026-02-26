#if !defined(__EURESYS_H__)
#define __EURESYS_H__


// ****************************************************************************************************
// Euresys namespace
// -----------------
namespace Euresys
{
	// ************************************************************************************************
	// Exception class
	// ---------------
  struct Exception
  {
	  virtual const char* What( ) = 0 ;
  };
}


#endif // !defined(__EURESYS_H__)

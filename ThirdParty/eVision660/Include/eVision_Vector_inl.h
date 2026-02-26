// eVision_Vector_inl.h

#ifndef _eVision_Vector_inl_h_
#define _eVision_Vector_inl_h_

#include "eVision_Vector.h"

namespace Euresys {
  namespace eVision {
    namespace Utils {

      template<class T> inline const T& Vector<T>::ItemAt( INT32 i ) const {
        if (i < 0 || i >= count_)
          throw ::Euresys::eVision::Exception(E_ERROR_PARAMETER_1_OUT_OF_RANGE);
        return data_[i];
      }

      template<class T> inline T& Vector<T>::ItemAt( INT32 i )
      {
        if (i < 0 || i >= count_)
          throw ::Euresys::eVision::Exception(E_ERROR_PARAMETER_1_OUT_OF_RANGE);
        return data_[i];
      }
    }
  }
}
#endif //_eVision_Vector_inl_h_

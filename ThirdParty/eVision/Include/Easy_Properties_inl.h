// Easy_Properties_inl.h

#ifndef Easy_Properties_inl_h_
#define Easy_Properties_inl_h_

#include "Easy_Properties.h"

namespace Euresys 
{
  namespace eVision 
  {
    namespace Utils 
    {
     namespace Properties
     {      

      template<typename OwnerType, typename PropertyType> inline HolderOptT<OwnerType, PropertyType>::operator PropertyType() const 
      {
            if (!_defined)
            {
              throw ::Euresys::eVision::Exception(E_ERROR_UNDEFINED_PROPERTY);
            }
            return _value; 
      }            

      template<typename OwnerType, typename PropertyType> inline void ChkHolderT<OwnerType, PropertyType>::SetValue( const PropertyType& value )
      {
            if ( value < _min )
              throw ::Euresys::eVision::Exception(E_ERROR_PARAMETER_1_OUT_OF_RANGE);
            if ( value > _max )
              throw ::Euresys::eVision::Exception(E_ERROR_PARAMETER_1_OUT_OF_RANGE);
            _value = value;
      }

      template<typename OwnerType, typename PropertyType> inline HolderOpt<OwnerType, PropertyType>::operator PropertyType ( ) const 
      {
            if (!_defined)
              throw ::Euresys::eVision::Exception(E_ERROR_UNDEFINED_PROPERTY);
            return *static_cast<const PropertyType*>(this);
      }        
     }      
    }
  }
}
#endif //Easy_Properties_inl_h_


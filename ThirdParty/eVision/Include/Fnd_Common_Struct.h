#ifndef __EFIND_COMMON_STRUCT_H__
#define __EFIND_COMMON_STRUCT_H__

#include "Easy_Extern_C.h"
#include "Fnd_Extern_C.h"

namespace Euresys {
  namespace eVision {
    struct FoundPattern {
      Euresys::eVision::Point Center;
      FLOAT32 Angle;
      FLOAT32 Scale;
      FLOAT32 Score;
      Euresys::eVision::Utils::Vector<Euresys::eVision::Point> FeaturePoints;
      Euresys::eVision::Utils::Vector<Euresys::eVision::Point> RectangleCorners;

      void Draw(HDC hDC, bool bEdges = false, FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f) {


        FoundPattern_Draw(hDC, reinterpret_cast<const void*>(&FeaturePoints), reinterpret_cast<const void*>(&RectangleCorners), 
          reinterpret_cast<const void*>(&Center), f32PanX, f32PanY, f32ZoomX, f32ZoomY, static_cast<int>(bEdges));

      };

      bool operator== (const FoundPattern& fndPat) const {
        if( fndPat.Center != Center )
          return false;
        if( fndPat.Angle != Angle )
          return false;
        if( fndPat.Scale != Scale )
          return false;
        if( fndPat.Score != Score )
          return false;
        if ( fndPat.FeaturePoints != FeaturePoints)
          return false;
        if ( fndPat.RectangleCorners != RectangleCorners)
          return false;
        return true;
      };
    };
  }
}

#endif //__EFIND_COMMON_STRUCT_H__

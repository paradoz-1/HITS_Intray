#ifndef __EASY_POINTLINESEGMENT_H__
#define __EASY_POINTLINESEGMENT_H__

namespace Euresys
{
  namespace eVision
  {

    struct Point {
      double  x;
      double  y;
      Point( double x_, double y_ ) { 
        x = x_; y = y_; } 
      Point( ) { } 

      bool operator== (const Point& pt) const {
        if (pt.x != x)
          return false;
        if (pt.y != y)
          return false;
        return true;
      }

      bool operator!= (const Point& pt) const {
        if (pt.x != x)
          return true;
        if (pt.y != y)
          return true;
        return false;
      }

      Point operator=(const Point& pt)
      {
        if (this!=&pt)
        {
          x=pt.x;
          y=pt.y;
        }
        return *this;
      }
    };

    struct Line
    {
      double x;
      double y;
      double angle;
    };

    struct Segment: public Line
    {
      double length;
    };

  }
}

#endif //__EASY_POINTLINESEGMENT_H__

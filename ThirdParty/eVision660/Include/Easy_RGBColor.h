#ifndef __EASY_RGBCOLOR_H__
#define __EASY_RGBCOLOR_H__


namespace Euresys
{
  // Simple RGB Color Structure
  class RGBColor
  {
  public:
    int red;
    int green;
    int blue;

    RGBColor()
    {
      red= 0;
      green= 0;
      blue= 0;
    }

    RGBColor(int redIn, int greenIn, int blueIn)
    {
      red= redIn;
      green= greenIn;
      blue= blueIn;
    }

    bool operator==(const RGBColor& color) const
    {
      return ((color.red == red) &&
        (color.green == green) &&
        (color.blue == blue));
    }

    bool operator!=(const RGBColor& color) const
    {
      return !((color.red == red) &&
        (color.green == green) &&
        (color.blue == blue));
    }

    static const RGBColor Black;
    static const RGBColor White;
    static const RGBColor Grey;
    static const RGBColor NoColor;
  };
}


#endif //__EASY_RGBCOLOR_H__

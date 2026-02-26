#ifndef __EASY_PIXELTYPES_H__
#define __EASY_PIXELTYPES_H__

////////////////////////////////////////////////////////////////////////////////////////////////////
// Pixel types

// BW structures
typedef struct EBW8
{
  UINT8 m_un8Value;
  // Default constructor
  EBW8( ) {}
  // Initializing constructor
  EBW8( UINT8 un8Value ) { m_un8Value = un8Value; }
  operator UINT8() const { return m_un8Value; }
} EBW8;

struct EBW16
{
  UINT16 m_un16Value;
  // Default constructor
  EBW16( ) {}
  // Initializing constructor
  EBW16( UINT16 un16Value ) { m_un16Value = un16Value; }
  // Type conversion operator
  operator UINT16() const { return m_un16Value; }
  EBW16& operator+=(const UINT16& un16Value) { m_un16Value = m_un16Value + un16Value; return *this; }
};

struct EBW32
{
  UINT32 m_un32Value;
  // Default constructor
  EBW32( ) {}
  // Initializing constructor
  EBW32( UINT32 un32Value ) { m_un32Value = un32Value; }
  // Type conversion operator
  operator UINT32() const { return m_un32Value; }
  EBW32& operator+=(const UINT32& un32Value) { m_un32Value += un32Value; return *this; }
};

struct EINT32
{
  INT32 m_n32Value;
  // Default constructor
  EINT32( ) {}
  // Initializing constructor
  EINT32( INT32 n32Value ) { m_n32Value = n32Value; }
  // Type conversion operator
  operator INT32() const { return m_n32Value; }
};

struct EF32
{
  FLOAT32 m_f32Value;
  // Default constructor
  EF32( ) {}
  // Initializing constructor
  EF32( FLOAT32 f32Value ) { m_f32Value = f32Value; }
  // Type conversion operator
  operator FLOAT32() const { return m_f32Value; }
};

// RGB triplet, windows 15 bpp bitmap format ( C0 C1 C2 = RGB)
struct EC15
{ 
  UINT16 m_un5C2:5, m_un5C1:5, m_un5C0:5, m_un8Pad:1;

  // Default constructor
  EC15( ) {}

  // Initializing constructor
  EC15( UINT8 un8C0, UINT8 un8C1, UINT8 un8C2) { m_un5C2 = un8C2; m_un5C1 = un8C1; m_un5C0 = un8C0; }
};

// EBW1 : unsigned 32 bit value for black and white monochrome images
struct EBW1
{
  UINT32 m_un32Value;

  // Default constructor
  EBW1( ) {}
  // Initializing constructor
  EBW1( UINT32 un32Value ) { m_un32Value = un32Value; }
  // Type conversion operator
  operator UINT32() const { return m_un32Value; }
};

// RGB triplet, windows 16 bpp bitmap format ( C0 C1 C2 = RGB)
struct EC16
{ 
  UINT16 m_un5C2:5, m_un6C1:6, m_un5C0:5;

  // Default constructor
  EC16( ) {}

  // Initializing constructor
  EC16( UINT8 un8C0, UINT8 un8C1, UINT8 un8C2) { m_un5C2 = un8C2; m_un6C1 = un8C1; m_un5C0 = un8C0; }
};

// RGB triplet, windows 24 bpp bitmap format ( C0 C1 C2 = RGB)
struct EC24
{ 
  UINT8 m_un8C2, m_un8C1, m_un8C0;

  // Default constructor
  EC24( ) {}

  // Initializing constructor
  EC24( UINT8 un8C0, UINT8 un8C1, UINT8 un8C2) { m_un8C2 = un8C2; m_un8C1 = un8C1; m_un8C0 = un8C0; }
};

// RGB triplet, windows 24 bpp bitmap format ( C0 C1 C2 = RGB)
struct EYUY2
{ 
  UINT8 m_un8Y, m_un8U, m_un8V;

  // Default constructor
  EYUY2( ) {}

  // Initializing constructor
  EYUY2( UINT8 un8Y, UINT8 un8U, UINT8 un8V) { m_un8Y= un8Y; m_un8U = un8U; m_un8V = un8V; }
};

// RGB triplet, windows 32 bpp bitmap format ( A C0 C1 C2 = ARGB)
struct EC24A
{ 
  UINT8 m_un8C2, m_un8C1, m_un8C0, m_un8A;

  // Default constructor
  EC24A( ) {}

  // Initializing constructor
  EC24A( UINT8 un8C0, UINT8 un8C1, UINT8 un8C2) { m_un8C2 = un8C2; m_un8C1 = un8C1; m_un8C0 = un8C0; }
};


// Sub-pixel pointer
typedef union
{
  // Offset/sub-coordinates
  struct {
    INT32 n32Offset;
    INT16 n16SubX, n16SubY;
  } Oxy;

  // Coordinates/sub-coordinates
  struct {
    INT32 n32X, n32Y;
  } XxYy;

} ESubPixel64;


struct EComplex64
  // Complex pair
{ 
  FLOAT32 m_f32Re, m_f32Im;
};

struct ERaw32
  // Raw 32 bits
{
  UINT8 un8Byte[4];
};

struct ERaw96
  // Raw 96 bits
{
  UINT8 un8Byte[12];
};

#endif //__EASY_PIXELTYPES_H__

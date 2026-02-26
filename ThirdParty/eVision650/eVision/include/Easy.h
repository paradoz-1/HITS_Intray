////////////////////////////////////////////////////////////////////////////////////////////////////
// Easy.h: Easy library header file for eVision 6.5.0.0
//
// Easy is a general library providing basic support for the other eVision components
//
// Copyright ( c) 1997-2004, Euresys. All rights reserved.
//
#ifndef __EASY_H__
#define __EASY_H__

// Compiler identification
//-----------------------------------------------------------------------------
#if defined __BORLANDC__
  #define E_COMPILER "Borland C++ ( Builder)"
  #define E_COMPILER_VERSION __BORLANDC__
  #if __BORLANDC__ == 0x460
    #define E_BC
    #define E_BC45
    #define E_COMPILER_SHORT_STRING  "BC45"
  #elif __BORLANDC__ == 0x500
    #define E_BC
    #define E_BC50
    #define E_COMPILER_SHORT_STRING  "BC50"
  #elif __BORLANDC__ == 0x510 || __BORLANDC__ == 0x520 || __BORLANDC__ == 0x530
    #define E_BCB
    #define E_BCB1
    #define E_COMPILER_SHORT_STRING  "BcB1"
  #elif __BORLANDC__ == 0x540
    #define E_BCB
    #define E_BCB4
    #define E_COMPILER_SHORT_STRING  "BcB4"
  #elif __BORLANDC__ < 0x560
    #define E_BCB
    #define E_BCB5
    #define E_COMPILER_SHORT_STRING  "BcB5"
  #elif __BORLANDC__ == 0x560
    #define E_BCB
    #define E_BCB6
    #define E_COMPILER_SHORT_STRING  "BcB6"
  #elif __BORLANDC__ > 0x560
    #define E_BCB
    #define E_BCB6
// The following define was intended to identify the patched version but it prevent EasyCheck
// to open a directory with a '+' in the pathname, so it has been commented out
//    #define E_COMPILER_SHORT_STRING  "BcB6+"
    #define E_COMPILER_SHORT_STRING  "BcB6"
  #endif

  // External linkage attributes ( DLL import/export)
  #define E_DLL0
  #if defined E_STATIC
    #define E_DLL1
  #elif defined E_DLL_EXPORT
    #define E_DLL1 __export
  #else
    #define E_DLL1 __import
  #endif

  #define E_STDCALL __stdcall
  #define E_CDECL __cdecl

//-----------------------------------------------------------------------------
#elif defined _MSC_VER

  #define E_COMPILER "Microsoft Visual C++"
  #define E_COMPILER_VERSION _MSC_VER
  #define E_MSVC

  #if ( _MSC_VER == 1000)
    #define E_MSVC4
    #define E_COMPILER_SHORT_STRING   "Ms40"
  #elif ( _MSC_VER == 1100)
    #define E_MSVC5
    #define E_COMPILER_SHORT_STRING   "Ms50"
  #elif ( _MSC_VER == 1200)
    #define E_MSVC6
    #define E_COMPILER_SHORT_STRING   "Ms60"
  #elif ( _MSC_VER == 1300) // Visual Studio .NET
    #define E_MSVC7
    #define E_COMPILER_SHORT_STRING   "Ms70"
  #elif ( _MSC_VER >= 1310) // Visual Studio .NET 2003
    #define E_MSVC71
    #define E_COMPILER_SHORT_STRING   "Ms71"
  #endif

  #if _MSC_VER < 1300
    #pragma warning(disable : 4786) // identifier was truncated to '255' characters in the browser/debug information
    #pragma warning(disable : 4660) // template-class specialization 'identifier' is already instantiated
  #endif

  // External linkage attributes ( DLL import/export)
  #if defined E_STATIC
    #define E_DLL0
  #elif defined E_DLL_EXPORT
    #define E_DLL0 _declspec( dllexport)
  #else
    #define E_DLL0 _declspec( dllimport)
  #endif
  #define E_DLL1

  #define E_STDCALL __stdcall
  #define E_CDECL __cdecl

//-----------------------------------------------------------------------------
#elif defined CADUL

  #define E_COMPILER "CAD-UL Organon CC386"
  #define E_COMPILER_VERSION V612E
  #define CU_

  #define E_STDCALL 
  #define E_CDECL 

  // External linkage attributes ( DLL import/export)
  #define E_DLL0
  #define E_DLL1

//-----------------------------------------------------------------------------
#elif defined __GNUC__

  #define E_COMPILER "GNU C under Linux"
  #define E_GCC
  #define E_COMPILER_SHORT_STRING   "Gcc"
  #define E_DLL0
  #define E_DLL1

  #define E_STDCALL 
  #define E_CDECL 

//-----------------------------------------------------------------------------
#else

  #error Unsupported compiler

#endif
//-----------------------------------------------------------------------------

#define CONSTRUCTOR
#define DESTRUCTOR

// Pack attribute for structures and unions ( needed by GCC only)
#ifdef __GNUC__
  #define E_PACKED __attribute__( ( packed))
#else
  #define E_PACKED
#endif

// Basic data types
typedef int BOOL;
typedef unsigned short UNICHAR;
typedef signed char INT8;
typedef unsigned char UINT8;
typedef signed short INT16;
typedef unsigned short UINT16;
typedef signed int INT32;
typedef unsigned int UINT32;
typedef float FLOAT32;
typedef double FLOAT64;

#ifdef __GNUC__
  typedef long long INT64;
  typedef unsigned long long UINT64;
#else
  typedef __int64 INT64;
  typedef unsigned __int64 UINT64;
#endif

typedef INT8* PINT8;
typedef INT16* PINT16;
typedef INT32* PINT32;
typedef UINT8* PUINT8;
typedef UINT16* PUINT16;
typedef UINT32* PUINT32;
typedef float* PFLOAT32;
typedef double* PFLOAT64;

#include <string>
#include <memory>
#include <vector>
#include <algorithm>
#include <map>
#include <cstdio>
#include <cassert>

#ifndef _WIN32
  
  #if defined E_GCC  // Linux declarations
  
    #include <X11/Xlib.h>
    #include <X11/Xutil.h>
    #include <sys/ipc.h>
    #include <sys/shm.h>
    #include <X11/extensions/XShm.h>
    
    typedef void* HGDIOBJ;

    #if !defined __WINTYPES_H
      typedef struct EDC {
        Display *dpy;
        Drawable d;
	INT32 n32XOffset, n32YOffset;
        GC gc;
        HGDIOBJ GDIObject;

        EDC() { n32XOffset = n32YOffset = 0; }

      } E_PACKED EDC;

      typedef EDC* HDC;
    #endif

  #else

    // STRICT definitions
    // Courtesy of Microsoft Corporation
    struct HWND__ { int unused; };
    typedef struct HWND__ * HWND;
    struct HDC__ { int unused; };
    typedef struct HDC__ * HDC;
    struct HANDLE__ { int unused; };
    typedef struct HANDLE__ * HANDLE;

  #endif

#else
  // the following #define prevents the windows headers from defining min and max, which would break 
  // some of the standard headers
  #define NOMINMAX
  #include <windows.h>
#endif

#if !defined TRUE
  #define TRUE 1
  #define FALSE 0
#endif

#if !defined NULL
  #define NULL 0
#endif

////////////////////////////////////////////////////////////////////////////////
// Numerical limits
//

#ifdef _MSC_VER

  #define INT8_MIN ( ( INT8)-128i8)
  #define INT8_MAX ( ( INT8)127i8)
  #define INT16_MIN ( ( INT16)-32768i16)
  #define INT16_MAX ( ( INT16)32767i16)
  #define INT32_MIN ( ( INT32)-2147483648i32)
  #define INT32_MAX ( ( INT32)2147483647i32)
  #define INT64_MIN ( ( INT64)-0x7FFFFFFFFFFFFFFFui64)
  #define INT64_MAX ( ( INT64)0x7FFFFFFFFFFFFFFFui64)

  #define UINT8_MIN   (static_cast<UINT8>(0))
  #define UINT8_MAX   (static_cast<UINT8>(0xFF))
  #define UINT16_MIN  (static_cast<UINT16>(0))
  #define UINT16_MAX  (static_cast<UINT16>(0xFFFF))
  #define UINT32_MIN  (static_cast<UINT32>(0))
  #define UINT32_MAX  (static_cast<UINT32>(0xFFFFFFFF))
  #define UINT64_MAX  (static_cast<UINT64>(0xFFFFFFFFFFFFFFFF))

#elif defined __GNUC__ || defined E_BCB

  #define INT8_MIN ( ( ( INT8)-127)-1)
  #define INT8_MAX ( ( INT8)127)
  #define INT16_MIN ( ( ( INT16)-32767L)-1)
  #define INT16_MAX ( ( INT16)32767L)
  #define INT32_MIN ( ( ( INT32)-2147483647L)-1)
  #define INT32_MAX ( ( INT32)2147483647L)
  #define INT64_MIN ( ( INT64)-0x7FFFFFFFFFFFFFFFL)
  #define INT64_MAX ( ( INT64)0x7FFFFFFFFFFFFFFFL)

  #define UINT8_MIN   (static_cast<UINT8>(0))
  #define UINT8_MAX   (static_cast<UINT8>(0xFF))
  #define UINT16_MIN  (static_cast<UINT16>(0))
  #define UINT16_MAX  (static_cast<UINT16>(0xFFFF))
  #define UINT32_MIN  (static_cast<UINT32>(0))
  #define UINT32_MAX  (static_cast<UINT32>(0xFFFFFFFF))
  #define UINT64_MAX  (static_cast<UINT64>(0xFFFFFFFFFFFFFFFF))

#else

  #define INT8_MIN ( ( INT8)-128)
  #define INT8_MAX ( ( INT8)127)
  #define INT16_MIN ( ( INT16)-32768L)
  #define INT16_MAX ( ( INT16)32767L)
  #define INT32_MIN ( ( INT32)-2147483648L)
  #define INT32_MAX ( ( INT32)2147483647L)
  #define INT64_MIN ( ( INT64)-0x7FFFFFFFFFFFFFFFL)
  #define INT64_MAX ( ( INT64)0x7FFFFFFFFFFFFFFFL)

  #define UINT8_MIN   (static_cast<UINT8>(0))
  #define UINT8_MAX   (static_cast<UINT8>(0xFF))
  #define UINT16_MIN  (static_cast<UINT16>(0))
  #define UINT16_MAX  (static_cast<UINT16>(0xFFFF))
  #define UINT32_MIN  (static_cast<UINT32>(0))
  #define UINT32_MAX  (static_cast<UINT32>(0xFFFFFFFF))
  #define UINT64_MAX  (static_cast<UINT64>(0xFFFFFFFFFFFFFFFF))

#endif

#define FLOAT32_MAX 3.402823466e+38F
#define FLOAT32_MIN 1.175494351e-38F
#define FLOAT64_MAX 1.7976931348623158e+308
#define FLOAT64_MIN 2.2250738585072014e-308

#define UINT32_UNDEFINED  (static_cast<UINT32>(~0))
#define INT32_UNDEFINED   (static_cast<INT32>(~0))
#define BOOL_UNDEFINED    (static_cast<BOOL>(~0))
#define FLOAT32_UNDEFINED FLOAT32_MAX

////////////////////////////////////////////////////////////////////////////////
// Standard includes
//
#include <iostream>
#include <stdio.h>
 
////////////////////////////////////////////////////////////////////////////////
// Constant definitions
//

// Dragging handle size
#define HALF_HANDLE_SIZE 4

// Output a detailed error message and forward the status
#define ETrace( f) ( EETraceTraceMode( ), f, ETraceFullError( __FILE__, __LINE__, #f))

// Output a detailed error message and exit from the calling function without status
#define ETraceR( f) { f; if ( EGetError( ) != E_OK) return; }

// Output a detailed error message and exit from the calling function with status
#define ETraceRS( f) { f; if ( EGetError( ) != E_OK) return EGetError( ); }

// The following macros are no more in use in eVision libraries 
// but they will remain in the file for backward compatibility.
// Data member access helpers
#define GetBool( Member) \
  protected: BOOL m_b##Member;\
  public: E_DLL0 BOOL E_DLL1  Get##Member( )\
  
#define GetInt32( Member) \
  protected: INT32 m_n32##Member;\
  public: E_DLL0 INT32 E_DLL1  Get##Member( )\
  
#define GetUint32( Member) \
  protected: UINT32 m_un32##Member;\
  public: E_DLL0 UINT32 E_DLL1  Get##Member( )\
  
#define GetFloat32( Member) \
  protected: FLOAT32 m_f32##Member;\
  public: E_DLL0 FLOAT32 E_DLL1  Get##Member( )\
  
#define GetSetBool( Member) \
  protected: BOOL m_b##Member;\
  public: E_DLL0 BOOL E_DLL1  Get##Member( );\
  public: E_DLL0 void E_DLL1  Set##Member( BOOL b##Member)\
  
#define GetSetInt32( Member) \
  protected: INT32 m_n32##Member;\
  public: E_DLL0 INT32 E_DLL1  Get##Member( );\
  public: E_DLL0 void E_DLL1  Set##Member( INT32 n32##Member)\
  
#define GetSetUint32( Member) \
  protected: UINT32 m_un32##Member;\
  public: E_DLL0 UINT32 E_DLL1  Get##Member( );\
  public: E_DLL0 void E_DLL1  Set##Member( UINT32 un32##Member)\
  
#define GetSetFloat32( Member) \
  protected: FLOAT32 m_f32##Member;\
  public: E_DLL0 FLOAT32 E_DLL1  Get##Member( );\
  public: E_DLL0 void E_DLL1  Set##Member( FLOAT32 f32##Member)\
  
#define GetSetEnum( Type, Member) \
  protected: enum Type m_e##Member;\
  public: E_DLL0 enum Type E_DLL1  Get##Member( );\
  public: E_DLL0 void E_DLL1  Set##Member( enum Type e##Member)\
  
// In-ETrace-macro flag
#define E_ETRACE_USED 0x4

// Trace modes
enum E_TRACE_MODE
{
  E_TRACE_DISPLAY_MESSAGE = 0,
  E_TRACE_SILENT = 1,
  E_TRACE_DISPLAY_FULL_MESSAGE = 2,

  E_TRACE_SILENT_ETRACE = E_TRACE_SILENT | E_ETRACE_USED,
  E_TRACE_DISPLAY_MESSAGE_ETRACE = E_TRACE_DISPLAY_MESSAGE | E_ETRACE_USED,
  E_TRACE_DISPLAY_FULL_MESSAGE_ETRACE = E_TRACE_DISPLAY_FULL_MESSAGE | E_ETRACE_USED,
  
  E_TRACE_UNKNOWN  = 0xFFFFFFFF
};

// Selected items processing mode
enum E_SELECTION_MODE
{ 
  E_SELECTED_ANY,
  E_SELECTED_TRUE,
  E_SELECTED_FALSE,
  E_SELECTED_UNKNOWN  = 0xFFFFFFFF
};

// Frame drawing position
enum E_FRAME_POSITION
{
  E_FRAME_ON,
  E_FRAME_INSIDE,
  E_FRAME_OUTSIDE,
  E_FRAME_UNKNOWN  = 0xFFFFFFFF
};

// Pixel data types
enum DATA_TYPE
{ 
  E_DATA_TYPE_UNSIGNED_INT = 1,
  E_DATA_TYPE_SIGNED_INT = 2, 
  E_DATA_TYPE_FLOAT = 4,
  E_DATA_TYPE_UNKNOWN  = 0xFFFFFFFF
};

// Predefined image types
enum E_IMAGE_TYPES
{
  E_BW1,
  E_BW8,
  E_BW16,
  E_BW32,
  E_C15,
  E_C16,
  E_C24,
  E_C24A,
  E_GRADIENT32,
  E_SUBPIXEL64,
  E_COMPLEX64,
  E_RAW32,
  E_RAW96,
  E_YUY2,
  
  E_UNKNOWN  = 0xFFFFFFFF
};

// Predefined vector types
enum VECT_TYPE
{ 
  E_VECT_TYPE_CONTOUR = 1, 
  E_VECT_TYPE_HIST = 2, 
  E_VECT_TYPE_LUT_UINT8 = 3,
  E_VECT_TYPE_SEG = 4, 
  E_VECT_TYPE_PEAK = 5,
  E_VECT_TYPE_MEASURE = 6,
  E_VECT_TYPE_LUT_FLOAT32 = 7,
  E_VECT_TYPE_UNKNOWN  = 0xFFFFFFFF
};

// Data size
enum DATA_SIZE
{
  E_1_BIT_DATA = 1, 
  E_8_BIT_DATA = 2,
  E_16_BIT_DATA = 4, 
  E_32_BIT_DATA = 8, 
  E_64_BIT_DATA = 16,
  E_24_BIT_DATA = 32,
  E_96_BIT_DATA = 64,
  E_24_BITS_PER_PIXEL = E_24_BIT_DATA,
  E_1_BIT_PER_PIXEL = E_1_BIT_DATA, 
  E_8_BITS_PER_PIXEL = E_8_BIT_DATA,
  E_16_BITS_PER_PIXEL = E_16_BIT_DATA, 
  E_32_BITS_PER_PIXEL = E_32_BIT_DATA, 
  E_64_BITS_PER_PIXEL = E_64_BIT_DATA,
  E_96_BITS_PER_PIXEL = E_96_BIT_DATA,
  E_SIZE_DATA_UNKNOWN  = 0xFFFFFFFF
};

// Colorimetric systems
enum E_COLOR_SYSTEM
{ 
  E_COLOR_SYSTEM_NONE,
  
  // Achromatic
  E_COLOR_SYSTEM_BILEVEL,
  E_COLOR_SYSTEM_GRAY_LEVEL,
  
  // Raw color components
  E_COLOR_SYSTEM_XYZ,
  E_COLOR_SYSTEM_RGB,
  //E_COLOR_SYSTEM_CMY, // UNUSED
  //E_COLOR_SYSTEM_CMYK, // UNUSED
  
  // Luminance/chrominance
  E_COLOR_SYSTEM_LAB,
  E_COLOR_SYSTEM_LUV,
  E_COLOR_SYSTEM_YUV,
  E_COLOR_SYSTEM_YIQ,
  
  // Luminance/hue/saturation
  E_COLOR_SYSTEM_LCH,
  E_COLOR_SYSTEM_ISH,
  E_COLOR_SYSTEM_LSH,
  E_COLOR_SYSTEM_VSH,
  E_COLOR_SYSTEM_YSH,
  
  // Labelized
  E_COLOR_SYSTEM_LABELIZED,
  
  // Gradient
  E_COLOR_SYSTEM_GRADIENT,
  
  E_COLOR_SYSTEM_UNKNOWN  = 0xFFFFFFFF
};

enum E_RGB_STANDARD
{
  E_RGB_STANDARD_NTSC,
  E_RGB_STANDARD_PAL,
  E_RGB_STANDARD_SMPTE, // UNUSED
  E_RGB_STANDARD_UNKNOWN  = 0xFFFFFFFF
};

enum E_COLOR_QUANTIZATION
{
  E_COLOR_QUANTIZATION_FULL_RANGE,
  E_COLOR_QUANTIZATION_CCIR_601,
  E_COLOR_QUANTIZATION_UNKNOWN  = 0xFFFFFFFF
};

// + OBSOLETE
enum VECTOR_USE
{
  E_VECT_USE_NONE, 
  E_VECT_USE_HIST, 
  E_VECT_USE_CONTOUR,
  E_VECT_USE_MEASU,
  E_VECT_USE_PROJ, 
  E_VECT_USE_SEG, 
  E_VECT_USE_EXTREM,
  E_VECT_USE_TRANS, 
  E_VECT_USE_COMPARE,
  E_VECT_USE_PEAK,
  E_VECT_USE_LUT,
  E_VECT_USE_UNKNOWN  = 0xFFFFFFFF
};
// - OBSOLETE


// Image file types
enum IMAGE_FILE_TYPES
{ 
  E_FILE_FORMAT_BILEVEL_TIFF,
  E_FILE_FORMAT_GRAY_LEVEL_TIFF,
  E_FILE_FORMAT_COLOR_TIFF,
  E_FILE_FORMAT_PACKED_BILEVEL_TIFF,
  E_FILE_FORMAT_PACKED_GRAY_LEVEL_TIFF,
  E_FILE_FORMAT_PACKED_COLOR_TIFF, // UNUSED
  E_FILE_FORMAT_BILEVEL_BMP,
  E_FILE_FORMAT_GRAY_LEVEL_BMP,
  E_FILE_FORMAT_COLOR_BMP,
  E_FILE_FORMAT_BILEVEL_JPEG, // UNUSED
  E_FILE_FORMAT_GRAY_LEVEL_JPEG,
  E_FILE_FORMAT_COLOR_JPEG,
  
  E_FILE_FORMAT_AUTO,
  
  // Generic types
  E_FILE_FORMAT_TIFF = E_FILE_FORMAT_GRAY_LEVEL_TIFF,
  E_FILE_FORMAT_BMP = E_FILE_FORMAT_GRAY_LEVEL_BMP,
  E_FILE_FORMAT_JPEG = E_FILE_FORMAT_GRAY_LEVEL_JPEG,
  
  E_FILE_FORMAT_UNKNOWN  = 0xFFFFFFFF
};

// Predefined measurement units
enum E_MEASUREMENT_UNITS
{ 
  E_UNIT_NONE,
  E_UNIT_UM, 
  E_UNIT_MM,
  E_UNIT_CM,
  E_UNIT_DM,
  E_UNIT_M,
  E_UNIT_DAM,
  E_UNIT_HM,
  E_UNIT_KM,
  E_UNIT_MIL, 
  E_UNIT_INCH, 
  E_UNIT_FOOT, 
  E_UNIT_YARD, 
  E_UNIT_MILE,
  E_UNIT_UNKNOWN  = 0xFFFFFFFF
};

// Angular modes
enum E_ANGLE_UNITS
{
  E_ANGLE_UNIT_REVOLUTIONS,
  E_ANGLE_UNIT_RADIANS,
  E_ANGLE_UNIT_DEGREES,
  E_ANGLE_UNIT_GRADES,
  E_ANGLE_UNIT_UNKWOWN  = 0xFFFFFFFF
};


// Handle names
enum E_HANDLES
{
  E_HANDLE_NONE,
  E_HANDLE_INSIDE,
  E_HANDLE_NORTH,
  E_HANDLE_EAST,
  E_HANDLE_SOUTH,
  E_HANDLE_WEST,
  E_HANDLE_NORTH_WEST,
  E_HANDLE_SOUTH_WEST,
  E_HANDLE_NORTH_EAST,
  E_HANDLE_SOUTH_EAST,
  E_HANDLE_UNKNOWN  = 0xFFFFFFFF
};

enum E_EVISION_LICENSES
{
  E_EVISION_LICENSE_EASY,
  E_EVISION_LICENSE_EASYIMAGE,
  E_EVISION_LICENSE_EASYCOLOR,
  E_EVISION_LICENSE_EASYOBJECT,
  E_EVISION_LICENSE_EASYMEASURE,
  E_EVISION_LICENSE_EASYOCR,
  E_EVISION_LICENSE_EASYOCV,
  E_EVISION_LICENSE_EASYMATCH,
  E_EVISION_LICENSE_EASYMATRIXCODE,
  E_EVISION_LICENSE_EASYINSPECT,
  E_EVISION_LICENSE_EASYBGA,
  E_EVISION_LICENSE_EASYFIND,
  E_EVISION_LICENSE_EASYGAUGE,
  E_EVISION_LICENSE_EASYBARCODE,
  E_EVISION_LICENSE_SPECIAL1,
  E_EVISION_LICENSE_UNKNOWN = 0xFFFFFFFF
};

////////////////////////////////////////////////////////////////////////////////////////////////////
// Color Systems

typedef struct { FLOAT32 m_f32X, m_f32Y, m_f32Z; } EXYZ;
typedef struct { FLOAT32 m_f32R, m_f32G, m_f32B; } ERGB;
typedef struct { FLOAT32 m_f32Y, m_f32U, m_f32V; } EYUV;
typedef struct { FLOAT32 m_f32Y, m_f32I, m_f32Q; } EYIQ;
typedef struct { FLOAT32 m_f32L, m_f32S, m_f32H; } ELSH;
typedef struct { FLOAT32 m_f32I, m_f32S, m_f32H; } EISH;
typedef struct { FLOAT32 m_f32Y, m_f32S, m_f32H; } EYSH;
typedef struct { FLOAT32 m_f32V, m_f32S, m_f32H; } EVSH;
typedef struct { FLOAT32 m_f32L, m_f32A, m_f32B; } ELAB;
typedef struct { FLOAT32 m_f32L, m_f32C, m_f32H; } ELCH;
typedef struct { FLOAT32 m_f32L, m_f32U, m_f32V; } ELUV;

typedef union EColor
{ 
  EXYZ m_XYZ;
  ERGB m_RGB;
  ELAB m_LAB;
  ELUV m_LUV;
  EYUV m_YUV;
  EYIQ m_YIQ;
  ELCH m_LCH;
  ELSH m_LSH;
  EISH m_ISH;
  EVSH m_VSH;
  EYSH m_YSH;
  
  // Default constructor
  E_DLL0 CONSTRUCTOR E_DLL1             EColor            ( ) {}
                                                      
  // Initializing constructor                         
  E_DLL0 CONSTRUCTOR E_DLL1             EColor            ( FLOAT32 f32C0, FLOAT32 f32C1, FLOAT32 f32C2) {
                                                              m_RGB.m_f32R = f32C0;
                                                              m_RGB.m_f32G = f32C1;
                                                              m_RGB.m_f32B = f32C2;
                                                            }
} EColor;


///////////////////////////////////////////////////////////////////////////////
// class EMeasurementUnit

class EMeasurementUnit
{
public :
  // Constructor. Ex.( 1000., "Km") -> 1000.( m) "Km"
  E_DLL0 CONSTRUCTOR E_DLL1             EMeasurementUnit  ( );
  E_DLL0 CONSTRUCTOR E_DLL1             EMeasurementUnit  ( EMeasurementUnit *pUnit);
  E_DLL0 CONSTRUCTOR E_DLL1             EMeasurementUnit  ( FLOAT32 f32Magnitude, const char* pszName);
  E_DLL0 CONSTRUCTOR E_DLL1             EMeasurementUnit  ( FLOAT32 f32Magnitude, const UNICHAR* pszName);
  
  // Returns the unit name. Ex:( ) -> returns "Km"
  const E_DLL0 char* E_DLL1             GetName           ( );
  const E_DLL0 UNICHAR* E_DLL1          GetNameUnicode    ( );
  const E_DLL0 char* E_DLL1             GetName           ( ) const;
  const E_DLL0 UNICHAR* E_DLL1          GetNameUnicode    ( ) const;
  E_DLL0 void E_DLL1                    SetName           ( const char* pszName);
  E_DLL0 void E_DLL1                    SetNameUnicode    ( const UNICHAR* pszName);
  
  // Get or set the unit magnitude. Ex:( ) -> returns 1000.( m)
  E_DLL0 FLOAT32 E_DLL1                 GetMagnitude      ( ) const { return m_f32Magnitude; }
  E_DLL0 void E_DLL1                    SetMagnitude      ( FLOAT32 f32Magnitude) { m_f32Magnitude = f32Magnitude; }

  // Returns a conversion factor to another unit. Ex:( &Dm) -> returns 100.
  E_DLL0 FLOAT32 E_DLL1                 ConversionFactorTo( EMeasurementUnit& Unit);

  static E_DLL0 EMeasurementUnit* E_DLL1 GetPredefinedUnit( const char* pszUnitName);
  const E_DLL0 BOOL E_DLL1              IsPredefinedUnit  ( ) const;
                                  
protected:                        
  FLOAT32                               m_f32Magnitude; 
                                        
private :                               
  char                                  m_pszName[16];

  static E_DLL0 EMeasurementUnit*       E_DLL1  EPredefinedUnits[];
};


///////////////////////////////////////////////////////////////////////////////
// Global variables

extern E_DLL0 EMeasurementUnit E_DLL1  EUnitNone;

// Metric units 
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_um;
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_mm;
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_cm;
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_dm;
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_m;
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_dam;
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_hm;
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_km;

// Imperial/US units
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_mil; 
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_inch;
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_foot;
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_yard;
extern E_DLL0 EMeasurementUnit E_DLL1  EUnit_mile;

///////////////////////////////////////////////////////////////////////////////
// class EDimensionalValue
class ESerializer;

class EDimensionalValue
{
public :
  // Default constructor ( 1 NoUnit)
  E_DLL0 CONSTRUCTOR E_DLL1               EDimensionalValue ( );
  
  // Constructor; sets the value and unit. Ex:( 3., &Km) -> 3. Km
  E_DLL0 CONSTRUCTOR E_DLL1               EDimensionalValue ( FLOAT32 f32Value, EMeasurementUnit* pUnit);
  
  // Destructor
  virtual E_DLL0 DESTRUCTOR E_DLL1        ~EDimensionalValue( );

  E_DLL0 EDimensionalValue& E_DLL1        operator=         ( const EDimensionalValue& other);
  
  // Get or set value, regardless the unit
  E_DLL0 FLOAT32 E_DLL1                   GetValue          ( ) const { return m_f32Value; }
  E_DLL0 void E_DLL1                      SetValue          ( FLOAT32 f32Value) { m_f32Value = f32Value; }

  // Sets the value and unit. Ex:( 3., &Km) -> 3. Km
  E_DLL0 void E_DLL1                      SetValue          ( FLOAT32 f32Value, EMeasurementUnit* pUnit);
  
  // Returns the value converted to another unit. Ex:( &M) -> 5. Km, return 5000.
  E_DLL0 FLOAT32 E_DLL1                   GetValue          ( EMeasurementUnit* pUnit);
  
  // Returns the current unit. Ex:( ) -> 5. Km, return &Km
  E_DLL0 EMeasurementUnit* E_DLL1         GetUnit           ( );
  E_DLL0 const EMeasurementUnit* E_DLL1   GetUnit           ( ) const;
  
  // Sets a new unit and converts the value. Ex:( &M) -> 5000. M
  E_DLL0 void E_DLL1                      SetUnit           ( EMeasurementUnit* pUnit);

  E_DLL0 void E_DLL1                      Serialize         ( ESerializer*  serializer, UINT32 un32Version = 0xFFFFFFFF);
  E_DLL0 UINT32 E_DLL1                    GetVersion        ( ) const;

protected:
  FLOAT32                                 m_f32Value; 

private :
  EMeasurementUnit                        m_Unit;
  
  static const UINT32                     m_un32FileVersion;
};

///////////////////////////////////////////////////////////////////////////////
// class EStatistics

class EStatistics
{
public:
  // Constructor/destructor
  E_DLL0 CONSTRUCTOR E_DLL1             EStatistics       ( UINT32 un32MaxElements = 0);
  E_DLL0 DESTRUCTOR E_DLL1              ~EStatistics      ( );
  
  // Values
  E_DLL0 void E_DLL1                    Reset             ( UINT32 un32MaxElements);
  E_DLL0 void E_DLL1                    NewElement        ( FLOAT32 f32Value);
  
  // Simple statistics
  E_DLL0 UINT32 E_DLL1                  Count             ( ) { return m_un32NumElements; }
  E_DLL0 FLOAT32 E_DLL1                 Average           ( );
  E_DLL0 FLOAT32 E_DLL1                 Deviation         ( );
  E_DLL0 FLOAT32 E_DLL1                 Minimum           ( );
  E_DLL0 FLOAT32 E_DLL1                 Maximum           ( );

private:
  // Data storage
  UINT32                                m_un32MaxElements;
  UINT32                                m_un32NumElements;
  UINT32                                m_un32NewElement;
  FLOAT32                               *m_pArray;
};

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


////////////////////////////////////////////////////////////////////////////////////////////////////
// Primary colors

extern E_DLL0 EC24 E_DLL1  EBlack24;
extern E_DLL0 EC24 E_DLL1  ERed24;
extern E_DLL0 EC24 E_DLL1  EGreen24;
extern E_DLL0 EC24 E_DLL1  EBlue24;
extern E_DLL0 EC24 E_DLL1  ECyan24;
extern E_DLL0 EC24 E_DLL1  EMagenta24;
extern E_DLL0 EC24 E_DLL1  EYellow24;
extern E_DLL0 EC24 E_DLL1  EWhite24;
extern E_DLL0 EC24 E_DLL1  EGray24;

////////////////////////////////////////////////////////////////////////////////
// Vector classes

class EPlot
{
public:
  // Plot window
  FLOAT64                               m_f64XMin;
  FLOAT64                               m_f64XMax;
  FLOAT64                               m_f64YMin;
  FLOAT64                               m_f64YMax;
                                        
  // Plot viewport                      
  INT32                                 m_n32XMin;
  INT32                                 m_n32XMax;
  INT32                                 m_n32YMin;
  INT32                                 m_n32YMax;
  
  // Automatic Y extent adjustment      
  BOOL                                  m_bAutoYRange;
  void                                  SetYRange         ( INT32 n32YMin, UINT32 un32YMax);
  E_DLL0 void E_DLL1                    SetAutoYRange     ( );
                                  
public:                           
  E_DLL0 void E_DLL1                    DrawAnnotations   ( HDC hDC, INT32 n32Width, INT32 n32Height,
                                                            INT32 n32OrgX, INT32 n32OrgY,
                                                            char* pszXLabel, char* pszYLabel);
  E_DLL0 INT32 E_DLL1                   XView             ( FLOAT64 f64X);
  E_DLL0 INT32 E_DLL1                   YView             ( FLOAT64 f64Y); 
};

////////////////////////////////////////////////////////////////////////////////
// Template vector class
template<class Type> class
#ifdef E_BCB6
E_DLL1
#endif
EVectorTemplate
{
public:
  static  Type              m_PlaceHolder;
  
// Constructor/destructor
// ---------------------------------------------------------------------------
public:
  E_DLL0 CONSTRUCTOR E_DLL1             EVectorTemplate   ( );
  E_DLL0 CONSTRUCTOR E_DLL1             EVectorTemplate   ( UINT32 un32NumElements);
  E_DLL0 CONSTRUCTOR E_DLL1             EVectorTemplate   ( const EVectorTemplate<Type>& Vec);

  virtual  E_DLL0 DESTRUCTOR E_DLL1     ~EVectorTemplate  ( );
  
// Assignment
// ---------------------------------------------------------------------------
public:
   E_DLL0 EVectorTemplate<Type>& E_DLL1 operator=         ( const EVectorTemplate<Type>& Vec);

// Copy
// ---------------------------------------------------------------------------
private :
   void                                 InitEmpty         ( );

public:
   E_DLL0 EVectorTemplate<Type>* E_DLL1 CopyTo            ( EVectorTemplate<Type>* pVec = NULL) const;

protected :
   EVectorTemplate<Type>*               InternalCopyTo    ( EVectorTemplate<Type>* pVec, BOOL bIsACtor) const;
  
public :
// Debug stream
// ---------------------------------------------------------------------------
//  virtual  void                       DumpToStream      ( std::ostream& strm , int indent = 0 ) const;

// Size information
// ---------------------------------------------------------------------------
public:
   E_DLL0 UINT32 E_DLL1                 GetNumElements    ( ) const { return m_un32NumElements; }
  
// Data access
// ---------------------------------------------------------------------------
public:
   E_DLL0 void E_DLL1                   Empty             ( );
   E_DLL0 void E_DLL1                   AddElement        ( Type Element);
   E_DLL0 void E_DLL1                   RemoveElement     ( UINT32 un32Index);
   E_DLL0 Type& E_DLL1                  operator[]        ( UINT32 un32Index) const;
  
// File storage
// ---------------------------------------------------------------------------
protected:
  static UINT8              m_un8Signature;
  static UINT8              m_un8Version;

public:
   E_DLL0 void E_DLL1                   Save              ( const char* pszPathName);
   E_DLL0 void E_DLL1                   Save              ( const UNICHAR* pszPathName);
                                                    
   E_DLL0 void E_DLL1                   Load              ( const char* pszPathName);
   E_DLL0 void E_DLL1                   Load              ( const UNICHAR* pszPathName);
  
   E_DLL0 void E_DLL1                   Serialize         ( void* pFile, BOOL bOutput, UINT32 un32Version);

// Reserved
// ---------------------------------------------------------------------------
protected:
  // Data members
  UINT32                                m_un32NumElements;
  UINT32                                m_un32MaxElements;
  Type*                                 m_pArray;

public:
  E_DLL0 UINT32 E_DLL1                  GetMaxElements    ( ) const { return m_un32MaxElements; }
  E_DLL0 void E_DLL1                    SetMaxElements    ( UINT32 un32MaxElements, BOOL bKeepElements = TRUE);
  E_DLL0 void E_DLL1                    SetNumElements    ( UINT32 un32NumElements);
  E_DLL0 Type* E_DLL1                   GetDataPtr        ( ) const { return m_pArray; }
  E_DLL0 void E_DLL1                    AddElementByRef   ( Type& Element);
  
  E_DLL0 void E_DLL1                    Sift              ( const Type& Element, INT32 (*pfLessThan)( const Type& Element1, const Type& Element2));
};


// Serialization support
// ---------------------------------------------------------------------------

class EOpaqueSerializer;

class E_DLL1 ESerializer
{
public :
  enum FileWriterMode
  {
    Create,
    Overwrite,
    Append
  };
  
  enum ObjectType
  {
    EndOfArchive,
    NotSerializable,
    EMatch = 0x20,
    EImageBW1,
    EImageBW8,
    EImageBW16,
    EImageBW32,
    EImageC15,
    EImageC16,
    EImageC24,
    EImageYUY2,
    EImageC24A,
    EImageSubPixel64,
    EImageComplex64,
    EImageRaw32,
    EImageRaw96,
    EROIBW1,
    EROIBW8,
    EROIBW16,
    EROIBW32,
    EROIC15,
    EROIC16,
    EROIC24,
    EROIYUY2,
    EROIC24A,
    EROISubPixel64,
    EROIComplex64,
    EROIRaw32,
    EROIRaw96,
    EJpegHandler,
    Unknown = 0xffffffff
  };

  enum
  {
    ArchiveFileSig = 0x45
  };

public :
  // allows to retrieve the type of the next object to be read from the archive
  virtual E_DLL0 ObjectType E_DLL1      GetNextObjectType     ( );
  virtual E_DLL0 void E_DLL1            Close                 ( );
  E_DLL0 BOOL E_DLL1                    IsReading             ( ) const;
  E_DLL0 BOOL E_DLL1                    IsWriting             ( ) const;
  E_DLL0 BOOL E_DLL1                    IsEOS                 ( ) const;
  E_DLL0 void E_DLL1                    PushStreamPos         ( );
  E_DLL0 void E_DLL1                    PopAndForgetStreamPos ( );
  E_DLL0 void E_DLL1                    PopAndApplyStreamPos  ( );

public :
  static E_DLL0 ESerializer* E_DLL1     CreateFileWriter      ( const std::string& filePath, FileWriterMode mode = Create);
  static E_DLL0 ESerializer* E_DLL1     CreateFileReader      ( const std::string& filePath);
  static E_DLL0 ESerializer* E_DLL1     CreateFileWriter      ( const std::basic_string<wchar_t>& filePath, FileWriterMode mode = Create);
  static E_DLL0 ESerializer* E_DLL1     CreateFileReader      ( const std::basic_string<wchar_t>& filePath);

// +--------------------------+
// | private interface below  |
// +--------------------------+
public :
  EOpaqueSerializer*                    GetOpaqueSerializer   ( );
  const EOpaqueSerializer*              GetOpaqueSerializer   ( ) const;

protected : 
                                        ESerializer           ( );  
public :
  virtual E_DLL0 DESTRUCTOR E_DLL1      ~ESerializer          ( );
private :
                                        ESerializer           ( const ESerializer& other);
  ESerializer&                          operator=             ( const ESerializer& other);

protected :
  EOpaqueSerializer*                    m_OpaqueSerializer;
};

inline EOpaqueSerializer* ESerializer::GetOpaqueSerializer( )
{
  return m_OpaqueSerializer;
}

inline const EOpaqueSerializer* ESerializer::GetOpaqueSerializer( ) const
{
  return m_OpaqueSerializer;
}

////////////////////////////////////////////////////////////////////////////////
// Image classes

// Base class for generic regions of interest
// Class EGenericROI

class E_DLL1 EGenericROI
{
// Constructor/destructor  
// ---------------------------------------------------------------------------
public:
  E_DLL0 CONSTRUCTOR E_DLL1             EGenericROI       ( );
  E_DLL0 void E_DLL1                    InitEmpty         ( );
  E_DLL0 void E_DLL1                    MakeEmpty         ( );
  virtual E_DLL0 DESTRUCTOR E_DLL1      ~EGenericROI      ( );

// Copy constructor/assignment operator
// ---------------------------------------------------------------------------
private :
  EGenericROI&                          operator=         ( const EGenericROI& sourceObj);
                                        EGenericROI       ( const EGenericROI& sourceObj);

// Creation of an image from a path. The caller is taking ownership of 
// the returned object.
// NULL is returned in case of error, and the global error code is set
// accordingly.
// ---------------------------------------------------------------------------
public :
  static E_DLL0 EGenericROI* E_DLL1   CreateImageFromFile( const char* path);
  static E_DLL0 EGenericROI* E_DLL1   CreateImageFromFile( const wchar_t* path);

// Textual information          
// ---------------------------------------------------------------------------
protected:  
  char*                                 m_pszAuthorASCII;
  UNICHAR*                              m_pszAuthorUnicode;
  char*                                 m_pszCommentASCII;
  UNICHAR*                              m_pszCommentUnicode;
  char*                                 m_pszDateASCII;
  UNICHAR*                              m_pszDateUnicode;
  char*                                 m_pszTitleASCII;
  UNICHAR*                              m_pszTitleUnicode;
                                  
public:
  E_DLL0 const char* E_DLL1             GetAuthor         ( ) const;
  E_DLL0 const UNICHAR* E_DLL1          GetAuthorUnicode  ( ) const;
  E_DLL0 const char* E_DLL1             GetComment        ( ) const;
  E_DLL0 const UNICHAR* E_DLL1          GetCommentUnicode ( ) const;
  E_DLL0 const char* E_DLL1             GetDate           ( ) const;
  E_DLL0 const UNICHAR* E_DLL1          GetDateUnicode    ( ) const;
  E_DLL0 const char* E_DLL1             GetTitle          ( ) const;
  E_DLL0 const UNICHAR* E_DLL1          GetTitleUnicode   ( ) const;
                                  
  E_DLL0 void E_DLL1                    SetAuthor         ( const char* pszAuthor);
  E_DLL0 void E_DLL1                    SetAuthor         ( const UNICHAR* pszAuthor);
  E_DLL0 void E_DLL1                    SetComment        ( const char* pszComment);
  E_DLL0 void E_DLL1                    SetComment        ( const UNICHAR* pszComment);
  E_DLL0 void E_DLL1                    SetDate           ( const char* pszDate);
  E_DLL0 void E_DLL1                    SetDate           ( const UNICHAR* pszDate);
  E_DLL0 void E_DLL1                    SetTitle          ( const char* pszTitle);
  E_DLL0 void E_DLL1                    SetTitle          ( const UNICHAR* pszTitle);
                                  
// ROIs hierarchy               
// ---------------------------------------------------------------------------
public:
  EGenericROI                           *m_pParent;
  EGenericROI                           *m_pSibling;
  EGenericROI                           *m_pDaughter;
                                  
  virtual E_DLL0 EGenericROI* E_DLL1        GetTopParent      ( ) = 0;
  virtual E_DLL0 const EGenericROI* E_DLL1  GetTopParent      ( ) const = 0;
                                  
  E_DLL0 EGenericROI* E_DLL1            GetParent         ( );
  E_DLL0 EGenericROI* E_DLL1            GetNextSiblingROI ( );
  E_DLL0 EGenericROI* E_DLL1            GetFirstSubROI    ( );
  E_DLL0 EGenericROI* E_DLL1            GetNextROI        ( EGenericROI* pStartROI);

  const E_DLL0 EGenericROI* E_DLL1      GetParent         ( ) const;
  const E_DLL0 EGenericROI* E_DLL1      GetNextSiblingROI ( ) const;
  const E_DLL0 EGenericROI* E_DLL1      GetFirstSubROI    ( ) const;
  const E_DLL0 EGenericROI* E_DLL1      GetNextROI        ( const EGenericROI* pStartROI) const;

// Geometry                     
// ---------------------------------------------------------------------------
protected:                        
  INT32                                 m_n32OrgX;
  INT32                                 m_n32OrgY;
  INT32                                 m_n32Width;
  INT32                                 m_n32Height;
                                  
public:
  E_DLL0 INT32 E_DLL1                   GetOrgX           ( ) const;
  E_DLL0 INT32 E_DLL1                   GetOrgY           ( ) const;
  E_DLL0 INT32 E_DLL1                   GetWidth          ( ) const;
  E_DLL0 INT32 E_DLL1                   GetHeight         ( ) const;
                                  
// Absolute geometry            
// ---------------------------------------------------------------------------
public:
  E_DLL0 INT32 E_DLL1                   GetTotalOrgX      ( ) const;
  E_DLL0 INT32 E_DLL1                   GetTotalOrgY      ( ) const;
  E_DLL0 INT32 E_DLL1                   GetTotalWidth     ( ) const;
  E_DLL0 INT32 E_DLL1                   GetTotalHeight    ( ) const;
                                  
// Mask                         
// ---------------------------------------------------------------------------
public:
  virtual void                          ResetMask         ( ) = 0;
  virtual void                          SetRectangleMask  ( INT32 n32OrgX = 0 , INT32 n32OrgY = 0,
                                                            INT32 n32Width = 0, INT32 n32Height = 0) = 0;
  virtual void                          SetEllipseMask    ( INT32 n32OrgX = 0 , INT32 n32OrgY = 0,
                                                            INT32 n32Width = 0, INT32 n32Height = 0) = 0;
  virtual void                          SetBinarizedMask  ( UINT32 un32Threshold) = 0;
  virtual void                          SetObjectMask     ( EListItem* pObject) = 0;
                                  
// Colorimetry                  
// ---------------------------------------------------------------------------
public:
  enum E_COLOR_SYSTEM                   m_eColorSystem;
  
public:
  virtual E_DLL0 void E_DLL1            SetColorSystem    ( ) = 0;
  E_DLL0 void E_DLL1                    SetColorSystem    ( enum E_COLOR_SYSTEM eColorSystem);
  E_DLL0 enum E_COLOR_SYSTEM E_DLL1     GetColorSystem    ( );
                                  
// Spatial resolution           
// ---------------------------------------------------------------------------
public:
  virtual E_DLL0 void E_DLL1            GetPixelDimensions( FLOAT32& f32PixelWidth, FLOAT32& f32PixelHeight,
                                                      EMeasurementUnit*( &pUnitofLength)) = 0;
  virtual E_DLL0 void E_DLL1            GetResolution     ( FLOAT32& f32HorizontalPixelsPerUnit, FLOAT32& f32VerticalPixelsPerUnit,
                                                      EMeasurementUnit*( &pUnitofLength)) = 0;
                                  
  virtual E_DLL0 void E_DLL1            SetPixelDimensions( FLOAT32 f32PixelWidth, FLOAT32 f32PixelHeight,
                                                      EMeasurementUnit* pPixelUnitOfLength = &EUnitNone) = 0;
  virtual E_DLL0 void E_DLL1            SetResolution     ( FLOAT32 f32HorizontalPixelsPerUnit, FLOAT32 f32VerticalPixelsPerUnit,
                                                      EMeasurementUnit* pPixelUnitOfLength = &EUnitNone) = 0;
                                  
// Typing and compatibility     
// ---------------------------------------------------------------------------
public:
  virtual E_DLL0 BOOL E_DLL1                IsAnROI           ( ) = 0;
  virtual E_DLL0 enum E_IMAGE_TYPES E_DLL1  GetType           ( ) const = 0;
                                  
                                  
  virtual E_DLL0 INT32 E_DLL1               GetBitsPerPixel   ( ) const = 0;
  virtual E_DLL0 INT32 E_DLL1               GetPlanesPerPixel ( ) const = 0;
                                  
  virtual E_DLL0 INT16 E_DLL1               SameSize          ( const EGenericROI* pROI) const;
                                  
// Data access                  
// ---------------------------------------------------------------------------
public:
  virtual E_DLL0 BOOL E_DLL1            Void              ( ) const = 0;
  virtual E_DLL0 void E_DLL1            SetSize           ( INT32 n32Width, INT32 n32Height) = 0;
  virtual E_DLL0 void E_DLL1            SetSize           ( EGenericROI* pImage) = 0;
  virtual E_DLL0 void E_DLL1            SetSize           ( const EGenericROI* pImage) = 0;
  virtual E_DLL0 void* E_DLL1           GetGenericImagePtr( const INT32 n32X = 0, const INT32 n32Y = 0) = 0;
  virtual E_DLL0 const void* E_DLL1     GetGenericImagePtr( const INT32 n32X = 0, const INT32 n32Y = 0) const = 0;
  E_DLL0 void* E_DLL1                   GetImagePtr       ( const INT32 n32X = 0, const INT32 n32Y = 0) { return GetGenericImagePtr( n32X, n32Y); }
  E_DLL0 const void* E_DLL1             GetImagePtr       ( const INT32 n32X = 0, const INT32 n32Y = 0) const { return GetGenericImagePtr( n32X, n32Y); }
  virtual E_DLL0 INT32 E_DLL1           GetColPitch       ( ) const = 0;
  virtual E_DLL0 INT32 E_DLL1           GetRowPitch       ( ) const = 0;
  virtual E_DLL0 INT32 E_DLL1           GetImgPitch       ( ) const = 0;
                                  
// Serialization                
// ---------------------------------------------------------------------------
public:
  virtual E_DLL0 void E_DLL1            PartialSerialize  ( void* pFile, BOOL bOutput, UINT32 un32Version) = 0;
  virtual E_DLL0 void E_DLL1            PartialSerialize  ( ESerializer* serializer ) = 0;
  E_DLL0 void E_DLL1                    Load              ( ESerializer* serializer );
  E_DLL0 void E_DLL1                    Load              ( FILE* file);
  E_DLL0 void E_DLL1                    Save              ( ESerializer* serializer );
  E_DLL0 void E_DLL1                    Save              ( FILE* file);
    
protected :
  virtual E_DLL0 void E_DLL1            Serialize         ( ESerializer* serializer, UINT32 un32Version ) = 0;

private :
  virtual E_DLL0 ESerializer::ObjectType E_DLL1   GetSerializationType( ) const = 0;
  virtual E_DLL0 UINT32 E_DLL1                    GetCurrentVersion ( ) const;
  static EGenericROI*                             CreateGenericROIFromArchive( ESerializer* serializer );
  void                                            SerializeStrings  ( ESerializer* serializer, UINT32 un32Version );
  
// Ownership handling
// ---------------------------------------------------------------------------  
protected :
  BOOL                                  m_bAllocated;
public :
  E_DLL0 void E_DLL1                    SetAllocated      ( );
      
// Debug DumpToStream method
// ---------------------------------------------------------------------------
public :
  virtual E_DLL0 void E_DLL1            DumpToStream      ( std::ostream& strm , int indent = 0 ) const;

// Drawing                      
// ---------------------------------------------------------------------------
public:
  E_DLL0 void E_DLL1                    DrawFrame         ( HDC hDC, E_FRAME_POSITION eFramePosition = E_FRAME_ON,
                                                            BOOL bHandles = FALSE,
                                                            FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f,
                                                            FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  virtual void                          DrawMask          ( HDC hDC,
                                                            FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f,
                                                            FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f) = 0;
  virtual E_DLL0 void E_DLL1            Draw              ( HDC hDC,
                                                            FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f) = 0;
                                  
// Helpers                      
// ---------------------------------------------------------------------------
public:
  virtual E_DLL0 UINT32 E_DLL1          GetBitIndex       ( INT32 n32X = 0, INT32 n32Y = 0) = 0;
  virtual E_DLL0 void E_DLL1            NotVoid           ( ) const = 0;
  virtual E_DLL0 INT32 E_DLL1           GetSkip           ( ) const = 0;
                                  
// + OBSOLETE after 5.2         
// ---------------------------------------------------------------------------
public:
  virtual E_DLL0 INT16 E_DLL1           GetBitsPerPixelCode( ) const = 0;
  virtual E_DLL0 INT16 E_DLL1           GetDataType       ( ) = 0;
                                  
  virtual E_DLL0 INT16 E_DLL1           SameDataType      ( EGenericROI* pROI);
  virtual E_DLL0 INT16 E_DLL1           SameSizeDepthType ( EGenericROI* pROI, INT16 n16NumBitsCode, INT16 n16DataType);
  virtual E_DLL0 INT16 E_DLL1           SameDepth         ( EGenericROI* pROI);
  virtual E_DLL0 INT16 E_DLL1           PermittedDepth    ( INT16 n16NumBitsCode);
  virtual E_DLL0 INT16 E_DLL1           PermittedDataType ( INT16 n16DataType);
// ---------------------------------------------------------------------------
// - OBSOLETE after 5.2         
};

///////////////////////////////////////////////////////////////////////////////
// Template class EROI

class EBW8Vector;
class EC24Vector;

///////////////////////////////////////////////////////////////////////////////
// Template class for typed regions of interest
//
template<class Pixel> class EROI: public EGenericROI
{
// Constructor/Destructor
// ---------------------------------------------------------------------------
public:
  E_DLL0 CONSTRUCTOR E_DLL1             EROI              ( );
  E_DLL0 CONSTRUCTOR E_DLL1             EROI              ( EROI<Pixel>* pParent,
                                                            INT32 n32OrgX, INT32 n32OrgY,
                                                            INT32 n32Width, INT32 n32Height);
                                  
  virtual E_DLL0 DESTRUCTOR E_DLL1      ~EROI             ( );

private :
  E_DLL0 void E_DLL1                    InitEmpty         ( );

protected:
  E_DLL0 void E_DLL1                    MakeEmpty         ( );

// Copy constructor and assignment operators ( and service methods)
// ---------------------------------------------------------------------------
public :
  E_DLL0 EROI<Pixel>* E_DLL1            CopyTo            ( EROI<Pixel>* destObj, 
                                                            BOOL         bRecursiveCopy) const;
  E_DLL0 EROI<Pixel>& E_DLL1            operator=         ( const EROI<Pixel>& sourceObj);
  E_DLL0 CONSTRUCTOR E_DLL1             EROI<Pixel>       ( const EROI<Pixel>& sourceObj);
protected :
  E_DLL0 EROI<Pixel>* E_DLL1            InternalCopyTo    ( EROI<Pixel>* destObj, 
                                                            BOOL         bRecursiveCopy, 
                                                            BOOL         isAConstructor) const;
public : 
  // virtual copy constructor
  // NOTE : it does not use a covariant return type because this is not supported by Visual C++ 6.0
  virtual E_DLL0 EROI<Pixel>* E_DLL1    CreateROIClone    ( BOOL bRecursive ) const;
                                  
// Typing                       
// ---------------------------------------------------------------------------
public:
  E_DLL0 BOOL E_DLL1                    IsAnROI           ( );
  E_DLL0 enum E_IMAGE_TYPES E_DLL1      GetType           ( ) const;
                                  
  E_DLL0 INT32 E_DLL1                   GetBitsPerPixel   ( ) const;
  E_DLL0 INT32 E_DLL1                   GetPlanesPerPixel ( ) const;
                                  
// ROIs hierarchy               
// ---------------------------------------------------------------------------
public:
  E_DLL0 EGenericROI* E_DLL1            GetTopParent      ( );
  E_DLL0 const EGenericROI* E_DLL1      GetTopParent      ( ) const;
                                  
  virtual E_DLL0 void E_DLL1            Attach            ( EROI<Pixel>* pParent);
  virtual E_DLL0 void E_DLL1            Detach            ( );
                                  
// Geometry                     
// ---------------------------------------------------------------------------
public:
  E_DLL0 void E_DLL1                    SetOrgX           ( INT32 n32OrgX);
  E_DLL0 void E_DLL1                    SetOrgY           ( INT32 n32OrgY);
  E_DLL0 void E_DLL1                    SetWidth          ( INT32 n32Width);
  E_DLL0 void E_DLL1                    SetHeight         ( INT32 n32Height);
                                  
// Mask                         
// ---------------------------------------------------------------------------
protected:
  BOOL                                  m_bMaskOffsets; 

public:
  EVectorTemplate<ERun>                 m_Mask;
                                  
  E_DLL0 void E_DLL1                    ResetMask         ( );
  E_DLL0 void E_DLL1                    SetRectangleMask  ( INT32 n32OrgX = 0, INT32 n32OrgY = 0,
                                                            INT32 n32EndX = 0, INT32 n32EndY = 0);
  E_DLL0 void E_DLL1                    SetEllipseMask    ( INT32 n32OrgX = 0, INT32 n32OrgY = 0,
                                                            INT32 n32EndX = 0, INT32 n32EndY = 0);
  E_DLL0 void E_DLL1                    SetRingMask       ( FLOAT32 f32InnerFraction);
                                  
  E_DLL0 void E_DLL1                    SetBinarizedMask  ( UINT32 un32Threshold);
  E_DLL0 void E_DLL1                    SetObjectMask     ( EListItem* pObject);
  E_DLL0 BOOL E_DLL1                    GetMaskOffsets    ( ) { return m_bMaskOffsets; }
  E_DLL0 void E_DLL1                    SetMaskOffsets    ( BOOL bMaskOffsets) { m_bMaskOffsets = bMaskOffsets; }
                                  
// Spatial resolution           
// ---------------------------------------------------------------------------
public:
  E_DLL0 void E_DLL1                    GetPixelDimensions( FLOAT32& f32PixelWidth, FLOAT32& f32PixelHeight,
                                                            EMeasurementUnit*( &pUnitofLength));
  E_DLL0 void E_DLL1                    GetResolution     ( FLOAT32& f32HorizontalPixelsPerUnit, FLOAT32& f32VerticalPixelsPerUnit,
                                                            EMeasurementUnit*( &pUnitofLength));
                                  
  E_DLL0 void E_DLL1                    SetPixelDimensions( FLOAT32 f32PixelWidth, FLOAT32 f32PixelHeight,
                                                            EMeasurementUnit* pPixelUnitOfLength = &EUnitNone);
  E_DLL0 void E_DLL1                    SetResolution     ( FLOAT32 f32HorizontalPixelsPerUnit, FLOAT32 f32VerticalPixelsPerUnit,
                                                            EMeasurementUnit* pPixelUnitOfLength = &EUnitNone);
                                  
// Colorimetry                  
// ---------------------------------------------------------------------------
public:
  E_DLL0 void E_DLL1                    SetColorSystem    ( enum E_COLOR_SYSTEM eColorSystem);
  E_DLL0 void E_DLL1                    SetColorSystem    ( );
                                  
// Data access                  
// ---------------------------------------------------------------------------
public:
  E_DLL0 BOOL E_DLL1                    Void              ( ) const { return GetImagePtr( ) == NULL; }
  E_DLL0 void E_DLL1                    SetSize           ( INT32 n32Width, INT32 n32Height);
  E_DLL0 void E_DLL1                    SetSize           ( EGenericROI* pImage);
  E_DLL0 void E_DLL1                    SetSize           ( const EGenericROI* pImage);
  E_DLL0 void E_DLL1                    SetPlacement      ( INT32 n32OrgX, INT32 n32OrgY,
                                                            INT32 n32Width, INT32 n32Height);
                                  
  E_DLL0 void* E_DLL1                   GetGenericImagePtr( const INT32 n32X = 0, const INT32 n32Y = 0);
  E_DLL0 const void* E_DLL1             GetGenericImagePtr( const INT32 n32X = 0, const INT32 n32Y = 0) const;
  E_DLL0 Pixel* E_DLL1                  GetImagePtr       ( const INT32 n32X = 0, const INT32 n32Y = 0);
  E_DLL0 const Pixel* E_DLL1            GetImagePtr       ( const INT32 n32X = 0, const INT32 n32Y = 0) const;
                                  
  E_DLL0 Pixel E_DLL1                   GetPixel          ( INT32 n32X = 0, INT32 n32Y = 0);
  E_DLL0 void E_DLL1                    SetPixel          ( Pixel Value, INT32 n32X = 0, INT32 n32Y = 0);
                                  
  E_DLL0 INT32 E_DLL1                   GetColPitch       ( ) const;
  E_DLL0 INT32 E_DLL1                   GetRowPitch       ( ) const;
  E_DLL0 INT32 E_DLL1                   GetImgPitch       ( ) const;
                                  
// Archival and Serialization
// ---------------------------------------------------------------------------
public:
  E_DLL0 void E_DLL1                    Save              ( const char* pszPathName,
                                                            enum IMAGE_FILE_TYPES eFormat = E_FILE_FORMAT_AUTO);
  E_DLL0 void E_DLL1                    Save              ( const UNICHAR* pszPathName,
                                                            enum IMAGE_FILE_TYPES eFormat = E_FILE_FORMAT_AUTO);
                                                    
  E_DLL0 enum IMAGE_FILE_TYPES E_DLL1   Load              ( const char* pszPathName);
  E_DLL0 enum IMAGE_FILE_TYPES E_DLL1   Load              ( const UNICHAR* pszPathName);
  
  E_DLL0 void E_DLL1                    Save              ( ESerializer* serializer);
  E_DLL0 void E_DLL1                    Save              ( FILE* file);
  E_DLL0 void E_DLL1                    Load              ( ESerializer* serializer);
  E_DLL0 void E_DLL1                    Load              ( FILE* file);


  virtual E_DLL0 void E_DLL1                    PartialSerialize      ( void* pFile, BOOL bOutput, UINT32 un32Version);
  virtual E_DLL0 void E_DLL1                    Serialize             ( ESerializer* serializer, UINT32 un32Version);
  virtual E_DLL0 ESerializer::ObjectType E_DLL1 GetSerializationType  ( ) const;
  virtual E_DLL0 void E_DLL1                    PartialSerialize      ( ESerializer* serializer);

// Debug DumpToStream method
// ---------------------------------------------------------------------------
public :
  virtual E_DLL0 void E_DLL1            DumpToStream      ( std::ostream& strm , int indent = 0 ) const;

// Drawing
// ---------------------------------------------------------------------------
public:
  E_DLL0 void E_DLL1                    Draw              ( HDC hDC,
                                                      FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
  E_DLL0 void E_DLL1                    Draw              ( HDC hDC, EBW8Vector* pGrayScale,
                                                      FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
  E_DLL0 void E_DLL1                    Draw              ( HDC hDC, EC24Vector* pColorScale,
                                                      FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
  E_DLL0 void E_DLL1                    DrawMask          ( HDC hDC,
                                                      FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f,
                                                      FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
// Dragging
// ---------------------------------------------------------------------------
protected:
  INT32                                 m_n32CursorX;
  INT32                                 m_n32CursorY;

public:
  E_DLL0 enum E_HANDLES E_DLL1          HitTest           ( INT32 n32X, INT32 n32Y,
                                                            FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f,
                                                            FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1                    Drag              ( enum E_HANDLES, INT32 n32X, INT32 n32Y,
                                                            FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f,
                                                            FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
// Helpers
// ---------------------------------------------------------------------------
public:
  E_DLL0 void E_DLL1                    NotVoid           ( ) const;
  E_DLL0 UINT32 E_DLL1                  GetBitIndex       ( INT32 n32X = 0, INT32 n32Y = 0);
  E_DLL0 INT32 E_DLL1                   GetSkip           ( ) const;
  
// + OBSOLETE after 5.2
// ---------------------------------------------------------------------------
public:
  E_DLL0 INT16 E_DLL1                   GetBitsPerPixelCode( ) const;
  E_DLL0 INT16 E_DLL1                   GetDataType       ( );
// ---------------------------------------------------------------------------
// - OBSOLETE after 5.2
};

////////////////////////////////////////////////////////////////////////////////////////////////////
// Image classes

template<class Pixel> class E_DLL1 EImage: public EROI<Pixel>
{
// Construction/destruction
// ---------------------------------------------------------------------------
public:
  E_DLL0 CONSTRUCTOR E_DLL1             EImage            ( );
  E_DLL0 CONSTRUCTOR E_DLL1             EImage            ( INT32 n32Width, INT32 n32Height);

  virtual E_DLL0 DESTRUCTOR E_DLL1      ~EImage           ( );

private :
  E_DLL0 void E_DLL1                    InitEmpty         ( );
  E_DLL0 void E_DLL1                    MakeEmpty         ( );

// Copy constructor and assignment operators ( and service methods)
// ---------------------------------------------------------------------------
public :
  E_DLL0 EImage<Pixel>* E_DLL1          CopyTo            ( EImage<Pixel>* destObj, 
                                                            BOOL           bRecursiveCopy) const;
  E_DLL0 EImage<Pixel>& E_DLL1          operator=         ( const EImage<Pixel>& sourceObj);
  E_DLL0 CONSTRUCTOR E_DLL1             EImage<Pixel>     ( const EImage<Pixel>& sourceObj);

protected :  
  E_DLL0 EImage<Pixel>* E_DLL1          InternalCopyTo    ( EImage<Pixel>* destObj, 
                                                            BOOL           bRecursiveCopy, 
                                                            BOOL           isAConstructor) const;
public :
  // virtual copy constructor
  // NOTE : it does not use a covariant return type because this is not supported by Visual C++ 6.0
  virtual E_DLL0 EROI<Pixel>* E_DLL1    CreateROIClone    ( BOOL bRecursive ) const;
  
// Typing/compatibility
// ---------------------------------------------------------------------------
public:
  E_DLL0 BOOL E_DLL1                    IsAnROI           ( );
                                                    
// Geometry                                       
// ---------------------------------------------------------------------------
public:
  E_DLL0 void E_DLL1                    SetSize           ( INT32 n32Width, INT32 n32Height );
  E_DLL0 void E_DLL1                    SetSize           ( EGenericROI* pImage);
  E_DLL0 void E_DLL1                    SetSize           ( const EGenericROI* pImage);

private :
  E_DLL0 void E_DLL1                    SetSize           ( INT32 n32Width, INT32 n32Height, bool bClipChildren );
  

// ROIs hierarchy
// ---------------------------------------------------------------------------
public:
  E_DLL0 EGenericROI* E_DLL1            GetTopParent      ( );
  E_DLL0 const EGenericROI* E_DLL1      GetTopParent      ( ) const;
  
// Data access
// ---------------------------------------------------------------------------
public :
  // Internal allocation
  UINT8                                 *m_pAlloc;
  
  // Internal/external data area
  Pixel                                 *m_pImagePtr;
  
  // Data format
  INT32                                 m_n32BitsPerPixel;
  INT32                                 m_n32BitsPerRow;

public:
  E_DLL0 BOOL E_DLL1                    Void              ( ) { return m_pImagePtr == NULL; }
  E_DLL0 INT32 E_DLL1                   GetBitsPerRow     ( ) const;
  E_DLL0 void* E_DLL1                   GetGenericImagePtr( const INT32 n32X = 0, const INT32 n32Y = 0);
  E_DLL0 const void* E_DLL1             GetGenericImagePtr( const INT32 n32X = 0, const INT32 n32Y = 0) const;
  E_DLL0 void E_DLL1                    SetImagePtr       ( void* pImagePtr, INT32 n32BitsPerRow = 0);
  E_DLL0 void E_DLL1                    SetImagePtr       ( INT32 n32Width, INT32 n32Height,
                                                            void* pImagePtr, INT32 n32BitsPerRow = 0);
  
// Spatial resolution
// ---------------------------------------------------------------------------
private:
  EDimensionalValue                     m_PixelWidth;
  EDimensionalValue                     m_PixelHeight;
  
public:
  E_DLL0 void E_DLL1                    GetPixelDimensions( FLOAT32& f32PixelWidth, FLOAT32& f32PixelHeight,
                                                            EMeasurementUnit*( &pUnitofLength));
  E_DLL0 void E_DLL1                    GetResolution     ( FLOAT32& f32HorizontalPixelsPerUnit, FLOAT32& f32VerticalPixelsPerUnit,
                                                            EMeasurementUnit*( &pUnitofLength));
                                  
  E_DLL0 void E_DLL1                    SetPixelDimensions( FLOAT32 f32PixelWidth, FLOAT32 f32PixelHeight,
                                                            EMeasurementUnit* pPixelUnitOfLength = &EUnitNone);
  E_DLL0 void E_DLL1                    SetResolution     ( FLOAT32 f32HorizontalPixelsPerUnit, FLOAT32 f32VerticalPixelsPerUnit,
                                                            EMeasurementUnit* pPixelUnitOfLength = &EUnitNone);
                                  
// Archival and Serialization
// ---------------------------------------------------------------------------
public:
  E_DLL0 void E_DLL1                    Save              ( const char* pszPathName,
                                                            enum IMAGE_FILE_TYPES eFormat = E_FILE_FORMAT_AUTO);
  E_DLL0 void E_DLL1                    Save              ( const UNICHAR* pszPathName,
                                                            enum IMAGE_FILE_TYPES eFormat = E_FILE_FORMAT_AUTO);
                                                    
  E_DLL0 enum IMAGE_FILE_TYPES E_DLL1   Load              ( const char* pszPathName);
  E_DLL0 enum IMAGE_FILE_TYPES E_DLL1   Load              ( const UNICHAR* pszPathName);

  E_DLL0 void E_DLL1                    Serialize         ( ESerializer* serializer, UINT32 un32Version );
  E_DLL0 void E_DLL1                    Save              ( ESerializer* serializer );
  E_DLL0 void E_DLL1                    Save              ( FILE* pFile);
  E_DLL0 void E_DLL1                    Load              ( ESerializer* serializer );
  E_DLL0 void E_DLL1                    Load              ( FILE* pFile);
  E_DLL0 void E_DLL1                    PartialSerialize  ( void* pFile, BOOL bOutput, UINT32 un32Version);
  virtual E_DLL0 void E_DLL1            PartialSerialize  ( ESerializer* serializer );

private :
  virtual E_DLL0 ESerializer::ObjectType E_DLL1   GetSerializationType( ) const;


// Debug DumpToStream method
// ---------------------------------------------------------------------------
public :
  virtual E_DLL0 void E_DLL1            DumpToStream      ( std::ostream& strm , int indent = 0 ) const;

// Drawing                                        
// ---------------------------------------------------------------------------
public:
  E_DLL0 void E_DLL1                    Draw              ( HDC hDC,
                                                            FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
  E_DLL0 void E_DLL1                    Draw              ( HDC hDC, EBW8Vector* pGrayScale,
                                                            FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
  E_DLL0 void E_DLL1                    Draw              ( HDC hDC, EC24Vector* pColorScale,
                                                            FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
  E_DLL0 void E_DLL1                    DrawMask          ( HDC hDC,
                                                            FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f,
                                                            FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
// Helpers
// ---------------------------------------------------------------------------
public:
  E_DLL0 UINT32 E_DLL1                  GetBitIndex       ( INT32 n32X = 0, INT32 n32Y = 0);

// Friends functions
// ---------------------------------------------------------------------------
  static E_DLL0 void E_DLL1  SwapImages( EImage<Pixel>* pSrc, EImage<Pixel>* pDst);
};

// Predefined ROI types
typedef EROI<EBW1> EROIBW1;
typedef EROI<EBW8> EROIBW8;
typedef EROI<EBW16> EROIBW16;
typedef EROI<EBW32> EROIBW32;
typedef EROI<EC15> EROIC15;
typedef EROI<EC16> EROIC16;
typedef EROI<EC24> EROIC24;
typedef EROI<EYUY2> EROIYUY2;
typedef EROI<EC24A> EROIC24A;
typedef EROI<ESubPixel64> EROISubPixel64;
typedef EROI<EComplex64> EROIComplex64;
typedef EROI<ERaw32> EROIRaw32;
typedef EROI<ERaw96> EROIRaw96;

// Predefined image types
typedef EImage<EBW1> EImageBW1;
typedef EImage<EBW8> EImageBW8;
typedef EImage<EBW16> EImageBW16;
typedef EImage<EBW32> EImageBW32;
typedef EImage<EC15> EImageC15;
typedef EImage<EC16> EImageC16;
typedef EImage<EC24> EImageC24;
typedef EImage<EYUY2> EImageYUY2;
typedef EImage<EC24A> EImageC24A;
typedef EImage<ESubPixel64> EImageSubPixel64;
typedef EImage<EComplex64> EImageComplex64;
typedef EImage<ERaw32> EImageRaw32;
typedef EImage<ERaw96> EImageRaw96;


////////////////////////////////////////////////////////////////////////////////
// EVector class
//

// Predefined vector types

class E_DLL1 EBW8Vector: public EVectorTemplate<EBW8>, public EPlot
{
public:
  // Mandated to avoid confusion with the copy constructor
  E_DLL0 CONSTRUCTOR E_DLL1  EBW8Vector( UINT32 un32MaxElements = 0, BOOL bUnsigned = TRUE);
  
  // Drawing
  E_DLL0 void E_DLL1  SetYRange( INT32 n32YMin = 0, UINT32 un32YMax = 255);
  E_DLL0 void E_DLL1  Draw( HDC hDC, FLOAT32 f32Width, FLOAT32 f32Height, FLOAT32 f32OrgX = 0.f, FLOAT32 f32OrgY = 0.f);
  
  // Initialization
  E_DLL0 void E_DLL1  SetupGainOffset( FLOAT32 f32Gain, FLOAT32 f32Offset = 0, FLOAT32 f32Gamma = 1);
  E_DLL0 void E_DLL1  SetupThreshold( EBW8 bw8Threshold, EBW8 bw8Black = 0, EBW8 bw8White = 255);
  
  // Statistics
  E_DLL0 FLOAT32 E_DLL1  WeighedMoment( UINT32 un32From = 0, UINT32 un32To = ~0);

  // Miscellaneous
  E_DLL0 BOOL E_DLL1  GetUnsigned( ) { return m_bUnsigned; }
  E_DLL0 void E_DLL1  SetUnsigned( BOOL bUnsigned) { m_bUnsigned = bUnsigned; }

protected:
  // Signedness
  BOOL m_bUnsigned;
};

class E_DLL1 EBW16Vector: public EVectorTemplate<EBW16>, public EPlot
{
public:
  // Mandated to avoid confusion with the copy constructor
  E_DLL0 CONSTRUCTOR E_DLL1  EBW16Vector( UINT32 un32MaxElements = 0, BOOL bUnsigned = TRUE);
  
  E_DLL0 void E_DLL1  SetYRange( INT32 n32YMin = 0, UINT32 un32YMax = 65535);
  E_DLL0 void E_DLL1  Draw( HDC hDC, FLOAT32 f32Width, FLOAT32 f32Height, FLOAT32 f32OrgX = 0.f, FLOAT32 f32OrgY = 0.f);
  
  // Statistics
  E_DLL0 FLOAT32 E_DLL1  WeighedMoment( UINT32 un32From = 0, UINT32 un32To = ~0);

  // Miscellaneous
  E_DLL0 BOOL E_DLL1  GetUnsigned( ) { return m_bUnsigned; }
  E_DLL0 void E_DLL1  SetUnsigned( BOOL bUnsigned) { m_bUnsigned = bUnsigned; }

protected:
  // Signedness
  BOOL m_bUnsigned;
};

class EBW32Vector : public EVectorTemplate<EBW32>, public EPlot
{
public:
  // Mandated to avoid confusion with the copy constructor
  E_DLL0 CONSTRUCTOR E_DLL1  EBW32Vector( UINT32 un32MaxElements = 0, BOOL bUnsigned = TRUE);
  
  E_DLL0 void E_DLL1  SetYRange( INT32 n32YMin = 0, UINT32 un32YMax = 4294967295U);
  E_DLL0 void E_DLL1  Draw( HDC hDC, FLOAT32 f32Width, FLOAT32 f32Height, FLOAT32 f32OrgX = 0.f, FLOAT32 f32OrgY = 0.f);
  
  // Statistics
  E_DLL0 FLOAT32 E_DLL1  WeighedMoment( UINT32 un32From = 0, UINT32 un32To = ~0);

  // Miscellaneous
  E_DLL0 void E_DLL1  SetUnsigned( BOOL bUnsigned) { m_bUnsigned = bUnsigned; }
  E_DLL0 BOOL E_DLL1  GetUnsigned( ) { return m_bUnsigned; }

protected:
  // Signedness
  BOOL m_bUnsigned;
  };

class EC24Vector : public EVectorTemplate<EC24>, public EPlot
{
public:
  // Mandated to avoid confusion with the copy constructor
  E_DLL0 CONSTRUCTOR E_DLL1  EC24Vector( UINT32 un32MaxElements = 0);
  
  E_DLL0 void E_DLL1  SetYRange( INT32 n32YMin = 0, UINT32 un32YMax = 255);
  E_DLL0 void E_DLL1  Draw( HDC hDC, FLOAT32 f32Width, FLOAT32 f32Height, FLOAT32 f32OrgX = 0.f, FLOAT32 f32OrgY = 0.f,
    HGDIOBJ hPen0 = 0, HGDIOBJ hPen1 = 0, HGDIOBJ hPen2 = 0);
};

class EINT32Vector : public EVectorTemplate<EINT32>, public EPlot
{
public:
  // Mandated to avoid confusion with the copy constructor
  E_DLL0 CONSTRUCTOR E_DLL1  EINT32Vector( UINT32 un32MaxElements = 0);

  E_DLL0 void E_DLL1  SetYRange( INT32 n32YMin = 0, UINT32 un32YMax = 255);
  E_DLL0 void E_DLL1  Draw( HDC hDC, FLOAT32 f32Width, FLOAT32 f32Height, FLOAT32 f32OrgX = 0.f, FLOAT32 f32OrgY = 0.f,
    HGDIOBJ hPen0 = 0, HGDIOBJ hPen1 = 0, HGDIOBJ hPen2 = 0);
};

class EVector
{
private:
  INT32                               m_n32AllocatedSize;
  INT32                               m_n32DataType;
  INT32                               m_n32NbGroup;
  INT32                               m_n32GroupLength;
  INT32                               m_n32NbMaxGroup;
  INT32                               m_n32DataSize;
  INT32                               m_n32VectType;
  INT32                               m_n32Use;
  INT32                               m_n32Param0;
  INT32                               m_n32Param1;
  INT32                               m_n32Param2;
  INT32                               m_n32Param3;
  INT32                               m_n32Param4;
  INT32                               m_n32Param5;
  INT32                               m_n32Param6;
  INT32                               m_n32Param7;
  void*                               m_DataPtr;
  
public :
  E_DLL0 CONSTRUCTOR E_DLL1           EVector               ( INT32 n32AllocateMemory = 0);
  virtual E_DLL0 DESTRUCTOR E_DLL1    ~EVector              ( );
  
  E_DLL0 void* E_DLL1                 GetDataPtr            ( );
  E_DLL0 INT16 E_DLL1                 SetStructure          ( INT32 n32DataSize, INT32 n32NGroup, INT32 n32GroupLength, INT32 n32DataType);
  E_DLL0 INT16 E_DLL1                 SetType               ( INT32 n32VectType, INT32 n32NGroup, INT32 n32GroupLength = 0);
  E_DLL0 INT16 E_DLL1                 SetAllocatedSize      ( INT32 n32AllocateMemory);
  E_DLL0 INT16 E_DLL1                 SetItemsAllocatedSize ( INT32 n32NItemsToAllocate);
  E_DLL0 INT16 E_DLL1                 Reallocate            ( INT32 n32AllocateMemory);
  E_DLL0 void E_DLL1                  SetDataSize           ( INT32 n32NewVal);
  E_DLL0 void E_DLL1                  SetNbGroup            ( INT32 n32NewVal);
  E_DLL0 void E_DLL1                  SetNbMaxGroup         ( );
  E_DLL0 void E_DLL1                  SetGroupLength        ( INT32 n32NewVal);
  E_DLL0 void E_DLL1                  SetUse                ( INT32 n32NewVal);
  E_DLL0 void E_DLL1                  SetDataType           ( INT32 n32NewVal);
  E_DLL0 void E_DLL1                  SetVectType           ( INT32 n32NewVal);
  E_DLL0 BOOL E_DLL1                  IsSameVectType        ( INT32 n32VectType);
  
  E_DLL0 INT16 E_DLL1                 GetGroups             ( INT32 n32StartGroup, INT32 n32Number, UINT8* pun8Data);
  E_DLL0 INT16 E_DLL1                 GetGroups             ( INT32 n32StartGroup, INT32 n32Number, UINT16* pun16Data);
  E_DLL0 INT16 E_DLL1                 GetGroups             ( INT32 n32StartGroup, INT32 n32Number, UINT32* pun32Data);
  E_DLL0 INT16 E_DLL1                 GetGroups             ( INT32 n32StartGroup, INT32 n32Number, INT8* pn8Data);
  E_DLL0 INT16 E_DLL1                 GetGroups             ( INT32 n32StartGroup, INT32 n32Number, INT16* pn16Data);
  E_DLL0 INT16 E_DLL1                 GetGroups             ( INT32 n32StartGroup, INT32 n32Number, INT32* pn32Data);
  E_DLL0 INT16 E_DLL1                 GetGroups             ( INT32 n32StartGroup, INT32 n32Number, FLOAT32* pf32Data);
  E_DLL0 INT16 E_DLL1                 GetGroups             ( INT32 n32StartGroup, INT32 n32Number, FLOAT64* pf64Data);
                                
  E_DLL0 INT16 E_DLL1                 GetData               ( INT32 n32Group, INT32 n32Offset, UINT8& un8Data);
  E_DLL0 INT16 E_DLL1                 GetData               ( INT32 n32Group, INT32 n32Offset, UINT16& un16Data);
  E_DLL0 INT16 E_DLL1                 GetData               ( INT32 n32Group, INT32 n32Offset, UINT32& un32Data);
  E_DLL0 INT16 E_DLL1                 GetData               ( INT32 n32Group, INT32 n32Offset, INT8& n8Data);
  E_DLL0 INT16 E_DLL1                 GetData               ( INT32 n32Group, INT32 n32Offset, INT16& n16Data);
  E_DLL0 INT16 E_DLL1                 GetData               ( INT32 n32Group, INT32 n32Offset, INT32& n32Data);
  E_DLL0 INT16 E_DLL1                 GetData               ( INT32 n32Group, INT32 n32Offset, FLOAT32& f32Data);
  E_DLL0 INT16 E_DLL1                 GetData               ( INT32 n32Group, INT32 n32Offset, FLOAT64& f64Data);
                                
  E_DLL0 INT16 E_DLL1                 SetGroups             ( INT32 n32StartGroup, INT32 n32Number, UINT8* pun8Data);
  E_DLL0 INT16 E_DLL1                 SetGroups             ( INT32 n32StartGroup, INT32 n32Number, UINT16* pun16Data);
  E_DLL0 INT16 E_DLL1                 SetGroups             ( INT32 n32StartGroup, INT32 n32Number, UINT32* pun32Data);
  E_DLL0 INT16 E_DLL1                 SetGroups             ( INT32 n32StartGroup, INT32 n32Number, INT8* pn8Data);
  E_DLL0 INT16 E_DLL1                 SetGroups             ( INT32 n32StartGroup, INT32 n32Number, INT16* pn16Data);
  E_DLL0 INT16 E_DLL1                 SetGroups             ( INT32 n32StartGroup, INT32 n32Number, INT32* pn32Data);
  E_DLL0 INT16 E_DLL1                 SetGroups             ( INT32 n32StartGroup, INT32 n32Number, FLOAT32* pf32Data);
  E_DLL0 INT16 E_DLL1                 SetGroups             ( INT32 n32StartGroup, INT32 n32Number, FLOAT64* pf64Data);
                                
  E_DLL0 INT16 E_DLL1                 SetData               ( INT32 n32Group, INT32 n32Offset, UINT8 un8Data);
  E_DLL0 INT16 E_DLL1                 SetData               ( INT32 n32Group, INT32 n32Offset, UINT16 un16Data);
  E_DLL0 INT16 E_DLL1                 SetData               ( INT32 n32Group, INT32 n32Offset, UINT32 un32Data);
  E_DLL0 INT16 E_DLL1                 SetData               ( INT32 n32Group, INT32 n32Offset, INT8 n8Data);
  E_DLL0 INT16 E_DLL1                 SetData               ( INT32 n32Group, INT32 n32Offset, INT16 n16Data);
  E_DLL0 INT16 E_DLL1                 SetData               ( INT32 n32Group, INT32 n32Offset, INT32 n32Data);
  E_DLL0 INT16 E_DLL1                 SetData               ( INT32 n32Group, INT32 n32Offset, FLOAT32 f32Data);
  E_DLL0 INT16 E_DLL1                 SetData               ( INT32 n32Group, INT32 n32Offset, FLOAT64 f64Data);
                                
  E_DLL0 INT32 E_DLL1                 GetAllocatedSize      ( );
  E_DLL0 INT32 E_DLL1                 GetDataType           ( );
  E_DLL0 INT32 E_DLL1                 GetDataSize           ( );
  E_DLL0 INT32 E_DLL1                 GetVectType           ( );
  E_DLL0 INT32 E_DLL1                 GetNbGroup            ( );
  E_DLL0 INT32 E_DLL1                 GetNbMaxGroup         ( );
  E_DLL0 INT32 E_DLL1                 GetGroupLength        ( );
  E_DLL0 INT32 E_DLL1                 GetUse                ( );
};


////////////////////////////////////////////////////////////////////////////////////////////////////
// Angle unit
//
E_DLL0 void E_DLL1                ESetAngleUnit     ( enum E_ANGLE_UNITS);
E_DLL0 enum E_ANGLE_UNITS E_DLL1  EGetAngleUnit     ( );
const E_DLL0 char* E_DLL1         EGetAngleUnitName ( );
E_DLL0 FLOAT32 E_DLL1             EFromRadians      ( FLOAT32 f32Angle);
E_DLL0 FLOAT32 E_DLL1             EToRadians        ( FLOAT32 f32Angle);

E_DLL0 void E_DLL1                ESkewScaleSteps   ( INT32 n32Width, INT32 n32Height,
                                                      FLOAT32 f32SkewRange,
                                                      UINT32& un32SkewCount,
                                                      FLOAT32& f32SkewStep,
                                                      FLOAT32 f32ScaleRange,
                                                      UINT32& un32ScaleCount,
                                                      FLOAT32& f32ScaleStep,
                                                      BOOL bExactSteps = FALSE);

////////////////////////////////////////////////////////////////////////////////////////////////////
// MMX Support
//
E_DLL0 BOOL E_DLL1    EGetMMX     ( );
E_DLL0 void E_DLL1    ESetMMX     ( BOOL bSupported);

////////////////////////////////////////////////////////////////////////////////////////////////////
// Image archiving
//
E_DLL0 INT16 E_DLL1   ELoadImage  ( EImageBW1* pDstImage, const char* pszFileName, INT16& n16FileFormat);
E_DLL0 void E_DLL1    ELoadImage  ( EImageBW1* pDstImage, const UNICHAR* pszFileName, INT16& n16FileFormat);

E_DLL0 INT16 E_DLL1   ELoadImage  ( EROIBW8* pDstImage, const char* pszFileName, INT16& n16FileFormat);
E_DLL0 void E_DLL1    ELoadImage  ( EROIBW8* pDstImage, const UNICHAR* pszFileName, INT16& n16FileFormat);

E_DLL0 INT16 E_DLL1   ELoadImage  ( EROIBW16* pDstImage, const char* pszFileName, INT16& n16FileFormat);
E_DLL0 void E_DLL1    ELoadImage  ( EROIBW16* pDstImage, const UNICHAR* pszFileName, INT16& n16FileFormat);

E_DLL0 INT16 E_DLL1   ELoadImage  ( EROIBW32* pDstImage, const char* pszFileName, INT16& n16FileFormat);
E_DLL0 void E_DLL1    ELoadImage  ( EROIBW32* pDstImage, const UNICHAR* pszFileName, INT16& n16FileFormat);

E_DLL0 INT16 E_DLL1   ELoadImage  ( EROIC15* pDstImage, const char* pszFileName, INT16& n16FileFormat);
E_DLL0 void E_DLL1    ELoadImage  ( EROIC15* pDstImage, const UNICHAR* pszFileName, INT16& n16FileFormat);

E_DLL0 INT16 E_DLL1   ELoadImage  ( EROIC16* pDstImage, const char* pszFileName, INT16& n16FileFormat);
E_DLL0 void E_DLL1    ELoadImage  ( EROIC16* pDstImage, const UNICHAR* pszFileName, INT16& n16FileFormat);

E_DLL0 INT16 E_DLL1   ELoadImage  ( EROIC24* pDstImage, const char* pszFileName, INT16& n16FileFormat);
E_DLL0 void E_DLL1    ELoadImage  ( EROIC24* pDstImage, const UNICHAR* pszFileName, INT16& n16FileFormat);

E_DLL0 INT16 E_DLL1   ELoadImage  ( EROIC24A* pDstImage, const char* pszFileName, INT16& n16FileFormat);
E_DLL0 void E_DLL1    ELoadImage  ( EROIC24A* pDstImage, const UNICHAR* pszFileName, INT16& n16FileFormat);

E_DLL0 INT16 E_DLL1   ESaveImage  ( EImageBW1* pSrcImage, const char* pszPathName, INT16 n16FileFormat);
E_DLL0 void E_DLL1    ESaveImage  ( EImageBW1* pSrcImage, const UNICHAR* pszPathName, INT16 n16FileFormat);

E_DLL0 INT16 E_DLL1   ESaveImage  ( EROIBW8* pSrcImage, const char* pszPathName, INT16 n16FileFormat);
E_DLL0 void E_DLL1    ESaveImage  ( EROIBW8* pSrcImage, const UNICHAR* pszPathName, INT16 n16FileFormat);

E_DLL0 INT16 E_DLL1   ESaveImage  ( EROIBW16* pSrcImage, const char* pszPathName, INT16 n16FileFormat);
E_DLL0 void E_DLL1    ESaveImage  ( EROIBW16* pSrcImage, const UNICHAR* pszPathName, INT16 n16FileFormat);

E_DLL0 INT16 E_DLL1   ESaveImage  ( EROIBW32* pSrcImage, const char* pszPathName, INT16 n16FileFormat);
E_DLL0 void E_DLL1    ESaveImage  ( EROIBW32* pSrcImage, const UNICHAR* pszPathName, INT16 n16FileFormat);

E_DLL0 INT16 E_DLL1   ESaveImage  ( EROIC15* pSrcImage, const char* pszPathName, INT16 n16FileFormat);
E_DLL0 void E_DLL1    ESaveImage  ( EROIC15* pSrcImage, const UNICHAR* pszPathName, INT16 n16FileFormat);

E_DLL0 INT16 E_DLL1   ESaveImage  ( EROIC16* pSrcImage, const char* pszPathName, INT16 n16FileFormat);
E_DLL0 void E_DLL1    ESaveImage  ( EROIC16* pSrcImage, const UNICHAR* pszPathName, INT16 n16FileFormat);

E_DLL0 INT16 E_DLL1   ESaveImage  ( EROIC24* pSrcImage, const char* pszPathName, INT16 n16FileFormat);
E_DLL0 void E_DLL1    ESaveImage  ( EROIC24* pSrcImage, const UNICHAR* pszPathName, INT16 n16FileFormat);

E_DLL0 INT16 E_DLL1   ESaveImage  ( EROIC24A* pSrcImage, const char* pszPathName, INT16 n16FileFormat);
E_DLL0 void E_DLL1    ESaveImage  ( EROIC24A* pSrcImage, const UNICHAR* pszPathName, INT16 n16FileFormat);

E_DLL0 void E_DLL1    ESetJpegQuality( UINT32 un32Quality);
E_DLL0 void E_DLL1    ESetTiffThreshold( UINT32 un32Threshold);
E_DLL0 void E_DLL1    ESetTiffStripSize( UINT32 un32Size = 8192);

////////////////////////////////////////////////////////////////////////////////////////////////////
// Timing
//
E_DLL0 void E_DLL1    EStartTiming( );
E_DLL0 INT32 E_DLL1   EStopTiming( INT32 n32Resolution = 1000);
E_DLL0 INT32 E_DLL1   ETrueTimingResolution( );

////////////////////////////////////////////////////////////////////////////////////////////////////
// 3D rendering
//
E_DLL0 void E_DLL1    ERender3D               ( EROIBW8* pSrcImage, EROIBW8* pDstImage,
                                                FLOAT32 f32Phi, FLOAT32 f32Psi,
                                                FLOAT32 f32XScale = 1.f,
                                                FLOAT32 f32YScale = 1.f,
                                                FLOAT32 f32ZScale = 1.f,
                                                INT32 n32PixelSize = 4);

E_DLL0 void E_DLL1    ERender3D               ( EROIC24* pSrcImage, EROIBW8* pZImage,
                                                EROIC24* pDstImage,
                                                FLOAT32 f32Phi, FLOAT32 f32Psi,
                                                FLOAT32 f32XScale = 1.f,
                                                FLOAT32 f32YScale = 1.f,
                                                FLOAT32 f32ZScale = 1.f,
                                                INT32 n32PixelSize = 4);

E_DLL0 void E_DLL1    ERenderColorHistogram   ( EROIC24* pRgbImage, EROIC24* pDstImage,
                                                FLOAT32 f32Phi, FLOAT32 f32Psi,
                                                FLOAT32 f32XScale = 1.f,
                                                FLOAT32 f32YScale = 1.f,
                                                FLOAT32 f32ZScale = 1.f);

E_DLL0 void E_DLL1    ERenderColorHistogram   ( EROIC24* pRgbImage, EROIC24* pSysImage,
                                                EROIC24* pDstImage,
                                                FLOAT32 f32Phi, FLOAT32 f32Psi,
                                                FLOAT32 f32XScale = 1.f,
                                                FLOAT32 f32YScale = 1.f,
                                                FLOAT32 f32ZScale = 1.f);

// Image display
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EImageBW1* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIBW1* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);

E_DLL0 INT16 E_DLL1   EDrawImageInWindow      ( EImageBW8* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIBW8* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EImageBW8* pImage, HDC hDC,
                                                EBW8Vector* pGrayScale,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIBW8* pImage, HDC hDC,
                                                EBW8Vector* pGrayScale,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EImageBW8* pImage, HDC hDC,
                                                EC24Vector* pColorScale,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIBW8* pImage, HDC hDC,
                                                EC24Vector* pColorScale,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);

E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIBW16* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIBW32* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);

E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIC15* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIC16* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIC24* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIC24A* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);

// unimplemented
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIYUY2* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROISubPixel64* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIComplex64* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIRaw32* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);
E_DLL0 void E_DLL1    EDrawImageInWindow      ( EROIRaw96* pImage, HDC hDC,
                                                FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f);

E_DLL0 void E_DLL1    EUpdatePalette          ( );

// Drawing in image
E_DLL0 HDC E_DLL1     EOpenImageDC            ( EImageBW8* pImage);
E_DLL0 HDC E_DLL1     EOpenImageDC            ( EImageC24* pImage);
E_DLL0 void E_DLL1    ECloseImageDC           ( EImageBW8* pImage, HDC hDC = NULL);
E_DLL0 void E_DLL1    ECloseImageDC           ( EImageC24* pImage, HDC hDC = NULL);

////////////////////////////////////////////////////////////////////////////////////////////////////
// Miscellaneous
//

E_DLL0 void E_DLL1    EResize                 ( EROIBW8* pSrc, EROIBW8* pDst);
E_DLL0 void E_DLL1    EResize                 ( EROIBW16* pSrc, EROIBW16* pDst);
E_DLL0 void E_DLL1    EResize                 ( EROIC15* pSrc, EROIC15* pDst);
E_DLL0 void E_DLL1    EResize                 ( EROIC16* pSrc, EROIC16* pDst);
E_DLL0 void E_DLL1    EResize                 ( EROIC24* pSrc, EROIC24* pDst);
E_DLL0 void E_DLL1    EResize                 ( EROIC24A* pSrc, EROIC24A* pDst);


E_DLL0 void E_DLL1    ImgRescale              ( EImageBW8* pSrc, EImageBW8* pDst, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY);
E_DLL0 void E_DLL1    ImgRescale              ( EImageBW8* pSrc, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY);
E_DLL0 void E_DLL1    ImgRescale              ( EImageBW16* pSrc, EImageBW16* pDst, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY);
E_DLL0 void E_DLL1    ImgRescale              ( EImageBW16* pSrc, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY);
E_DLL0 void E_DLL1    ImgRescale              ( EImageC15* pSrc, EImageC15* pDst, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY);
E_DLL0 void E_DLL1    ImgRescale              ( EImageC15* pSrc, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY);
E_DLL0 void E_DLL1    ImgRescale              ( EImageC16* pSrc, EImageC16* pDst, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY);
E_DLL0 void E_DLL1    ImgRescale              ( EImageC16* pSrc, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY);
E_DLL0 void E_DLL1    ImgRescale              ( EImageC24* pSrc, EImageC24* pDst, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY);
E_DLL0 void E_DLL1    ImgRescale              ( EImageC24* pSrc, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY);
E_DLL0 void E_DLL1    ImgRescale              ( EImageC24A* pSrc, EImageC24A* pDst, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY);
E_DLL0 void E_DLL1    ImgRescale              ( EImageC24A* pSrc, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY);

E_DLL0 void E_DLL1    ESwapImages             ( EImageBW8* pSrc0, EImageBW8* pSrc1);
E_DLL0 void E_DLL1    ESwapImages             ( EImageBW16* pSrc0, EImageBW16* pSrc1);
E_DLL0 void E_DLL1    ESwapImages             ( EImageC15* pSrc0, EImageC15* pSrc1);
E_DLL0 void E_DLL1    ESwapImages             ( EImageC16* pSrc0, EImageC16* pSrc1);
E_DLL0 void E_DLL1    ESwapImages             ( EImageC24* pSrc0, EImageC24* pSrc1);
E_DLL0 void E_DLL1    ESwapImages             ( EImageC24A* pSrc0, EImageC24A* pSrc1);


////////////////////////////////////////////////////////////////////////////////////////////////////
// Error codes
//
enum E_ERRORS
{
  E_OK = 0,

  E_ERROR_FIRST_INFO_CODE = 100,
  E_ERROR_FIRST_ERROR_CODE = 1000,

  // General
  E_ERROR_CANNOT_TRACE_ERRORS = 32765,
  E_ERROR_FEATURE_NOT_YET_IMPLEMENTED = 32766,
  E_ERROR_INTERNAL_ERROR = 32767,
  E_ERROR_NOT_A_VALID_DESCRIPTOR = 1000,
  E_ERROR_INITIALIZATION_ERROR = 1002,
  E_ERROR_INVALID_OPERATION = 1003,
  E_ERROR_INVALID_BITS_PER_PIXEL = 1004,
  E_ERROR_INVALID_DATA_TYPE = 1005,
  E_ERROR_INVALID_DATA_SIZE = 1006,
  E_ERROR_CONSTANT_VALUE_TOO_LARGE = 1008,
  E_ERROR_INVALID_MODE = 1009,
  E_ERROR_END_SMALLER_THAN_START = 1010,
  E_ERROR_PARAMETERS_OUT_OF_RANGE = 1007,
  E_ERROR_PARAMETER_1_OUT_OF_RANGE = 1011,
  E_ERROR_PARAMETER_2_OUT_OF_RANGE = 1012,
  E_ERROR_PARAMETER_3_OUT_OF_RANGE = 1013,
  E_ERROR_PARAMETER_4_OUT_OF_RANGE = 1014,
  E_ERROR_PARAMETER_5_OUT_OF_RANGE = 1015,
  E_ERROR_PARAMETER_6_OUT_OF_RANGE = 1016,
  E_ERROR_PARAMETER_7_OUT_OF_RANGE = 1017,
  E_ERROR_PARAMETER_8_OUT_OF_RANGE = 1018,
  E_ERROR_PARAMETER_9_OUT_OF_RANGE = 1019,
  E_ERROR_PARAMETER_10_OUT_OF_RANGE = 1020,
  E_ERROR_WINDOWS_ERROR = 1021,
  E_ERROR_INVALID_PLANES_PER_PIXEL = 1022,
  E_ERROR_BW1_IMAGE_EXPECTED = 1023,
  E_ERROR_BW8_IMAGE_EXPECTED = 1024,
  E_ERROR_BW16_IMAGE_EXPECTED = 1025,
  E_ERROR_BW32_IMAGE_EXPECTED = 1026,
  E_ERROR_C15_IMAGE_EXPECTED = 1027,
  E_ERROR_C16_IMAGE_EXPECTED = 1028,
  E_ERROR_C24_IMAGE_EXPECTED = 1029,
  E_ERROR_GRADIENT32_IMAGE_EXPECTED = 1030,
  E_ERROR_TEMPLATE_CALL_NEEDS_SPECIALIZATION = 1031,
  E_ERROR_CANNOT_CREATE_MUTEX = 1032,
  E_ERROR_CANNOT_LOCK_MUTEX = 1033,
  E_ERROR_CANNOT_UNLOCK_MUTEX = 1034,
  E_ERROR_CANNOT_DELETE_MUTEX = 1035,

  // Numerical processing
  E_ERROR_SINGULAR_MATRIX = 1050,
  E_ERROR_DIVISION_BY_ZERO = 1051,

  // properties
  E_ERROR_READONLY_PROPERTY = 1052,
  E_ERROR_UNDEFINED_PROPERTY = 1053,

  // File access
  E_ERROR_FILE_ACCESS_PROBLEMS = 1100,
  E_ERROR_FILE_NOT_FOUND = 1101,
  E_ERROR_FILE_COULD_NOT_BE_OPENED = 1102,
  E_ERROR_FILE_ERROR_WHILE_READING = 1103,
  E_ERROR_FILE_ERROR_WHILE_WRITING = 1104,
  E_ERROR_BAD_FILE_FORMAT = 1105,
  E_ERROR_FILE_COULD_NOT_BE_CLOSED = 1106,
  E_ERROR_OBSOLETE_FILE_FORMAT = 1107,
  E_ERROR_UNSUPPORTED_FILE_FORMAT_VERSION = 1108,
  E_ERROR_MISSING_OR_UNSUPPORTED_FILE_EXTENSION = 1109,
  E_ERROR_FILE_IS_READ_ONLY = 1110,
  E_ERROR_UNSUPPORTED_OBJECT_TYPE_IN_ARCHIVE = 1111,
  E_ERROR_UNKNOWN_ARCHIVE_ERROR = 1112,
  E_ERROR_SERIALIZER_SHOULD_BE_IN_READ_MODE = 1113,
  E_ERROR_SERIALIZER_SHOULD_BE_IN_WRITE_MODE = 1114,
  E_ERROR_FILE_EXISTS = 1115,
  E_ERROR_SERIALIZER_NOT_OPEN = 1116,

  // AVI
  E_ERROR_MISSING_OR_INVALID_AVI_STREAM = 1150,
  E_ERROR_UNSUPPORTED_AVI_STREAM_TYPE = 1151,
  E_ERROR_AVI_COMPRESSOR_NOT_FOUND = 1152,
  E_ERROR_AVI_COMPRESSOR_DOES_NOT_SUPPORT_THIS_IMAGE_FORMAT = 1153,

  // Load/save images
  E_ERROR_UNABLE_TO_LOAD_INTO_AN_ROI = 1200,
  E_ERROR_UNABLE_TO_SAVE_FROM_AN_ROI = 1201,
  E_ERROR_UNSUPPORTED_TIFF_FORMAT = 1202,

  E_ERROR_UNSUPPORTED_BMP_FORMAT = 1203,
  E_ERROR_DISK_IMAGE_TOO_WIDE_FOR_BLOCK = 1204,
  E_ERROR_TOO_MANY_BITS_PER_PIXEL = 1205,
  E_ERROR_UNSUPPORTED_VISILOG_FORMAT = 1206,
  E_ERROR_UNSUPPORTED_JPEG_FORMAT = 1207,
  E_ERROR_BILEVEL_IMAGE_EXPECTED = 1208,
  E_ERROR_GRAY_LEVEL_IMAGE_EXPECTED = 1209,
  E_ERROR_COLOR_IMAGE_EXPECTED = 1210,
  E_ERROR_BILEVEL_FORMAT_EXPECTED = 1212,
  E_ERROR_GRAY_LEVEL_FORMAT_EXPECTED = 1213,
  E_ERROR_COLOR_FORMAT_EXPECTED = 1214,
  E_ERROR_CANNOT_READ_JPEG_FILE = 1215,
  E_ERROR_CANNOT_WRITE_JPEG_FILE = 1216,

  // Memory allocation
  E_ERROR_UNABLE_TO_ALLOCATE_TEMPORARY_MEMORY = 1301,
  E_ERROR_INSUFFICIENT_ALLOC_MEM = 1302,
  E_ERROR_UNABLE_TO_ALLOCATE_MEMORY = 1303,
  E_ERROR_UNABLE_TO_REALLOC_MEMORY = 1304,

  // Xlib
  E_ERROR_XSHMSEGINFO = 1350,
  E_ERROR_XSHMATTACH = 1351,
  E_ERROR_XSHMXIMAGE = 1352,
  E_ERROR_XIMAGE = 1353,

  // Images
  E_ERROR_UNABLE_TO_ACCESS_IMAGE_MEMORY = 1400,
  E_ERROR_ROI_TOO_LARGE = 1401,
  E_ERROR_NOT_A_VALID_IMAGE = 1402,
  E_ERROR_IMAGES_NOT_SAME_SIZE = 1403,
  E_ERROR_IMAGES_NOT_SAME_BITS_PER_PIXEL = 1404,
  E_ERROR_SOURCE_IMAGE_TOO_SMALL = 1405,
  E_ERROR_UNABLE_TO_MODIFY_ROI = 1406,
  E_ERROR_UNABLE_TO_MODIFY_PARENT_IMAGE_ORG = 1407,
  E_ERROR_UNABLE_TO_MODIFY_PARENT_IMAGE_SIZE = 1408,
  E_ERROR_PIXELS_MUST_HAVE_FINITE_SIZE = 1409,
  E_ERROR_PIXELS_MUST_HAVE_POSITIVE_SIZE = 1410,
  E_ERROR_CONSTANT_IS_NULL = 1411,
  E_ERROR_PIXEL_NULL_ENCOUNTERED = 1412,
  E_ERROR_IMAGES_MAY_NOT_OVERLAP = 1413,
  E_ERROR_ROI_OUT_OF_PARENT_LIMITS = 1414,
  E_ERROR_ROI_ALREADY_HAS_A_PARENT = 1415,
  E_ERROR_ROI_HAS_NO_PARENT_IMAGE = 1416,
  E_ERROR_CANNOT_APPLY_TO_AN_IMAGE = 1417,
  E_ERROR_UNSUPPORTED_IMAGE_TYPE = 1418,
  E_ERROR_INVALID_IMAGE_TYPE = 1419,
  E_ERROR_UNSUPPORTED_XSERVER_DEPTH = 1420,
  E_ERROR_INCONSISTENT_ROI_HIERARCHY = 1421,
  E_ERROR_SOURCE_IMAGE_TOO_BIG = 1422,

  // Image sequences
  E_ERROR_UNSUPPORTED_IMAGE_SEQUENCE_FORMAT = 1450,
  E_ERROR_UNSUPPORTED_IMAGE_SEQUENCE_FILE_FORMAT = 1451,
  E_INFO_END_OF_IMAGE_SEQUENCE = 104,
  E_INFO_USER_DIALOG_FAILED = 105,

  // Contour
  E_ERROR_PIXEL_OUTSIDE_PERIMETER = 1500,
  E_ERROR_PIXEL_INSIDE_PERIMETER = 1501,
  E_ERROR_ISOLATED_PIXEL = 1502,
  E_INFO_IMAGE_LIMITS_REACHED = 106,
  E_ERROR_MAX_PIXEL_IN_CONTOUR_REACHED = 1504,
  E_ERROR_NOT_A_VALID_CONTOUR = 1505,

  // Vectors
  E_ERROR_UNABLE_TO_ACCESS_VECTOR_MEMORY = 1601,
  E_ERROR_NOT_A_VALID_VECTOR_DESCRIPTOR = 1602,
  E_ERROR_VECTOR_TYPE_IS_NOT_HIST = 1603,
  E_ERROR_NOT_ENOUGH_GROUPS_IN_VECTOR = 1604,
  E_ERROR_INVALID_VECTOR_DATA_SIZE = 1605,

  E_ERROR_INVALID_VECTOR_DATA_TYPE = 1606,
  E_ERROR_INVALID_VECTOR_TYPE = 1607,
  E_ERROR_RESULT_TOO_BIG_TO_FIT_IN_VECTOR = 1608,
  E_ERROR_GROUP_OUT_OF_RANGE = 1609,
  E_ERROR_INVALID_VECTOR_USE = 1610,
  E_ERROR_INVALID_VECTOR_GROUP_LENGTH = 1611,
  E_ERROR_INVALID_VECTOR_NUMBER_OF_GROUPS = 1612,
  E_ERROR_INVALID_NUMBER_OF_VECTOR_ELEMENTS = 1613,
  E_ERROR_UNSUPPORTED_VECTOR_TYPE = 1614,
  E_ERROR_VECTORS_NOT_SAME_SIZE = 1615,

  // Kernels
  E_ERROR_UNABLE_TO_ACCESS_KERNEL_MEMORY = 1700,
  E_ERROR_NOT_A_VALID_KERNEL_DESCRIPTOR = 1701,
  E_ERROR_INVALID_KERNEL = 1702,
  E_ERROR_KERNEL_INVALID_SIZE = 1703,
  E_ERROR_KERNEL_NOT_ALLOCATED = 1704,

  // List
  E_ERROR_LIST_ALREADY_INITIALIZED = 1800,
  E_ERROR_LIST_NOT_INITIALIZED = 1801,
  E_ERROR_BAD_LIST_POSITION = 1802,
  E_ERROR_LIST_IS_EMPTY = 1803,
  E_ERROR_TOP_OF_LIST = 1804,
  E_ERROR_BOT_OF_LIST = 1805,
  E_ERROR_LIST_ERROR = 1806,

  // Libraries authorization
  E_ERROR_LICENSE_MISSING = 1900,
  E_ERROR_LICENSE_KEY_MISSING = 1901,
  E_ERROR_LICENSE_WRONG_KEY_TYPE = 1902,
  E_ERROR_LICENSE_EXPIRED = 1903,

  E_ERROR_EASY_ACCESS_LICENSE_MISSING = 1904,
  E_ERROR_EASY_IMAGE_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 1,
  E_ERROR_EASY_OBJECT_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 2,
  E_ERROR_EASY_MEASURE_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 3,
  E_ERROR_EASY_OCR_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 4,
  E_ERROR_EASY_HCR_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 5,
  E_ERROR_EASY_MATCH_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 6,
  E_ERROR_EASY_GRANULA_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 7,
  E_ERROR_EASY_OPV_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 8,
  E_ERROR_EASY_COLOR_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 9,
  E_ERROR_EASY_OCV_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 10,
  E_ERROR_EASY_MATRIX_CODE_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 11,
  E_ERROR_EASY_INSPECT_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 12,
  E_ERROR_EASY_BGA_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 13,
  E_ERROR_EASY_FIND_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 14,
  E_ERROR_EASY_GAUGE_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 15,
  E_ERROR_EASY_BAR_CODE_LICENSE_MISSING = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 16,
  E_ERROR_FEATURE_NOT_AVAILABLE = E_ERROR_EASY_ACCESS_LICENSE_MISSING + 17,
  E_ERROR_EURECARD_MISSING = 1950,
  E_ERROR_EURECARD_DOMINO_MISSING = 1951,
  E_ERROR_EURECARD_PICOLO_MISSING = 1952,
  E_ERROR_EURECARD_MULTI_MISSING = 1953,
  E_ERROR_EURECARD_SIRCAM_MISSING = 1954,
  E_ERROR_NO_PLACE_TO_WRITE_OEM_KEY_IN = 1955,
  E_ERROR_NO_SENTINEL_DONGLE_TO_WRITE_OEM_KEY_IN = 1956,
  E_ERROR_NO_EURECARD_TO_WRITE_OEM_KEY_IN = 1957,
  E_ERROR_CANNOT_WRITE_KEY_IN_SENTINEL_DONGLE  = 1958,
  E_ERROR_CANNOT_WRITE_KEY_IN_EURECARD = 1959,

  // Libraries authorization file
  E_ERROR_COULD_NOT_READ_THE_LICENSE_FILE = 2000,
  E_ERROR_COULD_NOT_GRANT_THE_LICENSES = 2001,
  E_ERROR_LICENSE_PATH_NOT_DEFINED = 2002,
  E_ERROR_BAD_CONTENTS = 2003,
  E_ERROR_BAD_CONTENTS_COULD_NOT_BE_LOGGED = 2004,
  E_ERROR_WRONG_CHECKSUM = 2005,
  E_ERROR_BAD_SERIAL_NO = 2006,
  E_ERROR_BAD_PART_NAME = 2007,
  E_ERROR_BAD_PART_NO = 2008,
  E_ERROR_PART_MISMATCH = 2009,
  E_ERROR_BAD_EXPIRES = 2010,
  E_ERROR_BAD_ACCESS_KEY = 2011,
  E_ERROR_BAD_CHECKSUM = 2012,
  E_ERROR_BAD_DATE = 2013,
  E_ERROR_BAD_HOUR = 2014,
  E_ERROR_LICENSE_FILE_NOT_FOUND = 2015,

  // General licence holders
  E_ERROR_MEDIUM_INACCESSIBLE = 2020,
  E_ERROR_IDENTIFICATION_UNAVAILABLE = 2021,
  E_ERROR_INVALID_CHECKSUM = 2022,
  E_ERROR_ILLEGAL_OPERATION = 2023,
  E_ERROR_INFORMATION_NOT_ACCESSIBLE = 2024,
  E_ERROR_INFORMATION_NOT_PRESENT = 2025,
  E_ERROR_IDENTIFICATION_ALTERED = 2026,
  // range reserved upto 2099.

  // Dallas Dongles and other keys
  E_ERROR_COULD_NOT_FIND_THE_DALSEMI_KEYS = 2100,
  E_ERROR_DALSEMI_DRIVER_NOT_FOUND = 2101,
  E_ERROR_DALSEMI_KEYOPEN_FAILED = 2102,
  E_ERROR_DALSEMI_SETUP_FAILED = 2103,
  E_ERROR_DALSEMI_GNDTEST_FAILED = 2104,
  E_ERROR_DALSEMI_ACCESS_FAILED = 2105,
  E_ERROR_DALSEMI_NOT_A_TIME_BUTTON = 2107,
  E_ERROR_DALSEMI_BAD_BUTTON_TIME = 2108,
  E_ERROR_DALSEMI_WRITE_PROTECTED = 2109,
  E_ERROR_DALSEMI_NOT_A_MULTI_BUTTON = 2110,
  E_ERROR_TOO_MANY_KEYS = 2106,
  E_ERROR_DOMINO_DRIVER_NOT_FOUND = 2120,
  E_ERROR_DOMINO_ACCESS_FAILED = 2121,
  E_ERROR_DOMINO_UNKNOWN_BOARD = 2122,
  E_ERROR_PICOLO_DRIVER_NOT_FOUND = 2130,
  E_ERROR_PICOLO_ACCESS_FAILED = 2131,
  E_ERROR_PICOLO_UNKNOWN_BOARD = 2132,
  E_ERROR_MULTI_DRIVER_NOT_FOUND = 2133,
  E_ERROR_MULTI_ACCESS_FAILED = 2134,
  E_ERROR_MULTI_UNKNOWN_BOARD = 2135,
  E_ERROR_SENTINEL_INTERNAL_ERROR = 2136,
  E_ERROR_SENTINEL_DRIVER_NOT_FOUND = 2137,
  E_ERROR_SENTINEL_ACCESS_FAILED = 2138,
  E_ERROR_UNKNOWN_SENTINEL_DEVELOPER_ID = 2139,
  E_ERROR_CANNOT_READ_EURECARD_EXTERNAL_NUMBER = 2140,
  E_ERROR_SIRCAM_DRIVER_NOT_FOUND = 2141,
  E_ERROR_SIRCAM_ACCESS_FAILED = 2142,
  E_ERROR_SIRCAM_UNKNOWN_BOARD = 2143,

  // Warp
  E_ERROR_WARP_IMAGES_TOO_SMALL = 2200,

  // Scanner
  E_ERROR_SCANNER_ERROR = 2500,

  // EasyImage
  E_ERROR_UNSUPPORTED_IMAGE_SIZE = 2600,

  // EasyObject
  E_ERROR_UNABLE_TO_ACCESS_CODED_IMAGE_MEMORY = 3000,
  E_ERROR_FEATURE_DEPENDENCY_ERROR = 3001,
  E_ERROR_OBJECT_TOO_SMALL_FOR_FEATURE = 3002,
  E_ERROR_UNKNOWN_FEATURE = 3003,
  E_ERROR_INVALID_SELECTION_ARGUMENT = 3004,
  E_ERROR_SORT_LIST_TOO_LONG = 3005,
  E_ERROR_NOT_A_VALID_OPERATION_CODE = 3006,
  E_ERROR_TOO_MANY_OBJECTS_DETECTED = 3008,
  E_ERROR_TOO_MANY_RUNS_DETECTED = 3009,
  E_ERROR_TIME_OUT_REACHED = 3010,
  E_ERROR_TOO_MANY_RUNS = 3011,
  E_ERROR_INVALID_FEATURE = 3012,
  E_ERROR_FEATURE_NOT_CALCULATED = 3013,
  E_ERROR_BAD_OBJECT_NUMBER = 3014,
  E_ERROR_NO_OBJECT_SELECTED = 3015,
  E_ERROR_LOW_THRESHOLD_HIGHER_THAN_HIGH_THRESHOLD = 3016,
  E_ERROR_INVALID_THRESHOLD_MODE = 3017,

  // EasyMeasure
  E_ERROR_MEASURE_OBJ_MUST_NOT_BE_POINT = 4001,

  // EasyOPV
  E_ERROR_BROKEN_OBJECT = 5000,
  E_ERROR_SUPERFLUOUS_OBJECT = 5001,
  E_ERROR_MISSING_OBJECT = 5002,
  E_ERROR_OBJECT_UNDER_THRESHOLD = 5003,
  E_ERROR_OBJECT_OVER_THRESHOLD = 5004,

  // EasyMatch
  E_ERROR_NO_PATTERN_LEARNT = 6000,
  E_ERROR_PATTERN_TOO_LARGE = 6001,
  E_ERROR_PATTERN_TOO_SMALL = 6002,
  E_ERROR_UNSUPPORTED_SCALING_MODE = 6003,
  E_ERROR_NOT_AN_EASY_MATCH_FILE = 6004,
  E_ERROR_UNSUPPORTED_EASY_MATCH_FILE_VERSION = 6005,
  E_ERROR_NO_IMAGE_LEARNT = 6006,
  E_ERROR_WRONG_NUMBER_OF_DEGREES_OF_FREEDOM = 6007,

  // EasyFind
  E_ERROR_INSUFFICIENT_CONTRAST = 6500,
  E_ERROR_NOT_AN_EASY_FIND_FILE = 6501,
  E_ERROR_UNSUPPORTED_EASY_FIND_FILE_VERSION = 6502,
  E_ERROR_PATTERN_TOO_CLOSE_TO_IMAGE_BORDER = 6503,

  // EasyOCR
  E_ERROR_NO_PATTERNS_LOADED = 7000,
  E_ERROR_NO_PATTERNS_IN_THESE_CLASSES = 7001,
  E_INFO_TOO_FEW_CHARACTERS_FOUND = 101,
  E_INFO_TOO_MANY_CHARACTERS_FOUND = 102,
  E_ERROR_CHARACTER_TOO_SMALL = 7004,

  // EasyHCR
  E_INFO_WORD_NOT_FOUND = 103,
  E_ERROR_NO_SUCH_NGRAM = 8001,
  E_ERROR_INDEX_FULL = 8002,
  E_ERROR_WORD_LIST_FULL = 8003,
  E_ERROR_INVALID_FIELD_TYPE = 8004,
  E_ERROR_NO_CLASSIFIER_FOR_TEXT_OR_NUMBER_FIELD = 8005,
  E_ERROR_INCOMPATIBLE_FIELD_TYPES = 8006,

  // EasyColor
  E_ERROR_MISMATCHING_COLOR_SYSTEM = 9000,
  E_ERROR_COLOR_LOOKUP_MUST_BE_INITIALIZED = 9001,
  E_ERROR_UNSUPPORTED_COLOR_TRANSFORM = 9002,

  // EasyMatrixCode
/*  
  E_ERROR_INVALID_ASCII_CHARACTER = 10001,
  E_ERROR_INVALID_C40_CHARACTER = 10002,
  E_ERROR_INVALID_TEXT_CHARACTER = 10003,
  E_ERROR_INVALID_X12_CHARACTER = 10004,
  E_ERROR_INVALID_EDIFACT_CHARACTER = 10005,
  E_ERROR_INVALID_BASE256_CHARACTER = 10006,
*/
  E_INFO_INVALID_ASCII_PADDING = 107,
  E_ERROR_UNKNOWN_SYMBOL_SIZE = 10008,
  E_ERROR_UNKNOWN_ECC_FAMILY = 10009,
  E_ERROR_NOT_ENOUGH_CORNERS = 10010,
  E_ERROR_UNCORRECTABLE_ERRORS = 10011,
  E_ERROR_COULD_NOT_LOCATE_SYMBOL = 10012,
  E_ERROR_UNKNOWN_FORMAT_ID = 10013,
  E_ERROR_INVALID_CRC = 10014,
  E_ERROR_NOT_AN_EASY_MATRIX_CODE_FILE = 10015,
  E_ERROR_UNSUPPORTED_EASY_MATRIX_CODE_FILE_VERSION = 10016,
  E_ERROR_COULD_NOT_LOCATE_SYMBOL_AREA = 10017,
  E_ERROR_COULD_NOT_LOCATE_SYMBOL_SIZE = 10018,
  E_ERROR_COULD_NOT_LOCATE_SINGLE_SYMBOL = 10019,
  E_ERROR_COULD_NOT_DETERMINE_SYMBOL_SIZE = 100020,
  E_ERROR_COULD_NOT_DECODE_SYMBOL = 100021,

  // EasyBarCode
  E_ERROR_COULD_NOT_LOCATE_BARCODE = 10501,
  E_ERROR_COULD_NOT_LOCATE_SINGLE_BARCODE = 10502,
  E_ERROR_UNRECOGNIZED_SIGNATURE = 10503,
  E_ERROR_INVALID_NUMBER_OF_BARS = 10504,
  E_ERROR_EXTRA_EDGES_FOUND = 10505,
  E_ERROR_INCOHERENT_BAR_SPACE_THICKNESS = 10506,
  E_ERROR_INVALID_CHECK_CHARACTER = 10507,
  E_ERROR_SYMBOLOGY_NOT_ENABLED = 10508,
  E_ERROR_NO_EDGES_FOUND = 10509,

  // EasyOCV
  E_ERROR_NOT_AN_EASY_OCV_FILE = 11001,
  E_ERROR_UNSUPPORTED_EASY_OCV_FILE_VERSION = 11002,
  E_ERROR_NOT_ENOUGH_SAMPLE_IMAGES = 11003,
  E_ERROR_NOT_AN_ECHECKER_FILE = 11004,
  E_ERROR_UNSUPPORTED_ECHECKER_FILE_VERSION = 11005,
  E_ERROR_TEXT_LOCATION_OUT_OF_IMAGE = 11006,
  E_ERROR_NOT_ENOUGH_SAMPLES_LEARNT = 11007,
  E_ERROR_INVALID_NORMALIZATION_MODE = 11008,
  E_ERROR_IMAGE_NOT_REGISTERED = 11009,
  E_ERROR_INVALID_LEARNING_SEQUENCE = 11010,

  // EasyInspect
  E_ERROR_SHAPE_ALREADY_HAS_A_MOTHER = 12001,
  E_ERROR_MOTHER_ALREADY_HAS_THIS_DAUGHTER = 12002,
  E_ERROR_MOTHER_ALREADY_HAS_DAUGHTERS = 12003,
  E_ERROR_SHAPE_ALREADY_HAS_THIS_DAUGHTER = 12004,
  E_ERROR_SHAPE_ALREADY_HAS_DAUGHTERS = 12005,

  E_ERROR_SINGULAR_TRANSFORM = 12006,
  E_ERROR_NO_VALID_POINT_FOUND = 12007,
  E_ERROR_NOT_IN_LIST_ATTACHMENT_MODE = 12008,
  E_ERROR_NOT_IN_INDEXED_ATTACHMENT_MODE = 12009,

  E_ERROR_UNSUPPORTED_SHAPE_VERSION = 12010,

  E_ERROR_RAW_CALIBRATION_MODE = 12011,
  E_ERROR_USER_CALIBRATION_MODE = 12012,
  E_ERROR_INCOMPATIBLE_CALIBRATION_MODES = 12013,
  E_ERROR_NOT_ENOUGH_LANDMARKS = 12014,

  E_ERROR_UNEXPECTED_SHAPE_TYPE_IN_FILE = 12015,
  E_ERROR_UNSUPPORTED_MODEL_FILE_VERSION = 12016,

  E_ERROR_CANNOT_ATTACH_DETACH_WORLD_SHAPES = 12017,

  E_ERROR_UNEXPECTED_WORLD_SHAPE_IN_FILE = 12018,
  E_ERROR_UNEXPECTED_FRAME_SHAPE_IN_FILE = 12019,
  E_ERROR_UNEXPECTED_POINT_SHAPE_IN_FILE = 12020,
  E_ERROR_UNEXPECTED_LINE_SHAPE_IN_FILE = 12021,
  E_ERROR_UNEXPECTED_CIRCLE_SHAPE_IN_FILE = 12022,
  E_ERROR_UNEXPECTED_RECTANGLE_SHAPE_IN_FILE = 12023,
  E_ERROR_UNEXPECTED_WEDGE_SHAPE_IN_FILE = 12024,
  E_ERROR_UNEXPECTED_POINT_GAUGE_IN_FILE = 12025,
  E_ERROR_UNEXPECTED_LINE_GAUGE_IN_FILE = 12026,
  E_ERROR_UNEXPECTED_CIRCLE_GAUGE_IN_FILE = 12027,
  E_ERROR_UNEXPECTED_RECTANGLE_GAUGE_IN_FILE = 12028,
  E_ERROR_UNEXPECTED_WEGDE_GAUGE_IN_FILE = 12029,
  E_ERROR_UNEXPECTED_FIND_IN_FILE = 12030,
  E_ERROR_UNEXPECTED_BAR_CODE_IN_FILE = 12031,
  E_ERROR_UNEXPECTED_BGA_IN_FILE = 12032,
  E_ERROR_UNEXPECTED_BGA_COMPONENT_IN_FILE = 12033,
  E_ERROR_UNEXPECTED_BGA_ARRAY_IN_FILE = 12034,
  E_ERROR_UNEXPECTED_BGA_BALL_IN_FILE = 12035,

  // EasyGauge
  E_ERROR_AN_ACTIVE_CURVED_EDGE_IS_REQUIRED = 12100,

  // EasyBGA
  E_ERROR_NO_COMPONENT = 13001,
  E_ERROR_NO_SUCH_COMPONENT = 13002,
  E_ERROR_CANNOT_EDIT_MULTIPLE_COMPONENTS = 13003,
  E_ERROR_NO_ARRAY = 13004,
  E_ERROR_NO_SUCH_ARRAY = 13005,
  E_ERROR_NO_BALL = 13006,
  E_ERROR_NO_SUCH_BALL = 13007,
  E_ERROR_WORLD_CALIBRATION_FAILED = 13008,
  E_ERROR_BALLS_CALIBRATION_FAILED = 13009,
  E_ERROR_INVALID_MEASURE_ASSESSMENT_FLAGS = 13010,
  E_ERROR_INVALID_CIRCULARITY_ASSESSMENT_FLAGS = 13011,

  // EasyMultiCam
  E_ERROR_CANNOT_LINK_CHANNEL_TO_BOARD = 14001,
  E_ERROR_CANNOT_LINK_PROCESSOR_TO_BOARD = 14002,
  E_ERROR_NO_BOARD_CORRESPONDING_TO_BOARDNAME = 14003,
  E_ERROR_NO_BOARD_CORRESPONDING_TO_BOARDIDENTIFIER = 14004,
  E_ERROR_NO_BOARD_CORRESPONDING_TO_DRIVERINDEX = 14005,
  E_ERROR_NO_BOARD_CORRESPONDING_TO_PCIPOSITION = 14006,
  E_ERROR_MODEL_LOAD_FAILED = 14007,
  E_ERROR_CAM_FILE_LOAD_FAILED = 14008,
  E_ERROR_CANNOT_FIND_FREE_PROCESSOR = 14009,
  E_ERROR_CHANNEL_CREATION_FAILED_WHEN_OTHER_ACTIVE = 14011,
  E_ERROR_CANNOT_ACTIVATE_THE_CHANNEL = 14012,
  E_ERROR_CANNOT_DESACTIVATE_THE_CHANNEL = 14013,
  E_ERROR_NULL_EMCCHANNEL_POINTER = 14014,
  E_ERROR_NULL_EMCCONFIGURATION_POINTER = 14015,
  E_ERROR_EMCOPEN_FAILURE = 14016,
  E_ERROR_CANNOT_APPLY_TO_AN_EMCIMAGE = 14017,
  E_ERROR_NOT_IMPLEMENTED = 14018,
  E_ERROR_OPEN_FAILURE = E_ERROR_EMCOPEN_FAILURE,
  E_ERROR_REGISTER_CONFIGURATION_SIGNAL_CALLBACK_FAILURE = 14019, 
  E_ERROR_REGISTER_CONFIGURATION_ERROR_CALLBACK_FAILURE = 14020, 
  E_ERROR_INVALID_MODEL = 14021, 
  E_ERROR_INVALID_STANDARD = 14026, 
  E_ERROR_UNSUPPORTED_FUNCTION = 14027, 
  E_ERROR_INCONSISTENT_MODEL_FOR_SPECIFIED_BOARD = 14028,
  E_ERROR_EMCIMAGE_NOT_ASSIGNED = 14029,
  E_ERROR_CHANNEL_CREATION_WIZARD_FAILURE = 14030,
  E_ERROR_IMAGE_TYPE_DIFFERS_FROM_SOURCE = 14031,

  E_ERROR_MULTICAM_0 = 14100,
  E_ERROR_MULTICAM_NO_BOARD_FOUND = 14101,
  E_ERROR_MULTICAM_BAD_PARAMETER = 14102,
  E_ERROR_MULTICAM_IO_ERROR = 14103,
  E_ERROR_MULTICAM_INTERNAL_ERROR = 14104,
  E_ERROR_MULTICAM_NO_MORE_RESOURCES = 14105,
  E_ERROR_MULTICAM_IN_USE = 14106,
  E_ERROR_MULTICAM_NOT_SUPPORTED = 14107,
  E_ERROR_MULTICAM_DATABASE_ERROR = 14108,
  E_ERROR_MULTICAM_OUT_OF_BOUND = 14109,
  E_ERROR_MULTICAM_INSTANCE_NOT_FOUND = 14110,
  E_ERROR_MULTICAM_INVALID_HANDLE = 14111,
  E_ERROR_MULTICAM_TIMEOUT = 14112,
  E_ERROR_MULTICAM_INVALID_VALUE = 14113,
  E_ERROR_MULTICAM_RANGE_ERROR = 14114,
  E_ERROR_MULTICAM_BAD_HW_CONFIG = 14115,
  E_ERROR_MULTICAM_NO_EVENT = 14116,
  E_ERROR_MULTICAM_LICENSE_NOT_GRANTED = 14117,
  E_ERROR_MULTICAM_FATAL_ERROR = 14118,
  E_ERROR_MULTICAM_HW_EVENT_CONFLICT = 14119,
  E_ERROR_MULTICAM_FILE_NOT_FOUND = 14120,

  E_ERROR_MULTICAM_PICOLO_0 = 14200,
  E_ERROR_MULTICAM_PICOLO_DEVICE_NOT_FOUND = 14201,
  E_ERROR_MULTICAM_PICOLO_INVALID_PARAMETER = 14202,
  E_ERROR_MULTICAM_PICOLO_TIMEOUT = 14203,
  E_ERROR_MULTICAM_PICOLO_INVALID_HANDLE = 14204,
  E_ERROR_MULTICAM_PICOLO_SURFACE_ERROR = 14205,
  E_ERROR_MULTICAM_PICOLO_CHANNEL_ERROR = 14206,
  E_ERROR_MULTICAM_PICOLO_SYSTEM_ERROR = 14207,
  E_ERROR_MULTICAM_PICOLO_UNSUCCESSFUL = 14208,
  E_ERROR_MULTICAM_PICOLO_NO_DATA = 14209,
  E_ERROR_MULTICAM_PICOLO_INVALID_PARAMETER_VALUE = 14210,
  E_ERROR_MULTICAM_PICOLO_NOT_IMPLEMENTED = 14300,

  // Jpeg Library
  E_ERROR_IJPEG_BASE_ERROR                  = 15000,
  E_ERROR_IJPEG_EXCEPTION_DETECTED          = 15000+1,
  E_ERROR_IJPEG_INVALID_ENCODER             = 15000+2,
  E_ERROR_IJPEG_UNSUPPORTED_SUBSAMPLING     = 15000+3,
  E_ERROR_IJPEG_UNSUPPORTED_BYTES_PER_PIXEL = 15000+4,
  E_ERROR_IJPEG_MEMORY_ERROR                = 15000+5,
  E_ERROR_IJPEG_BAD_HUFFMAN_TABLE           = 15000+6,
  E_ERROR_IJPEG_BAD_QUANT_TABLE             = 15000+7,
  E_ERROR_IJPEG_INVALID_JPEG_PROPERTIES     = 15000+8,
  E_ERROR_IJPEG_ERR_FILECLOSE               = 15000+9,
  E_ERROR_IJPEG_INVALID_FILENAME            = 15000+10,
  E_ERROR_IJPEG_ERROR_EOF                   = 15000+11,
  E_ERROR_IJPEG_PROG_NOT_SUPPORTED          = 15000+12,
  E_ERROR_IJPEG_ERR_NOT_JPEG                = 15000+13,
  E_ERROR_IJPEG_ERR_COMP                    = 15000+14,
  E_ERROR_IJPEG_ERR_SOF                     = 15000+15,
  E_ERROR_IJPEG_ERR_DNL                     = 15000+16,
  E_ERROR_IJPEG_ERR_NO_HUF                  = 15000+17,
  E_ERROR_IJPEG_ERR_NO_QUAN                 = 15000+18,
  E_ERROR_IJPEG_ERR_NO_FRAME                = 15000+19,
  E_ERROR_IJPEG_ERR_MULT_FRAME              = 15000+20,
  E_ERROR_IJPEG_ERR_DATA                    = 15000+21,
  E_ERROR_IJPEG_ERR_NO_IMAGE                = 15000+22,
  E_ERROR_IJPEG_FILE_ERROR                  = 15000+23,
  E_ERROR_IJPEG_INTERNAL_ERROR              = 15000+24,
  E_ERROR_IJPEG_BAD_RST_MARKER              = 15000+25,
  E_ERROR_IJPEG_THUMBNAIL_DIB_TOO_SMALL     = 15000+26,
  E_ERROR_IJPEG_THUMBNAIL_DIB_WRONG_COLOR   = 15000+27,
  E_ERROR_IJPEG_BUFFER_TOO_SMALL            = 15000+28,
  E_ERROR_IJPEG_UNSUPPORTED_FRAME           = 15000+29,
  E_ERROR_IJPEG_ERR_COM_BUFFER              = 15000+30,
  E_ERROR_IJPEG_RESERVED                    = 15000+99,
  E_ERROR_IJPEG_UNKNOWN                     = 15000+100,
  E_ERROR_IJPEG_SOI_MARKER_NOT_FOUND        = 15000+101,
  E_ERROR_IJPEG_EOI_MARKER_NOT_FOUND        = 15000+102,
  E_ERROR_IJPEG_CORRUPTED_JPEG_BUFFER       = 15000+103,
  E_ERROR_IJPEG_EMPTY_JPEG_BUFFER           = 15000+104,
  E_ERROR_IJPEG_LAST_ERROR                  = 15000+105,

  E_ERROR_UNKNOWN  = 0xFFFFFFFF
}; 

////////////////////////////////////////////////////////////////////////////////////////////////////
// Global stream operators for debugging info
//
E_DLL0 std::ostream& E_DLL1  operator<< (  std::ostream& strm, const EGenericROI& objref);
//template<typename T> E_DLL0 std::ostream& E_DLL1       operator<< (  std::ostream& strm, const EVectorTemplate<T>& obj);

E_DLL0 std::ostream& E_DLL1  operator<< ( std::ostream& strm, const ERun& run);
E_DLL0 std::ostream& E_DLL1  operator<< ( std::ostream& strm, const EC24& obj);
E_DLL0 std::ostream& E_DLL1  operator<< ( std::ostream& strm, const EColor& obj);

////////////////////////////////////////////////////////////////////////////////////////////////////
// Error handling and miscellaneous
//

// Versioning
const E_DLL0 char* E_DLL1             EGetVersion           ( );
const E_DLL0 UNICHAR* E_DLL1          EGetVersionUnicode    ( );

// Tracing modes
E_DLL0 void E_DLL1                    ESetTraceMode         ( enum E_TRACE_MODE TraceMode);
E_DLL0 enum E_TRACE_MODE E_DLL1       EGetTraceMode         ( );

// Error conditions
E_DLL0 enum E_ERRORS E_DLL1           EGetError             ( );
E_DLL0 BOOL E_DLL1                    ESuccess              ( );
E_DLL0 BOOL E_DLL1                    EFailure              ( );

// Error messages
const E_DLL0 char* E_DLL1             EGetErrorText         ( );
const E_DLL0 UNICHAR* E_DLL1          EGetErrorTextUnicode  ( );

const E_DLL0 char* E_DLL1             EGetErrorText         ( enum E_ERRORS eError);
const E_DLL0 UNICHAR* E_DLL1          EGetErrorTextUnicode  ( enum E_ERRORS eError);

// Helpers
E_DLL0 enum E_ERRORS E_DLL1           EOk                   ( );
E_DLL0 enum E_ERRORS E_DLL1           ESetError             ( enum E_ERRORS eError);
E_DLL0 enum E_ERRORS E_DLL1           ETraceError           ( char* pszFunction);
E_DLL0 void E_DLL1                    EETraceTraceMode      ( );
E_DLL0 INT16 E_DLL1                   ETraceFullError       ( char* pszFile, int nLine, char* pszCall);

extern E_DLL0 BOOL E_DLL1             bEMacroTrace;

////////////////////////////////////////////////////////////////////////////////////////////////////
// License management
//
E_DLL0 UINT32 E_DLL1                  EGetLicenseSet        ( UINT32 un32Subset = 0);
E_DLL0 BOOL E_DLL1                    ECheckLicense         ( enum E_EVISION_LICENSES eLicense);

////////////////////////////////////////////////////////////////////////////////////////////////////
// Control of the behaviour of composite objects when using a copy 
// constructor or an assignment operator

E_DLL0 BOOL E_DLL1                  EGetRecursiveCopyBehavior ( );
E_DLL0 void E_DLL1                  ESetRecursiveCopyBehavior ( BOOL bRecursiveCopy);

E_DLL0 void E_DLL1 EnableSPROStubsDebugLog(bool enable);

class EJpegHandler_OpDat;

class E_DLL1 EJpegHandler 
{
public :
  E_DLL0 CONSTRUCTOR E_DLL1           EJpegHandler            ( );
  virtual E_DLL0 CONSTRUCTOR E_DLL1  ~EJpegHandler            ( );
  E_DLL0 void E_DLL1                  SetBuffers              ( UINT8* upField, const UINT32 upFieldByteSize, UINT8* downField, const UINT32 downFieldByteSize );
  E_DLL0 void E_DLL1                  DecompressToImage       ( EImageC24& ) const;
  E_DLL0 void E_DLL1                  Load                    ( const char* );
  E_DLL0 void E_DLL1                  Load                    ( const UNICHAR* pszPathName);
  E_DLL0 void E_DLL1                  Load                    ( const std::string& );
  E_DLL0 void E_DLL1                  Load                    ( const std::basic_string<wchar_t>& );
  E_DLL0 void E_DLL1                  Load                    ( FILE* );
  E_DLL0 void E_DLL1                  Load                    ( ESerializer* );
  E_DLL0 void E_DLL1                  Save                    ( const char* ) const;
  E_DLL0 void E_DLL1                  Save                    ( const UNICHAR* ) const;
  E_DLL0 void E_DLL1                  Save                    ( const std::string& ) const;
  E_DLL0 void E_DLL1                  Save                    ( const std::basic_string<wchar_t>& ) const;
  E_DLL0 void E_DLL1                  Save                    ( FILE* ) const;
  E_DLL0 void E_DLL1                  Save                    ( ESerializer* ) const;
  static E_DLL0 void E_DLL1           CreateJpegFromRGB24     ( UINT8*& resultBuffer, UINT32& resultBufferSize, const UINT8* srcImg, const UINT32 linePitch, const UINT32 width, const UINT32 height, const UINT32 quality);
private :
  explicit                            EJpegHandler            ( const EJpegHandler& );
  EJpegHandler&                       operator=               ( const EJpegHandler& );
protected :
  EJpegHandler_OpDat*  _opdat;
};

namespace Euresys {
	namespace eVision	{
    namespace Utils {
      struct NonCopyable {
      protected:
        NonCopyable ( ) { }
        ~NonCopyable ( ) { }
      private:
        NonCopyable ( const NonCopyable& );
        const NonCopyable&  operator=   ( const NonCopyable& );
      };
      namespace Properties {
        template<typename PropertyType > struct HolderTRO : private NonCopyable {
          HolderTRO<PropertyType >& operator=(const PropertyType& );
          operator PropertyType ( ) const { return _value; }
          PropertyType  _value;
        private :
          HolderTRO<PropertyType>& operator=( const HolderTRO<PropertyType >& );
        };
      }
    }

    struct Exception {
      Exception( E_ERRORS error ) {
//      What.Set(this,Exception::FWhat);
        Error._value = error; }
      Exception& operator=(const Exception& other) { 
        Error._value = other.Error._value; return *this; }
      Exception(const Exception& other) {
        Error._value = other.Error._value; }
      const char* What( ) { 
        return EGetErrorText(Error._value); }
      Utils::Properties::HolderTRO<E_ERRORS> Error;
    };

    inline void ThrowOnEError( ) {
      E_ERRORS  error;
      error = EGetError( );
      if ( error != E_OK) 
        throw eVision::Exception( EGetError( ));
    }

    namespace Licenses {
      namespace Location {
        enum Type {
          Auto,
          EureCard,
          SentinelDongle
        };
      };

      E_DLL0 void E_DLL1 SetOemKey(char key[8], Location::Type where= Location::Auto, int index= -1);
      E_DLL0 BOOL E_DLL1 CheckOemKey(char key[8], Location::Type where= Location::Auto, int index= -1);
    };

    struct Point {
      double  x;
      double  y;
      Point( double x_, double y_ ) { 
        x = x_; y = y_; } 
      Point( ) { } 
    };

    namespace Utils { 
      namespace Properties {
        template<typename OwnerType, typename PropertyType> struct AdapterT : private NonCopyable {
                                                  AdapterT          ( ) { }
          AdapterT<OwnerType, PropertyType>&      operator=             ( const PropertyType& );
                                                  operator PropertyType ( ) const;
          void                                    Set                   (OwnerType*  owner, int index) { _owner = owner; _index = index; }
          OwnerType*  _owner;
          int         _index;
        private :
          template<typename OwnerType2/*, typename OwnerType, typename PropertyType*/> AdapterT<OwnerType, PropertyType >&  operator=( const AdapterT<OwnerType2, PropertyType >& );
        };
        template<typename OwnerType, typename PropertyType > 
        struct HolderT : private NonCopyable
        {
          HolderT<OwnerType, PropertyType >&  operator=             (const PropertyType& propertyValue) { _value = propertyValue; return *this; }
                                              operator PropertyType ( ) const { return _value; }
          PropertyType  _value;
          template< typename OwnerType2 > 
          HolderT<OwnerType, PropertyType >&  operator=( const HolderT<OwnerType2, PropertyType >& other) { _value = other._value; return *this; }
        };
        
        template<typename OwnerType, typename PropertyType >
        struct ChkHolderT : private NonCopyable {
          ChkHolderT& operator=             ( const PropertyType& value ) { SetValue(value); return *this; }
                      operator PropertyType ( ) const { return _value; }
          void        SetMinMax             ( const PropertyType& min, const PropertyType& max ) { _min = min; _max = max; }
          void        SetValue              ( const PropertyType& value )
          {
            if ( value < _min )
              throw ::Euresys::eVision::Exception(E_ERROR_PARAMETER_1_OUT_OF_RANGE);
            if ( value > _max )
              throw ::Euresys::eVision::Exception(E_ERROR_PARAMETER_1_OUT_OF_RANGE);
            _value = value;
          }

          PropertyType  _value;
          PropertyType  _min;
          PropertyType  _max;

          template< typename OwnerType2 > 
          ChkHolderT& operator=             ( const ChkHolderT<OwnerType2, PropertyType >& other)
          { 
            SetValue(other._value); return *this; 
          }
        };

        template<typename OwnerType, typename PropertyType > struct HolderTRO_Owned : private NonCopyable
        {
          HolderTRO_Owned<OwnerType, PropertyType >&                        operator=             (const PropertyType& );
          operator PropertyType ( ) const;
          void                                                            Set                   (OwnerType*  owner, int index) { _owner = owner; _index = index; }
          OwnerType*    _owner;
          int           _index;
          PropertyType  _value;
        private :
          template< typename OwnerType2 > HolderTRO_Owned<OwnerType, PropertyType >& operator=( const HolderTRO_Owned<OwnerType2, PropertyType >& ); 
        };

        template<typename PropertyType> inline HolderTRO<PropertyType>& HolderTRO<PropertyType>::operator=( const HolderTRO<PropertyType >& ) { 
          throw Exception(E_ERROR_READONLY_PROPERTY); }
        template<typename OwnerType, typename PropertyType > struct HolderTNotify : private NonCopyable
        {
          HolderTNotify<OwnerType, PropertyType >&                    operator=             (const PropertyType& );
                                                                          operator PropertyType ( ) const;
          void                                                            Set                   (OwnerType*  owner, int index) { _owner = owner; _index = index; }
          OwnerType*    _owner;
          int           _index;
          PropertyType  _value;
          template< typename OwnerType2/*, typename OwnerType, typename PropertyType */> HolderTNotify<OwnerType, PropertyType >& operator=( const HolderTNotify<OwnerType2, PropertyType >& other )
          {
            *this = other._value;
            return *this;
          }
        };
        template<typename OwnerType, typename PropertyType > struct HolderOptT
        {
          HolderOptT                                            ( ) : _defined(false) { };
          HolderOptT                                      ( const PropertyType& propertyValue)
          {
            _value = propertyValue;
            _defined = true;
            return *this;
          }

          HolderOptT<OwnerType, PropertyType >& operator= ( const PropertyType& propertyValue)
          {
            _value = propertyValue;
            _defined = true;
            return *this;
          }
          bool  IsDefined ( ) const { return _defined; }
	        bool  IsUndefined ( ) const { return !_defined; }
          operator PropertyType ( ) const {
            if (!_defined)
              throw ::Euresys::eVision::Exception(E_ERROR_UNDEFINED_PROPERTY);
            return _value; }
          void Set( OwnerType*  owner, int index ) { 
            _owner = owner; _index = index; }
          
          PropertyType  _value;
          OwnerType*    _owner;
          int           _index;
          bool          _defined;
          
          template <typename OwnerType2> HolderOptT<OwnerType, PropertyType >& operator=(const HolderOptT<OwnerType2, PropertyType >& other ) {
            *this = other._value;
            return *this; }
        };
        template<typename OwnerType, typename PropertyType > struct HolderOptTRO : private NonCopyable {
          HolderOptTRO        ( ) { } 
          operator PropertyType   ( ) const;
          void          Set( OwnerType*  owner, int index ) { 
            _owner = owner; _index = index; }
          OwnerType*    _owner;
          int           _index;
          PropertyType  _value;
          bool          _defined;
          private :
          HolderOptTRO<OwnerType, PropertyType >& operator=( const PropertyType& );
          HolderOptTRO<OwnerType, PropertyType >& operator=( const HolderOptTRO<OwnerType, PropertyType >& );
        };
        template<typename OwnerType, typename PropertyType > struct HolderOptTNotify : private NonCopyable
        {
                                                                          HolderOptTNotify  ( ) { } 
          HolderOptTNotify<OwnerType, PropertyType >&                 operator=             ( const PropertyType& );
          HolderOptTNotify<OwnerType, PropertyType >&                 operator=             (const HolderOptTNotify<OwnerType, PropertyType >& );
                                                                          operator PropertyType ( ) const;
          void                                                            Set                   ( OwnerType*  owner, int index ) { _owner = owner; _index = index; }
          OwnerType*    _owner;
          int           _index;
          PropertyType  _value;
          bool          _defined;
        };
        template<typename OwnerType, typename PropertyType> struct Adapter : private NonCopyable
        {
                                                Adapter           ( ) { }
          Adapter<OwnerType, PropertyType>& operator=             ( const PropertyType& );
                                                operator PropertyType ( ) const;
          void                                  Set(OwnerType*  owner, int index) { _owner = owner; _index = index; }
          OwnerType*  _owner;
          int         _index;
        };
        template<typename OwnerType, typename PropertyType > struct Holder : public PropertyType, private NonCopyable
        {
                                                  Holder            ( ) { }
          Holder<OwnerType, PropertyType >&   operator=             ( const PropertyType& );
                                                  operator PropertyType ( ) const;
          void                                    Set                   ( OwnerType*  owner, int index) { _owner = owner; _index = index; }
          OwnerType*    _owner;
          int           _index;
        };
        template<typename OwnerType, typename PropertyType > struct HolderNotify : public PropertyType, private NonCopyable
        {
          HolderNotify<OwnerType, PropertyType >&    operator=(const PropertyType& );
          operator PropertyType( ) const;
          void Set(OwnerType*  owner, int index) { _owner = owner; _index = index; }
          OwnerType*    _owner;
          int           _index;
        };
        template<typename OwnerType, typename PropertyType > struct HolderOpt : public PropertyType
        {
          HolderOpt( ) : _defined(false) { } 
          HolderOpt(const PropertyType& propertyValue) :
            PropertyType(propertyValue)
          {
            _defined = true;
          }
          HolderOpt<OwnerType, PropertyType >& operator=(const PropertyType& propertyValue)
          {
            this->PropertyType::operator=(propertyValue);
            _defined = true;
            return *this;
          }

          operator PropertyType( ) const
          {
            if (!_defined)
              throw ::Euresys::eVision::Exception(E_ERROR_UNDEFINED_PROPERTY);
            return *static_cast<const PropertyType*>(this);
          }

          void Set( OwnerType*  owner, int index ) { _owner = owner; _index = index; }
          OwnerType*    _owner;
          int           _index;
          bool          _defined;
        };
        template<typename OwnerType, typename PropertyType > struct HolderOptRO : public PropertyType, private NonCopyable
        {
                        HolderOptRO           ( ) { } 
                        operator PropertyType ( ) const;
          void          Set                   ( OwnerType*  owner, int index ) { _owner = owner; _index = index; }
          OwnerType*    _owner;
          int           _index;
          bool          _defined;
        };
        template<typename OwnerType, typename PropertyType > struct HolderOptNotify : public PropertyType, private NonCopyable
        {
                                                                          HolderOptNotify   ( ) { } 
          HolderOptNotify<OwnerType, PropertyType >&                      operator=             ( const PropertyType& );
                                                                          operator PropertyType ( ) const;
          void                                                            Set( OwnerType*  owner, int index ) { _owner = owner; _index = index; }
          OwnerType*    _owner;
          int           _index;
          bool          _defined;
        };
      }
      template<typename PointeeType> struct SharedPtr
      {
      private:
        typedef int CountType;
      public:
        typedef PointeeType ElementType;
        typedef PointeeType ValueType;

        explicit SharedPtr(PointeeType* p = 0): _px(p)
        {
          try  {
            // prevent leak if new throws
            _pn = new CountType(1);
          }
          catch(...) {
            delete p;
            throw;
          }
        }

        ~SharedPtr()
        {
          if(--*_pn == 0)
          {
            delete _px;
            delete _pn;
          }
        }

        SharedPtr(const SharedPtr& rhs): _px(rhs._px)
        {
          _pn = rhs._pn;
          ++*_pn;
        }

        SharedPtr& operator=(PointeeType* ptr)
        {
          SharedPtr<PointeeType>(ptr).Swap(*this);
          return *this;
        }

        SharedPtr& operator=(const SharedPtr& rhs)
        {
          SharedPtr<PointeeType>(rhs).Swap(*this);
          return *this;
        }

        explicit SharedPtr(std::auto_ptr<PointeeType> & r)
        { 
          pn = new CountType(1);
          px = r.release();
        } 

        SharedPtr& operator=(std::auto_ptr<PointeeType> & r)
        {
          SharedPtr(r).Swap(*this);
          return *this;
        }

        void Reset(PointeeType* p = 0)
        {
          SharedPtr(p).Swap(*this);
        }

        PointeeType & operator*( ) const  // never throws
        {
          return *_px;
        }

        PointeeType * operator->( ) const  // never throws
        {
          return _px;
        }

        PointeeType * Get() const  // never throws
        {
          return _px;
        }

        void Swap(SharedPtr<PointeeType>& other)
        {
          std::swap(_px, other._px);
          std::swap(_pn, other._pn);
        }

      private:

        PointeeType*          _px;
        CountType*  _pn;
      };
      template<typename ItemType> struct Vector
      {
        std::vector<ItemType> _vector;
        
        bool Contains(const ItemType& item) const { 
          return std::find(_vector.begin(),_vector.end(),item) != _vector.end(); }
        
        size_t Find(const ItemType& item) {
          typename std::vector<ItemType>::iterator itor = std::find(_vector.begin(),_vector.end(),item); 
          if( itor == _vector.end() )
            throw Exception(E_ERROR_PARAMETER_1_OUT_OF_RANGE);
          return itor - _vector.begin(); }

        void  Remove(size_t index) {
          if( index >= _vector.size() )
            throw Exception(E_ERROR_PARAMETER_1_OUT_OF_RANGE);
          _vector.erase(_vector.begin()+index); }

        void  Remove(const ItemType& item) {
          size_t index = Find(item);
          Remove(index); }
        
        size_t NbItems( ) const { 
          return _vector.size( ); }
        
        ItemType& operator[]( size_t i ) {
          if( i >= 0 && i < _vector.size( )) { 
            return _vector[i]; } 
          else { 
            throw Exception(E_ERROR_PARAMETER_1_OUT_OF_RANGE); } }
        
        const ItemType& operator[]( size_t i ) const {
          if( i < 0 || i >= _vector.size( )) 
            throw Exception(E_ERROR_PARAMETER_1_OUT_OF_RANGE);
          return _vector[i]; }
        
        void Add(const ItemType& item) { 
          if(!Contains(item)) { 
            _vector.push_back(item); } }
        
        void Clear( ) { 
          _vector.clear( ); }
      };
      template<typename FlagType> struct FlagMask
      {
        std::map<FlagType,bool> _mask;
        void Clear(void)                            { _mask.clear(); }
        void Add(FlagType flag)                     { _mask[flag] = true; }
        void Remove(FlagType flag)                  { _mask[flag] = false; }
        bool operator[](FlagType flag) const        { return Contains(flag); }
        FlagMask& operator +=(const FlagType& flag) { Add(flag); return *this; }
        FlagMask& operator -=(const FlagType&)      { Remove(flag); return *this; }
        bool Contains(FlagType flag)
        {
          typename std::map<FlagType,bool>::const_iterator itor = _mask.find(flag); 
          if (itor == _mask.end( )) 
            return false;
          else 
            return _mask[flag];
        }
      };
    }
  }
}

#endif //__EASY_H__


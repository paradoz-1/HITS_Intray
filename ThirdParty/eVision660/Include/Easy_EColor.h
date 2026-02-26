#ifndef __EASY_ECOLOR_H__
#define __EASY_ECOLOR_H__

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

#endif //__EASY_ECOLOR_H__

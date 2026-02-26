////////////////////////////////////////////////////////////////////////////////////////////////////
// EBarCode.h: EasyBarCode library header file for eVision 6.5.0.0
//
// EasyBarCode implements a bar code reader
//
// Copyright ( c) 1997-2004, Euresys. All rights reserved.
//

#ifndef __EBARCODE_H__
#define __EBARCODE_H__

// eVision header files
#include "EGauge.h"


enum BRC_SYMBOLOGIES
{
  BRC_STANDARD_SYMBOLOGY = 0x1,
  BRC_ADDITIONAL_SYMBOLOGY = 0x2,
  
  // Standard types
  BRC_CODABAR = 0x4 | BRC_STANDARD_SYMBOLOGY,
  BRC_CODE_128 = 0x8 | BRC_STANDARD_SYMBOLOGY,
  BRC_CODE_25_INTERLEAVED = 0x10 | BRC_STANDARD_SYMBOLOGY,
  BRC_CODE_39 = 0x20 | BRC_STANDARD_SYMBOLOGY,
  BRC_EAN_128 = 0x40 | BRC_STANDARD_SYMBOLOGY,
  BRC_EAN_13 = 0x80 | BRC_STANDARD_SYMBOLOGY,  
  BRC_MSI = 0x100 | BRC_STANDARD_SYMBOLOGY,
  BRC_UPC_A = 0x200 | BRC_STANDARD_SYMBOLOGY,            
  BRC_UPC_E = 0x400 | BRC_STANDARD_SYMBOLOGY,

  // Keep up-to-date
  BRC_FIRST_STANDARD = BRC_CODABAR,
  BRC_LAST_STANDARD = BRC_UPC_E,
  
  // Additional types 
  BRC_BINARY_CODE = 0x4 | BRC_ADDITIONAL_SYMBOLOGY,
  BRC_ADS_ANKER = 0x8 | BRC_ADDITIONAL_SYMBOLOGY,
  BRC_BC_412 = 0x10 | BRC_ADDITIONAL_SYMBOLOGY,          
  BRC_CODE_11 = 0x20 | BRC_ADDITIONAL_SYMBOLOGY,
  BRC_CODE_13 = 0x40 | BRC_ADDITIONAL_SYMBOLOGY,
  BRC_CODE_25_DATALOGIC = 0x80 | BRC_ADDITIONAL_SYMBOLOGY,  
  BRC_CODE_25_MATRIX = 0x100 | BRC_ADDITIONAL_SYMBOLOGY,    
  BRC_CODE_25_IATA = 0x200 | BRC_ADDITIONAL_SYMBOLOGY,      
  BRC_CODE_25_INDUSTRY = 0x400 | BRC_ADDITIONAL_SYMBOLOGY,    
  BRC_CODE_25_COMPRESSED = 0x800 | BRC_ADDITIONAL_SYMBOLOGY,
  BRC_CODE_25_INVERTED = 0x1000 | BRC_ADDITIONAL_SYMBOLOGY,    
  BRC_CODE_32 = 0x2000 | BRC_ADDITIONAL_SYMBOLOGY,              
  BRC_CODE_39_EXTENDED = 0x4000 | BRC_ADDITIONAL_SYMBOLOGY,      
  BRC_CODE_39_REDUCED = 0x8000 | BRC_ADDITIONAL_SYMBOLOGY,      
  BRC_CODE_93 = 0x10000 | BRC_ADDITIONAL_SYMBOLOGY,          
  BRC_CODE_93_EXTENDED = 0x20000 | BRC_ADDITIONAL_SYMBOLOGY,      
  BRC_CODE_BCD_MATRIX = 0x40000 | BRC_ADDITIONAL_SYMBOLOGY,      
  BRC_CODE_CIP = 0x80000 | BRC_ADDITIONAL_SYMBOLOGY,          
  BRC_CODE_STK = 0x100000 | BRC_ADDITIONAL_SYMBOLOGY,            
  BRC_EAN_8 = 0x200000 | BRC_ADDITIONAL_SYMBOLOGY,            
  BRC_IBM_DELTA_DISTANCE_A = 0x400000 | BRC_ADDITIONAL_SYMBOLOGY,      
  BRC_PLESSEY = 0x800000 | BRC_ADDITIONAL_SYMBOLOGY,          
  BRC_TELEPEN = 0x1000000 | BRC_ADDITIONAL_SYMBOLOGY,          

  // Keep up-to-date
  BRC_FIRST_ADDITIONAL = BRC_BINARY_CODE,
  BRC_LAST_ADDITIONAL = BRC_TELEPEN,
  
  // Groups
  BRC_STANDARD = BRC_CODABAR | BRC_CODE_128 | BRC_CODE_25_INTERLEAVED | BRC_CODE_39 |
    BRC_EAN_128 | BRC_EAN_13 | BRC_MSI | BRC_UPC_A | BRC_UPC_E,
  
  BRC_ADDITIONAL = BRC_BINARY_CODE | BRC_ADS_ANKER | BRC_BC_412 | BRC_CODE_11 |
    BRC_CODE_25_DATALOGIC | BRC_CODE_25_MATRIX | BRC_CODE_25_IATA | BRC_CODE_25_INDUSTRY | 
    BRC_CODE_25_COMPRESSED | BRC_CODE_25_INVERTED | BRC_CODE_32 | BRC_CODE_39_EXTENDED | 
    BRC_CODE_39_REDUCED | BRC_CODE_93 | BRC_CODE_93_EXTENDED | BRC_CODE_BCD_MATRIX | BRC_CODE_CIP |
    BRC_CODE_STK | BRC_EAN_8 | BRC_IBM_DELTA_DISTANCE_A | BRC_PLESSEY | BRC_TELEPEN | BRC_CODE_13,
  
  BRC_SYMBOLOGY_UNKNOWN  = 0xFFFFFFFF
};


enum BRC_SYMBOL_DIRECTIONS
{
  // Orientation
  BRC_LEFT_TO_RIGHT = 0x1,
  BRC_RIGHT_TO_LEFT = 0x2,
  
  BRC_HORIZONTAL = BRC_LEFT_TO_RIGHT | BRC_RIGHT_TO_LEFT,
  
  BRC_BOTTOM_TO_TOP = 0x4,
  BRC_TOP_TO_BOTTOM = 0x8,
  
  BRC_VERTICAL = BRC_BOTTOM_TO_TOP | BRC_TOP_TO_BOTTOM,
  
  BRC_FOUR_WAYS = BRC_HORIZONTAL | BRC_VERTICAL,
  
  BRC_OBLIQUE = 0x10,
  
  BRC_DIRECTION_UNKNOWN  = 0xFFFFFFFF,
};

const FLOAT32 BRC_DEFAULT_CUT_ANGLE = FLOAT32_MAX;

class EBarCode: public ERectangleShape
{
public:
  // Default constructor/destructor
  E_DLL0 CONSTRUCTOR E_DLL1           EBarCode            ( );
  E_DLL0 DESTRUCTOR E_DLL1            ~EBarCode           ( );
                                
  // Updates                    
  E_DLL0 void E_DLL1                  Set                 ( ERectangle Rectangle);
                                
  // Direction                  
  E_DLL0 UINT32 E_DLL1                GetDirections       ( ) { return m_un32Directions; }
  E_DLL0 void E_DLL1                  SetDirections       ( UINT32 un32Directions) { m_un32Directions = un32Directions; }
                                
  E_DLL0 BOOL E_DLL1                  GetDirectReading    ( ) { return m_bDirectReading; }
  E_DLL0 void E_DLL1                  SetDirectReading    ( BOOL bDirectReading) { m_bDirectReading = bDirectReading; }
                                
  // Reading parameters         
  E_DLL0 void E_DLL1                  SetReadingCenter    ( FLOAT32 f32RelativeX, FLOAT32 f32RelativeY);
  E_DLL0 void E_DLL1                  SetReadingSize      ( FLOAT32 f32RelativeSizeX, FLOAT32 f32RelativeSizeY);
  E_DLL0 FLOAT32 E_DLL1               GetReadingAngle     ( ) { return m_f32ReadingAngle; }
  E_DLL0 void E_DLL1                  SetReadingAngle     ( FLOAT32 f32ReadingAngle) { m_f32ReadingAngle = f32ReadingAngle; }
                                
  E_DLL0 FLOAT32 E_DLL1               GetRelativeReadingX ( ) { return m_f32RelativeReadingX; }
                                
  E_DLL0 FLOAT32 E_DLL1               GetRelativeReadingY ( ) { return m_f32RelativeReadingY; }
                                
  E_DLL0 FLOAT32 E_DLL1               GetRelativeReadingSizeX( ) { return m_f32RelativeReadingSizeX; }
                                
  E_DLL0 FLOAT32 E_DLL1               GetRelativeReadingSizeY( ) { return m_f32RelativeReadingSizeY; }
                                
  E_DLL0 FLOAT32 E_DLL1               GetModule           ( ) { return m_f32Module; }
  E_DLL0 void E_DLL1                  SetModule           ( FLOAT32 f32Module) { m_f32Module = f32Module; }
                                
  E_DLL0 FLOAT32 E_DLL1               GetThicknessRatio   ( ) { return m_f32ThicknessRatio; }
  E_DLL0 void E_DLL1                  SetThicknessRatio   ( FLOAT32 f32ThicknessRatio) { m_f32ThicknessRatio = f32ThicknessRatio; }
                                
  E_DLL0 UINT32 E_DLL1                GetThreshold        ( ) { return m_un32Threshold; }
  E_DLL0 void E_DLL1                  SetThreshold        ( UINT32 un32Threshold) { m_un32Threshold = un32Threshold; }
                                
  // Reading modes              
  E_DLL0 BOOL E_DLL1                  GetKnownLocation    ( ) { return m_bKnownLocation; }
  E_DLL0 void E_DLL1                  SetKnownLocation    ( BOOL bKnownLocation) { m_bKnownLocation = bKnownLocation; }
                                
  E_DLL0 BOOL E_DLL1                  GetKnownModule      ( ) { return m_bKnownModule; }
  E_DLL0 void E_DLL1                  SetKnownModule      ( BOOL bKnownModule) { m_bKnownModule = bKnownModule; }
                                
  E_DLL0 BOOL E_DLL1                  GetVerifyChecksum   ( ) { return m_bVerifyChecksum; }
  E_DLL0 void E_DLL1                  SetVerifyChecksum   ( BOOL bVerifyChecksum) { m_bVerifyChecksum = bVerifyChecksum; }
                                
  // Reading                    
  E_DLL0 void E_DLL1                  Detect              ( EROIBW8* pSrc);
  E_DLL0 void E_DLL1                  Decode              ( enum BRC_SYMBOLOGIES eSymbology, char* pszString, UINT32 un32Length);
  E_DLL0 void E_DLL1                  Decode              ( enum BRC_SYMBOLOGIES eSymbology, UNICHAR* puszString, UINT32 un32Length);
  E_DLL0 void E_DLL1                  Read                ( EROIBW8* pSrc, char* pszString, UINT32 un32Length);
  E_DLL0 void E_DLL1                  Read                ( EROIBW8* pSrc, UNICHAR* puszString, UINT32 un32Length);
  E_DLL0 void E_DLL1                  GetDecodedDirection ( enum BRC_SYMBOLOGIES eSymbology, BOOL &bDirectEncoding);
  E_DLL0 void E_DLL1                  GetDecodedDirection ( BOOL &bDirectEncoding);
  E_DLL0 void E_DLL1                  GetDecodedModule    ( enum BRC_SYMBOLOGIES eSymbology, FLOAT32 &f32Module);
  E_DLL0 void E_DLL1                  GetDecodedModule    ( FLOAT32 &f32Module);
  E_DLL0 void E_DLL1                  GetDecodedThicknessRatio( enum BRC_SYMBOLOGIES eSymbology, FLOAT32 &f32ThicknessRatio);
  E_DLL0 void E_DLL1                  GetDecodedThicknessRatio( FLOAT32 &f32ThicknessRatio);
  E_DLL0 void E_DLL1                  GetDecodedAngle     ( enum BRC_SYMBOLOGIES eSymbology, FLOAT32 &f32DecodedAngle, FLOAT32 f32CutAngle = BRC_DEFAULT_CUT_ANGLE);
  E_DLL0 void E_DLL1                  GetDecodedAngle     ( FLOAT32 &f32DecodedAngle, FLOAT32 f32CutAngle = BRC_DEFAULT_CUT_ANGLE);
  E_DLL0 void E_DLL1                  GetDecodedRectangle ( enum BRC_SYMBOLOGIES eSymbology, ERectangle &rect);
  E_DLL0 void E_DLL1                  GetDecodedRectangle ( ERectangle &rect);

  
  // Reading results            
  E_DLL0 UINT32 E_DLL1                GetNumEnabledSymbologies( );
  E_DLL0 UINT32 E_DLL1                GetNumDecodedSymbologies( ) { return m_un32NumDecodedSymbologies; }

  E_DLL0 enum BRC_SYMBOLOGIES E_DLL1  GetDecodedSymbology ( UINT32 un32Index);
  
  // Symbologies
  E_DLL0 UINT32 E_DLL1                GetStandardSymbologies( ) { return m_un32StandardSymbologies; }
  E_DLL0 void E_DLL1                  SetStandardSymbologies( UINT32 un32StandardSymbologies);
                                
  E_DLL0 UINT32 E_DLL1                GetAdditionalSymbologies( ) { return m_un32AdditionalSymbologies; }
  E_DLL0 void E_DLL1                  SetAdditionalSymbologies( UINT32 un32AdditionalSymbologies);
                                
  // Drawing                    
  E_DLL0 void E_DLL1                  Draw                ( HDC hDC, enum INS_DRAWING_MODES eDrawingMode = INS_DRAW_NOMINAL, BOOL bDaughters = FALSE);
                                
  // Dragging                   
  E_DLL0 BOOL E_DLL1                  HitTest             ( BOOL bDaughters = TRUE);
  E_DLL0 void E_DLL1                  Drag                ( INT32 n32CursorX, INT32 n32CursorY);
                                
  // Geometry                   
  E_DLL0 EFrame* E_DLL1               CastToFrame         ( ) { return this; }
  
  // Reading area
  EImageBW8                           m_Registered;
  ETransition                         m_Transition;

  // Helpers
  const E_DLL0 char* E_DLL1           GetSymbologyName    ( enum BRC_SYMBOLOGIES eSymbology);

protected:
  // Serialization
  E_DLL0 UINT32 E_DLL1                GetSignature        ( );
  E_DLL0 void E_DLL1                  Serialize           ( void* pFile, BOOL bWrite, UINT32 un32FileVersion, BOOL bDaughters = TRUE);

  UINT32                              m_un32Directions; 
  FLOAT32                             m_f32ReadingAngle; 
  FLOAT32                             m_f32RelativeReadingX; 
  FLOAT32                             m_f32RelativeReadingY; 
  FLOAT32                             m_f32RelativeReadingSizeX; 
  FLOAT32                             m_f32RelativeReadingSizeY; 
  FLOAT32                             m_f32Module; 
  FLOAT32                             m_f32ThicknessRatio; 
  UINT32                              m_un32Threshold; 
  BOOL                                m_bKnownLocation; 
  BOOL                                m_bKnownModule; 
  BOOL                                m_bVerifyChecksum; 
  UINT32                              m_un32NumDecodedSymbologies; 
  UINT32                              m_un32StandardSymbologies; 
  UINT32                              m_un32AdditionalSymbologies;
                                      
  BOOL                                m_bDirectReading;
                                      
private:                              
  // Reading area                     
  ERectangleShape                     m_ReadingArea;

  // Private EWorldShape
  EWorldShape                         m_InternalWorldShape;
                                      
  // Symbologies                      
  enum BRC_SYMBOLOGIES                m_eDecodedSymbology;
                                      
  // Helpers                          
  UINT32                              GetSymbologyIndex   ( enum BRC_SYMBOLOGIES eSymbology);
};

#endif //__EBARCODE_H__

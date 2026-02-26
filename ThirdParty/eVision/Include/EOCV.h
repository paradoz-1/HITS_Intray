////////////////////////////////////////////////////////////////////////////////////////////////////
// EOCV.h: EasyOCV library header file for eVision 6.6.0.0
//
// EasyOCV performs optical character verification on printed text
//
// Copyright ( c) 1997-2005, Euresys. All rights reserved.
//

#ifndef __EOCV_H__
#define __EOCV_H__

///////////////////////////////////////////////////////////////////////////////
// eVision header files
#include "EImage.h"
#include "EObject.h"
#include "EMatch.h"
#include "EOCV_Enum.h"


///////////////////////////////////////////////////////////////////////////////
// Object descriptor
struct EOCVObject
{ 
  EListItem* m_pCodedObject;
  BOOL m_bSelected;
};

///////////////////////////////////////////////////////////////////////////////
// Vector of objects
class E_DLL1 EObjectsVector: public EVectorTemplate<EOCVObject> 
{
public:
  E_DLL0 CONSTRUCTOR E_DLL1  EObjectsVector( ) {}
  E_DLL0 CONSTRUCTOR E_DLL1  EObjectsVector( UINT32 un32MaxElements);
};

///////////////////////////////////////////////////////////////////////////////
class E_DLL1 EOCVChar 
{
// Wrapping members
public:
  int handle_;
  FinalizeCallback callback_;

public:
  // == General
  // Construction and assignment + helpers
  E_DLL0 CONSTRUCTOR E_DLL1 EOCVChar( );
  E_DLL0 CONSTRUCTOR E_DLL1 EOCVChar( const EOCVChar& other);
  E_DLL0 EOCVChar& E_DLL1   operator=( const EOCVChar& other);

private :
  void                      CopyTo( EOCVChar* target) const;

public:
  // Initialization
  E_DLL0 void E_DLL1  ResetParameters( );
  
  // == Contrast  
  BOOL m_bWhiteOnBlack;
  
  // == Template edition  
  // Selection
  BOOL m_bSelected;
  
  // Objects list
  EObjectsVector m_Objects;
  
  // == Location  
  // Location parameters
  UINT32 m_un32NumContourPoints;
  
  // Relative tolerance
  FLOAT32 m_f32RelativeTolerance;
  
  // Location score
  FLOAT32 m_f32TemplateLocationScore;
  FLOAT32 m_f32SampleLocationScore;
  FLOAT32 m_f32LocationScoreTolerance;
  
  // Translation parameters
  FLOAT32 m_f32ShiftX, m_f32ShiftY;
  FLOAT32 m_f32ShiftXBias, m_f32ShiftXTolerance;
  FLOAT32 m_f32ShiftYBias, m_f32ShiftYTolerance;
  UINT32 m_un32ShiftXStride, m_un32ShiftYStride;
  
  // Inspected ROI
  EROIBW8 m_InspectedRoi;
  
  // == Inspection  
  // Qualitative diagnostics
  UINT32 m_un32Diagnostics;
  
  // Margin width
  UINT32 m_un32MarginWidth;
  
  // Quality indicators
  UINT32 m_un32TemplateForegroundArea, m_un32LearntTemplateForegroundArea;
  UINT32 m_un32SampleForegroundArea;
  UINT32 m_un32ForegroundAreaTolerance;
  
  UINT32 m_un32TemplateBackgroundArea, m_un32LearntTemplateBackgroundArea;
  UINT32 m_un32SampleBackgroundArea;
  UINT32 m_un32BackgroundAreaTolerance;
  
  FLOAT32 m_f32TemplateForegroundSum;
  FLOAT32 m_f32SampleForegroundSum;
  FLOAT32 m_f32ForegroundSumTolerance;
  
  FLOAT32 m_f32TemplateBackgroundSum;
  FLOAT32 m_f32SampleBackgroundSum;
  FLOAT32 m_f32BackgroundSumTolerance;
  
  FLOAT32 m_f32Correlation;
  FLOAT32 m_f32CorrelationTolerance;
  
  // == Statistics  
  // Accumulators
  FLOAT32 m_f32LocationScoreAverage, m_f32LocationScoreDeviation;
  FLOAT32 m_f32ShiftXAverage, m_f32ShiftXDeviation;
  FLOAT32 m_f32ShiftXMin, m_f32ShiftXMax;
  FLOAT32 m_f32ShiftYAverage, m_f32ShiftYDeviation;
  FLOAT32 m_f32ShiftYMin, m_f32ShiftYMax;
  FLOAT32 m_f32ForegroundAreaAverage, m_f32ForegroundAreaDeviation;
  FLOAT32 m_f32BackgroundAreaAverage, m_f32BackgroundAreaDeviation;
  FLOAT32 m_f32ForegroundSumAverage, m_f32ForegroundSumDeviation;
  FLOAT32 m_f32BackgroundSumAverage, m_f32BackgroundSumDeviation;
  FLOAT32 m_f32CorrelationAverage, m_f32CorrelationDeviation;
  
  // Drawing
  E_DLL0 void E_DLL1  Draw( HDC hDC, FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1  Draw( Euresys::DrawAdapter* drawAdapter, FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
private:
  // == Template structure/geometry  
  // Contour
  EPathVector m_Contour;
  
  // Bounding box
  INT32 m_n32OrgX, m_n32OrgY, m_n32EndX, m_n32EndY;
  FLOAT32 m_f32HalfWidth, m_f32HalfHeight;
  
  // == Location  
  // Nominal position ( with respect to the text center)
  FLOAT32 m_f32NominalX, m_f32NominalY;
  
  // Measured position ( with respect to the text center)
  FLOAT32 m_f32CenterX, m_f32CenterY;
  
  // == Statistics
  // Update
  void ClearStatistics( );
  void UpdateStatistics( );
  
  friend class EOCV;
  friend void Serialize( EOCVChar& Value, void* pFile, BOOL bOutput, UINT32 un32Version);
};

class E_DLL1 EOCVCharVector: public EVectorTemplate<EOCVChar> 
{
public:
  // Constructors
  E_DLL0 CONSTRUCTOR E_DLL1  EOCVCharVector( ) {}
  E_DLL0 CONSTRUCTOR E_DLL1  EOCVCharVector( UINT32 un32MaxElements);
};

///////////////////////////////////////////////////////////////////////////////
class E_DLL1 EOCVText 
{
// Wrapping members
public:
  int handle_;
  FinalizeCallback callback_;

public:
  BOOL m_bIsotropicScaling;
  // == General
  // Construction and assignment + helpers
  E_DLL0 CONSTRUCTOR E_DLL1  EOCVText( );
  E_DLL0 CONSTRUCTOR E_DLL1 EOCVText( const EOCVText& other);
  E_DLL0 EOCVText& E_DLL1   operator=( const EOCVText& other);
private :
  void                      CopyTo( EOCVText* target) const;

public:
  // Initialization
  E_DLL0 void E_DLL1  ResetParameters( );
  
  // == Template edition  
  // Selection
  BOOL m_bSelected;    
  
  // == Location  
  // Location parameters
  UINT32 m_un32NumContourPoints;
  
  // Location score
  FLOAT32 m_f32TemplateLocationScore, m_f32SampleLocationScore, m_f32LocationScoreTolerance;
  
  // Location tolerance parameters
  FLOAT32 m_f32RelativeTolerance;
  FLOAT32 m_f32ShiftXBias, m_f32ShiftXTolerance;
  FLOAT32 m_f32ShiftYBias, m_f32ShiftYTolerance;
  FLOAT32 m_f32ScaleXBias, m_f32ScaleXTolerance;
  FLOAT32 m_f32ScaleYBias, m_f32ScaleYTolerance;
  FLOAT32 m_f32ShearBias, m_f32ShearTolerance;
  FLOAT32 m_f32SkewBias, m_f32SkewTolerance;
  
  UINT32 m_un32ShiftXStride, m_un32ShiftYStride;
  UINT32 m_un32ScaleXCount, m_un32ScaleYCount, m_un32ShearCount, m_un32SkewCount;
  
  // Measured position ( with respect to the nominal position)
  FLOAT32 m_f32ScaleX, m_f32ScaleY, m_f32Shear, m_f32Skew, m_f32ShiftX, m_f32ShiftY;
  
  // == Inspection  
  // Qualitative diagnostics
  UINT32 m_un32Diagnostics;
  
  // Margin width
  UINT32 m_un32MarginWidth;
  
  // Inspected ROI ( in the source image)
  EROIBW8 m_InspectedRoi;
  
  // Quality indicators
  UINT32 m_un32TemplateForegroundArea;
  UINT32 m_un32SampleForegroundArea;
  UINT32 m_un32ForegroundAreaTolerance;
  
  UINT32 m_un32TemplateBackgroundArea;
  UINT32 m_un32SampleBackgroundArea;
  UINT32 m_un32BackgroundAreaTolerance;
  
  FLOAT32 m_f32TemplateForegroundSum;
  FLOAT32 m_f32SampleForegroundSum;
  FLOAT32 m_f32ForegroundSumTolerance;
  
  FLOAT32 m_f32TemplateBackgroundSum;
  FLOAT32 m_f32SampleBackgroundSum;
  FLOAT32 m_f32BackgroundSumTolerance;
  
  FLOAT32 m_f32Correlation;
  FLOAT32 m_f32CorrelationTolerance;
  
  // == Statistics  
  // Statistical moments
  FLOAT32 m_f32ShiftXAverage, m_f32ShiftXDeviation;
  FLOAT32 m_f32ShiftXMin, m_f32ShiftXMax;
  FLOAT32 m_f32ShiftYAverage, m_f32ShiftYDeviation;
  FLOAT32 m_f32ShiftYMin, m_f32ShiftYMax;
  FLOAT32 m_f32ShearAverage, m_f32ShearDeviation;
  FLOAT32 m_f32ShearMin, m_f32ShearMax;
  FLOAT32 m_f32SkewAverage, m_f32SkewDeviation;
  FLOAT32 m_f32SkewMin, m_f32SkewMax;
  FLOAT32 m_f32ScaleXAverage, m_f32ScaleXDeviation;
  FLOAT32 m_f32ScaleXMin, m_f32ScaleXMax;
  FLOAT32 m_f32ScaleYAverage, m_f32ScaleYDeviation;
  FLOAT32 m_f32ScaleYMin, m_f32ScaleYMax;
  FLOAT32 m_f32ForegroundAreaAverage, m_f32ForegroundAreaDeviation;
  FLOAT32 m_f32BackgroundAreaAverage, m_f32BackgroundAreaDeviation;
  FLOAT32 m_f32ForegroundSumAverage, m_f32ForegroundSumDeviation;
  FLOAT32 m_f32BackgroundSumAverage, m_f32BackgroundSumDeviation;
  FLOAT32 m_f32CorrelationAverage, m_f32CorrelationDeviation;
  FLOAT32 m_f32LocationScoreAverage, m_f32LocationScoreDeviation;
  
  // Drawing
  E_DLL0 void E_DLL1  Draw( HDC hDC,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1  Draw( Euresys::DrawAdapter* drawAdapter,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
  
private:
  // == Template structure/geometry  
  // Character list
  EOCVCharVector m_Chars;
  
  // Total contour length
  UINT32 m_un32TotalContourLength;
  
  // Bounding box
  INT32 m_n32OrgX, m_n32OrgY, m_n32EndX, m_n32EndY;
  FLOAT32 m_f32HalfWidth, m_f32HalfHeight;
  
  // == Location
  // Location image 
  EImageBW8 m_LocationImage;
  
  // Nominal position ( with respect to the template center)
  FLOAT32 m_f32NominalX, m_f32NominalY;
  
  // Measured position ( with respect to the inspected ROI center)
  FLOAT32 m_f32CenterX, m_f32CenterY;
  
  // == Statistics
  // Update
  void ClearStatistics( );
  void UpdateStatistics( );
  
  friend class EOCV;
  friend void Serialize( EOCVText& Value, void* pFile, BOOL bOutput, UINT32 un32Version);
};

class E_DLL1 EOCVTextVector: public EVectorTemplate<EOCVText> 
{
public:
  E_DLL0 CONSTRUCTOR E_DLL1  EOCVTextVector( ) {}
  E_DLL0 CONSTRUCTOR E_DLL1  EOCVTextVector( UINT32 un32MaxElements);
};

///////////////////////////////////////////////////////////////////////////////
class E_DLL1 EOCV 
{
// Wrapping members
public:
  int handle_;
  FinalizeCallback callback_;
public:
  
  // == General
  // Constructor/destructor
  E_DLL0 CONSTRUCTOR E_DLL1  EOCV( );
  virtual E_DLL0 DESTRUCTOR E_DLL1  ~EOCV( );
  
  // Default parameters
  E_DLL0 FLOAT32 E_DLL1  GetRelativeTolerance( ) { return m_f32RelativeTolerance; }
  E_DLL0 void E_DLL1  SetRelativeTolerance( FLOAT32 f32RelativeTolerance) { m_f32RelativeTolerance = f32RelativeTolerance; }

  E_DLL0 void E_DLL1  ComputeDefaultTolerances( EROIBW8 *pRoi, UINT32 un32Threshold = IMG_MIN_RESIDUE_THRESHOLD);
  
  // Debugging
  E_DLL0 void E_DLL1  Dump( );
  
  // Serialization
  E_DLL0 void E_DLL1  Load( const char* pszPathName);
  E_DLL0 void E_DLL1  Load( const UNICHAR* pszPathName);
  
  E_DLL0 void E_DLL1  Save( const char* pszPathName);
  E_DLL0 void E_DLL1  Save( const UNICHAR* pszPathName);
  
  E_DLL0 void E_DLL1  Serialize( void* pFile, BOOL bOutput, UINT32 un32Version);
  
  // == Template structure/geometry
  // Template image
  EImageBW8 m_TemplateImage;
  
  // Pixels size
  FLOAT32 m_f32PixelWidth, m_f32PixelHeight;
  
  // Free objects list 
  EObjectsVector m_FreeObjects;
  
  // Free objects drawing
  E_DLL0 void E_DLL1  DrawTemplateObjects( HDC hDC,
    enum E_SELECTION_MODE eObjectsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
  E_DLL0 void E_DLL1  DrawTemplateObjects( Euresys::DrawAdapter* drawAdapter,
    enum E_SELECTION_MODE eObjectsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
  // Free characters list
  EOCVCharVector m_FreeChars;
  
  // Free characters drawing
  E_DLL0 void E_DLL1  DrawTemplateChars( HDC hDC,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
  E_DLL0 void E_DLL1  DrawTemplateChars( Euresys::DrawAdapter* drawAdapter,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
  // Texts list
  EOCVTextVector m_Texts;
  
  // Drawing
  E_DLL0 void E_DLL1  DrawTemplateTexts( HDC hDC,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1  DrawTemplateTexts( Euresys::DrawAdapter* drawAdapter,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);

  E_DLL0 void E_DLL1  DrawTemplateTextsChars( HDC hDC,    
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1  DrawTemplateTextsChars( Euresys::DrawAdapter* drawAdapter,    
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
    
  // == Template edition
  // Template image reference
  EROIBW8* m_pTemplateImage, * m_pTemplateObjectsImage;
  E_DLL0 void E_DLL1  SetTemplateImage( EROIBW8* pImage, EROIBW8* pObjectsImage = NULL);
  E_DLL0 EROIBW8* E_DLL1  GetTemplateImage( void);
  E_DLL0 EROIBW8* E_DLL1  GetTemplateObjectsImage( void);
  
  // Coded image reference
  ECodedImage* m_pCodedImage;
  
  // Free objects management
  E_DLL0 void E_DLL1  CreateTemplateObjects( ECodedImage* pCodedImage,
    enum E_SELECTION_MODE eCodedObjectsSelectionMode = E_SELECTED_TRUE);
  E_DLL0 void E_DLL1  SelectTemplateObjects( INT32 n32OrgX, INT32 n32OrgY, INT32 n32Width, INT32 n32Height,
    enum E_SELECTION_MODE eObjectsSelectionMode = E_SELECTED_ANY);
  E_DLL0 void E_DLL1  DeleteTemplateObjects( enum E_SELECTION_MODE eObjectsSelectionMode = E_SELECTED_TRUE);
  
  // Free characters management
  E_DLL0 void E_DLL1  CreateTemplateChars( 
    enum E_SELECTION_MODE eObjectsSelectionMode = E_SELECTED_TRUE,
    enum OCV_CHAR_CREATION_MODES eCreationMode = OCV_CREATE_CHAR_OVERLAP);
  E_DLL0 void E_DLL1  SelectTemplateChars( INT32 n32OrgX, INT32 n32OrgY, INT32 n32Width, INT32 n32Height,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_ANY);
  E_DLL0 void E_DLL1  DeleteTemplateChars( enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE);
  
  // Texts management
  E_DLL0 void E_DLL1  CreateTemplateTexts( enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE);
  E_DLL0 void E_DLL1  SelectTemplateTexts( 
    INT32 n32OrgX, INT32 n32OrgY, INT32 n32Width, INT32 n32Height,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_ANY);
  E_DLL0 void E_DLL1  DeleteTemplateTexts( enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE);
  
  // Texts selection
  E_DLL0 void E_DLL1  SelectSampleTexts( INT32 n32OrgX, INT32 n32OrgY, INT32 n32Width, INT32 n32Height,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_ANY);
  E_DLL0 void E_DLL1  SelectSampleTextsChars( INT32 n32OrgX, INT32 n32OrgY, INT32 n32Width, INT32 n32Height,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_ANY,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_ANY);
  
  // Learning
  E_DLL0 void E_DLL1  Learn( EROIBW8* pImage,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE);
  
  
  // == Contrast
  // Histogram analysis
  EBWHistogramVector m_Histogram;
  
  // Template contrast
  E_DLL0 BOOL E_DLL1  GetWhiteOnBlack( ) { return m_bWhiteOnBlack; }
  E_DLL0 void E_DLL1  SetWhiteOnBlack( BOOL bWhiteOnBlack) { m_bWhiteOnBlack = bWhiteOnBlack; }

  EBW8 m_bw8TemplateThreshold;
  FLOAT32 m_f32TemplateBackground, m_f32TemplateForeground;
  
  // Sample contrast
  EBW8 m_bw8SampleThreshold;
  FLOAT32 m_f32SampleBackground, m_f32SampleForeground;
  
  // Global contrast
  E_DLL0 FLOAT32 E_DLL1  GetSampleContrast( );
  E_DLL0 FLOAT32 E_DLL1  GetContrastAverage( );
  E_DLL0 FLOAT32 E_DLL1  GetContrastDeviation( );
  E_DLL0 void E_DLL1  SetContrastTolerance( FLOAT32);
  E_DLL0 FLOAT32 E_DLL1  GetContrastTolerance( );  
  E_DLL0 FLOAT32 E_DLL1  GetTemplateContrast( );
  
  // Global quality indicators
  E_DLL0 UINT32 E_DLL1  GetBackgroundAreaTolerance( );
  E_DLL0 void E_DLL1  SetBackgroundAreaTolerance( UINT32 un32Tolerance);
  E_DLL0 FLOAT32 E_DLL1  GetBackgroundAreaAverage( );
  E_DLL0 FLOAT32 E_DLL1  GetBackgroundAreaDeviation( );
  
  E_DLL0 UINT32 E_DLL1  GetForegroundAreaTolerance( );
  E_DLL0 void E_DLL1  SetForegroundAreaTolerance( UINT32 un32Tolerance);
  E_DLL0 FLOAT32 E_DLL1  GetForegroundAreaAverage( );
  E_DLL0 FLOAT32 E_DLL1  GetForegroundAreaDeviation( );
  
  E_DLL0 FLOAT32 E_DLL1  GetBackgroundSumTolerance( );
  E_DLL0 void E_DLL1  SetBackgroundSumTolerance( FLOAT32 f32Tolerance);
  E_DLL0 FLOAT32 E_DLL1  GetBackgroundSumAverage( );
  E_DLL0 FLOAT32 E_DLL1  GetBackgroundSumDeviation( );
  
  E_DLL0 FLOAT32 E_DLL1  GetForegroundSumTolerance( );
  E_DLL0 void E_DLL1  SetForegroundSumTolerance( FLOAT32 f32Tolerance);
  E_DLL0 FLOAT32 E_DLL1  GetForegroundSumAverage( );
  E_DLL0 FLOAT32 E_DLL1  GetForegroundSumDeviation( );
  
  // == Location
  // Sample image reference
  EImageBW8* m_pSampleImage;
  
  // Location image
  EImageBW8 m_LocationImage;
  
  // Absolute position with respect to the sample image
  FLOAT32 m_f32CenterX, m_f32CenterY;
  
  // Location options
  enum OCV_LOCATION_MODE m_eLocationMode;
  E_DLL0 BOOL E_DLL1  GetReduceLocationScore( ) { return m_bReduceLocationScore; }
  E_DLL0 void E_DLL1  SetReduceLocationScore( BOOL bReduceLocationScore) { m_bReduceLocationScore = bReduceLocationScore; }

  E_DLL0 BOOL E_DLL1  GetNormalizeLocationScore( ) { return m_bNormalizeLocationScore; }
  E_DLL0 void E_DLL1  SetNormalizeLocationScore( BOOL bNormalizeLocationScore) { m_bNormalizeLocationScore = bNormalizeLocationScore; }

  E_DLL0 BOOL E_DLL1  GetAccurateTextsLocationScores( ) { return m_bAccurateTextsLocationScores; }
  E_DLL0 void E_DLL1  SetAccurateTextsLocationScores( BOOL bAccurateTextsLocationScores) { m_bAccurateTextsLocationScores = bAccurateTextsLocationScores; }

  // Location shape
  INT32 m_n32ShapeXMin;
  INT32 m_n32ShapeXMax;
  INT32 m_n32ShapeYMin;
  INT32 m_n32ShapeYMax;
  EINT32Vector m_WhiteShape;
  EINT32Vector m_BlackShape;
  
  // Regions of interest
  void BoundTextRois( );
  static void Bound( FLOAT32& f32XMin, FLOAT32& f32XMax, FLOAT32& f32YMin, FLOAT32& f32YMax,
    FLOAT32 f32X, FLOAT32 f32Y,
    FLOAT32 f32ScaleX, FLOAT32 f32ScaleY, FLOAT32 f32Shear, FLOAT32 f32Skew, FLOAT32 f32ShiftX, FLOAT32 f32ShiftY);
  
  // Geometric transform
  static void TransformCoefficients( FLOAT32 f32ScaleX, FLOAT32 f32ScaleY, FLOAT32 f32Shear, FLOAT32 f32Skew, FLOAT32 f32ShiftX, FLOAT32 f32ShiftY,
    FLOAT32& f32Axx, FLOAT32& f32Axy, FLOAT32& f32Ax, FLOAT32& f32Ayx, FLOAT32& f32Ayy, FLOAT32& f32Ay);
  void TextToShape( EOCVText& Text, FLOAT32 f32ScaleX, FLOAT32 f32ScaleY, FLOAT32 f32Shear, FLOAT32 f32Skew, EROIBW8& Image);
  void CharToShape( EOCVText& Text, EOCVChar& Char, EROIBW8& Image);
  
  // Geometric search
  void LocateText( EOCVText& Text);
  void BestShapeTranslation( EROIBW8& Image, INT32& n32BestX, INT32& n32BestY, UINT32& un32BestScore,
    UINT32 un32XStride, UINT32 un32YStride);
  void BestTextTransform( EOCVText& Text);
  void BestCharsTranslation( EOCVText& Text);
  
  E_DLL0 UINT32 E_DLL1  GetNumTexts( );
  E_DLL0 void E_DLL1  GetTextParameters( EOCVText& Text, UINT32 un32TextIndex);
  E_DLL0 void E_DLL1  SetTextParameters( EOCVText& Text, UINT32 un32TextIndex);
  E_DLL0 void E_DLL1  GatherTextsParameters( EOCVText& Text, enum E_SELECTION_MODE eTextsSelectionMode);
  E_DLL0 void E_DLL1  ScatterTextsParameters( EOCVText& Text, 
    enum E_SELECTION_MODE eTextsSelectionMode);
  
  E_DLL0 UINT32 E_DLL1  GetNumTextChars( UINT32 un32TextIndex);
  E_DLL0 void E_DLL1  GetTextCharParameters( EOCVChar& Char, UINT32 un32TextIndex, UINT32 un32CharIndex);
  E_DLL0 void E_DLL1  SetTextCharParameters( EOCVChar& Char, UINT32 un32TextIndex, UINT32 un32CharIndex);
  E_DLL0 void E_DLL1  GatherTextsCharsParameters( EOCVChar& Char,
    enum E_SELECTION_MODE eTextsSelectionMode,
    enum E_SELECTION_MODE eCharsSelectionMode);
  E_DLL0 void E_DLL1  ScatterTextsCharsParameters( EOCVChar& Char, 
    enum E_SELECTION_MODE eTextsSelectionMode,
    enum E_SELECTION_MODE eCharsSelectionMode);
  
  // Parameters selection flags
  UINT32 m_un32GeneralMask;
  UINT8 m_un8LocationScoreMask;
  UINT8 m_un8ShiftXMask, m_un8ShiftYMask, m_un8SkewMask;
  UINT8 m_un8ScaleXMask, m_un8ScaleYMask, m_un8ShearMask;
  UINT8 m_un8ForegroundAreaMask, m_un8BackgroundAreaMask;
  UINT8 m_un8ForegroundSumMask, m_un8BackgroundSumMask;
  UINT8 m_un8CorrelationMask;
  
  // Sample text drawing
  E_DLL0 void E_DLL1  DrawTextRoi( HDC hDC, EOCVText& Text,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1  DrawTextRoi( Euresys::DrawAdapter* drawAdapter, EOCVText& Text,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);

  E_DLL0 void E_DLL1  DrawTextsRois( HDC hDC,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1  DrawTextsRois( Euresys::DrawAdapter* drawAdapter,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
  E_DLL0 void E_DLL1  DrawText( HDC hDC, EOCVText& Text,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1  DrawText( Euresys::DrawAdapter* drawAdapter, EOCVText& Text,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);

  E_DLL0 void E_DLL1  DrawTexts( HDC hDC,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1  DrawTexts( Euresys::DrawAdapter* drawAdapter,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);

  E_DLL0 void E_DLL1  GetTextPoint( UINT32 un32TextIndex, INT32& n32X, INT32& n32Y, 
    FLOAT32 f32ReducedX = 0.f, FLOAT32 f32ReducedY = 0.f, 
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
  
  // Sample texts characters drawing
  E_DLL0 void E_DLL1  DrawTextCharRoi( HDC hDC, EOCVText& Text, EOCVChar& Char,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1  DrawTextCharRoi( Euresys::DrawAdapter* drawAdapter, EOCVText& Text, EOCVChar& Char,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);

  E_DLL0 void E_DLL1  DrawTextsCharsRois( HDC hDC,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1  DrawTextsCharsRois( Euresys::DrawAdapter* drawAdapter,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
  E_DLL0 void E_DLL1  DrawTextChars( HDC hDC, EOCVText& Text,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1  DrawTextChars( Euresys::DrawAdapter* drawAdapter, EOCVText& Text,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);

  E_DLL0 void E_DLL1  DrawTextsChars( HDC hDC,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  E_DLL0 void E_DLL1  DrawTextsChars( Euresys::DrawAdapter* drawAdapter,
    enum E_SELECTION_MODE eTextsSelectionMode = E_SELECTED_TRUE,
    enum E_SELECTION_MODE eCharsSelectionMode = E_SELECTED_TRUE,
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);

  E_DLL0 void E_DLL1  GetTextCharPoint( UINT32 un32TextIndex, UINT32 un32CharIndex, INT32& n32X, INT32& n32Y, 
    FLOAT32 f32ReducedX = 0.f, FLOAT32 f32ReducedY = 0.f, 
    FLOAT32 f32ZoomX = 1.f, FLOAT32 f32ZoomY = 0.f, FLOAT32 f32PanX = 0.f, FLOAT32 f32PanY = 0.f);
  
  // == Inspection
  // Quality indicators selection
  UINT32 m_un32UsedQualityIndicators;
  E_DLL0 UINT32 E_DLL1  GetUsedQualityIndicators( );
  E_DLL0 void E_DLL1  SetUsedQualityIndicators( UINT32 un32UsedQualityIndicators);
  
  // Geometric matching mode
  BOOL m_bResampleChars;
  E_DLL0 BOOL E_DLL1  GetResampleChars( );
  E_DLL0 void E_DLL1  SetResampleChars( BOOL bResampleChars);
  
  // Qualitative diagnostics
  UINT32 m_un32Diagnostics;
  E_DLL0 UINT32 E_DLL1  GetDiagnostics( );
  
  // Inspection
  E_DLL0 void E_DLL1  Inspect( EROIBW8* pSampleImage, UINT32 un32Threshold);
  
  // Rating
  void RateTemplate( );
  void RateSample( );
  void RateTemplateText( EOCVText& Text);
  void RateSampleText( EOCVText& Text);
  void RateTemplateTextChar( EOCVText& Text, EOCVChar& Char);
  void RateSampleTextChar( EOCVText& Text, EOCVChar& Char);
  
  // == Statistics
  // Count
  UINT32 m_un32Count;
  E_DLL0 UINT32 E_DLL1  GetStatisticsCount( );
  
  // Updating
  E_DLL0 void E_DLL1  ClearStatistics( );
  E_DLL0 void E_DLL1  UpdateStatistics( );
  
  
  // == Adjustments
  
  // Shift tolerances from inspection ROI
  E_DLL0 void E_DLL1  AdjustShiftTolerances( EROIBW8 *pRoi);
  
  // Model updating from statistics
  E_DLL0 void E_DLL1  AdjustQualityRanges( FLOAT32 f32Factor);
  E_DLL0 void E_DLL1  AdjustTextsLocationRanges( FLOAT32 f32Factor = 1.2, 
    enum E_SELECTION_MODE eSelection = E_SELECTED_TRUE);
  E_DLL0 void E_DLL1  AdjustTextsQualityRanges( FLOAT32 f32Factor = 3.3, 
    enum E_SELECTION_MODE eSelection = E_SELECTED_TRUE);
  E_DLL0 void E_DLL1  AdjustCharsLocationRanges( FLOAT32 f32Factor = 1.2,
    enum E_SELECTION_MODE eTextSelection = E_SELECTED_TRUE,
    enum E_SELECTION_MODE eCharSelection = E_SELECTED_TRUE);
  E_DLL0 void E_DLL1  AdjustCharsQualityRanges( FLOAT32 f32Factor = 3.3,
    enum E_SELECTION_MODE eTextSelection = E_SELECTED_TRUE,
    enum E_SELECTION_MODE eCharSelection = E_SELECTED_TRUE);  
  
protected:
  FLOAT32 m_f32RelativeTolerance; 
  BOOL m_bWhiteOnBlack; 
  BOOL m_bReduceLocationScore; 
  BOOL m_bNormalizeLocationScore; 
  BOOL m_bAccurateTextsLocationScores; 

   // Learning ROI placement
  UINT32 m_un32LearningRoiHeight;
  UINT32 m_un32LearningRoiWidth;
  
  UINT32 GetTotalChars( );
  FLOAT32 m_f32ContrastSum;
  FLOAT32 m_f32ContrastSquareSum;  
  
  // Global contrast
  FLOAT32 m_f32TemplateContrast, m_f32SampleContrast;
  FLOAT32 m_f32ContrastAverage, m_f32ContrastDeviation, m_f32ContrastTolerance;
  
  // Quality indicators
  UINT32 m_un32TemplateForegroundArea;
  UINT32 m_un32SampleForegroundArea;
  UINT32 m_un32ForegroundAreaTolerance;
  
  UINT32 m_un32TemplateBackgroundArea;
  UINT32 m_un32SampleBackgroundArea;
  UINT32 m_un32BackgroundAreaTolerance;
  
  FLOAT32 m_f32TemplateForegroundSum;
  FLOAT32 m_f32SampleForegroundSum;
  FLOAT32 m_f32ForegroundSumTolerance;
  
  FLOAT32 m_f32TemplateBackgroundSum;
  FLOAT32 m_f32SampleBackgroundSum;
  FLOAT32 m_f32BackgroundSumTolerance;
  
  // Statistics
  FLOAT32 m_f32ForegroundAreaAverage, m_f32ForegroundAreaDeviation;
  FLOAT32 m_f32BackgroundAreaAverage, m_f32BackgroundAreaDeviation;
  FLOAT32 m_f32ForegroundSumAverage, m_f32ForegroundSumDeviation;
  FLOAT32 m_f32BackgroundSumAverage, m_f32BackgroundSumDeviation;
};

///////////////////////////////////////////////////////////////////////////////
// Allowed degrees of freedom
enum OCV_DEGREES_OF_FREEDOM
{
  OCV_TRANSLATION = 0x1,
    OCV_ROTATION = 0x2,
    OCV_SCALING = 0x4,
    OCV_DEGREES_OF_FREEDOM_UNKNOWN  = 0xFFFFFFFF
};

///////////////////////////////////////////////////////////////////////////////
// Gray-level normalization modes
enum OCV_NORMALIZATION_MODE
{
  OCV_NORMALIZE_NONE,
    OCV_NORMALIZE_MOMENTS,
    OCV_NORMALIZE_THRESHOLD,
    OCV_NORMALIZE_UNKNOWN  = 0xFFFFFFFF
};

///////////////////////////////////////////////////////////////////////////////
// Learning modes
enum OCV_LEARNING_MODES 
{
  OCV_RESET,
    OCV_TEMPLATE,
    OCV_AVERAGE,
    OCV_RMS_DEVIATION,
    OCV_ABS_DEVIATION,
    OCV_READY,
    
    // Internal states
    OCV_RMS_READY,
    OCV_ABS_READY,
    
    OCV_LEARNING_MODE_UNKNOWN  = 0xFFFFFFFF
};

///////////////////////////////////////////////////////////////////////////////
// Drawing modes
enum OCV_DRAWING_MODES
{
  OCV_DRAW_LEARN,
    OCV_DRAW_MATCH,
    OCV_DRAW_POSITION,
    OCV_DRAW_INSPECTED,
    OCV_DRAW_MAX_INSPECTED,
    OCV_DRAW_UNKNOWN  = 0xFFFFFFFF
};

///////////////////////////////////////////////////////////////////////////////
#if defined E_BC45
  // Forward declarations of class instances
  template<class Type> class EVectorTemplate;
  class EVectorTemplate<char*>;
#elif defined E_BC50 || defined E_BCB
  // Forward declarations of class instances
  template class E_DLL1 EVectorTemplate<char*>;
#endif

///////////////////////////////////////////////////////////////////////////////
class EChecker
{
public:
  // Matching contexts
  EMatch m_Match0, m_Match1;
  
  // Template images
  EImageBW8 m_Low, m_High;
  
public:
  // Registered image
  EImageBW8 m_Registered;
  
public:
  // Constructor
  E_DLL0 CONSTRUCTOR E_DLL1  EChecker( );
  E_DLL0 DESTRUCTOR E_DLL1  ~EChecker( );
  
  // Source image
  E_DLL0 void E_DLL1  Attach( EROIBW8* pSrc);
  E_DLL0 EROIBW8* E_DLL1  GetSrcImage( ) { return m_pSrcImage; }
  
  // Search tolerances
  E_DLL0 UINT32 E_DLL1  GetToleranceX( ) { return m_un32ToleranceX; }

  E_DLL0 UINT32 E_DLL1  GetToleranceY( ) { return m_un32ToleranceY; }

  E_DLL0 void E_DLL1  SetTolerance( UINT32 un32ToleranceX, UINT32 un32ToleranceY);
  
  // Statistics
  E_DLL0 UINT32 E_DLL1  GetNumAverageSamples( ) { return m_un32NumAverageSamples; }

  E_DLL0 UINT32 E_DLL1  GetNumDeviationSamples( ) { return m_un32NumDeviationSamples; }

  E_DLL0 enum OCV_NORMALIZATION_MODE E_DLL1  GetNormalize( ) { return m_eNormalize; }
  E_DLL0 void E_DLL1  SetNormalize( enum OCV_NORMALIZATION_MODE eNormalize) { m_eNormalize = eNormalize; }

  E_DLL0 FLOAT32 E_DLL1  GetAverage( ) { return m_f32Average; }

  E_DLL0 FLOAT32 E_DLL1  GetDeviation( ) { return m_f32Deviation; }

  // Allowed degrees of freedom
  E_DLL0 UINT32 E_DLL1  GetDegreesOfFreedom( ) { return m_un32DegreesOfFreedom; }
  E_DLL0 void E_DLL1  SetDegreesOfFreedom( UINT32 un32DegreesOfFreedom) { m_un32DegreesOfFreedom = un32DegreesOfFreedom; }

  // Learning
  E_DLL0 void E_DLL1  Register( );
  E_DLL0 void E_DLL1  Learn( enum OCV_LEARNING_MODES eMode);

  E_DLL0 FLOAT32 E_DLL1  GetRelativeTolerance( ) { return m_f32RelativeTolerance; }
  E_DLL0 void E_DLL1  SetRelativeTolerance( FLOAT32 f32RelativeTolerance) { m_f32RelativeTolerance = f32RelativeTolerance; }

  // Batch learning
  E_DLL0 void E_DLL1  EmptyPathNames( );
  E_DLL0 void E_DLL1  AddPathName( const char* pszPathName);
  E_DLL0 void E_DLL1  BatchLearn( enum OCV_LEARNING_MODES eMode);
  
  // Learning ROIs
  EROIBW8 m_LearnRoi0, m_LearnRoi1;
  
  // Searching ROIs
  EROIBW8 m_MatchRoi0, m_MatchRoi1;
  
  // Inspected ROI
  EROIBW8 m_InspectRoi;
  EROIBW8 m_MaxInspectRoi;
  
  // Miscellaneous
  E_DLL0 FLOAT32 E_DLL1  GetDarkGray( ) { return m_f32DarkGray; }
  E_DLL0 void E_DLL1  SetDarkGray( FLOAT32 f32DarkGray) { m_f32DarkGray = f32DarkGray; }

  E_DLL0 FLOAT32 E_DLL1  GetLightGray( ) { return m_f32LightGray; }
  E_DLL0 void E_DLL1  SetLightGray( FLOAT32 f32LightGray) { m_f32LightGray = f32LightGray; }

  // Zooming and paning
  E_DLL0 void E_DLL1  SetZoom( FLOAT32 f32Zoom) { m_f32ZoomX = f32Zoom; m_f32ZoomY = f32Zoom; }
  E_DLL0 void E_DLL1  SetZoom( FLOAT32 f32ZoomX, FLOAT32 f32ZoomY) { m_f32ZoomX = f32ZoomX; m_f32ZoomY = f32ZoomY; }
  E_DLL0 void E_DLL1  SetPan( FLOAT32 f32PanX, FLOAT32 f32PanY) { m_f32PanX = f32PanX; m_f32PanY = f32PanY; }

  E_DLL0 FLOAT32 E_DLL1  GetZoomX( ) { return m_f32ZoomX; }

  E_DLL0 FLOAT32 E_DLL1  GetZoomY( ) { return m_f32ZoomY; }

  E_DLL0 FLOAT32 E_DLL1  GetPanX( ) { return m_f32PanX; }

  E_DLL0 FLOAT32 E_DLL1  GetPanY( ) { return m_f32PanY; }

  // Drawing
  E_DLL0 void E_DLL1  Draw( HDC hDC, enum OCV_DRAWING_MODES eDrawingMode, BOOL bHandles = FALSE,
    FLOAT32 f32ZoomX = 1, FLOAT32 f32ZoomY = 0, FLOAT32 f32PanX = 0, FLOAT32 f32PanY = 0);

  E_DLL0 void E_DLL1  Draw( Euresys::DrawAdapter* drawAdapter, enum OCV_DRAWING_MODES eDrawingMode, BOOL bHandles = FALSE,
    FLOAT32 f32ZoomX = 1, FLOAT32 f32ZoomY = 0, FLOAT32 f32PanX = 0, FLOAT32 f32PanY = 0);
  
  // Dragging
  enum ROI_HIT { ROI_NONE, LEARN_0, LEARN_1, MATCH_O, MATCH_1, INSPECT, };

  E_DLL0 BOOL E_DLL1  HitTest( INT32 n32X, INT32 n32Y);
  E_DLL0 enum E_HANDLES E_DLL1  GetHitHandle( ) { return m_eHitHandle; }
  E_DLL0 enum ROI_HIT E_DLL1  GetHitRoi( ) { return m_eHitRoi; }
  
  E_DLL0 void E_DLL1  Drag( INT32 n32X, INT32 n32Y);
  E_DLL0 void E_DLL1  Drag( INT32 n32X, INT32 n32Y, enum ROI_HIT eHitRoi, enum E_HANDLES eHitHandle);
  
  // Serialization
  E_DLL0 void E_DLL1  Load( const char* pszPathName);
  E_DLL0 void E_DLL1  Load( const UNICHAR* pszPathName);
  
  E_DLL0 void E_DLL1  Save( const char* pszPathName);
  E_DLL0 void E_DLL1  Save( const UNICHAR* pszPathName);
  
protected:
  // Serialization
  E_DLL0 void E_DLL1  Serialize( void *pFile, BOOL bOutput, UINT32 un32Version);
  
  UINT32 m_un32ToleranceX; 
  UINT32 m_un32ToleranceY; 
  UINT32 m_un32NumAverageSamples; 
  UINT32 m_un32NumDeviationSamples; 
  enum OCV_NORMALIZATION_MODE m_eNormalize; 
  FLOAT32 m_f32Average; 
  FLOAT32 m_f32Deviation; 
  UINT32 m_un32DegreesOfFreedom; 
  FLOAT32 m_f32RelativeTolerance; 
  FLOAT32 m_f32DarkGray; 
  FLOAT32 m_f32LightGray; 
  FLOAT32 m_f32ZoomX; 
  FLOAT32 m_f32ZoomY; 
  FLOAT32 m_f32PanX; 
  FLOAT32 m_f32PanY; 

private:
  // Internal state
  enum OCV_LEARNING_MODES m_eState;
  
  // Accumulation images
  EImageBW16 m_Sum;
  EImageBW32 m_SumSum;
  
  // Source image
  EROIBW8* m_pSrcImage;
  
  // Registration
  FLOAT32 m_f32SrcPivotX, m_f32SrcPivotY, m_f32DstPivotX, m_f32DstPivotY, m_f32Angle, m_f32Scale;
  void Isometry
    ( FLOAT32 f32SrcPivot0X, FLOAT32 f32SrcPivot0Y, 
    FLOAT32 f32SrcPivot1X, FLOAT32 f32SrcPivot1Y,
    
    FLOAT32 f32DstPivot0X, FLOAT32 f32DstPivot0Y,
    FLOAT32 f32DstPivot1X, FLOAT32 f32DstPivot1Y);

  // Learning image set
  EVectorTemplate<char*> m_PathNames;
  
  // Dragging
  enum E_HANDLES m_eHitHandle;
  enum ROI_HIT m_eHitRoi;
};

///////////////////////////////////////////////////////////////////////////////
#endif //__EOCV_H__

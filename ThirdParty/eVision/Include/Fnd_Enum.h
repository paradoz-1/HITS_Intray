#ifndef __EFIND_ENUM_H__
#define __EFIND_ENUM_H__

namespace Euresys {
  namespace eVision {
    namespace EasyFind {

      namespace Contrast {
        enum Type
        {
          Normal,
          Inverse,
          Any,
          Unknown  = 0xFFFFFFFF
        };
      }

      namespace FeatureSelection {
        enum Type
        {
          All,
          Strongest,
          StrongestMaxima,
          StrongestXYMaxima,
          Sampled,
          SampledMaxima,
          SampledXYMaxima,
          Canny,

          Synthetic = Strongest,
          Natural = Canny,
          Homogeneous = All,

          Unknown = 0xFFFFFFFF
        };
      }

      namespace LocalSearchMode {
        enum Type
        {
          Basic,
          ExtendedTranslation,
          ExtendedAll,
          ExtendedMore,

          Unknown = 0xFFFFFFFF
        };
      }
    }
  }
}


// Generate old enums with new enums for compatibility
enum FND_CONTRAST_MODE
{
  FND_CONTRAST_NORMAL = Euresys::eVision::EasyFind::Contrast::Normal,
  FND_CONTRAST_INVERSE = Euresys::eVision::EasyFind::Contrast::Inverse,
  FND_CONTRAST_ANY = Euresys::eVision::EasyFind::Contrast::Any,
  FND_CONTRAST_UNKNOWN = Euresys::eVision::EasyFind::Contrast::Unknown
};

enum FND_FEATURE_SELECTION
{
  
  FND_ALL = Euresys::eVision::EasyFind::FeatureSelection::All,
  FND_STRONGEST = Euresys::eVision::EasyFind::FeatureSelection::Strongest,
  FND_STRONGEST_MAXIMA = Euresys::eVision::EasyFind::FeatureSelection::StrongestMaxima,
  FND_STRONGEST_XY_MAXIMA = Euresys::eVision::EasyFind::FeatureSelection::StrongestXYMaxima,
  FND_SAMPLED = Euresys::eVision::EasyFind::FeatureSelection::Sampled,
  FND_SAMPLED_MAXIMA = Euresys::eVision::EasyFind::FeatureSelection::SampledMaxima,
  FND_SAMPLED_XY_MAXIMA = Euresys::eVision::EasyFind::FeatureSelection::SampledXYMaxima,

  FND_SYNTHETIC = Euresys::eVision::EasyFind::FeatureSelection::Synthetic,
  FND_NATURAL = Euresys::eVision::EasyFind::FeatureSelection::Natural,
  FND_HOMOGENEOUS = Euresys::eVision::EasyFind::FeatureSelection::Homogeneous,

  FND_FEATURE_SELECTION_UNKNOWN = Euresys::eVision::EasyFind::FeatureSelection::Unknown
};


enum FND_LOCAL_SEARCH_MODE
{
  FND_LOCAL_SEARCH_BASIC = Euresys::eVision::EasyFind::LocalSearchMode::Basic,
  FND_LOCAL_SEARCH_EXTENDED_TRANSLATION = Euresys::eVision::EasyFind::LocalSearchMode::ExtendedTranslation,
  FND_LOCAL_SEARCH_EXTENDED_ALL = Euresys::eVision::EasyFind::LocalSearchMode::ExtendedAll,
  FND_LOCAL_SEARCH_EXTENDED_MORE = Euresys::eVision::EasyFind::LocalSearchMode::ExtendedMore,

  FND_LOCAL_SEARCH_UNKNOWN = Euresys::eVision::EasyFind::LocalSearchMode::Unknown
};

#endif //__EFIND_NEW_H__

#define OGRE_STATIC_LIB
#define private public
#define protected public

#define NOMINMAX
#include <winsock2.h>
#include <map>
#include <vector>
#include <list>
#include <set>
#include <deque>
#include <string>
#include <boost/shared_ptr.hpp>
#include <boost/weak_ptr.hpp>
#include <boost/function.hpp>
#include <G3D/ReferenceCount.h>
#include <G3D/Vector3.h>
#include <Ogre.h>
#include <OgreStaticGeometry.h>
typedef void (__thiscall Ogre::Technique::*roc_t_0)();
roc_t_0 roc_keep_ab97c684d80c96fb_0 = &Ogre::Technique::_prepare;
typedef void (__thiscall Ogre::Technique::*roc_t_1)();
roc_t_1 roc_keep_ab97c684d80c96fb_1 = &Ogre::Technique::_unprepare;
typedef void (__thiscall Ogre::Technique::*roc_t_2)(struct Ogre::Technique::GPUDeviceNameRule const &);
roc_t_2 roc_keep_ab97c684d80c96fb_2 = &Ogre::Technique::addGPUDeviceNameRule;
typedef void (__thiscall Ogre::Technique::*roc_t_3)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,enum Ogre::Technique::IncludeOrExclude,bool);
roc_t_3 roc_keep_ab97c684d80c96fb_3 = &Ogre::Technique::addGPUDeviceNameRule;
typedef void (__thiscall Ogre::Technique::*roc_t_4)(struct Ogre::Technique::GPUVendorRule const &);
roc_t_4 roc_keep_ab97c684d80c96fb_4 = &Ogre::Technique::addGPUVendorRule;
typedef void (__thiscall Ogre::Technique::*roc_t_5)(enum Ogre::GPUVendor,enum Ogre::Technique::IncludeOrExclude);
roc_t_5 roc_keep_ab97c684d80c96fb_5 = &Ogre::Technique::addGPUVendorRule;
typedef bool (__thiscall Ogre::Technique::*roc_t_6)(class std::basic_stringstream<char,struct std::char_traits<char>,class std::allocator<char> > &);
roc_t_6 roc_keep_ab97c684d80c96fb_6 = &Ogre::Technique::checkGPURules;
typedef bool (__thiscall Ogre::Technique::*roc_t_7)(bool,class std::basic_stringstream<char,struct std::char_traits<char>,class std::allocator<char> > &);
roc_t_7 roc_keep_ab97c684d80c96fb_7 = &Ogre::Technique::checkHardwareSupport;
typedef bool (__thiscall Ogre::Technique::*roc_t_8)();
roc_t_8 roc_keep_ab97c684d80c96fb_8 = &Ogre::Technique::checkManuallyOrganisedIlluminationPasses;
typedef void (__thiscall Ogre::Technique::*roc_t_9)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_9 roc_keep_ab97c684d80c96fb_9 = &Ogre::Technique::removeGPUDeviceNameRule;
typedef void (__thiscall Ogre::Technique::*roc_t_10)(enum Ogre::GPUVendor);
roc_t_10 roc_keep_ab97c684d80c96fb_10 = &Ogre::Technique::removeGPUVendorRule;
typedef void (__thiscall Ogre::Technique::*roc_t_11)(enum Ogre::SceneBlendFactor,enum Ogre::SceneBlendFactor,enum Ogre::SceneBlendFactor,enum Ogre::SceneBlendFactor);
roc_t_11 roc_keep_ab97c684d80c96fb_11 = &Ogre::Technique::setSeparateSceneBlending;
typedef void (__thiscall Ogre::Technique::*roc_t_12)(enum Ogre::SceneBlendType,enum Ogre::SceneBlendType);
roc_t_12 roc_keep_ab97c684d80c96fb_12 = &Ogre::Technique::setSeparateSceneBlending;
typedef void (__thiscall Ogre::Technique::*roc_t_13)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_13 roc_keep_ab97c684d80c96fb_13 = &Ogre::Technique::setShadowCasterMaterial;
typedef void (__thiscall Ogre::Technique::*roc_t_14)(class Ogre::MaterialPtr);
roc_t_14 roc_keep_ab97c684d80c96fb_14 = &Ogre::Technique::setShadowCasterMaterial;
typedef void (__thiscall Ogre::Technique::*roc_t_15)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_15 roc_keep_ab97c684d80c96fb_15 = &Ogre::Technique::setShadowReceiverMaterial;
typedef void (__thiscall Ogre::Technique::*roc_t_16)(class Ogre::MaterialPtr);
roc_t_16 roc_keep_ab97c684d80c96fb_16 = &Ogre::Technique::setShadowReceiverMaterial;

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
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_0)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_0 roc_keep_b69f6bd081e64eeb_0 = &Ogre::RenderSystemCapabilities::addShaderProfile;
typedef bool (__thiscall Ogre::RenderSystemCapabilities::*roc_t_1)(enum Ogre::Capabilities);
roc_t_1 roc_keep_b69f6bd081e64eeb_1 = &Ogre::RenderSystemCapabilities::isCapabilityRenderSystemSpecific;
typedef bool (__thiscall Ogre::RenderSystemCapabilities::*roc_t_2)(enum Ogre::CapabilitiesCategory);
roc_t_2 roc_keep_b69f6bd081e64eeb_2 = &Ogre::RenderSystemCapabilities::isCategoryRelevant;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_3)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_3 roc_keep_b69f6bd081e64eeb_3 = &Ogre::RenderSystemCapabilities::parseDriverVersionFromString;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_4)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_4 roc_keep_b69f6bd081e64eeb_4 = &Ogre::RenderSystemCapabilities::parseVendorFromString;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_5)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_5 roc_keep_b69f6bd081e64eeb_5 = &Ogre::RenderSystemCapabilities::removeShaderProfile;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_6)(enum Ogre::CapabilitiesCategory,bool);
roc_t_6 roc_keep_b69f6bd081e64eeb_6 = &Ogre::RenderSystemCapabilities::setCategoryRelevant;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_7)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_7 roc_keep_b69f6bd081e64eeb_7 = &Ogre::RenderSystemCapabilities::setDeviceName;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_8)(struct Ogre::DriverVersion const &);
roc_t_8 roc_keep_b69f6bd081e64eeb_8 = &Ogre::RenderSystemCapabilities::setDriverVersion;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_9)(unsigned short);
roc_t_9 roc_keep_b69f6bd081e64eeb_9 = &Ogre::RenderSystemCapabilities::setGeometryProgramConstantBoolCount;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_10)(unsigned short);
roc_t_10 roc_keep_b69f6bd081e64eeb_10 = &Ogre::RenderSystemCapabilities::setGeometryProgramConstantFloatCount;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_11)(unsigned short);
roc_t_11 roc_keep_b69f6bd081e64eeb_11 = &Ogre::RenderSystemCapabilities::setGeometryProgramConstantIntCount;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_12)(int);
roc_t_12 roc_keep_b69f6bd081e64eeb_12 = &Ogre::RenderSystemCapabilities::setGeometryProgramNumOutputVertices;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_13)(unsigned short);
roc_t_13 roc_keep_b69f6bd081e64eeb_13 = &Ogre::RenderSystemCapabilities::setNumWorldMatrices;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_14)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_14 roc_keep_b69f6bd081e64eeb_14 = &Ogre::RenderSystemCapabilities::setRenderSystemName;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_15)(enum Ogre::GPUVendor);
roc_t_15 roc_keep_b69f6bd081e64eeb_15 = &Ogre::RenderSystemCapabilities::setVendor;
typedef void (__thiscall Ogre::RenderSystemCapabilities::*roc_t_16)(enum Ogre::Capabilities);
roc_t_16 roc_keep_b69f6bd081e64eeb_16 = &Ogre::RenderSystemCapabilities::unsetCapability;
typedef enum Ogre::GPUVendor (__cdecl *roc_t_17)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_17 roc_keep_b69f6bd081e64eeb_17 = &Ogre::RenderSystemCapabilities::vendorFromString;

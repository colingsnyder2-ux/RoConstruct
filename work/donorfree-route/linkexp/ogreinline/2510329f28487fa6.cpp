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
typedef bool (__thiscall Ogre::Technique::*roc_t_0)(bool,class std::basic_stringstream<char,struct std::char_traits<char>,class std::allocator<char> > &);
roc_t_0 roc_keep_2510329f28487fa6_0 = &Ogre::Technique::checkHardwareSupport;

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
typedef void (__thiscall Ogre::RbxSceneManagerBase::*roc_t_0)(bool,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,float,float,float,bool,class Ogre::Quaternion const &,int,int,int,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &);
roc_t_0 roc_keep_9f7688e52a5f9ec6_0 = &Ogre::RbxSceneManagerBase::setSkyDome;

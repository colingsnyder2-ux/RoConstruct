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
typedef class Ogre::Entity * (__thiscall Ogre::RbxSceneManagerBase::*roc_t_0)(class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &,enum Ogre::SceneManager::PrefabType);
roc_t_0 roc_keep_f7bf6e12adb9e0c8_0 = &Ogre::RbxSceneManagerBase::createEntity;

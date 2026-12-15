// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /DNDEBUG /D_MBCS
// 0067d600 protected: void __thiscall std::vector<class Ogre::Plane,class std::allocator<class Ogre::Plane> >::_Insert_n(class std::_Vector_const_iterator<class Ogre::Plane,class std::allocator<class Ogre::Plane> >,unsigned int,class Ogre::Plane const &) as its own unit (template mode, extract_fn.py; includes from RbxEntity.cpp), no afx prelude.
#undef OGRE_NONCLIENT_BUILD
#include "OgreRbx/RbxEntity2008.h"
#include "AppUnit67C_2008/RbxSubEntity2008.h"
#define NOMINMAX                 // VisualEngine2008.h pulls <windows.h>; std::max below
#include <OgreSubEntity.h>
#include <OgreSubMesh.h>
#include "OgreRbx/RbxSubMesh2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include <OgreCamera.h>
#include <OgreLight.h>
#include "OgreRbxNode/RbxSceneNode2008.h"
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <algorithm>

template void std::vector<Ogre::Plane,std::allocator<Ogre::Plane> >::_Insert_n(std::_Vector_const_iterator<Ogre::Plane,std::allocator<Ogre::Plane> >,unsigned int,Ogre::Plane const &);

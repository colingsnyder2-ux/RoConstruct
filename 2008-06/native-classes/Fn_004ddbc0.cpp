// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 004ddbc0 protected: void __thiscall std::vector<class Ogre::Vector3,class std::allocator<class Ogre::Vector3> >::_Insert_n(class std::_Vector_const_iterator<class Ogre::Vector3,class std::allocator<class Ogre::Vector3> >,unsigned int,class Ogre::Vector3 const &) as its own unit (template mode, extract_fn.py; includes from RbxSky.cpp), no afx prelude.
#include <vector>
#include <OgreVector3.h>
#include "OgreRbx/RbxSky2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include <OgreSceneManager.h>
#include <OgreBillboardSet.h>
#include <OgreBillboard.h>
#include <OgreManualObject.h>
#include <OgreMaterialManager.h>
#include <OgreTextureManager.h>
#include <OgreMeshManager.h>
#include <OgreMesh.h>
#include <OgreSubMesh.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <OgreTextureUnitState.h>
#include <OgreStringConverter.h>
#include <OgreStringVector.h>
#include <OgreCamera.h>
#include <OgreRenderQueue.h>
#include <OgreRenderQueueSortingGrouping.h>
#include <OgreViewport.h>
#include <G3D/BinaryInput.h>
#include <G3D/fileutils.h>
#include <G3D/Vector3.h>
#include <G3D/Color3.h>
#include <G3D/Color4.h>
#include <G3D/g3dmath.h>
#include <GLG3D/LightingParameters.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>

template void std::vector<Ogre::Vector3,std::allocator<Ogre::Vector3> >::_Insert_n(std::_Vector_const_iterator<Ogre::Vector3,std::allocator<Ogre::Vector3> >,unsigned int,Ogre::Vector3 const &);

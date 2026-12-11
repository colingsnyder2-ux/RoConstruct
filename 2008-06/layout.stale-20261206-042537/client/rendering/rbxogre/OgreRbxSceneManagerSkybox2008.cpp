// =============================================================================
// RbxSceneManager__OgreRbxSceneManagerSkybox2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/RbxSceneManager__OgreRbxSceneManagerSkybox2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#undef OGRE_NONCLIENT_BUILD
#define NOMINMAX
#include <Ogre.h>
#include "OgreRbx/RbxSceneManager2008.h"
// INFERRED: fork field names from documented native offsets; source location from exact donor.
namespace Ogre
{
void RbxSceneManager::setSkyBox(bool enable,const String& materialName,Real distance,bool drawFirst,const Quaternion& orientation,const String& groupName) {
 if(enable) {
  if(mRbxSky.isNull()) {
   mRbxSky.bind(new RbxSky(this,mRbxSkyName,true));
  }
  MaterialPtr m=MaterialManager::getSingleton().getByName(materialName);
  if(m.isNull()) {
#line 1430 ".\\RbxSceneManager.cpp"
   OGRE_EXCEPT(Exception::ERR_INVALIDPARAMS,"Sky box material '"+materialName+"' not found.","RbxSceneManager::setSkyBox");
  }
  m->setDepthWriteEnabled(false);
  m->getTechnique(0)->getPass(0)->getTextureUnitState(0)->setNumMipmaps(0);
  m->load();
  m->getBestTechnique()->getPass(0)->getTextureUnitState(0)->setTextureAddressingMode(TextureUnitState::TAM_CLAMP);
  mSkyBoxDrawFirst=drawFirst;
  if(!mSkyBoxNode) {
   mSkyBoxNode=createSceneNode("SkyBoxNode");
   mRbxSkyNode=createSceneNode("SkyBoxTBNode");
   mRbxSkyNode->setOrientation(Quaternion(Radian(Math::fDeg2Rad*-90.0f),Vector3(0,1,0)));
  } else {
   mSkyBoxNode->detachAllObjects();
   mRbxSkyNode->detachAllObjects();
  }
  MaterialManager& matMgr=MaterialManager::getSingleton();
  for(int i=0;i<6;++i) {
   MeshPtr planeMesh=createSkyboxPlane((BoxPlane)i,distance,orientation,groupName);
   String entName=mName+"SkyBoxPlane"+StringConverter::toString(i);
   if(mSkyBoxEntity[i]) destroyEntity(entName);
   mSkyBoxEntity[i]=createEntity(entName,planeMesh->getName());
   mSkyBoxEntity[i]->setCastShadows(false);
   MaterialPtr boxMat=matMgr.getByName(entName);
   if(boxMat.isNull()) boxMat=m->clone(entName);
   else m->copyDetailsTo(boxMat);
   boxMat->setDepthWriteEnabled(false);
   boxMat->setSceneBlending(SBT_MODULATE);
   boxMat->load();
   Material::TechniqueIterator ti=boxMat->getSupportedTechniqueIterator();
   while(ti.hasMoreElements()) ti.getNext()->getPass(0)->getTextureUnitState(0)->setCurrentFrame(i);
   mSkyBoxEntity[i]->setMaterialName(boxMat->getName());
   if(i<4) mSkyBoxNode->attachObject(mSkyBoxEntity[i]);
   else mRbxSkyNode->attachObject(mSkyBoxEntity[i]);
  }
 }
 mSkyBoxEnabled=enable;
 mSkyBoxGenParameters.skyBoxDistance=distance;
}
}

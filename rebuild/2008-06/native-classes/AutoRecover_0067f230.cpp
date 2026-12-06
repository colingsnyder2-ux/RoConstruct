// native-flags: /O2 /Ob2 /Oi /Ot /Oy /GF /GS- /EHsc /MD /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include /I{headers}/../../../tools/libs/g3d-6.09/source/include
// INFERRED: Ogre::RbxSky::updateMoonAndStars(VisualEngine*, const LightingParameters&) 0067f230; registry name drawMoonAndStars (donor ios-2013 Ogre/drawMoonAndStars.c 00c59158, string starsMesh). Body shared with OgreRbxSky.cpp.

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

namespace Ogre {

void RbxSky::updateMoonAndStars(VisualEngine*, const G3D::LightingParameters& lighting)
{
	if (lighting.moonPosition.y > -.3f)
	{
		mStarsVisible = true;
		MeshPtr mesh(MeshManager::getSingleton().getByName("starsMesh"));
		if (!mesh.isNull())
		{
			if (0.3f < lighting.skyAmbient.r && lighting.skyAmbient.r < .7f)
			{
				for (int i = 0; i < 3; ++i)
				{
					MaterialManager& manager = MaterialManager::getSingleton();
					MaterialPtr material(manager.getByName(mesh->getSubMesh((unsigned short)i)->getMaterialName()));
					material->setSceneBlending(SBF_ONE_MINUS_DEST_COLOUR, SBF_ZERO);
				}
			}
			else
			{
				for (int i = 0; i < 3; ++i)
				{
					MaterialManager& manager = MaterialManager::getSingleton();
					MaterialPtr material(manager.getByName(mesh->getSubMesh((unsigned short)i)->getMaterialName()));
					material->setSceneBlending(SBT_REPLACE);
				}
			}
		}
	}
	else
		mStarsVisible = false;
	G3D::Vector3 moon = lighting.physicallyCorrect ? lighting.trueMoonPosition : lighting.moonPosition;
	float alpha = std::min(1.f - lighting.skyAmbient.g + .1f, 1.f);
	G3D::Vector3 world = moon * 2700.f;
	mMoonNode->setPosition(world.x, world.y, world.z);
	mMoon->getBillboard(0)->setColour(ColourValue(alpha, alpha, alpha, 1.f));
	mMoonPosition = Vector3(world.x, world.y, world.z);
}
}

// =============================================================================
// AdornRbxGfxCylX.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/AdornRbxGfxCylX.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: global names; the 1.4f / 0.5f constants are 00827298 / 00819bac.
#include "RbxGraphics/AdornRbxGfx2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbx/RbxAdornState2008.h"
#include "OgreRbxNode/RbxSceneNode2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include "AppUnit67C_2008/RbxSubEntity2008.h"
#include <OgreSceneManager.h>
#include <OgreCamera.h>
#include <OgreManualObject.h>
#include <OgreMesh.h>
#include <OgreSubMesh.h>
#include <OgreResourceGroupManager.h>
#include <OgreSphere.h>
#include <OgreQuaternion.h>
#include <OgreMatrix4.h>

static Ogre::MeshPtr adornCylinderMesh;           // 0097dabc
static std::string adornMeshSuffix("c01adorn");    // 0097dad4 (orig string; distinct from quad suffix q0adorn at 0097da68)

namespace RBX
{
	static inline void setSphereParam(Ogre::Vector4& p, float r, const Ogre::Vector3& c) { p.x = r; p.y = c.x; p.z = c.y; p.w = c.z; }

	static inline Ogre::SceneManager* cylSceneManager(Ogre::VisualEngine* e) { return e->sceneManager; }

	void AdornRbxGfx::cylinderAlongX(float radius, float length, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		const Ogre::Vector3& position = reinterpret_cast<const Ogre::Vector3&>(objectToWorld.translation);
		Ogre::Sphere bounds(Ogre::Vector3(length * 0.5f + position.x, position.y, position.z),
			(radius > length ? radius * 1.4f : length * 1.4f));
		if (!visualEngine->camera->isVisible(bounds, 0))
			return;
		setColorMaterial(solidColor, 0);
		{
			Ogre::RbxAdornState state;
			if (adornCylinderMesh.isNull())
			{
				Ogre::ManualObject* object = state.cylinder(
					cylSceneManager(visualEngine),
					"cyl" + uniqueName(),
					NULL,
					1.0f,
					1.0f,
					1.0f,
					12,
					1);
				state.setOffset(Ogre::Vector3(0, 0, 1));
				state.disk(cylSceneManager(visualEngine), "dsk" + uniqueName(), object, 0.0f, 1.0f, 12, 1);
				state.setOffset(Ogre::Vector3(0, 0, 0));
				state.orientation = Ogre::RbxAdornState::Inside;
				state.disk(cylSceneManager(visualEngine), "dsk" + uniqueName(), object, 0.0f, 1.0f, 12, 1);
				object->setMaterialName(0, textureMaterial->getName());
				object->setMaterialName(1, textureMaterial->getName());
				object->setMaterialName(2, textureMaterial->getName());
				adornCylinderMesh = object->convertToMesh(cylSceneManager(visualEngine)->getName() + adornMeshSuffix,
					Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
				Ogre::Mesh* mesh = adornCylinderMesh.getPointer();
				float meshRadius = adornCylinderMesh->getBoundingSphereRadius();
				Ogre::Vector4 parameter;
				setSphereParam(parameter, meshRadius, mesh->getBounds().getCenter());
				for (int i = 0; i < adornCylinderMesh->getNumSubMeshes(); ++i)
					renderNode->setSphere(adornCylinderMesh->getSubMesh((unsigned short)i),
					reinterpret_cast<const Ogre::Sphere&>(parameter));
			}
		}
		Ogre::Matrix4 world;
		{
			Ogre::Quaternion orientation(1, 0, 0, 0);
			orientation.FromRotationMatrix(reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation));
			world.makeTransform(position, Ogre::Vector3(1, 1, 1), orientation);
		}
		Ogre::Matrix4 local;
		local.makeTransform(Ogre::Vector3(length * -0.5f, 0, 0), Ogre::Vector3(radius, radius, length),
			Ogre::Quaternion(Ogre::Radian(Ogre::Degree(90)), Ogre::Vector3(0, 1, 0)));
		{
			Ogre::Matrix4 transform = world.concatenate(local);
			addMesh(adornCylinderMesh, transform, textureMaterial);
		}
	}
}

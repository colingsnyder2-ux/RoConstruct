// =============================================================================
// AdornRbxGfxShapes.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/appdraw/AdornRbxGfxShapes.cpp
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

// INFERRED differences from the exe: the donor's frustum culling (isVisible / distance) is omitted; the meshes are cached in
#include "RbxGraphics/AdornRbxGfx2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbx/RbxAdornState2008.h"
#include "OgreRbxNode/RbxSceneNode2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include "AppUnit67C_2008/RbxSubEntity2008.h"
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreTechnique.h>
#include <OgrePass.h>
#include <OgreManualObject.h>
#include <OgreMesh.h>
#include <OgreSubMesh.h>
#include <OgreStringConverter.h>
#include <OgreResourceGroupManager.h>
#include <OgreSphere.h>
#include <OgreMaterialManager.h>
#include <OgreQuaternion.h>
#include <OgreMatrix4.h>
#include <OgreColourValue.h>
#include <OgreCamera.h>
#include <stdexcept>
#include "leaves2008/IndexBox2008.h"
#include <stdio.h>
#include <math.h>

namespace Ogre
{
	// INFERRED: 006784d0 (Vector3) / 006784f0 (ColourValue) converters, cdecl by-value returns (see RenderSceneNew2008.cpp).
	Vector3 toVector3(const G3D::Vector3& vector);
	ColourValue toColourValue(const G3D::Color4& color);
}

static Ogre::MeshPtr adornQuadMesh;               // 0097dacc INFERRED name
static std::string adornQuadSuffix("q0adorn");    // 0097da68 INFERRED name/content

namespace RBX
{
	namespace
	{
		void registerBounds(Ogre::MeshPtr& mesh, Ogre::RbxSceneNode* node)
		{
			Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
			for (int i = 0; i < (int)mesh->getNumSubMeshes(); ++i)
				node->setSphere(mesh->getSubMesh(i), bounds);
		}
	}

	void AdornRbxGfx::box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
	{
		IndexBox indexBox(G3D::Vector3(-1.0f, -1.0f, -1.0f), G3D::Vector3(1.0f, 1.0f, 1.0f));

		char key[64];
		_snprintf(key, sizeof(key), "c%d%d%d", (int)(solidColor.r * 255.0f), (int)(solidColor.g * 255.0f), (int)(solidColor.b * 255.0f));
		Ogre::MeshPtr mesh = getMesh(std::string(key));
		if (mesh.isNull())
		{
			Ogre::SceneManager* manager = visualEngine->sceneManager;
			Ogre::ManualObject* object = manager->createManualObject("box" + uniqueName());
			object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
			object->colour(Ogre::toColourValue(solidColor));

			int index = 0;
			for (int face = 0; face < 6; ++face)
			{
				G3D::Vector3 v0;
				G3D::Vector3 v1;
				G3D::Vector3 v2;
				G3D::Vector3 v3;
				indexBox.getFaceCorners(face, v0, v1, v2, v3);
				object->normal(Ogre::toVector3(
					G3D::Vector3(IndexBox::INDEXBOX_FACE_TO_NORMAL[face][0], IndexBox::INDEXBOX_FACE_TO_NORMAL[face][1],
					IndexBox::INDEXBOX_FACE_TO_NORMAL[face][2])));
				object->position(Ogre::toVector3(v0));
				object->index(index++);
				object->position(Ogre::toVector3(v1));
				object->index(index++);
				object->position(Ogre::toVector3(v2));
				object->index(index++);
				object->position(Ogre::toVector3(v0));
				object->index(index++);
				object->position(Ogre::toVector3(v2));
				object->index(index++);
				object->position(Ogre::toVector3(v3));
				object->index(index++);
			}

			object->end();
			object->setMaterialName(0, solidMaterial->getName());
			mesh = object->convertToMesh(visualEngine->sceneManager->getName() + "bmsh" + Ogre::StringConverter::toString(meshes.size()),
				Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
			registerMesh(std::string(key), mesh);
			Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
			renderNode->setSphere(mesh->getSubMesh(0), bounds);
		}

		Ogre::Matrix4 local;
		Ogre::Matrix4 transform;
		getObjectToWorld(transform, Ogre::Vector3(0.0f, 0.0f, 0.0f), Ogre::Vector3(1.0f, 1.0f, 1.0f), Ogre::Quaternion(1, 0, 0, 0));
		local.makeTransform(
			Ogre::toVector3(box.center()),
			Ogre::Vector3((box.high().x - box.low().x) * 0.5f, (box.high().y - box.low().y) * 0.5f, (box.high().z - box.low().z) * 0.5f),
			Ogre::Quaternion(1, 0, 0, 0));

		Ogre::Matrix4 combined = transform.concatenate(local);
		addMesh(mesh, combined, solidMaterial);
	}

}

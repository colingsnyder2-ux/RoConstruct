// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// NEAR MISS 1264 vs 1274 B: only the visualEngine->sceneManager load is scheduled later than the exe (same pattern as ray 006735a0).
// 006726a0 AdornRbxGfx::cylinderAlongX recovered from the exe asm (not the old stopgap in AdornRbxGfxShapes.cpp).
// The exe caches the unit cylinder in a file-level MeshPtr at 0097dabc (not the meshes map) and names the mesh
// sceneManager name + the "q0adorn" string at 0097dad4 (dynamic initializer 007f8fb0). Culling: bounding Sphere vs camera.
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
static std::string adornMeshSuffix("q0adorn");    // 0097dad4

namespace RBX
{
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
                Ogre::ManualObject* object = state.cylinder(visualEngine->sceneManager, "cyl" + uniqueName(), NULL, 1.0f, 1.0f, 1.0f, 12, 1);
                state.setOffset(Ogre::Vector3(0, 0, 1));
                state.disk(visualEngine->sceneManager, "dsk" + uniqueName(), object, 0.0f, 1.0f, 12, 1);
                state.setOffset(Ogre::Vector3(0, 0, 0));
                state.orientation = Ogre::RbxAdornState::Inside;
                state.disk(visualEngine->sceneManager, "dsk" + uniqueName(), object, 0.0f, 1.0f, 12, 1);
                object->setMaterialName(0, textureMaterial->getName());
                object->setMaterialName(1, textureMaterial->getName());
                object->setMaterialName(2, textureMaterial->getName());
                adornCylinderMesh = object->convertToMesh(visualEngine->sceneManager->getName() + adornMeshSuffix,
                                                          Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
                Ogre::Sphere parameter(adornCylinderMesh->getBounds().getCenter(), adornCylinderMesh->getBoundingSphereRadius());
                for (unsigned short i = 0; i < adornCylinderMesh->getNumSubMeshes(); ++i)
                    renderNode->setSphere(adornCylinderMesh->getSubMesh(i), parameter);
            }
        }
        Ogre::Matrix4 world;
        {
            Ogre::Quaternion orientation;
            orientation.FromRotationMatrix(reinterpret_cast<const Ogre::Matrix3&>(objectToWorld.rotation));
            world.makeTransform(position, Ogre::Vector3(1, 1, 1), orientation);
        }
        Ogre::Matrix4 local;
        local.makeTransform(Ogre::Vector3(length * -0.5f, 0, 0), Ogre::Vector3(radius, radius, length),
                            Ogre::Quaternion(Ogre::Radian(Ogre::Degree(90)), Ogre::Vector3(0, 1, 0)));
        addMesh(adornCylinderMesh, world.concatenate(local), textureMaterial);
    }
}

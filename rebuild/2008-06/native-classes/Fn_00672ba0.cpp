// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 00672ba0 AdornRbxGfx::sphere hand-written (body from AdornRbxGfx3.cpp)
// PARKED: 72.82; frame 0x14c vs 0x144 (one extra 4-byte Color4/temp slot), named-local variants tried (AdornRbxGfx3.cpp notes)
// roc-sym: ?sphere@AdornRbxGfx@RBX@@UAEXABVSphere@G3D@@ABVColor4@4@1@Z
#include "RbxGraphics/AdornRbxGfx2008.h"
#include "OgreRbx/VisualEngine2008.h"
#include "OgreRbxNode/RbxSceneNode2008.h"
#include "OgreRbx/RbxEntity2008.h"
#include "AppUnit67C_2008/RbxSubEntity2008.h"
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreManualObject.h>
#include <OgreMesh.h>
#include <OgreSubMesh.h>
#include <OgreStringConverter.h>
#include <OgreResourceGroupManager.h>
#include <OgreSphere.h>
#include <OgreMaterialManager.h>
#include "OgreRbx/RbxAdornState2008.h"

namespace RBX
{
    void AdornRbxGfx::sphere(const G3D::Sphere& sphere, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
    {
        Ogre::RbxAdornState state;
        setColorMaterial(solidColor * 0.8f, 0);
        std::string name("sph0001");
        Ogre::MeshPtr mesh = getMesh(name);
        if (mesh.isNull())
        {
            Ogre::ManualObject* object = state.sphere(visualEngine->sceneManager, "sph" + uniqueName(), NULL, 1.0f, 17, 17);
            for (int i = 0; i < (int)object->getNumSections(); ++i)
                object->setMaterialName(i, textureMaterial->getName());
            mesh = object->convertToMesh(visualEngine->sceneManager->getName() + "smsh" + Ogre::StringConverter::toString(meshes.size()),
                                         Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
            meshes[name] = mesh;
            Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
            for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
                renderNode->setSphere(mesh->getSubMesh(i), bounds);
        }
        Ogre::Matrix4 transform;
        getObjectToWorld(transform, Ogre::Vector3(sphere.center.x, sphere.center.y, sphere.center.z),
                         Ogre::Vector3(sphere.radius, sphere.radius, sphere.radius), Ogre::Quaternion(1, 0, 0, 0));
        addMesh(mesh, transform, textureMaterial);
    }
}

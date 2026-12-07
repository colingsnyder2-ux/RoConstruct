// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// STOPGAP, NOT BYTE-EXACT (never census): RBX::AdornRbxGfx::box 00671fd0, cylinderAlongX 006726a0, quad 00672f50 and
// ray 006735a0 as functional drafts. Shape after the Dec 2007 donor tools/openrbx AppDraw/AdornRbxGfx.cpp (0x0066c2f0 box,
// 0x0066ca20 cylinderAlongX, 0x0066cf50 quad, 0x0066da00 ray) and the 2008 sphere recovery in AdornRbxGfx3.cpp
// (setColorMaterial 00670400, getMesh 006712e0 + meshes +0x78, RbxAdornState GLU builders, addMesh 00671f00).
// INFERRED differences from the exe: the donor's frustum culling (isVisible / distance) is omitted; the meshes are cached in
// the meshes map under one fixed unit-shape name (the exe keys the box on a colour snprintf 0084d244 and builds its
// ManualObject from a face table at 00875da4). Exe sizes are 1734 / 1280 / 1530 / 1270 B; these drafts exist so the
// startup path has defined symbols.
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
#include <stdio.h>
#include <math.h>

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

    // 00671fd0
    void AdornRbxGfx::box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
    {
        // 2008-06: unlit per-color unit box ("c%d%d%d") using BaseWhiteNoLighting + vertex color (matches RobloxOrig 00671fd0).
        char key[32];
        _snprintf(key, sizeof(key), "c%d%d%d", (int)(solidColor.r * 255.0f), (int)(solidColor.g * 255.0f), (int)(solidColor.b * 255.0f));
        std::string name(key);
        Ogre::MaterialPtr mat = Ogre::MaterialManager::getSingleton().getByName("BaseWhiteNoLighting");
        Ogre::MeshPtr mesh = getMesh(name);
        if (mesh.isNull())
        {
            Ogre::ManualObject* object = visualEngine->sceneManager->createManualObject("box" + uniqueName());
            object->begin("BaseWhiteNoLighting", Ogre::RenderOperation::OT_TRIANGLE_LIST);
            static const float normals[6][3] = { {1,0,0}, {-1,0,0}, {0,1,0}, {0,-1,0}, {0,0,1}, {0,0,-1} };
            int index = 0;
            for (int face = 0; face < 6; ++face)
            {
                Ogre::Vector3 n(normals[face][0], normals[face][1], normals[face][2]);
                Ogre::Vector3 u = (face < 2) ? Ogre::Vector3(0, 1, 0) : (face < 4) ? Ogre::Vector3(0, 0, 1) : Ogre::Vector3(1, 0, 0);
                Ogre::Vector3 v = n.crossProduct(u);
                Ogre::Vector3 c[4] = { n - u - v, n + u - v, n + u + v, n - u + v };
                static const int tri[6] = { 0, 1, 2, 0, 2, 3 };
                for (int t = 0; t < 6; ++t)
                {
                    object->position(c[tri[t]]);
                    object->colour(solidColor.r, solidColor.g, solidColor.b, solidColor.a);
                    object->index(index++);
                }
            }
            object->end();
            object->setMaterialName(0, "BaseWhiteNoLighting");
            mesh = object->convertToMesh(visualEngine->sceneManager->getName() + "bmsh" + Ogre::StringConverter::toString(meshes.size()),
                                         Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
            meshes[name] = mesh;
            registerBounds(mesh, renderNode);
        }
        G3D::Vector3 center = box.center();
        G3D::Vector3 half = (box.high() - box.low()) * 0.5f;
        // 00671fd0 (exe 00672626..00672664): transform = objectToWorld.concatenate(makeTransform(center, half, identity)), so the box
        // centre is rotated by the object-to-world rotation (the 4-argument getObjectToWorld adds the offset unrotated: rotated
        // parts got their selection bars at unrotated offsets). The material is the ctor's lighting-off solidMaterial (+0x38).
        Ogre::Matrix4 world;
        getObjectToWorld(world);
        Ogre::Matrix4 local;
        local.makeTransform(Ogre::Vector3(center.x, center.y, center.z), Ogre::Vector3(half.x, half.y, half.z),
                            Ogre::Quaternion(1, 0, 0, 0));
        addMesh(mesh, world.concatenate(local), solidMaterial);
    }

    // 006726a0
    void AdornRbxGfx::cylinderAlongX(float radius, float length, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
    {
        setColorMaterial(solidColor, 0);
        std::string name("cyl0001");
        Ogre::MeshPtr mesh = getMesh(name);
        if (mesh.isNull())
        {
            Ogre::RbxAdornState state;
            Ogre::SceneManager* manager = visualEngine->sceneManager;
            Ogre::ManualObject* object = state.cylinder(manager, "cyl" + uniqueName(), NULL, 1.0f, 1.0f, 1.0f, 12, 1);
            for (int i = 0; i < (int)object->getNumSections(); ++i)
                object->setMaterialName(i, textureMaterial->getName());
            mesh = object->convertToMesh(manager->getName() + "cmsh" + Ogre::StringConverter::toString(meshes.size()),
                                         Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
            meshes[name] = mesh;
            registerBounds(mesh, renderNode);
        }
        Ogre::Matrix4 world;
        getObjectToWorld(world);
        Ogre::Matrix4 local;
        local.makeTransform(Ogre::Vector3(-length * 0.5f, 0, 0), Ogre::Vector3(radius, radius, length),
                            Ogre::Quaternion(Ogre::Degree(90.0f), Ogre::Vector3(0, 1, 0)));
        addMesh(mesh, world.concatenate(local), textureMaterial);
    }

    // 00672f50
    void AdornRbxGfx::quad(const G3D::Vector3& v0, const G3D::Vector3& v1, const G3D::Vector3& v2,
                           const G3D::Vector3& v3, const G3D::Color4& color)
    {
        setColorMaterial(color, 0);
        std::string name("quad0001");
        Ogre::MeshPtr mesh = getMesh(name);
        if (mesh.isNull())
        {
            Ogre::ManualObject* object = visualEngine->sceneManager->createManualObject("ln" + uniqueName());
            object->begin("", Ogre::RenderOperation::OT_TRIANGLE_LIST);
            static const float pos[6][2] = { {0.5f, 0.5f}, {-0.5f, 0.5f}, {-0.5f, -0.5f}, {0.5f, 0.5f}, {-0.5f, -0.5f}, {0.5f, -0.5f} };
            for (int i = 0; i < 6; ++i)
            {
                object->position(0.0f, pos[i][0], pos[i][1]);
                object->normal(1.0f, 0.0f, 0.0f);
                object->index(i);
            }
            object->end();
            object->setMaterialName(0, textureMaterial->getName());
            mesh = object->convertToMesh(visualEngine->sceneManager->getName() + "qmsh" + Ogre::StringConverter::toString(meshes.size()),
                                         Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
            meshes[name] = mesh;
            registerBounds(mesh, renderNode);
        }
        G3D::Vector3 center(v0.x, (v0.y + v1.y + v2.y + v3.y) * 0.25f, (v0.z + v1.z + v2.z + v3.z) * 0.25f);
        Ogre::Matrix4 transform;
        getObjectToWorld(transform);
        Ogre::Matrix4 local;
        local.makeTransform(Ogre::Vector3(center.x, center.y, center.z), Ogre::Vector3(1.0f, v2.y - v0.y, v2.z - v0.z),
                            Ogre::Quaternion(1, 0, 0, 0));
        addMesh(mesh, transform.concatenate(local), textureMaterial);
    }

    // 006735a0: NOT BYTE-EXACT 1251 B (same size; only sceneManager load scheduling after the 2nd uniqueName differs). Body = RbxAdornState cylinder/cone/disk/disk per tools/rbxgs roc_adorn_ray_native_orientation4aeecbaf163133f1.cpp
    void AdornRbxGfx::ray(const G3D::Ray& ray, const G3D::Color4& color, float scale)
    {
        setColorMaterial(color, 0);
        Ogre::RbxAdornState unusedState; // exe constructs one before the lookup (00685e30), never used
        std::string name("ray0001");
        Ogre::MeshPtr mesh = getMesh(name);
        if (mesh.isNull())
        {
            Ogre::RbxAdornState state;
            Ogre::ManualObject* object = state.cylinder(visualEngine->sceneManager, uniqueName(), NULL, 0.05f, 0.05f, 1.0f, 12, 1);
            state.setOffset(Ogre::Vector3(0, 0, 1));
            state.cylinder(visualEngine->sceneManager, uniqueName(), object, 0.15f, 0.0f, 0.3f, 12, 1);
            state.orientation = Ogre::RbxAdornState::Inside;
            state.disk(visualEngine->sceneManager, uniqueName(), object, 0.0f, 0.15f, 12, 1);
            state.setOffset(Ogre::Vector3(0, 0, 0));
            state.disk(visualEngine->sceneManager, uniqueName(), object, 0.0f, 0.05f, 12, 1);
            for (int i = 0; i < 4; ++i)
                object->setMaterialName(i, textureMaterial->getName());
            mesh = object->convertToMesh(visualEngine->sceneManager->getName() + "amsh" + Ogre::StringConverter::toString(meshes.size()),
                                         Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
            meshes[name] = mesh;
            Ogre::Mesh* rawMesh = mesh.getPointer();
            float radius = rawMesh->getBoundingSphereRadius();
            Ogre::Sphere parameter(rawMesh->getBounds().getCenter(), radius);
            for (int i = 0; i < mesh->getNumSubMeshes(); ++i)
                renderNode->setSphere(mesh->getSubMesh((unsigned short)i), parameter);
        }
        float length = ray.direction.magnitude() * 0.7692307829856873f;
        Ogre::Quaternion rotation = Ogre::Vector3(0, 0, 1).getRotationTo(Ogre::Vector3(ray.direction.x, ray.direction.y, ray.direction.z), Ogre::Vector3::ZERO);
        Ogre::Matrix4 transform;
        getObjectToWorld(transform, Ogre::Vector3(ray.origin.x, ray.origin.y, ray.origin.z),
                         Ogre::Vector3(length * 0.5f, length * 0.5f, length), rotation);
        addMesh(mesh, transform, textureMaterial);
    }
}

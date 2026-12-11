// =============================================================================
// AdornRbxGfx__AdornRbxGfxShapes.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/appdraw/AdornRbxGfx__AdornRbxGfxShapes.cpp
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

    void AdornRbxGfx::box(const G3D::AABox& box, const G3D::Color4& solidColor, const G3D::Color4& wireColor)
    {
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
        Ogre::Matrix4 transform;
        getObjectToWorld(transform, Ogre::Vector3(center.x, center.y, center.z), Ogre::Vector3(half.x, half.y, half.z),
                         Ogre::Quaternion(1, 0, 0, 0));
        addMesh(mesh, transform, mat);
    }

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

    void AdornRbxGfx::ray(const G3D::Ray& ray, const G3D::Color4& color, float scale)
    {
        setColorMaterial(color, 0);
        std::string name("ray0001");
        Ogre::MeshPtr mesh = getMesh(name);
        if (mesh.isNull())
        {
            Ogre::RbxAdornState state;
            Ogre::SceneManager* manager = visualEngine->sceneManager;
            Ogre::ManualObject* object = state.cylinder(manager, "ray" + uniqueName(), NULL, 0.05f, 0.05f, 1.0f, 12, 1);
            // Arrowhead cone from z=1.0 (radius 0.15) to tip z=1.3 (matches RobloxOrig AdornRbxGfx::ray)
            const int slices = 12;
            const float coneR = 0.15f, zBase = 1.0f, zTip = 1.3f;
            const float twoPi = 6.2831853f;
            object->begin(textureMaterial->getName(), Ogre::RenderOperation::OT_TRIANGLE_LIST);
            int idx = 0;
            for (int i = 0; i < slices; ++i)
            {
                float a0 = twoPi * i / slices, a1 = twoPi * (i + 1) / slices;
                float c0 = cosf(a0), s0 = sinf(a0), c1 = cosf(a1), s1 = sinf(a1);
                Ogre::Vector3 n0(c0 * 0.8944f, s0 * 0.8944f, 0.4472f);
                Ogre::Vector3 n1(c1 * 0.8944f, s1 * 0.8944f, 0.4472f);
                object->position(coneR * c0, coneR * s0, zBase); object->normal(n0); object->index(idx++);
                object->position(coneR * c1, coneR * s1, zBase); object->normal(n1); object->index(idx++);
                object->position(0.0f, 0.0f, zTip);              object->normal((n0 + n1).normalisedCopy()); object->index(idx++);
                // Base cap
                object->position(0.0f, 0.0f, zBase);             object->normal(0.0f, 0.0f, -1.0f); object->index(idx++);
                object->position(coneR * c1, coneR * s1, zBase); object->normal(0.0f, 0.0f, -1.0f); object->index(idx++);
                object->position(coneR * c0, coneR * s0, zBase); object->normal(0.0f, 0.0f, -1.0f); object->index(idx++);
            }
            object->end();
            for (int i = 0; i < (int)object->getNumSections(); ++i)
                object->setMaterialName(i, textureMaterial->getName());
            mesh = object->convertToMesh(manager->getName() + "amsh" + Ogre::StringConverter::toString(meshes.size()),
                                         Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME);
            meshes[name] = mesh;
            registerBounds(mesh, renderNode);
        }
        float length = ray.direction.magnitude() / 1.3f;
        Ogre::Quaternion rotation = Ogre::Vector3(0, 0, 1).getRotationTo(Ogre::Vector3(ray.direction.x, ray.direction.y, ray.direction.z));
        Ogre::Matrix4 transform;
        getObjectToWorld(transform, Ogre::Vector3(ray.origin.x, ray.origin.y, ray.origin.z),
                         Ogre::Vector3(length * 0.5f, length * 0.5f, length), rotation);
        addMesh(mesh, transform, textureMaterial);
    }
}

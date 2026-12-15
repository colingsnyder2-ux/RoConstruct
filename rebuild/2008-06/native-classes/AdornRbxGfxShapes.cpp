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

    // 00671fd0 box: donor-shaped IndexBox/face-table body rebuilt from the 2008 exe.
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

    // 006726a0 cylinderAlongX: recovered from the exe in AdornRbxGfxCylX_006726a0.cpp (cylinder + two "dsk" end caps);
    // the old stopgap here built only the open tube, so cylinder caps (e.g. drag handles) did not draw.

    // 00672f50 quad: donor-shaped culling/throw/static-mesh body rebuilt from the 2008 exe (see lane notes).
    // quad body removed: exact copy provided by QuadFix2008.obj (2008-06 00672f50)

    // 006735a0: NOT BYTE-EXACT 1251 B (same size; only sceneManager load scheduling after the 2nd uniqueName differs). Body = RbxAdornState cylinder/cone/disk/disk per tools/rbxgs roc_adorn_ray_native_orientation4aeecbaf163133f1.cpp
    // ray body removed: exact copy provided by RayFix2008.obj (2008-06 006735a0)
}

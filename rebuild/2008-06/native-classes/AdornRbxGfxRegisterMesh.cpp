// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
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
    // 006784d0: componentwise copy into the return slot (fld/fstp x,y,z in the client).
    Vector3 toVector3(const G3D::Vector3& vector)
    {
        return Vector3(vector.x, vector.y, vector.z);
    }
}

namespace RBX
{
    // 00671b60: meshes[name] = mesh, then per-submesh bounds on renderNode
    // (disasm: map insert via 006719f0, sphere from getBounds().getCenter() + radius, setSphere loop).
    void AdornRbxGfx::registerMesh(const std::string& name, const Ogre::MeshPtr& mesh)
    {
        meshes[name] = mesh;
        Ogre::Sphere bounds(mesh->getBounds().getCenter(), mesh->getBoundingSphereRadius());
        for (int i = 0; i < (int)mesh->getNumSubMeshes(); ++i)
            renderNode->setSphere(mesh->getSubMesh(i), bounds);
    }
}

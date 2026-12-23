// RoConstruct: recovered Roblox 2008-06 client source (see layout/README.md)
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/variants/partchunk-profile /I{headers}/variants/part-embedded /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// Original 004db7c0: real Workspace descendant -> native render chunk registration.
#include "RenderLib/ViewNew2008.h"
#include "ViewG3D2008/ViewG3D2008.h"
#include "ViewNew/PartChunk.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Decal.h"
namespace RBX { namespace ViewNew {
} }

// 004db7c0
namespace RBX { namespace ViewNew {
void ViewG3D::onWorkspaceDescendentAdded(boost::shared_ptr<Instance> descendent)
{
    PartInstance* part=dynamic_cast<PartInstance*>(descendent.get());
    if (part) {
        new Part(shared_from(part),this);
    }
    else {
        if (PartInstance* parentPart=dynamic_cast<PartInstance*>(descendent->getParent())) {
            RBX::Texture* texture=dynamic_cast<RBX::Texture*>(descendent.get());
            if (texture) {
                new Texture(texture,parentPart,this);
                return;
            }
        }
        RBX::Decal* decal=dynamic_cast<RBX::Decal*>(descendent.get());
        if (decal) {
            new Decal(decal,dynamic_cast<PartInstance*>(decal->getParent()),this);
            return;
        }
    }
}
} }

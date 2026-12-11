// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 0045d850: CRobloxWnd G3D renderer attach (mode 2): new 0x6c ViewG3D(dataModelPtr) 004dbbe0 -> +0xb0, new 0x20
// AdornG3D(renderDevice) -> +0xb4 (its G3D::TextureManager(0xa00000) is the member default), each replacing (and deleting)
// the previous object. INFERRED: name attachG3DAdorn (CRobloxView.h); member form of AutoRecover_0045d850.cpp.
#include "CRobloxView.h"
#include "v8datamodel/DataModel.h"
#include "ViewG3D2008/ViewG3D2008.h"
#include "AppDraw/AdornG3D2008.h"

void CRobloxWnd::attachG3DAdorn()
{
    RBX::ViewBase* view = new RBX::ViewNew::ViewG3D(dataModelPtr);
    slot_b0.reset(view);

    RBX::Adorn* adorn = new RBX::AdornG3D(renderDevice.get());
    slot_b4.reset(adorn);
}

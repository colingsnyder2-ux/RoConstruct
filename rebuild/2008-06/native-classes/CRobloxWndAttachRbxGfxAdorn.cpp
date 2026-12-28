// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHs /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/../../../tools/libs/ogre-1.4.5/ogrenew/OgreMain/include
// 0045b3a0: CRobloxWnd RbxGfx renderer attach (setDataModel calls it unless graphicsMode == 2).
// new 0x4c ViewRbxGfx(dataModelPtr) 004d9990 -> +0xb0, new 0x144 AdornRbxGfx(visualEngine) 00674210 -> +0xb4,
// each replacing (and deleting) the previous object.
// INFERRED: name attachRbxGfxAdorn (CRobloxView.h); member form of AutoRecover_0045b3a0.cpp (was extern "C" fn_0045b3a0).
#include "CRobloxView.h"
#include "v8datamodel/DataModel.h"
#include "RenderLib/ViewNew2008.h"
#include "RbxGraphics/AdornRbxGfx2008.h"

// dedup: CRobloxWnd::attachRbxGfxAdorn defined in client_rendering_appdraw_AdornRbxGfx.cpp.obj








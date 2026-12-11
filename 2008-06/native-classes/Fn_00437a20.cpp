// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/std-noinline-string
// 00437a20 hand-written: CPropertyGridItemBrickColor::brickColorName as its own unit (MFC header class, needs /D_AFXDLL)
#include "CPropertyGridItemBrickColor.h"
#include "CRobloxControlColorSelector.h"
#include "v8datamodel/BrickColor.h"
#include <G3D/Color3uint8.h>

CString CPropertyGridItemBrickColor::brickColorName(COLORREF clr)
{
    const float scale = 1.0f / 255.0f;
    RBX::BrickColor color = RBX::BrickColor::closest(G3D::Color3(GetRValue(clr) * scale, GetGValue(clr) * scale,
                                                                 GetBValue(clr) * scale));
    return color.name().c_str();
}

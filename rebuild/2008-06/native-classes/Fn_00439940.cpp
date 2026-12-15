// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /I{headers}/std-noinline-string /I{headers}/mfc-noinline-pcxstr
// PARKED: 68.57 (was 51.5 in the unit) with mfc-noinline-pcxstr; target calls std::vector<Item*>::push_back out of line (0x4213a0, shared) and spills item, ours inlines it and allocates registers differently
// 00439940 CPropGrid::addItem<Color3> as its own unit (hand-written; original calls CSimpleStringT::operator PCXSTR through the MFC import, hence mfc-noinline-pcxstr).
// roc-sym: ??$addItem@V?$XItem@VColor3@G3D@@VCXTPPropertyGridItemColor@@V?$TypedPropertyDescriptor@VColor3@G3D@@@Reflection@RBX@@@@@CPropGrid@@QAEXPAV?$XItem@VColor3@G3D@@VCXTPPropertyGridItemColor@@V?$TypedPropertyDescriptor@VColor3@G3D@@@Reflection@RBX@@@@@Z
#include "PropertyGridItems.h"
#include "PropertyGridItems2008.h"
#include "CPropertyGridItemBrickColor.h"
#include "v8datamodel/BrickColor.h"
#include "util/Name.h"
#include <G3D/Color3.h>

template void CPropGrid::addItem(XItem<G3D::Color3, CXTPPropertyGridItemColor, RBX::Reflection::TypedPropertyDescriptor<G3D::Color3> >*);

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast
#include "v8datamodel/Lighting2008.h"

namespace RBX {
// INFERRED: Lighting2008.h now defines these getters inline (identical code folded at 004d6fb0 / 004d6fe0), so the
// out-of-line copies are emitted as free functions instead of undeclared members.
G3D::Color3 Lighting_sub_004d6fb0(const Lighting* self) { return self->getColorShiftBottom(); }
float Lighting_sub_004d6fe0(const Lighting* self) { return self->getBrightness(); }
}


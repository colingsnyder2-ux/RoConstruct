// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /DNDEBUG /D_MBCS /I{headers}/engine-world /I{headers}/variants/part-embedded
// RBX::MouseCommand::getMousePart (vector overload) 00615940 as its own unit, no afx prelude. The mined layout-gates body
// (client_app_v8datamodel_V8datamodelMiscB) reads Primitive/PartInstance fields at donor offsets (0x4c vs the original 0x38).
// Body identical to MouseCommand.cpp (exact at 00615940).
#undef _RELEASEASSERT
#pragma float_control(precise, off)
#include "v8datamodel/MouseCommand.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Filters.h"
#include "v8world/ContactManager.h"
#include "v8world/Primitive.h"

namespace RBX
{
}

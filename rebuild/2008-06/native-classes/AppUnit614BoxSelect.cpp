// native-flags: /I{headers}/selection-iterators /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /fp:fast /D_AFXDLL /DNDEBUG /D_MBCS
#include "tool/ToolsArrow.h"
#include "v8datamodel/Selection.h"
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"
#include "v8datamodel/PartInstance.h"
#include "util/ILocation.h"
#include "util/ISelectable3d.h"
#include "RbxGraphics/Adorn.h"
#include <G3D/Rect2D.h>
#include <G3D/Color3.h>
namespace RBX {
// dedup: BoxSelectCommand::getMouseInstances defined in client_app_tool_ToolMiscA.cpp.obj
}

namespace RBX {
// dedup: BoxSelectCommand::render2d defined in client_app_tool_ToolMiscA.cpp.obj
}

namespace RBX {
// dedup: BoxSelectCommand::onMouseMove defined in client_app_tool_ToolMiscA.cpp.obj
}

namespace RBX {
// dedup: BoxSelectCommand::onMouseDown defined in client_app_tool_ToolMiscA.cpp.obj
}

namespace RBX {
// dedup: RBX::BoxSelectCommand::BoxSelectCommand defined in client_app_tool_ToolMiscA.cpp.obj




}

namespace RBX {
// dedup: BoxSelectCommand::selectReverse defined in client_app_tool_ToolMiscA.cpp.obj
// 00616d80: Named<MouseCommand, sBoxSelectCommand>::getName call_once's callDoDeclare 006162a0 then returns doDeclare 006161d0.
template<> const Name& Named<MouseCommand, sBoxSelectCommand>::getName() const
{
	return Name::declare<sBoxSelectCommand>();
}
}

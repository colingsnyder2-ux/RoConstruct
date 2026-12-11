// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS
// 007f4e60 ??__Edesc_breakJoints@RBX@@YAXXZ hand-written own unit: static initializer of the "ZoomToExtents" BoundFuncDesc (zoomToExtents 005a0240, ctor 005a4a00) in the Workspace reflection unit
// INFERRED: the registry names this initializer desc_breakJoints; the descriptor it builds is ZoomToExtents (see AppUnit5A4WorkspaceReflection.cpp), the variable name is only the registry symbol.
#undef _RELEASEASSERT
#include "v8datamodel/Workspace.h"
#include "v8datamodel/Camera.h"

namespace RBX
{
	static Reflection::BoundFuncDesc<Workspace, void(), 0> desc_breakJoints(&Workspace::zoomToExtents, "ZoomToExtents", Reflection::FunctionDescriptor::AnyCaller);
}

// =============================================================================
// NamedMouseCommand_getName.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/NamedMouseCommand_getName.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred: no 2008 PDB exists, and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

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
namespace RBX
{
	// dedup: BoxSelectCommand::getMouseInstances defined in client_app_tool_ToolMiscA.cpp.obj

	// dedup: BoxSelectCommand::render2d defined in client_app_tool_ToolMiscA.cpp.obj

	// dedup: BoxSelectCommand::onMouseMove defined in client_app_tool_ToolMiscA.cpp.obj

	// dedup: BoxSelectCommand::onMouseDown defined in client_app_tool_ToolMiscA.cpp.obj

	// dedup: RBX::BoxSelectCommand::BoxSelectCommand defined in client_app_tool_ToolMiscA.cpp.obj

	template<> const Name& Named<MouseCommand, sBoxSelectCommand>::getName() const
	{
		return Name::declare<sBoxSelectCommand>();
	}
}

// =============================================================================
// ClassNames.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ClassNames.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: 0049eba0 NetworkServer / 0049ec10 GlobalSettings / 0059c7f0 Part / 005c3a40 Seat / 005d2760 SpawnLocation are
#include "v8datamodel/Workspace.h"
#include "util/Name.h"
#include "reflection/reflection.h"

using namespace RBX;
using RBX::Reflection::ClassDescriptor;

extern "C" {
	ClassDescriptor& fn_0049ea10();
	ClassDescriptor& fn_0049e9a0();
	ClassDescriptor& fn_00585090();

	ClassDescriptor& fn_0059c7f0() { static ClassDescriptor d(fn_00585090(), "Part"); return d; }
	ClassDescriptor& fn_0049eba0() { static ClassDescriptor d(fn_0049ea10(), "NetworkServer"); return d; }
	ClassDescriptor& fn_0049ec10() { static ClassDescriptor d(fn_0049e9a0(), "GlobalSettings"); return d; }
	ClassDescriptor& fn_005c3a40() { static ClassDescriptor d(fn_0059c7f0(), "Seat"); return d; }
	ClassDescriptor& fn_005d2760() { static ClassDescriptor d(fn_0059c7f0(), "SpawnLocation"); return d; }

	const Name* fn_00406770() { static const Name& n = Name::declare("RenderSettings", -1); return &n; }
}
// The toy object spells this one as a C++ function.
void* func_0042ced0() { static const Name& n = Name::declare("ScriptContext", -1); return (void*)&n; }

namespace RBX
{
	static Reflection::BoundFuncDesc<Workspace, void(), 0> desc_zoomToExtents(
		&Workspace::zoomToExtents,
		"ZoomToExtents",
		Reflection::FunctionDescriptor::AnyCaller);
}

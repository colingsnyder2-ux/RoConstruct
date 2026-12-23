// =============================================================================
// GeneratedUnfold.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/GeneratedUnfold.cpp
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

#include "v8datamodel/Workspace.h"
#include "util/Name.h"
#include "reflection/reflection.h"

using namespace RBX;
using RBX::Reflection::ClassDescriptor;

extern "C" {
	ClassDescriptor& fn_0040ad20();
	ClassDescriptor& fn_0040ad80();
	ClassDescriptor& fn_0045dc70();
	ClassDescriptor& fn_00556430();
	ClassDescriptor& fn_00585090();
	ClassDescriptor& fn_00585100();
	ClassDescriptor& fn_005ad200();
	ClassDescriptor& fn_005c95e0();
	ClassDescriptor& fn_005cd590();
	ClassDescriptor& fn_0040ad80() { static ClassDescriptor d(fn_0040ad20(), "Instance"); return d; }
	ClassDescriptor& fn_0045dc70() { static ClassDescriptor d(fn_0040ad80(), "StatsItem"); return d; }
	ClassDescriptor& fn_00556430() { static ClassDescriptor d(fn_0040ad80(), "RunService"); return d; }
	ClassDescriptor& fn_00585090() { static ClassDescriptor d(fn_0040ad80(), "PVInstance"); return d; }
	ClassDescriptor& fn_00585100() { static ClassDescriptor d(fn_00585090(), "Model"); return d; }
	ClassDescriptor& fn_005ad200() { static ClassDescriptor d(fn_0040ad80(), "ScriptContext"); return d; }
	ClassDescriptor& fn_005c95e0() { static ClassDescriptor d(fn_0045dc70(), "ProfilingItem"); return d; }
	ClassDescriptor& fn_005cd590() { static ClassDescriptor d(fn_0040ad80(), "Camera"); return d; }
}

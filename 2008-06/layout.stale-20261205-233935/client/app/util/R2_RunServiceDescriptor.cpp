// =============================================================================
// R2_RunServiceDescriptor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/R2_RunServiceDescriptor.cpp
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

#include "util/RunStateOwner.h"
#include "reflection/reflection.h"
namespace RBX
{
static Reflection::BoundFuncDesc<RunService, void(), 0> runFunction(&RunService::run, "Run", Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<RunService, void(), 0> pauseFunction(
    &RunService::pause,
    "Pause",
    Reflection::FunctionDescriptor::AnyCaller);
static Reflection::BoundFuncDesc<RunService, void(), 0> resetFunction(
    &RunService::reset,
    "Reset",
    Reflection::FunctionDescriptor::AnyCaller);
// The original initializer at 0x7f2830 constructs the interval descriptor in UnclassifiedMiscCB; do not add a second variant here.
Reflection::SignalDesc<RunService, void(float, float)> RunService::event_Stepped("Stepped", "time", "step");
namespace Reflection
{
template ClassDescriptor& Described<RunService, sRunService, FactoryProduct<RunService, Instance, sRunService> >::classDescriptor();
} }

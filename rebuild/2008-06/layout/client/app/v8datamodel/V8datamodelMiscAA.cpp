// =============================================================================
// DebugSettings__DebugSettingsSpecData.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/DebugSettings__DebugSettingsSpecData.cpp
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

#include "v8datamodel/DebugSettings.h"
#include "RenderLib/Profiler.h"

namespace RBX
{
int DebugSettings::videoMemory() const { return Render::SpecData().videoMemory; }
int DebugSettings::cpuSpeed() const { return Render::SpecData().CPUSpeed; }
int DebugSettings::cpuCount() const { return Render::SpecData().CPUCount; }
int DebugSettings::ram() const { return Render::SpecData().ram; }
float DebugSettings::shaderModel() const { return Render::SpecData().shaderModel; }
std::string DebugSettings::glVendor() const { return Render::SpecData().glVendor; }
std::string DebugSettings::cpu() const { return Render::SpecData().cpu; }
std::string DebugSettings::resolution() const { return Render::SpecData().resolution; }
}

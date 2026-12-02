// =============================================================================
// V8datamodelMiscQ.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscQ.cpp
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

namespace RBX {
int DebugSettings::videoMemory() const { return Render::SpecData().videoMemory; }
int DebugSettings::cpuSpeed() const { return Render::SpecData().CPUSpeed; }
int DebugSettings::cpuCount() const { return Render::SpecData().CPUCount; }
int DebugSettings::ram() const { return Render::SpecData().ram; }
float DebugSettings::shaderModel() const { return Render::SpecData().shaderModel; }
std::string DebugSettings::glVendor() const { return Render::SpecData().glVendor; }
std::string DebugSettings::cpu() const { return Render::SpecData().cpu; }
std::string DebugSettings::resolution() const { return Render::SpecData().resolution; }
}

// INFERRED: object layout; only the two floats at +0x14c (lower bound) and +0x150 (value) are used.
struct ClampedFloatObject {
    char  pad[0x14c];
    float minValue;   // +0x14c
    float value;      // +0x150
};

// INFERRED: global float upper bound at 0x8163a4
extern "C" float g_float_008163a4;
// INFERRED: property descriptor at 0x96d49c, passed to the change notifier
extern "C" char g_desc_0096d49c[];

// INFERRED: tail-called thiscall helper (property-changed raise) taking a descriptor pointer
extern "C" void __fastcall fn_0040db00(ClampedFloatObject* self, int unusedEdx, const void* desc);

extern "C" void __fastcall fn_004490c0(ClampedFloatObject* self, int unusedEdx, float v)
{
    float upper = g_float_008163a4;
    const float* p = (v > self->minValue) ? &v : &self->minValue;
    if (!(upper > *p))
        p = &upper;
    float result = *p;
    if (self->value != result) {
        self->value = result;
        fn_0040db00(self, 0, g_desc_0096d49c);
    }
}

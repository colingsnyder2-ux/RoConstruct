// =============================================================================
// Profiler.h
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/include/renderlib/Profiler.h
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

#pragma once
#include <string>

namespace RBX { namespace Render {
struct SpecData {
    const float shaderModel;
    const int videoMemory;
    const int CPUSpeed;
    const int CPUCount;
    const std::string glVendor;
    const std::string gfxcard;
    const std::string cpu;
    const int ram;
    const std::string resolution;

    static bool glLoaded;
    SpecData();
};
} }

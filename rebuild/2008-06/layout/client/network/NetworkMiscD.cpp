// =============================================================================
// NetworkMiscD.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/NetworkMiscD.cpp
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

// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /I{headers}/boost-function-pod-vtable /I{headers} /I{headers}/../../../tools/rbxgs/Client/App/include /I{headers}/../../../tools/libs/boost_1_35_0
// 004b5100: explicit instantiation of the class the body at 004b5100 stores the vftable of (RTTI identity, twin_lane.py, no model)
// /I{headers}/boost-function-pod-vtable (Boost 1.35 function_template.hpp: static stored_vtable, inline assign_to down
// to has_empty_target 0060a2f0) makes the constructor TypedStatsItem<bool>(const bool*) 004b5100 194 B IDENTICAL with
// relocations masked (b46 hn03; without it 120 B, function0 constructor called out of line). It stays uncredited only
// because the registry row is the placeholder func_004b5100 with no candidate mapping (registry proposal:
// ??0?$TypedStatsItem@_N@Stats@RBX@@QAE@PB_N@Z). No exact lost (100 -> 100 rows).
#include "stats/Stats.h"
template class RBX::Stats::TypedStatsItem<bool>;

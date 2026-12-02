// =============================================================================
// UnclassifiedMiscMV.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/UnclassifiedMiscMV.cpp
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
// 005bc860 ??0?$TypedStatsItem@I@Stats@RBX@@QAE@PBI@Z (registry name, 194 B): TypedStatsItem<unsigned int>(const unsigned*),
// the stats item SoundService creates through Creatable<Instance>::create<TypedStatsItem<unsigned>, const unsigned*>
// (AppUnit5B4SoundReflection.cpp). Same pattern and flags as TwinInst_004b5100.cpp (TypedStatsItem<bool>): the Boost
// 1.35 pod-vtable profile inlines assign_to down to has_empty_target. update() 005bc930 (34 B) is the instance's
// virtual update.
#include "stats/Stats.h"
template class RBX::Stats::TypedStatsItem<unsigned int>;

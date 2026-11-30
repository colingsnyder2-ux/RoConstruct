// =============================================================================
// Thunk_00456400.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Thunk_00456400.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "../../../../native-classes/AppUnit454_2008ReportStats.cpp"
// INFERRED: 00456400 is a 5-byte jump to RBX::ServiceProvider::doGetClassIndex<class RBX::Stats::StatsService>; the forwarder name and owner are placeholders.
unsigned int __cdecl sub_00456400() { return RBX::ServiceProvider::doGetClassIndex<class RBX::Stats::StatsService>(); }

// =============================================================================
// HumanoidState__Thunk_0066ea90.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/HumanoidState__Thunk_0066ea90.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "../../../../native-classes/HumanoidState.cpp"
// INFERRED: 0066ea90 is a 5-byte jump to RBX::HUMAN::HumanoidState::~HumanoidState: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_0066ea90 : RBX::HUMAN::HumanoidState { ~Thunk_0066ea90(); };
Thunk_0066ea90::~Thunk_0066ea90() {}

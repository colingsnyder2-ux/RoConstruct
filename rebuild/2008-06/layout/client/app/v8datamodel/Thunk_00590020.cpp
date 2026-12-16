// =============================================================================
// ModelInstance__Thunk_00590020.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/AddrRange_00590000-00591fff.cpp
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

#define NATIVE_MODELINSTANCE_SPLIT_DEFS // tl: the 6 per-function ModelInstance defs come from v8datamodel/modelinstance_2.cpp (LNK4006 dup cut)
#include "../../../../native-classes/AppUnit57C_2008ModelInstance.cpp"
// descriptor globals left out here (NATIVE_MODELINSTANCE_SPLIT_DEFS).
// INFERRED: 00590020 is a 5-byte jump to RBX::ModelInstance::~ModelInstance: the destructor of a derived class with nothing of its own to destroy; the class name is a placeholder.
struct __declspec(novtable) Thunk_00590020 : RBX::ModelInstance { ~Thunk_00590020(); };
Thunk_00590020::~Thunk_00590020() {}

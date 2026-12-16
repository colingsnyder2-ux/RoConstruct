// =============================================================================
// Stopgap8_RootDescriptor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Stopgap8_RootDescriptor.cpp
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

// INFERRED: the ClassDescriptor() ctor (exe 00570820) is private in native-headers/reflection/object.h and the header has no friend for this
#define private public
#include "v8datamodel/Workspace.h"
#include "reflection/reflection.h"
#undef private
#pragma comment(linker, "/alternatename:??0ClassDescriptor@Reflection@RBX@@QAE@XZ=??0ClassDescriptor@Reflection@RBX@@AAE@XZ")
using RBX::Reflection::ClassDescriptor;
extern "C" ClassDescriptor& fn_0040ad20() { static ClassDescriptor d; return d; }

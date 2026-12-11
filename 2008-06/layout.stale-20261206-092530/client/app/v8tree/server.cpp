// =============================================================================
// WF_RBX_Reflection_PropDescriptor_RBX_Instance_std_bas_004a2030.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/WF_RBX_Reflection_PropDescriptor_RBX_Instance_std_bas_004a2030.cpp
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

#include <memory>
#include <string>
#include "v8tree/Instance.h"

// Only getset is instantiated explicitly. GetImpl's vtable, getValue and
// isReadOnly are then instantiated implicitly through getset's `new GetImpl`.
// NEEDS-DECL: template<class Getter> static std::auto_ptr<TypedPropertyDescriptor<std::string>::GetSet> getset(Getter getter, int dummy);

template std::auto_ptr<RBX::Reflection::TypedPropertyDescriptor<std::string>::GetSet>
RBX::Reflection::PropDescriptor<RBX::Instance, std::string>::getset<std::string (RBX::Instance::*)() const>(
    std::string (RBX::Instance::*)() const, int);

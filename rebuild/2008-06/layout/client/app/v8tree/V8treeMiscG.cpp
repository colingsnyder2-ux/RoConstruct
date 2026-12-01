// =============================================================================
// AutoRecover_0045f230.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/AutoRecover_0045f230.cpp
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

#include <string>
#include <boost/shared_ptr.hpp>
#include "v8tree/Instance.h"

// INFERRED: func_0045f0a0 builds a shared_ptr<Instance> into the out-param (cdecl) and returns a pointer to a shared_ptr copy
extern "C" boost::shared_ptr<RBX::Instance>* fn_0045f0a0(boost::shared_ptr<RBX::Instance>* out, int arg);

// INFERRED: target is a __thiscall member of an unknown parent class; this is the new instance's parent
extern "C" RBX::Instance* __fastcall fn_0045f230(RBX::Instance* self, int unusedEdx, const char* name, int arg)
{
    boost::shared_ptr<RBX::Instance> tmp;
    boost::shared_ptr<RBX::Instance> inst = *fn_0045f0a0(&tmp, arg);
    inst->setName(std::string(name));
    inst->setParent(self);
    return inst.get();
}

// =============================================================================
// V8datamodelMiscFH.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/V8datamodelMiscFH.cpp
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

// 00567f10: explicit instantiation of the class the body at 00567f10 stores the vftable of (RTTI identity, twin_lane.py, no model)
#include <boost/shared_ptr.hpp>
#include <vector>
#include "reflection/Metadata.h"
#include "reflection/reflection.h"
#include "v8datamodel/Selection.h"
#include "v8tree/Instance.h"

template class RBX::Reflection::BoundFuncDesc<class RBX::Selection,class boost::shared_ptr<class std::vector<class boost::shared_ptr<class RBX::Instance>,class std::allocator<class boost::shared_ptr<class RBX::Instance> > > const > __cdecl(void),0>;

#include <exception>

// INFERRED: derived std::exception subclass with no extra members; its dtor sets the vtable and tail-jumps to ~exception.
struct DerivedException : public std::exception {
    virtual ~DerivedException() {}
};

extern "C" void __fastcall fn_00568410(DerivedException* self, int unusedEdx)
{
    self->DerivedException::~DerivedException();
}

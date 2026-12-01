// =============================================================================
// AutoRecover_0045f120.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/AutoRecover_0045f120.cpp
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

// INFERRED: func_0045f020 is cdecl(out shared_ptr*, arg), returns pointer to a shared_ptr.
extern "C" boost::shared_ptr<RBX::Instance>* fn_0045f020(boost::shared_ptr<RBX::Instance>* out, int arg);

// INFERRED: vtable slot 1 takes const std::string& (name setter); declared locally.
struct NameSlotObj {
    virtual void slot0();
    virtual void setNameSlot(const std::string& name);
};

// INFERRED: __thiscall member helper (ecx = parent); stack args: name, factory arg.
extern "C" RBX::Instance* __fastcall fn_0045f120(RBX::Instance* parent, int unusedEdx, const char* name, int arg)
{
    boost::shared_ptr<RBX::Instance> inst;
    {
        boost::shared_ptr<RBX::Instance> tmp;
        inst = *fn_0045f020(&tmp, arg);
    }
    reinterpret_cast<NameSlotObj*>(inst.get())->setNameSlot(std::string(name));
    inst->setParent(parent);
    return inst.get();
}

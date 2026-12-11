// =============================================================================
// AutoRecover_004530f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004530f0.cpp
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

// INFERRED: no native headers were provided, so minimal local declarations stand in for them.
#include <vector>
#include <cstddef>
#include <boost/shared_ptr.hpp>

namespace RBX
{

class ServiceProvider;

class Instance {
public:
    void setParent(Instance* parent);
};

class RunService : public Instance {
};

template<class T>
class Creatable {
public:
    template<class U>
    static boost::shared_ptr<U> create();
};

class ServiceProvider : public Instance {
public:
    // INFERRED: vector of shared_ptr<Instance> at +0x19c, filled by create<>
    mutable std::vector< boost::shared_ptr<Instance> > services;

    template<class T> static unsigned int doGetClassIndex();
    template<class T> T* create() const;
};

} // namespace RBX

// INFERRED: callee 0x452c80 is a thiscall lookup (ServiceProvider::find<RunService>) taking this in ecx
extern "C" RBX::RunService* __fastcall fn_00452c80(const RBX::ServiceProvider* self, int unusedEdx);
// INFERRED: once-init routine and flag used with boost::call_once
extern "C" void fn_00450860();
extern long g_runServiceClassIndexFlag;

namespace boost
{
void call_once(void (*f)(), long& flag);
}

template<>
RBX::RunService* RBX::ServiceProvider::create<RBX::RunService>() const
{
    RBX::RunService* existing = fn_00452c80(this, 0);
    if (existing)
        return existing;

    boost::shared_ptr<RBX::RunService> result = RBX::Creatable<RBX::Instance>::create<RBX::RunService>();

    boost::call_once(&fn_00450860, g_runServiceClassIndexFlag);
    unsigned int index = doGetClassIndex<RBX::RunService>();

    services[index] = result;

    result->setParent(const_cast<RBX::ServiceProvider*>(this));
    return result.get();
}

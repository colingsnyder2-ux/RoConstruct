// =============================================================================
// AutoRecover_004b1b00.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_004b1b00.cpp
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

// INFERRED: no class header was provided, so this relies on the boost headers being on the include path.
// INFERRED: this is boost::signal1<void, shared_ptr<Instance>>::connect(slot, at), called through a C-linkage wrapper.
// INFERRED: the stack args are (hidden connection return pointer, in_slot, at), which gives ret 12.
#include <new>
#include <boost/signal.hpp>
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>
#include <functional>

namespace RBX { class Instance; }

typedef boost::signal1<
    void,
    boost::shared_ptr<RBX::Instance>,
    boost::last_value<void>,
    int,
    std::less<int>,
    boost::function<void (boost::shared_ptr<RBX::Instance>)>
> InstanceSignal;

extern "C" boost::signals::connection* __fastcall fn_004b1b00(
    InstanceSignal* self,
    int unusedEdx,
    boost::signals::connection* ret,
    const InstanceSignal::slot_type& in_slot,
    boost::signals::connect_position at)
{
    // INFERRED: the vendor body (is_active check, then impl->connect_slot(get_slot_function(), group,
    // get_data(), at)) is reached through the public connect overload because impl is private.
    // The result is constructed into the caller-supplied hidden return slot.
    new (ret) boost::signals::connection(self->connect(in_slot, at));
    return ret;
}

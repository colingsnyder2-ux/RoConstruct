// =============================================================================
// AutoRecover_005594c0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005594c0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <new>
#include <boost/signal.hpp>
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>

namespace RBX { class Instance; }

// INFERRED: this is the boost::signal1<void, shared_ptr<Instance>>::connect(slot, at)
// instantiation. The 3 stack dwords are: hidden connection return slot, slot, at.
// The hidden return pointer is made explicit so the ABI matches (ret 12, eax = result).
// Vendor body (inlined by /Ob2):
//   if (!in_slot.is_active()) return connection();
//   return impl->connect_slot(in_slot.get_slot_function(), group, in_slot.get_data(), at);
typedef boost::signal1<void, boost::shared_ptr<RBX::Instance> > InstanceSignal;

extern "C" boost::signals::connection* __fastcall fn_005594c0(
    InstanceSignal* self,
    int unusedEdx,
    boost::signals::connection* result,
    const InstanceSignal::slot_type& inSlot,
    boost::signals::connect_position at)
{
    (void)unusedEdx;
    new (result) boost::signals::connection(self->connect(inSlot, at));
    return result;
}

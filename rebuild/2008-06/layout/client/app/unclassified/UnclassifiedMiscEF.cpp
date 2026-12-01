// =============================================================================
// AutoRecover_0048de50.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0048de50.cpp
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

#include <boost/shared_ptr.hpp>
#include <boost/signal.hpp>

namespace RBX { class Instance; }

// This target is the vendor boost::signal1<...>::connect(const slot_type&, connect_position).
// The vendor template body is:
//   if (!in_slot.is_active()) return signals::connection();
//   return impl->connect_slot(in_slot.get_slot_function(), stored_group(),
//                             in_slot.get_data(), at);
// The template arguments below are the defaults spelled out in the mangled name:
// last_value<void>, int, std::less<int>, function<void(shared_ptr<Instance>)>.
// INFERRED: emitting it through an explicit instantiation of the boost template
// reproduces the vendor statements and inlining.
typedef boost::signal1<
    void,
    boost::shared_ptr<RBX::Instance>,
    boost::last_value<void>,
    int,
    std::less<int>,
    boost::function<void (boost::shared_ptr<RBX::Instance>)>
> InstanceSignal1;

template boost::signals::connection
InstanceSignal1::connect(const InstanceSignal1::slot_type& in_slot,
                         boost::signals::connect_position at);

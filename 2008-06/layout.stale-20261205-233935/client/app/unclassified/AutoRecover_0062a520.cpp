// =============================================================================
// AutoRecover_0062a520.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0062a520.cpp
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

#include "boost/shared_ptr.hpp"
#include "boost/function.hpp"
#include "boost/signals.hpp"
#include <functional>

namespace RBX { class Instance; }

// Vendor code: boost::signal1<...>::connect(const slot_type&, connect_position)
// as instantiated in rbxgs v8datamodel/FlagStand.cpp. The body comes from the
// boost signals template (signal_template.hpp):
//
//   if (!in_slot.is_active())
//     return signals::connection();
//   any slot = in_slot.get_slot_function();
//   return impl->connect_slot(slot, stored_group(), in_slot.get_data(), at);
//
// INFERRED: emitting the exact template instantiation reproduces the vendor
// code (same statements and the same inlining).
template boost::signals::connection
boost::signal1<
    void,
    boost::shared_ptr<RBX::Instance>,
    boost::last_value<void>,
    int,
    std::less<int>,
    boost::function<void (boost::shared_ptr<RBX::Instance>)>
>::connect(
    const boost::slot< boost::function<void (boost::shared_ptr<RBX::Instance>)> >& in_slot,
    boost::signals::connect_position at);

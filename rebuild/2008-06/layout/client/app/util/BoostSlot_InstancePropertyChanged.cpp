// =============================================================================
// BoostSlot_InstancePropertyChanged.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/BoostSlot_InstancePropertyChanged.cpp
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

// INFERRED: std::allocator<void> (signal path: caller 0057a900) over the byte-identical [('ctor', 'functionN', 'fb')]
#include <string>
#include <vector>
#include <boost/shared_ptr.hpp>
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/thread/tss.hpp>
#include "reflection/signal.h"
#include "v8tree/Instance.h"
#include "reflection/property.h"
typedef RBX::Reflection::SignalDescImpl<2,void (boost::shared_ptr<RBX::Instance>,RBX::Reflection::PropertyDescriptor const *)>::GenericSlotAdapter F;
template boost::slot<boost::function<void (boost::shared_ptr<RBX::Instance>, RBX::Reflection::PropertyDescriptor const *), std::allocator<void> > >::slot(const F&);      // emits the functionN constructor at 0057a870 as its callee

// =============================================================================
// tool__BoostFunctionBindTemplates2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/tool__BoostFunctionBindTemplates2008.cpp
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

#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>
#include <boost/shared_ptr.hpp>
#include "util/Name.h"
#include "v8datamodel/Accoutrement.h"
#include "v8datamodel/Tool.h"
#include "v8datamodel/Flag.h"
#include "v8datamodel/Seat.h"

typedef boost::shared_ptr<RBX::Instance> InstancePtr;
typedef boost::function1<void, InstancePtr, std::allocator<void> > InstanceFn1;
typedef boost::slot<boost::function<void(InstancePtr)> > InstanceSlot;

#define INST(C) 	typedef boost::_bi::bind_t<void, boost::_mfi::mf1<void, RBX::C, InstancePtr>, 		boost::_bi::list2<boost::_bi::value<RBX::C*>, boost::arg<1> > > C##Bind; 	template void InstanceFn1::assign_to<C##Bind>(const C##Bind&); 	template InstanceSlot::slot(const C##Bind&);
INST(Accoutrement)
INST(Tool)
INST(Flag)
INST(Seat)

// retry

// =============================================================================
// ChangeHistorySlotCtors.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/ChangeHistorySlotCtors.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8datamodel/ChangeHistoryService.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <boost/signals/slot.hpp>

typedef boost::_bi::bind_t<void,
	boost::_mfi::mf1<void, RBX::ChangeHistoryService, boost::shared_ptr<RBX::Instance> >,
	boost::_bi::list2<boost::_bi::value<RBX::ChangeHistoryService*>, boost::arg<1> > > ChangeHistoryInstanceBinder;
typedef boost::_bi::bind_t<void,
	boost::_mfi::mf2<void, RBX::ChangeHistoryService, boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*>,
	boost::_bi::list3<boost::_bi::value<RBX::ChangeHistoryService*>, boost::arg<1>, boost::arg<2> > > ChangeHistoryChangedBinder;

template boost::slot<boost::function<void(boost::shared_ptr<RBX::Instance>, const RBX::Reflection::PropertyDescriptor*)> >::slot(
	const ChangeHistoryChangedBinder&);

template boost::slot<boost::function<void(boost::shared_ptr<RBX::Instance>)> >::slot(const ChangeHistoryInstanceBinder&);

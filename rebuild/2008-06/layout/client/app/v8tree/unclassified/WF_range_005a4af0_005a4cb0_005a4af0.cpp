// =============================================================================
// WF_range_005a4af0_005a4cb0_005a4af0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8tree/unclassified/WF_range_005a4af0_005a4cb0_005a4af0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <stdlib.h>
#include <memory>
#include "v8tree/Instance.h"
#include "v8datamodel/Stats.h"
#include "G3D/Stopwatch.h"
#include <boost/function.hpp>
#include <boost/shared_ptr.hpp>

template boost::shared_ptr<RBX::Stats::TypedStatsItem<int> >
RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<int>, boost::function0<int, std::allocator<boost::function_base> > >(boost::function0<int, std::allocator<boost::function_base> >);

template boost::shared_ptr<RBX::Stats::TypedStatsItem<unsigned int> >
RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<unsigned int>, boost::function0<unsigned int, std::allocator<boost::function_base> > >(boost::function0<unsigned int, std::allocator<boost::function_base> >);

template boost::shared_ptr<RBX::Stats::TypedStatsItem<G3D::Stopwatch> >
RBX::Creatable<RBX::Instance>::create<RBX::Stats::TypedStatsItem<G3D::Stopwatch>, boost::function0<G3D::Stopwatch, std::allocator<boost::function_base> > >(boost::function0<G3D::Stopwatch, std::allocator<boost::function_base> >);

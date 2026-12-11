// =============================================================================
// CreatableSharedCount2008Stats.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/CreatableSharedCount2008Stats.cpp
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

#include "stats/Stats.h"
#include "stats/WorkspaceStatsItem.h"

typedef RBX::Creatable<RBX::Instance>::Deleter CreatableInstanceDeleter;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template boost::detail::shared_count::shared_count(RBX::Stats::StatsService*, CreatableInstanceDeleter); // 00456410
template boost::detail::shared_count::shared_count(RBX::Stats::TypedStatsItem<bool>*, CreatableInstanceDeleter); // 004ac620
template boost::detail::shared_count::shared_count(RBX::WorkspaceStatsItem*, CreatableInstanceDeleter); // 005a0b50
template boost::detail::shared_count::shared_count(RBX::Stats::TypedStatsItem<double>*, CreatableInstanceDeleter); // 005a0be0
template boost::detail::shared_count::shared_count(RBX::Stats::TypedStatsItem<float>*, CreatableInstanceDeleter); // 005a0c70
template boost::detail::shared_count::shared_count(RBX::Stats::TypedStatsItem<unsigned int>*, CreatableInstanceDeleter); // 005b75a0

template class boost::function0<double,std::allocator<boost::function_base> >;
template class boost::function0<float,std::allocator<boost::function_base> >;

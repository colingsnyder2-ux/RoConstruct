// =============================================================================
// CreatableSharedCountNetwork.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/CreatableSharedCountNetwork.cpp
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

#include "Network/Client2008.h"
#include "Network/Server2008.h"
#include "Network/ClientProxy2008.h"

typedef RBX::Creatable<RBX::Instance>::Deleter CreatableInstanceDeleter;

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template boost::detail::shared_count::shared_count(RBX::Network::Client*, CreatableInstanceDeleter); // 0049a0a0
template boost::detail::shared_count::shared_count(RBX::Network::Server*, CreatableInstanceDeleter); // 0049a310
template boost::detail::shared_count::shared_count(RBX::Network::Replicator*, CreatableInstanceDeleter); // 0049e590
template boost::detail::shared_count::shared_count(RBX::Network::Server::ClientProxy*, CreatableInstanceDeleter); // 004a1be0
template boost::detail::shared_count::shared_count(RBX::Network::Replicator::ReplicatorStatsItem*,
												   CreatableInstanceDeleter); // 004ac3a0

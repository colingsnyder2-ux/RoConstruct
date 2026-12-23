// =============================================================================
// onAppearanceLoaded.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/onAppearanceLoaded.cpp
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

// INFERRED: name onAppearanceLoaded is the toy caller's symbol (src/2008-06/00495380.cpp:136); identity of the real
#include "util/NativeContentProvider.h"
#include "util/RunStateOwner.h"
#include <boost/bind.hpp>
#include <boost/function.hpp>
#include <algorithm>
#include <vector>

void setAppearanceParent(boost::shared_ptr<RBX::Instance> parent, boost::shared_ptr<RBX::Instance> instance);

static void setAppearanceParents(boost::shared_ptr<RBX::Instance> character,
	boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance> > > instances)
{
	std::for_each(instances->begin(), instances->end(), boost::bind(&setAppearanceParent, character, _1));
}

void onAppearanceLoaded(boost::shared_ptr<RBX::Instance> character, boost::shared_ptr<RBX::RunService> runService,
	RBX::ContentProvider::RequestResult result, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance> > > instances)
{
	if ((int)result == 1) // INFERRED: ContentProvider::Succeeded == 1 (binary compares against 1)
		runService->enqueueTask(boost::bind(&setAppearanceParents, character, instances));
}

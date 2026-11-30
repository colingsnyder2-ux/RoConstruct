// =============================================================================
// Inferred_00540300.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/rendering/renderlib/Inferred_00540300.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: RBX::RenderBase::AggregatingSceneManager::sub_00540300 (placeholder name for 00540300 from the identity tier; body byte-proved against the native headers by the placeholder lane)
#include "RenderLib/SceneManager2008.h"

#pragma optimize("", off)
RBX::RenderBase::AggregatingSceneManager* RBX::RenderBase::AggregatingSceneManager::sub_00540300(unsigned int flags)
{
	this->AggregatingSceneManager::~AggregatingSceneManager();
	if (flags & 1)
		operator delete(this);
	return this;
}
#pragma optimize("", on)

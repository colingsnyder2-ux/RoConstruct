// =============================================================================
// ViewNewPartConstructor.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rbxview/ViewNewPartConstructor.cpp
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

#undef OGRE_NONCLIENT_BUILD
#define CHUNK_HEADER_INLINES_SORT_VALUE
#define NOMINMAX
#include "ViewNew/PartChunk.h"
#include "RenderLib/ViewBase2008.h"
#include "v8datamodel/PartInstance.h"
#include <boost/bind.hpp>

namespace RBX { namespace ViewNew {
Part::Part(const boost::shared_ptr<PartInstance>& partInstance, ViewBase* view)
    : PartChunk(0.0f, partInstance, view)
{
    if (partInstance->getCanAggregate()) {
        view->sceneManager->setSleeping(this, true);
        if (getSortValue() < 1.0f) setSortValue(0.0f);
    } else if (getSortValue() < 0.5f) setSortValue(0.5f);
    if (partInstance) partInstance->Notifier<PartInstance, CanAggregateChanged>::addListener(this);
    connection = PartInstance::event_OutfitChanged.connect(partInstance.get(), boost::bind(&Part::invalidate, this), 10);
    invalidateMesh();
    invalidateMaterial();
}
} }

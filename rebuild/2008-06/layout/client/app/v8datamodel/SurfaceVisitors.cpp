// =============================================================================
// SurfaceVisitors.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/SurfaceVisitors.cpp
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

#include "v8datamodel/PartInstance.h"
#include "v8datamodel/Surfaces.h"
#include <boost/bind.hpp>
#include <algorithm>

namespace RBX
{

void weldInstance(boost::shared_ptr<Instance> value) {
	PartInstance* part = dynamic_cast<PartInstance*>(value.get());
	if (part) {
		Surfaces& surfaces = part->getSurfaces();
		for (int i = 0; i < 6; ++i)
			if (surfaces[static_cast<NormalId>(i)].getSurfaceType() == GLUE)
				surfaces[static_cast<NormalId>(i)].setSurfaceType(WELD);
	}
	if (value->children)
		std::for_each(value->children->begin(), value->children->end(), boost::bind(weldInstance, _1));
}

void snapInstance(boost::shared_ptr<Instance> value) {
	PartInstance* part = dynamic_cast<PartInstance*>(value.get());
	if (part) {
		Surfaces& surfaces = part->getSurfaces();
		for (int i = 0; i < 6; ++i)
			if (surfaces[static_cast<NormalId>(i)].getSurfaceType() == WELD)
				surfaces[static_cast<NormalId>(i)].setSurfaceType(STUDS);
	}
	if (value->children)
		std::for_each(value->children->begin(), value->children->end(), boost::bind(snapInstance, _1));
}

}

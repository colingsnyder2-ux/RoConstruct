// =============================================================================
// HumanoidGetPrimitives.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/HumanoidGetPrimitives.cpp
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

// INFERRED from that asm, the visitor/callback pair is not reproduced as separate functions.
#include "humanoid/Humanoid2008.h"
#include "util/Object.h"
#include "v8datamodel/ModelInstance.h"
#include "v8datamodel/PartInstance.h"
#include <vector>

namespace
{
	struct AddPrimitive
	{
		std::vector<RBX::Primitive*>* out;
		void operator()(boost::shared_ptr<RBX::Instance> child) const
		{
			if (RBX::PartInstance* part = dynamic_cast<RBX::PartInstance*>(child.get()))
				out->push_back(part->getPrimitive());
		}
	};
}

namespace RBX
{
	void Humanoid::getPrimitives(std::vector<Primitive*>& primitives)
	{
		if (this)
			if (ModelInstance* model = dynamic_cast<ModelInstance*>(getParent()))
			{
				AddPrimitive visitor = { &primitives };
				model->visitChildren(visitor);
			}
	}
}

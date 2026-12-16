// =============================================================================
// Filters.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/Filters.cpp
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

// 2008-06 native hit-test filters (inactive); evidence in native-headers/v8datamodel/Filters2008.h.
// Verified by tests/record_native_hit_filters.py. The original unit is 006601c0..00660544 (the inline
// PartInstance::getIsTransparent 006601c0 is emitted first). The PartByLocalCharacter constructor uses
// Humanoid::getHeadFromCharacter (005d75a0) from the native humanoid/Humanoid.h.
// native-flags: /O2 /Ob2 /Oy /GF /GS- /EHsc /MD /D_AFXDLL /DNDEBUG /D_MBCS /fp:fast /I{headers}/part-embedded
#include "v8datamodel/Filters2008.h"
#include "v8datamodel/PartInstance.h"
#include "v8datamodel/ModelInstance.h"
#include "Network/Players.h"
#include "humanoid/Humanoid.h" // native Humanoid::getHeadFromCharacter 005d75a0 (PartByLocalCharacter 00660380)

namespace RBX
{
	// 006601f0
	bool Unlocked::unlocked(const Primitive* testMe)
	{
		return !PartInstance::fromPrimitiveConst(testMe)->getPartLocked();
	}

	// 00660210
	FilterCharacterOcclusion::FilterCharacterOcclusion(int)
	{
	}

	// 00660220: the 0.95f literal is 008378a4; transparency is the stored (Xml) value, PartInstance +0x1e8.
	HitTestFilter::Result FilterCharacterOcclusion::filterResult(const Primitive* testMe) const
	{
		const PartInstance* part = PartInstance::fromPrimitiveConst(testMe);
		if (part->getCanCollide() && !(part->getTransparencyXml() > 0.95f))
			return HitTestFilter::INCLUDE_PRIM;
		return HitTestFilter::IGNORE_PRIM;
	}

	// 00660260
	// Parked (hard-leftover lf14): the original calls the head transparency test out of line (006601c0, thiscall on
	// head, only callers 0066028e and 006602df; fld1/fsub +0x1e8/fmul +0x328/fsubp/fcomp 0.1f), while the native
	// PartInstance.h getIsTransparent is inline and is expanded here (115 bytes against 73). Trial 1 (kept): the
	// /I{headers}/part-embedded layout, which moves alphaModifier from +0x230 to the binary's +0x328; the exact set is
	// unchanged. The remaining difference is the header definition of 006601c0 (header proposal), not this body.
	HitTestFilter::Result PartByLocalCharacter::filterResult(const Primitive* testMe) const
	{
		if (character && head)
		{
			const PartInstance* p = PartInstance::fromPrimitiveConst(testMe);

			if (p->isDescendentOf(character.get()))
			{
				return head->getIsTransparent() ? HitTestFilter::IGNORE_PRIM : HitTestFilter::STOP_TEST;
			}
		}

		return HitTestFilter::INCLUDE_PRIM;
	}

	// 006602b0: PartByLocalCharacter::filterResult and Unlocked::unlocked are inlined.
	// Parked with 00660260: the base call is inlined only once 006601c0 stays out of line (46 bytes against 97).
		HitTestFilter::Result UnlockedPartByLocalCharacter::filterResult(const Primitive* testMe) const
	{
		HitTestFilter::Result result = PartByLocalCharacter::filterResult(testMe);
		if (result == HitTestFilter::INCLUDE_PRIM)
			return Unlocked::unlocked(testMe) ? HitTestFilter::INCLUDE_PRIM : HitTestFilter::STOP_TEST;
		return result;
	}







	// 00660320: the parent test is expanded one level before the out-of-line Instance::isDescendentOf 00422ae0.
	HitTestFilter::Result FilterStairs::filterResult(const Primitive* testMe) const
	{
		if (model)
		{
			const PartInstance* part = PartInstance::fromPrimitiveConst(testMe);
			const Instance* ancestor = model.get();
			const Instance* parent = part->getParent();
			if (ancestor == parent || (parent && parent->isDescendentOf(ancestor)))
				return HitTestFilter::IGNORE_PRIM;
			if (!part->getCanCollide())
				return HitTestFilter::IGNORE_PRIM;
		}
		return HitTestFilter::INCLUDE_PRIM;
	}

	// 00660380
	PartByLocalCharacter::PartByLocalCharacter(Instance* root)
	{
		character = shared_from(Network::Players::findLocalCharacter(root));
		head = shared_from(Humanoid::getHeadFromCharacter(character.get()));
	}

	// 006604a0
	FilterStairs::FilterStairs(Instance* model)
	{
		this->model = shared_from(model);
	}
}

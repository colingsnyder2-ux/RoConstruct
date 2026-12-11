// =============================================================================
// jointstage__AutoRecover_00668470.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/jointstage__AutoRecover_00668470.cpp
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

#include "v8world/JointStage.h"

// INFERRED: 0x006a0920 is the allocator the original calls (push 0x30; call; add esp,4), so it is
extern "C" void* fn_006a0920(unsigned int size);

namespace RBX
{
	// INFERRED: unit-local copy of the ClumpStage declaration (as in the sibling JointStage2008.cpp),
	class ClumpStage : public IWorldStage
	{
	private:
		std::set<Edge*> set10;

	public:
		ClumpStage(IStage* upstream, World* world); // 0064cfd0
		~ClumpStage();

		virtual StageType getStageType();
		virtual void onEdgeAdded(Edge* e);
		virtual void onEdgeRemoving(Edge* e);

		// INFERRED: routes allocation through the original's allocator at 0x006a0920.
		static void* operator new(size_t size)
		{
			return fn_006a0920((unsigned int)size);
		}
		static void operator delete(void* p)
		{
			::operator delete(p);
		}
	};

	JointStage::JointStage(IStage* upstream, World* world)
		: IWorldStage(upstream, new ClumpStage(this, world), world)
	{
	}
}

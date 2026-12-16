// =============================================================================
// IPipelined2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/IPipelined2008.cpp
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

#include "v8kernel/IPipelined2008.h"
#include "v8kernel/Kernel2008.h"
namespace RBX
{
	IStage* IPipelined::getStage(IStage::StageType stageType) const
	{
		IStage* stage = currentStage;
		while (stage->getStageType() != stageType) {
			stage = static_cast<int>(stage->getStageType()) > static_cast<int>(stageType) ? stage->getUpstream() : stage->getDownstream();
		}
		return stage;
	}
	void IPipelined::removeFromPipeline(IStage*) { currentStage = NULL; }
	void IPipelined::putInKernel(Kernel* kernel) { currentStage = kernel; }
	void IPipelined::putInPipeline(IStage* stage) { currentStage = stage; }
	void IPipelined::putInStage(IStage* stage) { currentStage = stage; }
	void IPipelined::removeFromStage(IStage*) { currentStage = currentStage->getUpstream(); }
	Kernel* IPipelined::getKernel() const
	{
		// INFERRED: original 00645850 pushes 7; donor IStage enum has an extra stage.
		return static_cast<Kernel*>(getStage(static_cast<IStage::StageType>(7)));
	}
	void IPipelined::removeFromKernel() { currentStage = currentStage->getUpstream(); }
}

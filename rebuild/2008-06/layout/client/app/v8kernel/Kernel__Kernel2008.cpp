// =============================================================================
// Kernel__Kernel2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/Kernel__Kernel2008.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include "v8kernel/Kernel2008.h"
#include "v8kernel/KernelData.h"
#include "util/Profiling.h"

namespace RBX
{
	int Kernel::numKernels;

	Kernel::Kernel(IStage* upstream)
		: IStage(upstream, NULL),
		  inStepCode(false),
		  kernelData(new KernelData()),
		  profilingKernel(new Profiling::CodeProfiler("Kernel"))
	{
		++numKernels;
	}

	Kernel::~Kernel()
	{
		--numKernels;
		delete kernelData;
	}

	IStage::StageType Kernel::getStageType()
	{
		return KERNEL_STAGE;
	}

	int Kernel::numBodies() const
	{
		return kernelData->bodies.size();
	}

	int Kernel::numPoints() const
	{
		return kernelData->points.size();
	}

	int Kernel::numConnectors() const
	{
		return kernelData->connectors.size();
	}
}

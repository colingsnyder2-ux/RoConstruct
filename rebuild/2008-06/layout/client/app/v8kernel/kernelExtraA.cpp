// =============================================================================
// kernelExtraA.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8kernel/kernelExtraA.cpp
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

// include its native header; add missing declarations to that header under lease as // INFERRED: lines.

#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_KERNEL_STAGE_NUMBERING

#include "v8kernel/Connector2008.h"
#include "v8kernel/Kernel2008.h"
#include "v8kernel/KernelData2008.h"
#include "kernel/Constants2008.h"

#include "util/Profiling.h"

namespace RBX
{

	// INFERRED: KernelData size 0x3c differs from donor 0x30; CodeProfiler 0x20040 differs from 0xc048.
	Kernel::Kernel(IStage* upstream)
		: IStage(upstream, NULL),
		inStepCode(false),
		kernelData(new KernelData()),
		profilingKernel(new Profiling::CodeProfiler("Kernel"))
	{
		++numKernels;
	}

#ifdef KERNEL_HEADER_DECLARES_SOLVERITERATIONS
	int Kernel::solverIterations() const
	{
		return (int)sqrt(sqrt((double)(6 * kernelData->bodies.size() + kernelData->connectors.size() + 4))) + 1;
	}
#endif

	// INFERRED: the fourth argument convention and moveBodiesTest path are inferred from the binary;
}

// include its native header; add missing declarations to that header under lease as // INFERRED: lines.

#define NATIVE_PRIMITIVE_NATIVE_BODY
#define NATIVE_KERNEL_STAGE_NUMBERING

namespace RBX
{

#ifdef KERNEL_HEADER_DECLARES_SOLVERITERATIONS
#endif

	// INFERRED: the fourth argument convention and moveBodiesTest path are inferred from the binary;

}

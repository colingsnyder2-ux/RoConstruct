// =============================================================================
// Exact_NativeKernelStagesLayout.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8world/Exact_NativeKernelStagesLayout.cpp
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

#include <stddef.h>
#include "v8world/CleanStage2008.h"
#include "v8world/JointStage2008.h"
#include "v8world/SimJobStage2008.h"
#include "v8world/SimJob2008.h"
#include "v8kernel/Kernel2008.h"

struct NativeKernelStagesLayout
{
	typedef char JointIncomplete[offsetof(RBX::JointStage, incompleteJoints) == 0x10 ? 1 : -1];
	typedef char JointMap[offsetof(RBX::JointStage, jointMap) == 0x30 ? 1 : -1];
	typedef char SimJobStageJobs[offsetof(RBX::SimJobStage, simJobs) == 0x10 ? 1 : -1];
	typedef char SimJobMechanisms[offsetof(RBX::SimJob, mechanisms) == 0x4 ? 1 : -1];
	typedef char SimJobIterator[offsetof(RBX::SimJob, stageIterator) == 0x1c ? 1 : -1];
	typedef char AssemblySimJobAssembly[offsetof(RBX::AssemblySimJob, assembly) == 0x24 ? 1 : -1];
	typedef char KernelInStep[offsetof(RBX::Kernel, inStepCode) == 0xc ? 1 : -1];
	typedef char KernelData[offsetof(RBX::Kernel, kernelData) == 0x10 ? 1 : -1];
	typedef char KernelRealTime[offsetof(RBX::Kernel, realTimeConnectors) == 0x14 ? 1 : -1];
	typedef char KernelProfiling[offsetof(RBX::Kernel, profilingKernel) == 0x20 ? 1 : -1];
};

size_t nativeCleanStageSize() { return sizeof(RBX::CleanStage); }
size_t nativeJointStageSize() { return sizeof(RBX::JointStage); }
size_t nativeSimJobStageSize() { return sizeof(RBX::SimJobStage); }
size_t nativeSimJobSize() { return sizeof(RBX::SimJob); }
size_t nativeAssemblySimJobSize() { return sizeof(RBX::AssemblySimJob); }
size_t nativeKernelSize() { return sizeof(RBX::Kernel); }

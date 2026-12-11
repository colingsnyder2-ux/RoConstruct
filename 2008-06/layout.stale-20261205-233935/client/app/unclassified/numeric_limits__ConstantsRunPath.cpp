// =============================================================================
// numeric_limits__ConstantsRunPath.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/numeric_limits__ConstantsRunPath.cpp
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

// kernelStepsPerUiStep is INFERRED = kernelStepsPerWorldStep * worldStepsPerUiStep = 19 * 8 = 152 (kernelDt = 1/4560, uiDt = 1/30).
namespace RBX
{
	class Constants
	{
	public:
		static const int uiStepsPerSec();
		static const int kernelStepsPerWorldStep();
		static const int kernelStepsPerUiStep();
		static const float worldDt();
	};

	const int Constants::uiStepsPerSec() { return 30; }
	const int Constants::kernelStepsPerWorldStep() { return 19; }
	const int Constants::kernelStepsPerUiStep() { return 152; }
	const float Constants::worldDt() { return 1.0f / 240.0f; }

	int environmentalThrottleMode;
}

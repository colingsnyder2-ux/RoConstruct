// =============================================================================
// KernelGetPVStub.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/KernelGetPVStub.cpp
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

#include "v8kernel/Body2008.h"

namespace RBX
{

	class PV;

	class NativeBodyPVView
	{
	public:
		void updatePV() const;
		const PV& getPV() const;
	};

	void NativeBodyPVView::updatePV() const
	{
	}

	// dd: NativeBodyPVView::getPV is defined by KernelMimic.obj (n55 extract); the stub copy was a diff duplicate.

	class RocketPart
	{
		char prefix[0x2c8];
		Body* body;
	public:
		const G3D::CoordinateFrame& getCoordinateFrame() const;
	};

	const G3D::CoordinateFrame& RocketPart::getCoordinateFrame() const
	{
		return body->getCoordinateFrame();
	}

}

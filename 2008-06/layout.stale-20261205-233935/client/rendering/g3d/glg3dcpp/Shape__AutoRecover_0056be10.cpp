// =============================================================================
// Shape__AutoRecover_0056be10.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/g3d/glg3dcpp/Shape__AutoRecover_0056be10.cpp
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

// INFERRED: 0056be10 is an identical-COMDAT-folded function-local-static getter, not a real Shape::axes body.

namespace G3D
{
	class CoordinateFrame;

	class Shape
	{
	public:
		virtual CoordinateFrame& axes();
	};
}

namespace RBX
{
	// INFERRED: opaque layout; the ctor and dtor live elsewhere (ctor 00563070, dtor stub 007fd1a0)
	class GuidRegistryMutex
	{
	public:
		GuidRegistryMutex();
		~GuidRegistryMutex();
	};
}

G3D::CoordinateFrame& G3D::Shape::axes()
{
	static RBX::GuidRegistryMutex mutex;
	return *reinterpret_cast<G3D::CoordinateFrame*>(&mutex);
}

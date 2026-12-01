// =============================================================================
// Renderable__AutoRecover_0069fd26.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Renderable__AutoRecover_0069fd26.cpp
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

// INFERRED: no Ogre headers were provided, so the declarations below are guesses.
#include <vector>

namespace Ogre
{
	// INFERRED: minimal Plane, only needed to be a complete type for the vector.
	class Plane
	{
	public:
		float normal[3];
		float d;
	};

	// INFERRED: stand-in for the import-library entry of Renderable::getClipPlanes.
	class __declspec(dllimport) RenderableClipPlanesImport
	{
	public:
		const std::vector<Plane>& getClipPlanesImported() const;
	};

	class Renderable
	{
	public:
		virtual const std::vector<Plane>& getClipPlanes() const;
	};

	const std::vector<Plane>& Renderable::getClipPlanes() const
	{
		return reinterpret_cast<const RenderableClipPlanesImport*>(this)->getClipPlanesImported();
	}
}

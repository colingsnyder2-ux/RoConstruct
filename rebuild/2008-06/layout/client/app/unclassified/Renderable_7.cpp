// =============================================================================
// Renderable__AutoRecover_0069fd38.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Renderable__AutoRecover_0069fd38.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: 0069fd38 is a linker import thunk (jmp [__imp_...]) from rgmain's import lib.
namespace Ogre
{
	// INFERRED: stand-in for the rgmain.dll export; only the import-slot jump matters.
	class RenderableImport
	{
	public:
		__declspec(dllimport) void setPolygonModeOverrideable(bool override);
	};

	class Renderable
	{
	public:
		virtual ~Renderable() {}
		virtual void setPolygonModeOverrideable(bool override);
	};

	void Renderable::setPolygonModeOverrideable(bool override)
	{
		reinterpret_cast<RenderableImport*>(this)->setPolygonModeOverrideable(override);
	}
}

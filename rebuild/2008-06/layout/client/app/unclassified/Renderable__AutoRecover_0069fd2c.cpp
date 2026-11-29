// =============================================================================
// Renderable__AutoRecover_0069fd2c.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Renderable__AutoRecover_0069fd2c.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: 0069fd2c is a linker import thunk (jmp [IAT]) into rgmain.dll's
namespace Ogre
{
	class __declspec(dllimport) RenderableImp
	{
	public:
		bool getCastsShadows(void) const;
	};

	class Renderable
	{
	public:
		virtual bool getCastsShadows(void) const;
	};

	bool Renderable::getCastsShadows(void) const
	{
		return reinterpret_cast<const RenderableImp*>(this)->getCastsShadows();
	}
}

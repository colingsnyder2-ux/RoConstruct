// =============================================================================
// Renderable__AutoRecover_0069fd0e.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Renderable__AutoRecover_0069fd0e.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: 0x0069fd0e is a linker import thunk (jmp [IAT]) into rgmain.dll, not compiled code.
// INFERRED: no class header was provided, so this declares a minimal Ogre::Renderable.
namespace Ogre
{
	class Renderable;
}

// INFERRED: stands in for the rgmain.dll export. A one-argument __fastcall passes `this` in ecx, as __thiscall does.
extern "C" __declspec(dllimport) unsigned short __fastcall rgmain_getNumWorldTransforms(const Ogre::Renderable* self);

namespace Ogre
{
	class Renderable
	{
	public:
		virtual unsigned short getNumWorldTransforms(void) const;
	};

	unsigned short Renderable::getNumWorldTransforms(void) const
	{
		return rgmain_getNumWorldTransforms(this);
	}
}

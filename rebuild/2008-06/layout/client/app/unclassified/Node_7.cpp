// =============================================================================
// Node__AutoRecover_0069fe70.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Node__AutoRecover_0069fe70.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the real import is the mangled C++ symbol of Ogre::Node::setInitialState exported by rgmain.

namespace Ogre
{
	class Node
	{
	public:
		virtual void setInitialState();
	};
}

// INFERRED: stand-in for the imported rgmain export, which takes this in ecx.
extern "C" __declspec(dllimport) void __fastcall rgmain_Ogre_Node_setInitialState(Ogre::Node* self);

void Ogre::Node::setInitialState()
{
	rgmain_Ogre_Node_setInitialState(this);
}

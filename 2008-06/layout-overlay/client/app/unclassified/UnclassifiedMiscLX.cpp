// =============================================================================
// Node__AutoRecover_0069fe6a.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Node__AutoRecover_0069fe6a.cpp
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

// INFERRED: a tail call through a dllimport function with the same register
// INFERRED: the layout below is a placeholder, not the Ogre 1.4.5 layout.
namespace Ogre
{
	class Node
	{
	public:
		class Listener;
		virtual Listener* getListener(void) const;
	protected:
		Listener* mListener;
	};

	extern "C" __declspec(dllimport) Node::Listener* __fastcall rgmain_Node_getListener(const Node* self);

	Node::Listener* Node::getListener(void) const
	{
		return rgmain_Node_getListener(this);
	}
}

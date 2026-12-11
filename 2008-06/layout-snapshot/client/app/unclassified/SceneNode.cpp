// =============================================================================
// SceneNode__AutoRecover_0069fd44.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/SceneNode__AutoRecover_0069fd44.cpp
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

// INFERRED: 0069fd44 is a one-instruction thunk (jmp dword ptr [0x804164]) into rgmain's
// INFERRED: the classes are declared minimally here because the exact header path is not known.

namespace Ogre
{
	class Node;

	class SceneNode
	{
	public:
		// INFERRED: stand-in for the imported implementation; its name is arbitrary and only the
		// thiscall signature matters for the tail call.
		__declspec(dllimport) void setParentImported(Node* parent);

	protected:
		virtual void setParent(Node* parent);
	};

	void SceneNode::setParent(Node* parent)
	{
		setParentImported(parent);
	}
}

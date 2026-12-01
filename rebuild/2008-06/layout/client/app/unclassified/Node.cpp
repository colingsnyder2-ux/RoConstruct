// =============================================================================
// Node__AutoRecover_0069fcfc.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Node__AutoRecover_0069fcfc.cpp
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

// INFERRED: no Ogre headers are available, so Node and Matrix4 are forward-declared minimally here.
// INFERRED: the thunk is recreated as an optimized tail call. The forwarded call has the same this
// INFERRED: the imported callee is declared on a separate stand-in class (NodeImport) so it has a
namespace Ogre
{
	class Matrix4;

	class NodeImport
	{
	public:
		__declspec(dllimport) void getWorldTransformsImported(Matrix4* xform) const;
	};

	class Node
	{
	public:
		virtual void getWorldTransforms(Matrix4* xform) const;
	};

	void Node::getWorldTransforms(Matrix4* xform) const
	{
		reinterpret_cast<const NodeImport*>(this)->getWorldTransformsImported(xform);
	}
}

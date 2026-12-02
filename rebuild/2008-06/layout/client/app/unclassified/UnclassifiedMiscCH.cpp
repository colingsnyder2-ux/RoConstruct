// =============================================================================
// Node__AutoRecover_0069fe76.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Node__AutoRecover_0069fe76.cpp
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

// INFERRED: the import is modelled as a dllimport thiscall member of a stand-in type, so the

namespace Ogre
{
	// INFERRED: stand-in for the imported rgmain symbol, same thiscall shape (this in ecx, no args).
	struct NodeImportStub
	{
		__declspec(dllimport) void resetToInitialState();
	};

	class Node
	{
	public:
		virtual void resetToInitialState();
	};

	void Node::resetToInitialState()
	{
		reinterpret_cast<NodeImportStub*>(this)->resetToInitialState();
	}
}

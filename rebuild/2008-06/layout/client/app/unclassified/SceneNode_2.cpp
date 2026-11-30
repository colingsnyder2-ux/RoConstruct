// =============================================================================
// SceneNode__AutoRecover_0069fed6.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/SceneNode__AutoRecover_0069fed6.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the target at 0x0069fed6 is a bare import thunk (jmp dword ptr [0x804294]) that

namespace Ogre
{
	// INFERRED: stand-in for the imported implementation; only the IAT jump matters.
	struct ImportedSceneNode
	{
		__declspec(dllimport) bool isInSceneGraphImpl(void) const;
	};

	class SceneNode
	{
	public:
		virtual bool isInSceneGraph(void) const;
	};

	bool SceneNode::isInSceneGraph(void) const
	{
		return reinterpret_cast<const ImportedSceneNode*>(this)->isInSceneGraphImpl();
	}
}

// =============================================================================
// SceneNode__AutoRecover_0069ff5a.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/SceneNode__AutoRecover_0069ff5a.cpp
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

// INFERRED: 0x0069ff5a is a linker import thunk (jmp [0x8042ec]) for the

namespace Ogre
{
	class SceneNode
	{
	public:
		virtual void setVisible(bool visible, bool cascade);
	};

	// INFERRED: import address slot of rgmain's exported setVisible.
	// The slot name is local because the real __imp_ symbol cannot be named here.
	extern "C" void (__thiscall * const rgmain_imp_SceneNode_setVisible)(SceneNode* self, bool visible, bool cascade);

	void SceneNode::setVisible(bool visible, bool cascade)
	{
		rgmain_imp_SceneNode_setVisible(this, visible, cascade);
	}
}

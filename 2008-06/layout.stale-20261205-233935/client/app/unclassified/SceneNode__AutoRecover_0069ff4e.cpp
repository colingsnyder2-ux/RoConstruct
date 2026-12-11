// =============================================================================
// SceneNode__AutoRecover_0069ff4e.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/SceneNode__AutoRecover_0069ff4e.cpp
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

// INFERRED: forward to a __thiscall dllimport member with the same `this`

namespace Ogre
{
	class Vector3;

	// INFERRED: stand-in for the OgreMain export; only used to produce the
	// indirect jump through the import slot.
	class SceneNodeImport
	{
	public:
		__declspec(dllimport) const Vector3& getAutoTrackOffsetImpl(void);
	};

	class SceneNode
	{
	public:
		virtual const Vector3& getAutoTrackOffset(void);
	};
}

const Ogre::Vector3& Ogre::SceneNode::getAutoTrackOffset(void)
{
	return reinterpret_cast<SceneNodeImport*>(this)->getAutoTrackOffsetImpl();
}

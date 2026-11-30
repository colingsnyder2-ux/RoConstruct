// =============================================================================
// SceneNode__AutoRecover_0069ff54.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/SceneNode__AutoRecover_0069ff54.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

// INFERRED: the original at 0069ff54 is a linker-generated import thunk:
namespace Ogre
{
	class Vector3
	{
	public:
		float x, y, z;
	};

	class SceneNode;
}

// INFERRED: IAT slot at 0x008042e8; __fastcall with a single pointer keeps the object in ecx.
extern "C" const Ogre::Vector3& (__fastcall* fn_008042e8)(Ogre::SceneNode* self);

namespace Ogre
{
	class SceneNode
	{
	public:
		virtual const Vector3& getAutoTrackLocalDirection(void);
	};

	const Vector3& SceneNode::getAutoTrackLocalDirection(void)
	{
		return fn_008042e8(this);
	}
}

// =============================================================================
// Node__AutoRecover_0069fd02.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/Node__AutoRecover_0069fd02.cpp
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

// INFERRED: no Ogre headers are available, so Ogre::Node and Ogre::Quaternion are declared minimally here.
// INFERRED: the previous draft's __fastcall pointer forced "xor edx, edx". To keep ecx (this) untouched and

namespace Ogre
{
	class Quaternion;

	// INFERRED: stand-in for the imported __thiscall member (IAT slot 0x804468). The real import is
	// Ogre::Node::getWorldOrientation, which cannot be declared dllimport inside the class it is defined in.
	class NodeImport
	{
	public:
		__declspec(dllimport) const Quaternion& getWorldOrientation() const;
	};

	class Node
	{
	public:
		virtual const Quaternion& getWorldOrientation() const;
	};
}

const Ogre::Quaternion& Ogre::Node::getWorldOrientation() const
{
	return reinterpret_cast<const Ogre::NodeImport*>(this)->getWorldOrientation();
}

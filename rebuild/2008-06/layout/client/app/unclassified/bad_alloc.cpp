// =============================================================================
// AutoRecover_0069dd00.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_0069dd00.cpp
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

#include <map>
#include <string>

// INFERRED: no Ogre headers are guaranteed on the include path, so this is a minimal local
// layout. The map sits at +0x4268 and MovableObjectCollection is 0x20 bytes (the new(0x20) in
// the disassembly). Vendor body is Ogre 1.4.9 SceneManager::getMovableObjectCollection.
namespace Ogre
{

class MovableObject;

class SceneManager
{
public:
	struct MovableObjectCollection
	{
		std::map<std::string, MovableObject*> map;
		// INFERRED: remaining bytes are the auto-mutex, not touched here.
		char mutexPad[0x18];
	};

	typedef std::map<std::string, MovableObjectCollection*> MovableObjectCollectionMap;

protected:
	char pad[0x4268];
	MovableObjectCollectionMap mMovableObjectCollectionMap; // +0x4268

	MovableObjectCollection* getMovableObjectCollection(const std::string& typeName);
};

SceneManager::MovableObjectCollection*
SceneManager::getMovableObjectCollection(const std::string& typeName)
{
	MovableObjectCollectionMap::iterator i = mMovableObjectCollectionMap.find(typeName);
	if (i == mMovableObjectCollectionMap.end())
	{
		// create
		MovableObjectCollection* newCollection = new MovableObjectCollection();
		mMovableObjectCollectionMap[typeName] = newCollection;
		return newCollection;
	}
	else
	{
		return i->second;
	}
}

}

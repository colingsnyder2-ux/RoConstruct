// =============================================================================
// VisualEngine__OgreSubMeshNames2008.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/rendering/rbxogre/VisualEngine__OgreSubMeshNames2008.cpp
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

#include "OgreRbx/VisualEngine2008.h"
#include <boost/thread/recursive_mutex.hpp>
namespace Ogre
{
// INFERRED: map base, zero-initialized counter and recursive mutex from constructor 0054abe0.
struct SubMeshRegistry : SubMeshNames { int count; boost::recursive_mutex mutex; SubMeshRegistry() { count = 0; } };
SubMeshNames* subMeshNames;
boost::once_flag subMeshNamesOnce = BOOST_ONCE_INIT;
void initializeSubMeshNames() { subMeshNames = new SubMeshRegistry; }
}

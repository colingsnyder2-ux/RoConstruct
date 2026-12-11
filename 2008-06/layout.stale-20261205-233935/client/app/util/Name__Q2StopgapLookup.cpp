// =============================================================================
// Name__Q2StopgapLookup.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/Name__Q2StopgapLookup.cpp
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

#include <boost/thread/mutex.hpp>
#include <map>
#include <string>
typedef boost::mutex Lock;
typedef boost::mutex::scoped_lock Guard;
typedef std::map<std::string,void*> Map;
extern void __cdecl initialize(void (__cdecl*)(),void*);
extern void __cdecl initializeLock();
extern void __cdecl initializeDefault();
extern Lock* __cdecl getLock();
extern const Map* __cdecl getMap();
extern unsigned char lockStorage,defaultStorage;
extern void* defaultValue;
void* __cdecl lookup(const std::string& key) {
 initialize(initializeLock,&lockStorage);
 Guard guard(*getLock());
 Map::const_iterator it=getMap()->find(key);
 if(it!=getMap()->end()) return it->second;
 initialize(initializeDefault,&defaultStorage);
 return defaultValue;
}

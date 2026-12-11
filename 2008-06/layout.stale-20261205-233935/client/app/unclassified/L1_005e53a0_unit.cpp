// =============================================================================
// L1_005e53a0_unit.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/L1_005e53a0_unit.cpp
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

#include <vector>
struct Item;struct Destination{int reserved;std::vector<Item*>items;};struct Source{int reserved;std::vector<Item*>items;};struct Item{Destination*object;};
extern "C" void __cdecl detach(std::vector<Item*>*,Item**);
void __cdecl transfer(Source*source,Destination*destination){while(source->items.size()!=0){Item*item=*(source->items.end()-1);Destination*old=item->object;if(old){Item*owner=item;detach(&old->items,&owner);item->object=0;}if(destination){Item*value=item;destination->items.push_back(value);item->object=destination;}}}

// =============================================================================
// replicator__Unit_004adec0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/network/replicator__Unit_004adec0.cpp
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
struct Stream{int x;};
struct Key;
extern Stream& __cdecl operator<<(Stream&,unsigned int);extern Stream& __cdecl operator<<(Stream&,const std::string&);
struct S{std::map<const Key*,unsigned int> values;std::string get(const Key*);void f(Stream&);};
void S::f(Stream&output){output<<(unsigned int)values.size();for(std::map<const Key*,unsigned int>::iterator it=values.begin();it!=values.end();++it){unsigned int v=(*it).second;output<<v;std::string text=get((*it).first);output<<text;}}

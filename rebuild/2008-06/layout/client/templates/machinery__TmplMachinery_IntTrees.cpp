// =============================================================================
// machinery__TmplMachinery_IntTrees.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/templates/machinery__TmplMachinery_IntTrees.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <set>
#include <map>
template class std::set<int>;
template class std::map<int, int>;
std::pair<std::set<int>::iterator,bool> ins(std::set<int>& s,int v){ return s.insert(v); }
std::set<int>::iterator insh(std::set<int>& s,std::set<int>::iterator w,int v){ return s.insert(w,v); }
std::set<int>::iterator era(std::set<int>& s,std::set<int>::iterator w){ return s.erase(w); }
std::set<int>::iterator era2(std::set<int>& s,std::set<int>::iterator a,std::set<int>::iterator b){ return s.erase(a,b); }
std::set<int>::size_type era3(std::set<int>& s,int k){ return s.erase(k); }
int& mi(std::map<int,int>& m,int k){ return m[k]; }
std::map<int,int>::iterator minsh(std::map<int,int>& m,std::map<int,int>::iterator w,const std::pair<const int,int>& v){ return m.insert(w,v); }

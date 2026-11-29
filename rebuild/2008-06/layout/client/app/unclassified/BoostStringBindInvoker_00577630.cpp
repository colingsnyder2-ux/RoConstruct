// =============================================================================
// BoostStringBindInvoker_00577630.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/BoostStringBindInvoker_00577630.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <string>
#include <boost/bind.hpp>
#include <boost/function.hpp>

std::string rbxStringFnA(std::string s);
std::string rbxStringFnB(std::string s);

void assignStringBindA(boost::function0<void>& f, const std::string& s)
{
	f = boost::bind(&rbxStringFnA, s);
}

void assignStringBindB(boost::function0<void>& f, const std::string& s)
{
	f = boost::bind(&rbxStringFnB, s);
}

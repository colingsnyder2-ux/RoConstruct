// =============================================================================
// datamodel__BoostStringBindInvoker_00577630.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/datamodel__BoostStringBindInvoker_00577630.cpp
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

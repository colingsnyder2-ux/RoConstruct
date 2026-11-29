// =============================================================================
// AutoRecover_005e01b0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (organized layout, one file per original source path)
//   Path    : rebuild/2008-06/layout/client/app/unclassified/AutoRecover_005e01b0.cpp
//
// Recovered from the shipped binary and tidied for this layout. Where this file
// is a compiled unit, its object is checked identical to the live recovery source
// (same compiler and flags). Not a source-only client, a server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <string>
#include <sstream>
#include <boost/lexical_cast.hpp>

// INFERRED: this is boost::lexical_cast<unsigned short>(const std::string&) instantiated out of line.
// The disassembly shows the usual steps: stringstream, unsetf(skipws), precision(5),
// operator<<(string), operator>>(unsigned short), get()==EOF check, and a bad_lexical_cast throw otherwise.
extern "C" unsigned short fn_005e01b0(const std::string& s)
{
    return boost::lexical_cast<unsigned short>(s);
}

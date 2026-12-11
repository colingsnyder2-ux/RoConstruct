// =============================================================================
// DataModel__AutoRecover_005be120.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/DataModel__AutoRecover_005be120.cpp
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

#include <sstream>
#include <string>
#include <boost/lexical_cast.hpp>
#include <boost/throw_exception.hpp>

// INFERRED: this is boost::lexical_cast<int>(const std::string&) inlined as a standalone function.
extern "C" int fn_005be120(const std::string& arg)
{
    std::stringstream ss;
    ss.unsetf(std::ios_base::skipws);
    ss.precision(10);

    int result;
    if (!(ss << arg).fail() && !(ss >> result).fail() && ss.get() == EOF)
        return result;

    boost::throw_exception(boost::bad_lexical_cast());
    return 0;
}

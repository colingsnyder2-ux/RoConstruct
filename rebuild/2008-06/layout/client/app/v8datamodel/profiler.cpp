// =============================================================================
// DataModel__AutoRecover_005019f0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/DataModel__AutoRecover_005019f0.cpp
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
#include <boost/lexical_cast.hpp>
#include <windows.h>

namespace RBX
{
namespace Render
{

static __declspec(noinline) std::string getMaxRes()
{
	int width = GetSystemMetrics(SM_CXSCREEN);
	int height = GetSystemMetrics(SM_CYSCREEN);
	std::string w = boost::lexical_cast<std::string>(width);
	std::string h = boost::lexical_cast<std::string>(height);
	// INFERRED: the separator literal at 0x80f0cc is "x"
	return w + "x" + h;
}

}
}

// INFERRED: thin caller so MSVC compiles static getMaxRes with internal-linkage IPA matching RenderSpecData.cpp.
std::string Local_005019f0_keep()
{
	return RBX::Render::getMaxRes();
}

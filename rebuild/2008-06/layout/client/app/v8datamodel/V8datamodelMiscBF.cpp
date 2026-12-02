// =============================================================================
// datamodel__007f3530_httpgetinit.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/datamodel__007f3530_httpgetinit.cpp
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

#ifdef RBX_NATIVE_DATAMODEL_HTTPGET
#include "reflection/reflection.h"
#include "v8datamodel/DataModel.h"
#include <string>

namespace RBX
{
	static Reflection::BoundFuncDesc<DataModel, std::string(std::string, bool), 2> httpGetFunction(
		&DataModel::httpGet,
		"HttpGet",
		"url",
		"synchronous",
		false,
		static_cast<Reflection::FunctionDescriptor::Security>(4));
}
#endif

#ifdef RBX_NATIVE_DATAMODEL_DOHTTP
#include "util/Http.h"
#include "v8datamodel/DataModel.h"
#include <sstream>

namespace RBX
{
	std::string DataModel::doHttpGet(std::string url)
	{
		std::string result;
		Http(url.c_str()).get(result);
		return result;
	}

	std::string DataModel::doHttpPost(std::string url, std::string data)
	{
		std::string result;
		Http(url).post(std::istringstream(data), true, result);
		return result;
	}
}
#endif

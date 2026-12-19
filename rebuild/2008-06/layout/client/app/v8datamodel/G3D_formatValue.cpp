// =============================================================================
// Fn_005c8fa0.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/v8datamodel/G3D_formatValue.cpp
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

#include "Replicator.h"
#include "util/Log.h"
#include "util/Name.h"

namespace RBX
{

	template<>
	void Stats::Item::formatValue<G3D::Stopwatch>(const G3D::Stopwatch& sw)
	{
		val = sw.smoothElapsedTime();
		if (sw.smoothElapsedTime() > 0) {
			std::string t = Log::formatTime(sw.smoothElapsedTime());
			sValue = G3D::format("%s (%.3gfps)", t.c_str(), 1.0 / sw.smoothElapsedTime());
		} else {
			sValue = Log::formatTime(sw.smoothElapsedTime());
		}
	}

}

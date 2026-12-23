// =============================================================================
// list_clear.cpp
// =============================================================================
// RoConstruct: matching-decompilation / source recovery of the 2008-06 Roblox client.
//   Project : https://github.com/colingsnyder2-ux/RoConstruct
//   Branch  : layout/2008-06 (recovered source placed at a best-guess original path)
//   Path    : rebuild/2008-06/layout/client/app/util/list_clear.cpp
//
// Recovered from the shipped binary and tidied for this layout. The path and the file
// boundaries are inferred (the 2007 client PDB names sources, not this build), and this file may hold only part of an
// original source file. Each function in it compiles to bytes identical to the 2008-06
// binary (same compiler and flags, relocations compared). Not a source-only client, a
// server match or a runtime gate.
// Names or fields marked "// INFERRED:" are not in the binary and rest on stated evidence.
// Hex numbers in comments are addresses in the 2008-06 binary; more notes are in
// rebuild/2008-06/layout/evidence.json.
// =============================================================================

#include <list>
#include <vector>
#include "util/ContentId.h"
#include "util/ContentRequest.h"

namespace RBX
{
	struct ContentRequest // INFERRED: 0x38 bytes, member layout as util/ContentProvider.h; destructor implicit
	{
		ContentId id;
		std::vector<RequestCallback> callbacks;
		bool operator==(const ContentId& other) const { return id.toString() == other.toString(); }
		ContentRequest(const ContentRequest&);
		ContentRequest();
	};
}

// Explicit instantiations: they give this file the same symbols as the original object,
// where other files used them. Likely removable once the whole client links and those users exist.
template void std::list<RBX::ContentRequest,std::allocator<RBX::ContentRequest> >::clear(void);
